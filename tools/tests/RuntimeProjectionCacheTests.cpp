#define VRV_PROJCACHE_TEST_HOOKS
#include "RuntimeProjectionCache.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace vrv::projcache;
namespace fs = std::filesystem;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL RuntimeProjectionCacheTests: %s\n", why);
        std::exit(1);
    }
}

static bool WriteFileExact(const fs::path &p, const std::string &bytes) {
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    return static_cast<bool>(out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())));
}

struct SyncLatch {
    std::mutex m;
    std::condition_variable cv;
    bool flag = false;
    void Signal() {
        { std::lock_guard<std::mutex> lk(m); flag = true; }
        cv.notify_all();
    }
    bool WaitForMs(unsigned ms) {
        std::unique_lock<std::mutex> lk(m);
        return cv.wait_for(lk, std::chrono::milliseconds(ms), [&] { return flag; });
    }
};

#if defined(_WIN32)
static std::wstring GetSelfExePath() {
    std::wstring buf(32768, L'\0');
    const DWORD n = GetModuleFileNameW(nullptr, &buf[0], static_cast<DWORD>(buf.size()));
    buf.resize(n);
    return buf;
}

static bool SpawnChildProcess(const std::wstring &args, PROCESS_INFORMATION &pi) {
    std::memset(&pi, 0, sizeof(pi));
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    std::wstring cmd = L"\"" + GetSelfExePath() + L"\" " + args;
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(L'\0');
    return CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi) != 0;
}

static int RunWorkerMode(int argc, char **argv) {
    if (argc < 4) return 2;
    const std::string mode = argv[2];
    const fs::path runtimeRoot = fs::u8path(argv[3]);
    const fs::path cacheRoot = runtimeRoot / kCacheFolderName;

    if (mode == "hold-lease") {
        // args: --worker hold-lease <runtimeRoot> <depKey> <readyFile>
        if (argc < 6) return 2;
        const std::string depKey = argv[4];
        const fs::path readyFile = fs::u8path(argv[5]);
        auto loaded = TryLoad(runtimeRoot, depKey);
        if (!loaded.hit || !loaded.lease.Valid()) return 3;
        WriteFileExact(readyFile, loaded.folderAscii + "\n" + loaded.lease.LeasePath().u8string() + "\n");
        // Stay alive holding OS lease until terminated by parent (up to 30s safety cap)
        std::this_thread::sleep_for(std::chrono::seconds(30));
        return 0;
    }
    if (mode == "hold-coord-lock") {
        // args: --worker hold-coord-lock <runtimeRoot> <readyFile>
        if (argc < 5) return 2;
        const fs::path readyFile = fs::u8path(argv[4]);
        detail::CoordLockGuard lock;
        if (!lock.Acquire(cacheRoot, 5000)) return 3;
        WriteFileExact(readyFile, "LOCKED\n");
        std::this_thread::sleep_for(std::chrono::seconds(30));
        return 0;
    }
    if (mode == "stress-reader") {
        // args: --worker stress-reader <runtimeRoot> <iters>
        if (argc < 5) return 2;
        const int iters = std::atoi(argv[4]);
        for (int i = 0; i < iters; ++i) {
            const std::string k = "ver=0.4.9b|mp_stress=" + std::to_string(i % 6);
            auto loaded = TryLoad(runtimeRoot, k);
            if (loaded.hit) {
                if (!loaded.lease.Valid()) return 10;
                // Hold lease briefly while other OS processes sweep & publish
                std::this_thread::sleep_for(std::chrono::milliseconds(3));
                // Verify mounted generation STILL exists intact while lease is held!
                std::error_code ec;
                if (!fs::is_directory(loaded.cacheDir, ec)) return 11;
                if (!fs::is_regular_file(loaded.cacheDir / L"ivtank.odf", ec)) return 12;
                if (!fs::is_regular_file(loaded.cacheDir / L"COMPLETE", ec)) return 13;
                std::string body;
                if (!detail::ReadAllFile(loaded.cacheDir / L"ivtank.odf", body) || body.empty()) return 14;
                loaded.lease.Release();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return 0;
    }
    if (mode == "stress-publisher") {
        // args: --worker stress-publisher <runtimeRoot> <iters>
        if (argc < 5) return 2;
        const int iters = std::atoi(argv[4]);
        std::map<std::string, std::string> files{
            { "ivtank.odf", "[GameObjectClass]\nscrapCost = 55\n// mp\n" },
            { "vrv_runtime_probe.odf", "[VRV]\r\nvalue = 719\r\n" }
        };
        for (int i = 0; i < iters; ++i) {
            const std::string k = "ver=0.4.9b|mp_stress=" + std::to_string(i % 6);
            auto pub = Publish(runtimeRoot, k, files, {}, {}, {}, false);
            if (!pub.ok) return 20;
            if (!pub.lease.Valid()) return 21;
            std::error_code ec;
            if (!fs::is_directory(pub.cacheDir, ec)) return 22;
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            if (!fs::is_regular_file(pub.cacheDir / L"ivtank.odf", ec)) return 23;
            pub.lease.Release();
        }
        return 0;
    }
    if (mode == "stress-sweeper") {
        // args: --worker stress-sweeper <runtimeRoot> <iters>
        if (argc < 5) return 2;
        const int iters = std::atoi(argv[4]);
        for (int i = 0; i < iters; ++i) {
            auto r = SweepAndPruneDetailed(cacheRoot);
            if (r.abortedFailClosed && !r.lockTimedOut) return 30;
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        return 0;
    }
    return 4;
}
#endif

int main(int argc, char **argv) {
#if defined(_WIN32)
    if (argc >= 3 && std::string(argv[1]) == "--worker") {
        return RunWorkerMode(argc, argv);
    }
#else
    (void)argc;
    (void)argv;
#endif
    const fs::path root = fs::temp_directory_path() / ("VRV-projcache-v2-" + std::to_string(detail::CurrentPid()));
    std::error_code ec;
    fs::remove_all(root, ec);
    const fs::path runtimeRoot = root / L"Runtime";
    const fs::path srcRootA    = root / L"WorkshopSourceA";
    const fs::path srcRootB    = root / L"WorkshopSourceB";
    const fs::path extRoot     = root / L"ExternalDeps";
    fs::create_directories(runtimeRoot, ec);
    fs::create_directories(srcRootA / L"odfs", ec);
    fs::create_directories(srcRootB / L"odfs", ec);
    fs::create_directories(extRoot, ec);

    // -------------------------------------------------------------------------
    // 0. SHA-256 NIST vector + hardware BCrypt vs portable C++ bit-for-bit parity
    // -------------------------------------------------------------------------
    Check(detail::Sha256Bytes("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
          "SHA-256 empty string matches FIPS 180-4");
    Check(detail::Sha256Bytes("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
          "SHA-256 'abc' matches FIPS 180-4");
    {
        // Multi-chunk (>64 KB) differential parity between FastSha256 (BCrypt) and portable Sha256
        std::string payload(131079, '\0');
        for (size_t i = 0; i < payload.size(); ++i) payload[i] = static_cast<char>((i * 73u + 17u) & 0xFFu);
        detail::Sha256 sw;
        sw.Update(payload);
        const std::string expectedSw = sw.FinalHex();
        detail::FastSha256 hw;
        hw.Update(payload.data(), 40000);
        hw.Update(payload.data() + 40000, payload.size() - 40000);
        Check(hw.FinalHex() == expectedSw && detail::Sha256Bytes(payload) == expectedSw,
              "P1-04: FastSha256 matches portable FIPS 180-4 Sha256 bit-for-bit across multi-chunk payload");
    }

    // -------------------------------------------------------------------------
    // 1. P0-03: Source fingerprinting (content-verified, restored mtime, archives,
    //    root removal, precedence flip, unreadable dependency)
    // -------------------------------------------------------------------------
    const fs::path odfA = srcRootA / L"odfs" / L"ivtank.odf";
    const fs::path aipA = srcRootA / L"odfs" / L"vsr_f6_0.aip";
    const fs::path pakA = srcRootA / L"data.pak";
    const fs::path odfB = srcRootB / L"odfs" / L"ivscout.odf";
    Check(WriteFileExact(odfA, "[GameObjectClass]\nscrapCost = 55\n"), "seed ivtank.odf");
    Check(WriteFileExact(aipA, "[Start]\nplan = 10\n"), "seed vsr_f6_0.aip");
    Check(WriteFileExact(pakA, std::string("PACK\x01\x02\x03\x04", 8)), "seed data.pak");
    Check(WriteFileExact(odfB, "[GameObjectClass]\nscrapCost = 50\n"), "seed ivscout.odf");

    const auto fp1 = FingerprintSourceRootsVerified({ srcRootA, srcRootB });
    Check(fp1.ok && fp1.digest.size() == 64 && fp1.filesHashed == 4,
          "P0-03: FingerprintSourceRootsVerified produces 64-hex SHA-256 over all 4 files");

    // Restored timestamp + EXACT same byte size edit MUST change fingerprint!
    {
        const auto origTime = fs::last_write_time(odfA, ec);
        Check(!ec, "capture original mtime");
        Check(WriteFileExact(odfA, "[GameObjectClass]\nscrapCost = 99\n"), "same-size edit to ivtank.odf");
        fs::last_write_time(odfA, origTime, ec);
        Check(!ec, "restore original mtime");
        const auto fpSameSize = FingerprintSourceRootsVerified({ srcRootA, srcRootB });
        Check(fpSameSize.ok && fpSameSize.digest != fp1.digest,
              "P0-03: same-size edit with restored mtime invalidates fingerprint");
        // Restore original content
        Check(WriteFileExact(odfA, "[GameObjectClass]\nscrapCost = 55\n"), "restore ivtank.odf");
        fs::last_write_time(odfA, origTime, ec);
        Check(FingerprintSourceRootsVerified({ srcRootA, srcRootB }).digest == fp1.digest,
              "P0-03: restoring content reproduces identical digest");
    }

    // Archive replacement (same size + restored mtime on .pak)
    {
        const auto origTime = fs::last_write_time(pakA, ec);
        Check(WriteFileExact(pakA, std::string("PACK\x01\x02\x03\xFF", 8)), "same-size edit to data.pak");
        fs::last_write_time(pakA, origTime, ec);
        const auto fpPak = FingerprintSourceRootsVerified({ srcRootA, srcRootB });
        Check(fpPak.ok && fpPak.digest != fp1.digest,
              "P0-03: archive (.pak) replacement with restored mtime invalidates fingerprint");
        Check(WriteFileExact(pakA, std::string("PACK\x01\x02\x03\x04", 8)), "restore data.pak");
    }

    // Source precedence swap ({A, B} vs {B, A})
    {
        const auto fpSwapped = FingerprintSourceRootsVerified({ srcRootB, srcRootA });
        Check(fpSwapped.ok && fpSwapped.digest != fp1.digest,
              "P0-03: source root precedence flip invalidates fingerprint");
    }

    // Source root removal
    {
        const auto fpRemoved = FingerprintSourceRootsVerified({ srcRootA });
        Check(fpRemoved.ok && fpRemoved.digest != fp1.digest,
              "P0-03: removing a source root invalidates fingerprint");
    }

    // Unreadable source file fails closed (Windows exclusive lock / POSIX chmod 000)
    {
#if defined(_WIN32)
        HANDLE lockH = CreateFileW(odfA.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        Check(lockH != INVALID_HANDLE_VALUE, "open exclusive lock on ivtank.odf");
        const auto fpUnreadable = FingerprintSourceRootsVerified({ srcRootA, srcRootB });
        CloseHandle(lockH);
        Check(!fpUnreadable.ok && fpUnreadable.digest.empty(),
              "P0-03: unreadable source file fails closed");
#else
        if (::geteuid() != 0) {
            ::chmod(odfA.c_str(), 0);
            const auto fpUnreadable = FingerprintSourceRootsVerified({ srcRootA, srcRootB });
            ::chmod(odfA.c_str(), 0644);
            Check(!fpUnreadable.ok && fpUnreadable.digest.empty(),
                  "P0-03: unreadable source file fails closed");
        }
#endif
    }

    // -------------------------------------------------------------------------
    // 2. Cold miss, atomic Publish, warm hit with VfsDep + ExtDep verification
    // -------------------------------------------------------------------------
    const fs::path extPak = extRoot / L"bz2_data.pak";
    const std::string extPakBytes = "BZ2PAK_CONTENT_V1";
    Check(WriteFileExact(extPak, extPakBytes), "seed external bz2_data.pak");

    std::map<std::string, std::string> mockVfs{
        { "ivtank.odf", "[GameObjectClass]\nscrapCost = 55\n" },
        { "ivtank01.wav", std::string("RIFF\x10\x00\x00\x00WAVEfmt ", 16) }
    };
    bool vfsReadable = true;
    const VfsVerifier vfsCheck = [&](const std::string &name) -> VfsProbeResult {
        VfsProbeResult r{};
        if (!vfsReadable) { r.readable = false; return r; }
        r.readable = true;
        const auto it = mockVfs.find(name);
        if (it == mockVfs.end()) {
            r.exists = false;
            return r;
        }
        r.exists = true;
        r.size = it->second.size();
        r.sha256 = detail::Sha256Bytes(it->second);
        return r;
    };

    const std::vector<VfsDep> vfsDeps{
        { "ivtank.odf", true, mockVfs["ivtank.odf"].size(), detail::Sha256Bytes(mockVfs["ivtank.odf"]) },
        { "ivtank01.wav", true, mockVfs["ivtank01.wav"].size(), detail::Sha256Bytes(mockVfs["ivtank01.wav"]) },
        { "optional_override.odf", false, 0, "" }
    };
    const std::vector<ExtDep> extDeps{
        { extPak.u8string(), true, extPakBytes.size(), detail::Sha256Bytes(extPakBytes) },
        { (extRoot / L"missing_addon.pak").u8string(), false, 0, "" }
    };

    const std::string depKeyCold = "ver=0.4.9b|build=b1|net=0|par=1|lod=1|roots=" + fp1.digest;

    Check(!TryLoad(runtimeRoot, depKeyCold, vfsCheck).hit, "cold startup misses cache");

    std::map<std::string, std::string> projected{
        { "ivtank.odf", "[GameObjectClass]\nscrapCost = 55\n// projected\n" },
        { "vsr_f6_0.aip", "[Start]\nplan = 10\n// projected\n" },
        { "vrv_runtime_probe.odf", "[VRV]\r\nvalue = 719\r\n" },
        { "wire_ivtank.dds", std::string("DDS \x7C\x00\x00\x00\x01\x02\x03\x04\x05\x06\x07\x08", 16) },
        { "vrv_quiet.wav", std::string(128, '\x11') }
    };
    std::vector<std::string> radioNames{ "ivtank01.wav", "ivtank02.wav" };
    std::vector<std::string> impacts{ "xbulgnd", "xmortgnd" };
    std::vector<CachedBlast> blasts{
        { "xmortgnd", 250.0f, 18.5f, true, 3 },
        { "xbulgnd", 15.0f, 2.0f, false, 1 }
    };

    // Publish rejects case-insensitive filename collision upfront
    {
        std::map<std::string, std::string> colliding = projected;
        colliding["IVTANK.ODF"] = "collision";
        const auto badPub = Publish(runtimeRoot, depKeyCold, colliding, radioNames, impacts, blasts, true, vfsDeps, extDeps);
        Check(!badPub.ok && std::string(badPub.errorReason) == "case_collision_publish",
              "P0-01: Publish rejects case-insensitive duplicate output filenames");
    }

    auto pub = Publish(runtimeRoot, depKeyCold, projected, radioNames, impacts, blasts, true, vfsDeps, extDeps);
    Check(pub.ok && pub.lease.Valid() && pub.writtenFiles == projected.size(),
          "Publish succeeds with active lease and exact file count");
    pub.lease.Release();

    // Warm hit verifies SHA-256 of every cached file, VfsDep, and ExtDep
    {
        auto warm = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(warm.hit && warm.lease.Valid(), "warm startup hits cache and acquires active lease");
        Check(warm.reusedFiles == projected.size() && warm.reusedBytes == pub.writtenBytes,
              "warm hit reuses all cached files and exact byte count");
        Check(warm.manifest.lodStore == true &&
              warm.manifest.radioPurgeNames == radioNames &&
              warm.manifest.impactNames == impacts &&
              warm.manifest.blasts.size() == 2 &&
              warm.manifest.vfsDeps.size() == 3 &&
              warm.manifest.extDeps.size() == 2,
              "warm hit restores complete manifest metadata");
    }

    // Effective VFS winner change (same-size edit in VFS!) invalidates warm hit
    {
        mockVfs["ivtank.odf"] = "[GameObjectClass]\nscrapCost = 99\n";
        const auto miss = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!miss.hit && std::string(miss.missReason) == "vfs_dependency_changed",
              "P0-03: same-size VFS winner change invalidates warm hit");
        mockVfs["ivtank.odf"] = "[GameObjectClass]\nscrapCost = 55\n";
    }

    // Negative VFS probe turning positive (new override added!) invalidates warm hit
    {
        mockVfs["optional_override.odf"] = "[GameObjectClass]\n";
        const auto miss = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!miss.hit && std::string(miss.missReason) == "vfs_dependency_changed",
              "P0-03: newly appearing VFS resource invalidates warm hit");
        mockVfs.erase("optional_override.odf");
    }

    // Unreadable VFS fails closed
    {
        vfsReadable = false;
        const auto miss = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!miss.hit && std::string(miss.missReason) == "vfs_dependency_unreadable",
              "P0-03: unreadable VFS dependency fails closed");
        vfsReadable = true;
    }

    // External dependency (BZ2 PAK / LodCache) same-size edit with restored mtime invalidates warm hit
    {
        const auto origTime = fs::last_write_time(extPak, ec);
        Check(WriteFileExact(extPak, "BZ2PAK_CONTENT_V2"), "same-size edit to bz2_data.pak");
        fs::last_write_time(extPak, origTime, ec);
        const auto miss = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!miss.hit && std::string(miss.missReason) == "ext_dependency_changed",
              "P0-03: external PAK same-size edit with restored mtime invalidates warm hit");
        Check(WriteFileExact(extPak, extPakBytes), "restore bz2_data.pak");
    }

    // -------------------------------------------------------------------------
    // 3. P0-01: Adversarial content-integrity tampering tests
    // -------------------------------------------------------------------------
    // 3a. Same-size ODF modification (scrapCost = 55 -> 99)
    {
        const fs::path fp = pub.cacheDir / L"ivtank.odf";
        Check(WriteFileExact(fp, "[GameObjectClass]\nscrapCost = 99\n// projected\n"), "tamper ivtank.odf same size");
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "digest_mismatch_cached_file",
              "P0-01: same-size ODF tamper rejected with digest_mismatch_cached_file");
        Check(WriteFileExact(fp, projected["ivtank.odf"]), "restore ivtank.odf");
    }

    // 3b. Same-size AIP modification
    {
        const fs::path fp = pub.cacheDir / L"vsr_f6_0.aip";
        Check(WriteFileExact(fp, "[Start]\nplan = 99\n// projected\n"), "tamper vsr_f6_0.aip same size");
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "digest_mismatch_cached_file",
              "P0-01: same-size AIP tamper rejected with digest_mismatch_cached_file");
        Check(WriteFileExact(fp, projected["vsr_f6_0.aip"]), "restore vsr_f6_0.aip");
    }

    // 3c. Binary DDS & WAV single-byte modification (same size)
    {
        const fs::path ddsPath = pub.cacheDir / L"wire_ivtank.dds";
        std::string dds = projected["wire_ivtank.dds"];
        dds[10] ^= 0x01;
        Check(WriteFileExact(ddsPath, dds), "single-byte flip in wire_ivtank.dds");
        const auto badDds = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!badDds.hit && std::string(badDds.missReason) == "digest_mismatch_cached_file",
              "P0-01: single-byte binary DDS tamper rejected");
        Check(WriteFileExact(ddsPath, projected["wire_ivtank.dds"]), "restore wire_ivtank.dds");

        const fs::path wavPath = pub.cacheDir / L"vrv_quiet.wav";
        std::string wav = projected["vrv_quiet.wav"];
        wav[64] = '\x22';
        Check(WriteFileExact(wavPath, wav), "single-byte flip in vrv_quiet.wav");
        const auto badWav = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!badWav.hit && std::string(badWav.missReason) == "digest_mismatch_cached_file",
              "P0-01: single-byte binary WAV tamper rejected");
        Check(WriteFileExact(wavPath, projected["vrv_quiet.wav"]), "restore vrv_quiet.wav");
    }

    // 3d. Truncated output
    {
        const fs::path fp = pub.cacheDir / L"ivtank.odf";
        Check(WriteFileExact(fp, "short"), "truncate ivtank.odf");
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "size_mismatch_cached_file",
              "P0-01: truncated cached output rejected with size_mismatch_cached_file");
        Check(WriteFileExact(fp, projected["ivtank.odf"]), "restore ivtank.odf");
    }

    // 3e. Missing output
    {
        const fs::path fp = pub.cacheDir / L"ivtank.odf";
        fs::remove(fp, ec);
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "missing_cached_file",
              "P0-01: missing cached output rejected with missing_cached_file");
        Check(WriteFileExact(fp, projected["ivtank.odf"]), "restore ivtank.odf");
    }

    // 3f. Modified manifest, legacy v1 manifest, duplicate names, case-insensitive collision in manifest
    {
        std::string origMan;
        Check(detail::ReadAllFile(pub.cacheDir / L"manifest.bin", origMan), "read manifest");

        // Corrupt body without updating SHA256
        std::string badMan = origMan;
        const size_t pos = badMan.find("LOD ");
        Check(pos != std::string::npos, "locate LOD line");
        badMan[pos + 4] = (badMan[pos + 4] == '1') ? '0' : '1';
        Check(detail::WriteAllFile(pub.cacheDir / L"manifest.bin", badMan), "write tampered manifest");
        const auto rCorrupt = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!rCorrupt.hit && std::string(rCorrupt.missReason) == "manifest_corrupt",
              "P0-01: tampered manifest rejected via SHA-256 signature");

        // Legacy V1 header rejected cleanly
        std::string v1Man = "VRV_PROJCACHE_V1\nDEP x\nCRC 0000000000000000\n";
        Check(detail::WriteAllFile(pub.cacheDir / L"manifest.bin", v1Man), "write v1 manifest");
        const auto rV1 = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!rV1.hit && std::string(rV1.missReason) == "manifest_version_mismatch",
              "P0-01: legacy VRV_PROJCACHE_V1 manifest explicitly rejected");

        // Duplicate filename in re-signed manifest rejected
        CachedManifest dupM{};
        const char *parseErr = nullptr;
        Check(detail::ParseManifest(origMan, dupM, parseErr), "parse original manifest");
        dupM.files.push_back(dupM.files[0]);
        Check(detail::WriteAllFile(pub.cacheDir / L"manifest.bin", detail::SerializeManifest(dupM)), "write dup manifest");
        const auto rDup = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!rDup.hit && std::string(rDup.missReason) == "duplicate_manifest_file",
              "P0-01: duplicate filename in manifest rejected");

        // Case-insensitive collision in re-signed manifest rejected
        dupM.files.back().name = "IVTANK.ODF";
        Check(detail::WriteAllFile(pub.cacheDir / L"manifest.bin", detail::SerializeManifest(dupM)), "write case-collision manifest");
        const auto rCase = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!rCase.hit && std::string(rCase.missReason) == "case_collision_manifest_file",
              "P0-01: case-insensitive filename collision in manifest rejected");

        // Restore valid manifest
        Check(detail::WriteAllFile(pub.cacheDir / L"manifest.bin", origMan), "restore manifest");
        Check(TryLoad(runtimeRoot, depKeyCold, vfsCheck).hit, "restored manifest hits again");
    }

    // -------------------------------------------------------------------------
    // 4. P0-02: Unmanifested extra files, nested directories, symlinks/junctions,
    //    safe rebuild, and preservation of unrelated user assets
    // -------------------------------------------------------------------------
    // 4a. Extra unmanifested ODF file in cacheDir
    {
        const fs::path extra = pub.cacheDir / L"extra_cheat.odf";
        Check(WriteFileExact(extra, "[GameObjectClass]\nmaxHealth = 999999\n"), "inject extra_cheat.odf");
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "unmanifested_cache_file",
              "P0-02: unmanifested extra file in cacheDir rejected");
        fs::remove(extra, ec);
    }

    // 4b. Unexpected nested directory inside cacheDir
    {
        const fs::path nested = pub.cacheDir / L"nested_subdir";
        fs::create_directories(nested, ec);
        Check(WriteFileExact(nested / L"hidden.odf", "[GameObjectClass]\n"), "inject nested subdir");
        const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(!bad.hit && std::string(bad.missReason) == "unexpected_cache_subdir",
              "P0-02: unexpected nested directory in cacheDir rejected");
        fs::remove_all(nested, ec);
    }

    // 4c. Unexpected reparse point / junction / symlink inside cacheDir
    {
        const fs::path targetDir = root / L"OutsideTarget";
        fs::create_directories(targetDir, ec);
        const fs::path linkPath = pub.cacheDir / L"linked_dir";
        bool createdLink = false;
#if defined(_WIN32)
        // Windows directory junction via cmd mklink /J requires no elevation.
        const std::string cmd = "mklink /J \"" + linkPath.string() + "\" \"" + targetDir.string() + "\" >nul 2>&1";
        createdLink = (std::system(cmd.c_str()) == 0) && detail::IsReparseOrSymlink(linkPath);
#else
        std::error_code lec;
        fs::create_directory_symlink(targetDir, linkPath, lec);
        createdLink = !lec && detail::IsReparseOrSymlink(linkPath);
#endif
        if (createdLink) {
            const auto bad = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
            Check(!bad.hit && std::string(bad.missReason) == "unexpected_cache_symlink",
                  "P0-02: unexpected junction/symlink in cacheDir rejected");
#if defined(_WIN32)
            RemoveDirectoryW(linkPath.c_str());
#else
            fs::remove(linkPath, ec);
#endif
        }
    }

    // 4d. Safe rebuild after corruption: corrupt latest generation, republish -> clean new generation hits!
    {
        Check(WriteFileExact(pub.cacheDir / L"extra_corrupt.odf", "bad"), "poison old generation");
        Check(!TryLoad(runtimeRoot, depKeyCold, vfsCheck).hit, "poisoned generation misses");
        auto rebuilt = Publish(runtimeRoot, depKeyCold, projected, radioNames, impacts, blasts, true, vfsDeps, extDeps);
        Check(rebuilt.ok && rebuilt.folderAscii != pub.folderAscii,
              "P0-02/P0-04: rebuild publishes a fresh immutable generation folder");
        rebuilt.lease.Release();
        auto warmAfterRebuild = TryLoad(runtimeRoot, depKeyCold, vfsCheck);
        Check(warmAfterRebuild.hit && warmAfterRebuild.folderAscii == rebuilt.folderAscii,
              "P0-02: warm hit after rebuild uses clean new generation");
    }

    // 4e. Unrelated user directory inside cacheRoot is NEVER deleted by SweepAndPrune
    {
        const fs::path cacheRoot = runtimeRoot / kCacheFolderName;
        const fs::path userDir = cacheRoot / L"UserCustomNotes";
        fs::create_directories(userDir, ec);
        Check(WriteFileExact(userDir / L"keep.txt", "do not delete"), "create unrelated user asset");
        SweepAndPrune(cacheRoot);
        Check(fs::is_regular_file(userDir / L"keep.txt", ec),
              "P0-02: SweepAndPrune never deletes unrelated user assets");
        fs::remove_all(userDir, ec);
    }

    // -------------------------------------------------------------------------
    // 5. P0-04: Concurrent producers, active reader leases under eviction
    //    pressure, active stage protection, interrupted producers, stale leases
    // -------------------------------------------------------------------------
    {
        const fs::path cacheRoot = runtimeRoot / kCacheFolderName;
        fs::remove_all(cacheRoot, ec);

        // 5a. Two concurrent producers racing on the EXACT SAME depKey
        const std::string raceKey = "ver=0.4.9b|concurrent_race=1";
        PublishStats p1{}, p2{};
        std::thread t1([&] { p1 = Publish(runtimeRoot, raceKey, projected, radioNames, impacts, blasts, false); });
        std::thread t2([&] { p2 = Publish(runtimeRoot, raceKey, projected, radioNames, impacts, blasts, false); });
        t1.join();
        t2.join();
        Check(p1.ok && p2.ok, "P0-04: both concurrent producers succeed cleanly");
        Check(p1.folderAscii != p2.folderAscii, "P0-04: concurrent producers create distinct immutable generations");
        Check(fs::is_directory(p1.cacheDir, ec) && fs::is_directory(p2.cacheDir, ec),
              "P0-04: neither concurrent producer deletes the other's leased generation");
        p1.lease.Release();
        p2.lease.Release();
        // Once leases drop, SweepAndPrune cleans the superseded older generation
        const size_t prunedSuperseded = SweepAndPrune(cacheRoot);
        Check(prunedSuperseded >= 1, "P0-04: superseded unleased generation cleaned after leases release");
        Check(TryLoad(runtimeRoot, raceKey).hit, "P0-04: newest generation remains intact and valid");
    }

    // 5b. Active reader lease survives heavy LRU eviction pressure (> kMaxCacheEntries)
    {
        const fs::path cacheRoot = runtimeRoot / kCacheFolderName;
        fs::remove_all(cacheRoot, ec);

        const std::string pinnedKey = "ver=0.4.9b|pinned_reader=0";
        auto pPin = Publish(runtimeRoot, pinnedKey, projected, radioNames, impacts, blasts, false);
        Check(pPin.ok, "publish pinned generation");
        pPin.lease.Release();

        auto reader = TryLoad(runtimeRoot, pinnedKey);
        Check(reader.hit && reader.lease.Valid(), "active reader acquires lease on oldest generation");

        // Publish 7 newer keys (far exceeding kMaxCacheEntries = 4)
        for (int i = 1; i <= 7; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            const std::string k = "ver=0.4.9b|evict_pressure=" + std::to_string(i);
            auto p = Publish(runtimeRoot, k, projected, radioNames, impacts, blasts, false);
            Check(p.ok, "publish under eviction pressure");
            p.lease.Release();
        }
        SweepAndPrune(cacheRoot);
        Check(fs::is_directory(reader.cacheDir, ec) && fs::is_regular_file(reader.cacheDir / L"ivtank.odf", ec),
              "P0-04: actively leased generation is NEVER evicted under LRU pressure");

        // Release reader lease -> next publish pushes count over kMaxCacheEntries and evicts oldest entry
        const fs::path previouslyPinnedDir = reader.cacheDir;
        reader.lease.Release();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        {
            auto p8 = Publish(runtimeRoot, "ver=0.4.9b|evict_pressure=8", projected, radioNames, impacts, blasts, false);
            Check(p8.ok, "publish after releasing reader lease");
            p8.lease.Release();
        }
        SweepAndPrune(cacheRoot);
        Check(!fs::exists(previouslyPinnedDir, ec),
              "P0-04: once reader lease releases, oldest generation is cleanly evicted");

        size_t cacheDirCount = 0;
        for (const auto &e : fs::directory_iterator(cacheRoot, ec)) {
            const auto n = e.path().filename().u8string();
            if (e.is_directory(ec) && n.compare(0, 6, "cache-") == 0) ++cacheDirCount;
        }
        Check(cacheDirCount == kMaxCacheEntries,
              "P0-04: unleased cache count capped exactly at kMaxCacheEntries (4)");
    }

    // 5c. Active producer stage-* lease protects staging dir; stale lease & interrupted stage cleaned
    {
        const fs::path cacheRoot = runtimeRoot / kCacheFolderName;
        const std::string activeStageName = "stage-active-1";
        const fs::path activeStageDir = cacheRoot / std::filesystem::u8path(activeStageName);
        CacheLease activeStageLease;
        Check(activeStageLease.Acquire(cacheRoot, activeStageName), "acquire active stage lease");
        fs::create_directories(activeStageDir, ec);
        Check(WriteFileExact(activeStageDir / L"partial.odf", "writing"), "write partial file in active stage");

        // Interrupted stage with NO lease + stale lease file left behind by a crashed process
        const std::string deadStageName = "stage-999999-1";
        const fs::path deadStageDir = cacheRoot / std::filesystem::u8path(deadStageName);
        fs::create_directories(deadStageDir, ec);
        Check(WriteFileExact(deadStageDir / L"partial.odf", "abandoned"), "write abandoned stage");
        const fs::path staleLeaseFile = detail::LeasesDir(cacheRoot) / L"lease-stage-999999-1-999999-1.lock";
        Check(WriteFileExact(staleLeaseFile, "stage-999999-1\n999999\n"), "seed stale lease file");

        // Incomplete cache dir without COMPLETE marker
        const fs::path incompleteDir = cacheRoot / L"cache-00000000000000000000000000000000-g0000000000000001";
        fs::create_directories(incompleteDir, ec);

        size_t staleCleaned = 0;
        const size_t swept = SweepAndPrune(cacheRoot, {}, &staleCleaned);
        Check(staleCleaned >= 1, "P0-04: stale lease file detected and removed");
        Check(swept >= 2, "P0-04: abandoned stage and incomplete cache dir swept");
        Check(fs::is_directory(activeStageDir, ec), "P0-04: active leased stage-* directory is NEVER swept");
        Check(!fs::exists(deadStageDir, ec), "P0-04: abandoned stage with stale lease removed");
        Check(!fs::exists(incompleteDir, ec), "P0-04: incomplete cache-* dir removed");
        Check(!fs::exists(staleLeaseFile, ec), "P0-04: stale lease file deleted");

        activeStageLease.Release();
        SweepAndPrune(cacheRoot);
        Check(!fs::exists(activeStageDir, ec), "P0-04: released stage dir cleaned on subsequent sweep");
    }

    // -------------------------------------------------------------------------
    // 6. P1-06: Differential cold-vs-warm metadata & overlay parity fixture
    // -------------------------------------------------------------------------
    {
        const fs::path diffRoot = root / L"DiffParity";
        fs::create_directories(diffRoot, ec);

        // Cold projection produces base cacheable outputs + map-specific vrvrfx shadow
        std::map<std::string, std::string> coldProjected = projected;
        coldProjected["vrvrfx_xbulgnd.odf"] = "[ExplosionClass]\n// map A preloaded shadow\n";
        std::vector<std::string> coldImpacts = { "vrvrfx_xbulgnd", "xbulgnd", "xmortgnd" };
        std::vector<CachedBlast> coldBlasts = {
            { "xbulgnd", 15.0f, 2.0f, false, 1 },
            { "xmortgnd", 250.0f, 18.5f, true, 3 },
            { "vrvrfx_xbulgnd", 15.0f, 2.0f, false, 1 }
        };

        // Filter mission-specific vrvrfx_* BEFORE publishing to cache (exact WorkshopBootstrap contract)
        std::map<std::string, std::string> cacheable;
        for (const auto &kv : coldProjected) {
            if (kv.first.compare(0, 7, "vrvrfx_") != 0) cacheable.emplace(kv.first, kv.second);
        }
        std::vector<std::string> cacheableImpacts;
        for (const auto &imp : coldImpacts) {
            if (imp.compare(0, 7, "vrvrfx_") != 0) cacheableImpacts.push_back(imp);
        }
        std::vector<CachedBlast> cacheableBlasts;
        for (const auto &b : coldBlasts) {
            if (b.name.compare(0, 7, "vrvrfx_") != 0) cacheableBlasts.push_back(b);
        }

        const std::string diffKey = "ver=0.4.9b|parity=1|net=1|classicfxActive=0";
        auto p = Publish(diffRoot, diffKey, cacheable, radioNames, cacheableImpacts, cacheableBlasts, true);
        Check(p.ok, "P1-06: publish differential fixture");
        p.lease.Release();

        auto w = TryLoad(diffRoot, diffKey);
        Check(w.hit, "P1-06: warm load differential fixture");
        // Verify ZERO vrvrfx_* leakage in cached files, cached impactNames, or cached blasts
        for (const auto &f : w.manifest.files) Check(f.name.compare(0, 7, "vrvrfx_") != 0, "P1-06: no vrvrfx file in cache");
        for (const auto &i : w.manifest.impactNames) Check(i.compare(0, 7, "vrvrfx_") != 0, "P1-06: no vrvrfx impactName in cache");
        for (const auto &b : w.manifest.blasts) Check(b.name.compare(0, 7, "vrvrfx_") != 0, "P1-06: no vrvrfx blast in cache");

        // Verify byte-for-byte parity of every mounted file between cold cacheable map and warm disk cache
        Check(w.manifest.files.size() == cacheable.size(), "P1-06: warm file count equals cold cacheable count");
        for (const auto &kv : cacheable) {
            std::string diskBytes;
            Check(detail::ReadAllFile(w.cacheDir / std::filesystem::u8path(kv.first), diskBytes), "P1-06: read warm file");
            Check(diskBytes == kv.second, "P1-06: warm file bytes identical to cold projected bytes");
        }
    }

    // -------------------------------------------------------------------------
    // 7. P0-01 (Audit VI): Deterministic interleaving & fail-closed concurrency
    //    tests covering every race surface in the lease/eviction protocol
    // -------------------------------------------------------------------------
    // 7a. EXACT Audit VI reproducer: Reader admission during eviction
    //     Victim + 4 leased generations -> release victim -> SweepAndPrune pauses
    //     right after ScanActiveLeasesAndCleanStale -> TryLoad runs concurrently ->
    //     MUST serialize under CoordLockGuard so reader NEVER obtains a lease on
    //     an evicted victim!
    {
        const fs::path rt = root / L"Race7a";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string victimKey = "ver=0.4.9b|audit6_victim=0";
        auto pVictim = Publish(rt, victimKey, projected, radioNames, impacts, blasts, false);
        Check(pVictim.ok, "7a: publish victim generation");
        const fs::path victimDir = pVictim.cacheDir;

        std::vector<CacheLease> retainedLeases;
        for (int i = 1; i <= 4; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            auto p = Publish(rt, "ver=0.4.9b|audit6_keep=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok && p.lease.Valid(), "7a: publish retained generation");
            retainedLeases.push_back(std::move(p.lease));
        }
        // Release victim lease AFTER all 5 generations exist so SweepAndPrune below actually evicts it!
        pVictim.lease.Release();
        Check(fs::is_directory(victimDir, ec), "7a: victim exists before sweep");

        SyncLatch sweepPaused;
        SyncLatch sweepResume;
        std::atomic<bool> readerCompletedWhilePaused{false};
        GetTestHooks().afterSweepLeaseScan = [&]() {
            sweepPaused.Signal();
            sweepResume.WaitForMs(3000);
        };

        SweepResult sweepRes{};
        std::thread sweepThread([&]() {
            sweepRes = SweepAndPruneDetailed(cr);
        });
        Check(sweepPaused.WaitForMs(3000), "7a: sweep paused after lease scan");

        LookupStats readerRes{};
        std::thread readerThread([&]() {
            readerRes = TryLoad(rt, victimKey);
            if (!sweepResume.flag) readerCompletedWhilePaused.store(true);
        });

        // Give readerThread ample time to attempt lease admission while sweep holds CoordLockGuard
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
        Check(!readerCompletedWhilePaused.load(),
              "P0-01: reader cannot admit a lease while sweep holds CoordLockGuard after lease scan");

        sweepResume.Signal();
        sweepThread.join();
        readerThread.join();
        ResetTestHooks();

        Check(!sweepRes.abortedFailClosed && sweepRes.removed >= 1,
              "P0-01: sweep quarantined and removed unleased victim");
        Check(!fs::exists(victimDir, ec), "P0-01: victim directory removed");
        Check(!readerRes.hit && !readerRes.lease.Valid() && std::string(readerRes.missReason) == "key_miss",
              "P0-01: reader NEVER gets phantom hit or dangling lease on evicted victim");
        retainedLeases.clear();
    }

    // 7b. Reader acquires lease, releases CoordLockGuard, pauses BEFORE SHA-256 hashing ->
    //     SweepAndPrune runs concurrently WITHOUT blocking on hashing and NEVER evicts reader's dir!
    {
        const fs::path rt = root / L"Race7b";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string key0 = "ver=0.4.9b|reader_first=0";
        auto p0 = Publish(rt, key0, projected, radioNames, impacts, blasts, false);
        Check(p0.ok, "7b: publish generation 0");
        const fs::path dir0 = p0.cacheDir;

        std::vector<CacheLease> retained;
        for (int i = 1; i <= 4; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            auto p = Publish(rt, "ver=0.4.9b|reader_first_keep=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "7b: publish retained gen");
            retained.push_back(std::move(p.lease));
        }
        p0.lease.Release();
        Check(fs::is_directory(dir0, ec), "7b: dir0 exists before reader TryLoad");

        SyncLatch readerHasLease;
        SyncLatch readerResumeHash;
        GetTestHooks().afterReaderLeaseBeforeHash = [&]() {
            readerHasLease.Signal();
            readerResumeHash.WaitForMs(3000);
        };

        LookupStats readerRes{};
        std::thread readerThread([&]() {
            readerRes = TryLoad(rt, key0);
        });
        Check(readerHasLease.WaitForMs(3000), "7b: reader acquired lease and released CoordLockGuard before hashing");

        // Sweep runs while reader is paused before hashing: MUST complete promptly (no lock held during hash!)
        // and MUST NOT evict dir0!
        const auto sweepRes = SweepAndPruneDetailed(cr);
        Check(!sweepRes.abortedFailClosed && !sweepRes.lockTimedOut,
              "P0-01: sweep does not block on reader SHA-256 hashing");
        Check(sweepRes.removed == 0 && fs::is_directory(dir0, ec),
              "P0-01: leased generation survives concurrent sweep during hashing");

        readerResumeHash.Signal();
        readerThread.join();
        ResetTestHooks();

        Check(readerRes.hit && readerRes.lease.Valid() && fs::is_regular_file(dir0 / L"ivtank.odf", ec),
              "P0-01: reader completes verified hit with intact mounted generation");
        readerRes.lease.Release();
        retained.clear();
    }

    // 7c. Quarantine non-blocking delete + invisibility:
    //     Sweep quarantines victim to evict-* and pauses BEFORE remove_all (OUTSIDE CoordLockGuard).
    //     A concurrent reader MUST NOT block AND MUST NOT see the quarantined victim!
    {
        const fs::path rt = root / L"Race7c";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string victimKey = "ver=0.4.9b|quarantine_victim=0";
        auto pv = Publish(rt, victimKey, projected, radioNames, impacts, blasts, false);
        Check(pv.ok, "7c: publish victim");
        std::vector<CacheLease> retained;
        for (int i = 1; i <= 4; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            auto p = Publish(rt, "ver=0.4.9b|quarantine_keep=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "7c: publish keep");
            retained.push_back(std::move(p.lease));
        }
        pv.lease.Release();

        SyncLatch inDeletePhase;
        SyncLatch resumeDelete;
        GetTestHooks().afterSweepQuarantineBeforeDelete = [&]() {
            inDeletePhase.Signal();
            resumeDelete.WaitForMs(3000);
        };

        SweepResult sweepRes{};
        std::thread sweepThread([&]() { sweepRes = SweepAndPruneDetailed(cr); });
        Check(inDeletePhase.WaitForMs(3000), "7c: sweep reached post-lock delete phase");

        // Concurrent reader MUST NOT block on slow remove_all and MUST cleanly miss quarantined victim!
        const auto readerRes = TryLoad(rt, victimKey);
        Check(!readerRes.hit && !readerRes.lease.Valid() && std::string(readerRes.missReason) == "key_miss",
              "P0-01: quarantined victim is immediately invisible to readers without blocking on remove_all");

        resumeDelete.Signal();
        sweepThread.join();
        ResetTestHooks();
        Check(sweepRes.removed == 1, "7c: quarantined victim deleted");
        retained.clear();
    }

    // 7d. Reader retry when chosen generation disappears before lease admission
    {
        const fs::path rt = root / L"Race7d";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string retryKey = "ver=0.4.9b|retry_before_admit=1";
        auto p1 = Publish(rt, retryKey, projected, radioNames, impacts, blasts, false);
        Check(p1.ok, "7d: publish gen 1");
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        auto p2 = Publish(rt, retryKey, projected, radioNames, impacts, blasts, false);
        Check(p2.ok && p2.folderAscii != p1.folderAscii, "7d: publish gen 2");
        // Keep p1 leased while gen 2 disappears before reader enters CoordLockGuard
        p2.lease.Release();
        const fs::path p2Dir = p2.cacheDir;

        std::atomic<int> hookCount{0};
        GetTestHooks().beforeReaderCoordLock = [&]() {
            if (hookCount.fetch_add(1) == 0) {
                // Evict/remove newest gen2 right before reader acquires CoordLockGuard
                std::error_code rmEc;
                fs::remove_all(p2Dir, rmEc);
            }
        };

        auto loaded = TryLoad(rt, retryKey);
        ResetTestHooks();
        Check(loaded.hit && loaded.lease.Valid() && loaded.folderAscii == p1.folderAscii,
              "P0-01: reader safely retries/selects surviving generation when newest disappears before admission");
        loaded.lease.Release();
        p1.lease.Release();
    }

    // 7e. Producer staging during sweep & Publication during sweep
    {
        const fs::path rt = root / L"Race7e";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        std::atomic<int> sweepsDuringStage{0};
        std::atomic<int> sweepsBeforeCommit{0};
        GetTestHooks().afterStageLeaseBeforeWrite = [&]() {
            // Run SweepAndPrune right while stageDir exists and is being written!
            const auto r = SweepAndPruneDetailed(cr);
            Check(!r.abortedFailClosed && r.removed == 0, "P0-01: sweep during staging must not delete active stageDir");
            ++sweepsDuringStage;
        };
        GetTestHooks().beforePublishCommitLock = [&]() {
            // Run SweepAndPrune right before commit rename!
            const auto r = SweepAndPruneDetailed(cr);
            Check(!r.abortedFailClosed && r.removed == 0, "P0-01: sweep before commit must not delete staged files");
            ++sweepsBeforeCommit;
        };

        auto pubStage = Publish(rt, "ver=0.4.9b|stage_during_sweep=1", projected, radioNames, impacts, blasts, false);
        ResetTestHooks();
        Check(pubStage.ok && pubStage.lease.Valid() && sweepsDuringStage.load() == 1 && sweepsBeforeCommit.load() == 1,
              "P0-01: producer staging and publication survive concurrent sweeps intact");
        pubStage.lease.Release();

        // Also test producer starting while sweep holds CoordLockGuard after lease scan
        SyncLatch sweepPaused;
        SyncLatch sweepResume;
        GetTestHooks().afterSweepLeaseScan = [&]() {
            sweepPaused.Signal();
            sweepResume.WaitForMs(3000);
        };
        std::thread sweepThread([&]() { SweepAndPruneDetailed(cr); });
        Check(sweepPaused.WaitForMs(3000), "7e2: sweep paused");
        PublishStats pub2{};
        std::thread pubThread([&]() {
            pub2 = Publish(rt, "ver=0.4.9b|stage_blocked_by_sweep=2", projected, radioNames, impacts, blasts, false);
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        sweepResume.Signal();
        sweepThread.join();
        pubThread.join();
        ResetTestHooks();
        Check(pub2.ok && pub2.lease.Valid() && fs::is_directory(pub2.cacheDir, ec),
              "P0-01: publication serialized cleanly with in-flight sweep");
        pub2.lease.Release();
    }

    // 7f. Lease release during sweep + Concurrent readers + Concurrent publishers
    {
        const fs::path rt = root / L"Race7f";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        // Seed 6 keys
        for (int i = 0; i < 6; ++i) {
            auto p = Publish(rt, "ver=0.4.9b|conc_key=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "7f: seed concurrent key");
            p.lease.Release();
        }

        std::atomic<bool> failed{false};
        std::atomic<int> totalHits{0};
        std::atomic<int> totalPubs{0};
        std::vector<std::thread> workers;

        // 6 concurrent readers holding leases across concurrent sweeps & releasing leases mid-sweep
        for (int r = 0; r < 6; ++r) {
            workers.emplace_back([&, r]() {
                for (int iter = 0; iter < 30; ++iter) {
                    const std::string k = "ver=0.4.9b|conc_key=" + std::to_string((r + iter) % 6);
                    auto loaded = TryLoad(rt, k);
                    if (loaded.hit) {
                        if (!loaded.lease.Valid()) { failed.store(true); return; }
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                        std::error_code lec;
                        if (!fs::is_directory(loaded.cacheDir, lec) || !fs::is_regular_file(loaded.cacheDir / L"ivtank.odf", lec)) {
                            failed.store(true);
                            return;
                        }
                        ++totalHits;
                        loaded.lease.Release();
                    }
                }
            });
        }
        // 3 concurrent publishers
        for (int p = 0; p < 3; ++p) {
            workers.emplace_back([&, p]() {
                for (int iter = 0; iter < 10; ++iter) {
                    const std::string k = "ver=0.4.9b|conc_key=" + std::to_string((p + iter) % 6);
                    auto pubConc = Publish(rt, k, projected, radioNames, impacts, blasts, false);
                    if (!pubConc.ok || !pubConc.lease.Valid()) { failed.store(true); return; }
                    std::error_code pec;
                    if (!fs::is_directory(pubConc.cacheDir, pec)) { failed.store(true); return; }
                    ++totalPubs;
                    pubConc.lease.Release();
                }
            });
        }
        // 2 concurrent sweepers
        for (int s = 0; s < 2; ++s) {
            workers.emplace_back([&]() {
                for (int iter = 0; iter < 25; ++iter) {
                    const auto sr = SweepAndPruneDetailed(cr);
                    if (sr.abortedFailClosed && !sr.lockTimedOut) { failed.store(true); return; }
                    std::this_thread::sleep_for(std::chrono::milliseconds(2));
                }
            });
        }
        for (auto &w : workers) w.join();

        Check(!failed.load() && totalHits.load() > 0 && totalPubs.load() == 30,
              "P0-01: concurrent readers, publishers, lease releases, and sweepers maintain zero lost generations");

        SweepAndPrune(cr);
        size_t remainingCacheDirs = 0;
        for (const auto &e : fs::directory_iterator(cr, ec)) {
            const auto n = e.path().filename().u8string();
            if (e.is_directory(ec) && n.compare(0, 6, "cache-") == 0) ++remainingCacheDirs;
        }
        Check(remainingCacheDirs <= kMaxCacheEntries,
              "P0-01: bounded cache storage preserved after heavy concurrency");
    }

    // 7g. Corrupt generation fallback (newest gen corrupt, older valid gen survives and is selected)
    {
        const fs::path rt = root / L"Race7g";
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string fbKey = "ver=0.4.9b|corrupt_fallback=1";
        auto pOld = Publish(rt, fbKey, projected, radioNames, impacts, blasts, false);
        Check(pOld.ok, "7g: publish valid older generation");
        // Keep pOld leased so publishing pNew doesn't immediately sweep pOld
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        auto pNew = Publish(rt, fbKey, projected, radioNames, impacts, blasts, false);
        Check(pNew.ok && pNew.folderAscii != pOld.folderAscii, "7g: publish newer generation");
        pNew.lease.Release();

        // Corrupt newest generation
        Check(WriteFileExact(pNew.cacheDir / L"ivtank.odf", "[GameObjectClass]\nscrapCost = 99\n// projected\n"),
              "7g: corrupt newest generation");

        auto loaded = TryLoad(rt, fbKey);
        Check(loaded.hit && loaded.lease.Valid() && loaded.folderAscii == pOld.folderAscii,
              "P0-01: TryLoad falls back from corrupt newest generation to valid older generation");
        loaded.lease.Release();
        pOld.lease.Release();
    }

    // 7h. Incomplete lease enumeration fails closed (deletes NOTHING)
    {
        const fs::path rt = root / L"Race7h";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        std::vector<fs::path> dirs;
        for (int i = 0; i < 6; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            auto p = Publish(rt, "ver=0.4.9b|failclosed=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "7h: publish entry");
            dirs.push_back(p.cacheDir);
            p.lease.Release();
        }
        // Seed an extra unleased abandoned stage dir
        const fs::path abandonedStage = cr / L"stage-9999-1-1";
        fs::create_directories(abandonedStage, ec);

        // 7h-1: Injected incomplete lease enumeration
        GetTestHooks().injectIncompleteLeaseEnum = []() { return true; };
        auto r1 = SweepAndPruneDetailed(cr);
        ResetTestHooks();
        Check(r1.abortedFailClosed && r1.removed == 0 && fs::is_directory(abandonedStage, ec),
              "P0-01: incomplete lease enumeration fails closed without deleting anything");

        // 7h-2: Malformed lease file inside leases/ fails closed
        const fs::path badLease = detail::LeasesDir(cr) / L"lease-malformed.lock";
        Check(WriteFileExact(badLease, "corrupt"), "7h: write malformed lease file");
        auto r2 = SweepAndPruneDetailed(cr);
        Check(r2.abortedFailClosed && r2.removed == 0 && fs::is_directory(abandonedStage, ec),
              "P0-01: malformed lease file inside leases/ fails closed");
        fs::remove(badLease, ec);

        // 7h-3: Unexpected subdirectory inside leases/ fails closed
        const fs::path subInLeases = detail::LeasesDir(cr) / L"unexpected_sub";
        fs::create_directories(subInLeases, ec);
        auto r3 = SweepAndPruneDetailed(cr);
        Check(r3.abortedFailClosed && r3.removed == 0 && fs::is_directory(abandonedStage, ec),
              "P0-01: unexpected subdirectory inside leases/ fails closed");
        fs::remove_all(subInLeases, ec);

        // Once leases/ is clean again, SweepAndPrune succeeds and cleans abandonedStage
        auto r4 = SweepAndPruneDetailed(cr);
        Check(!r4.abortedFailClosed && r4.removed >= 1 && !fs::exists(abandonedStage, ec),
              "P0-01: sweep recovers cleanly once leases/ directory is valid");
    }

    // 7i. Lock timeout & recursive acquisition deadlock guard
    {
        const fs::path rt = root / L"Race7i";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string k = "ver=0.4.9b|lock_timeout=1";
        auto p = Publish(rt, k, projected, radioNames, impacts, blasts, false);
        Check(p.ok, "7i: publish baseline");
        p.lease.Release();

        // Recursive same-thread acquisition MUST fail closed immediately without deadlocking
        {
            detail::CoordLockGuard outer;
            Check(outer.Acquire(cr, 1000), "7i: outer CoordLockGuard acquired");
            detail::CoordLockGuard inner;
            Check(!inner.Acquire(cr, 1000), "P0-01: recursive CoordLockGuard fails closed instead of deadlocking");
            outer.Release();
        }

        // Cross-thread lock contention timeout
        SyncLatch lockHeld;
        SyncLatch releaseLock;
        std::thread holder([&]() {
            detail::CoordLockGuard lk;
            Check(lk.Acquire(cr, 2000), "7i: holder acquired lock");
            lockHeld.Signal();
            releaseLock.WaitForMs(3000);
            lk.Release();
        });
        Check(lockHeld.WaitForMs(2000), "7i: lock held by holder thread");

        GetTestHooks().coordLockTimeoutMs = 60;
        const auto tl = TryLoad(rt, k);
        Check(!tl.hit && std::string(tl.missReason) == "coord_lock_timeout",
              "P0-01: TryLoad fails closed on CoordLockGuard timeout");
        const auto ps = Publish(rt, "ver=0.4.9b|lock_timeout=2", projected, radioNames, impacts, blasts, false);
        Check(!ps.ok && std::string(ps.errorReason) == "coord_lock_timeout",
              "P0-01: Publish fails closed on CoordLockGuard timeout");
        const auto sr = SweepAndPruneDetailed(cr);
        Check(sr.abortedFailClosed && sr.lockTimedOut && sr.removed == 0,
              "P0-01: SweepAndPrune fails closed on CoordLockGuard timeout");
        ResetTestHooks();

        releaseLock.Signal();
        holder.join();
    }

    // 7j. Windows x86 filesystem behavior: open handle inside unleased victim blocks rename
    //     fail-safely without corrupting victim; leftover evict-* cleaned on recovery
    {
        const fs::path rt = root / L"Race7j";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        auto pVictim = Publish(rt, "ver=0.4.9b|win_fs_victim=0", projected, radioNames, impacts, blasts, false);
        Check(pVictim.ok, "7j: publish win fs victim");
        const fs::path victimDir = pVictim.cacheDir;

        std::vector<CacheLease> retained;
        for (int i = 1; i <= 4; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            auto p = Publish(rt, "ver=0.4.9b|win_fs_keep=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "7j: publish keep");
            retained.push_back(std::move(p.lease));
        }
        pVictim.lease.Release();

        // Seed a leftover evict-* directory as if a previous sweeper crashed mid-delete
        const fs::path crashEvict = cr / L"evict-999999-1-1";
        fs::create_directories(crashEvict, ec);
        Check(WriteFileExact(crashEvict / L"leftover.odf", "junk"), "7j: seed crash evict-*");

#if defined(_WIN32)
        // Hold an open file handle inside victimDir (Windows blocks directory rename)
        HANDLE openInside = CreateFileW(
            (victimDir / L"ivtank.odf").c_str(),
            GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
        Check(openInside != INVALID_HANDLE_VALUE, "7j: open handle inside victimDir");

        const auto srBlocked = SweepAndPruneDetailed(cr);
        Check(!srBlocked.abortedFailClosed, "7j: sweep completes cleanly when one rename is blocked by Windows open handle");
        Check(fs::is_directory(victimDir, ec) && fs::is_regular_file(victimDir / L"ivtank.odf", ec),
              "P0-01: Windows open handle causes fail-safe skip (victim remains intact, not partially deleted)");
        Check(!fs::exists(crashEvict, ec), "P0-01: crashed sweeper leftover evict-* directory cleaned");

        CloseHandle(openInside);
        const auto srAfterClose = SweepAndPruneDetailed(cr);
        Check(!srAfterClose.abortedFailClosed && srAfterClose.removed >= 1 && !fs::exists(victimDir, ec),
              "P0-01: after Windows open handle closes, victim is cleanly quarantined and deleted");
#else
        GetTestHooks().injectRenameFailure = [&](const fs::path &from, const fs::path &) {
            return from == victimDir;
        };
        const auto srBlocked = SweepAndPruneDetailed(cr);
        ResetTestHooks();
        Check(!srBlocked.abortedFailClosed && fs::is_directory(victimDir, ec) && !fs::exists(crashEvict, ec),
              "P0-01: failed quarantine rename leaves victim intact while cleaning leftover evict-*");
        const auto srAfter = SweepAndPruneDetailed(cr);
        Check(srAfter.removed >= 1 && !fs::exists(victimDir, ec),
              "P0-01: subsequent sweep removes victim cleanly");
#endif
        retained.clear();
    }

#if defined(_WIN32)
    // -------------------------------------------------------------------------
    // 8. Native Windows SEPARATE-PROCESS concurrency, TerminateProcess &
    //    cross-process lock timeout tests (CreateProcessW)
    // -------------------------------------------------------------------------
    // 8a. Cross-process OS lease + abrupt TerminateProcess recovery
    {
        const fs::path rt = root / L"WinProc8a";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string victimKey = "ver=0.4.9b|winproc_victim=0";
        auto pVictim = Publish(rt, victimKey, projected, radioNames, impacts, blasts, false);
        Check(pVictim.ok, "8a: publish victim");
        const fs::path victimDir = pVictim.cacheDir;

        std::vector<CacheLease> retained;
        for (int i = 1; i <= 4; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
            auto p = Publish(rt, "ver=0.4.9b|winproc_keep=" + std::to_string(i), projected, radioNames, impacts, blasts, false);
            Check(p.ok, "8a: publish keep");
            retained.push_back(std::move(p.lease));
        }
        pVictim.lease.Release();

        const fs::path readyFile = root / L"winproc8a_ready.txt";
        PROCESS_INFORMATION pi{};
        const std::wstring args = L"--worker hold-lease \"" + rt.wstring() + L"\" \"" +
            std::wstring(victimKey.begin(), victimKey.end()) + L"\" \"" + readyFile.wstring() + L"\"";
        Check(SpawnChildProcess(args, pi), "8a: spawn child lease-holder process");

        bool ready = false;
        for (int ms = 0; ms < 5000; ms += 20) {
            if (fs::is_regular_file(readyFile, ec) && fs::file_size(readyFile, ec) > 0) {
                ready = true;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        Check(ready, "8a: child process acquired OS lease on victim");

        // While child process is alive, parent SweepAndPrune MUST NOT evict victimDir!
        const auto srAlive = SweepAndPruneDetailed(cr);
        Check(!srAlive.abortedFailClosed && srAlive.removed == 0 && fs::is_directory(victimDir, ec),
              "P0-01 (Win32 process): cross-process OS lease protects mounted generation from eviction");

        // Abruptly kill child process with TerminateProcess (simulating hard crash)
        Check(TerminateProcess(pi.hProcess, 99) != 0, "8a: TerminateProcess child");
        WaitForSingleObject(pi.hProcess, 5000);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);

        // Parent SweepAndPrune MUST detect dead lease, clean stale lease file, and evict victimDir!
        const auto srDead = SweepAndPruneDetailed(cr);
        Check(!srDead.abortedFailClosed && srDead.staleLeasesCleaned >= 1 && srDead.removed >= 1 && !fs::exists(victimDir, ec),
              "P0-01 (Win32 process): after TerminateProcess, stale lease cleaned and victim evicted");
        retained.clear();
    }

    // 8b. Cross-process CoordLockGuard timeout
    {
        const fs::path rt = root / L"WinProc8b";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        const std::string k = "ver=0.4.9b|winproc_lock=1";
        auto p = Publish(rt, k, projected, radioNames, impacts, blasts, false);
        Check(p.ok, "8b: publish baseline");
        p.lease.Release();

        const fs::path readyFile = root / L"winproc8b_ready.txt";
        PROCESS_INFORMATION pi{};
        const std::wstring args = L"--worker hold-coord-lock \"" + rt.wstring() + L"\" \"" + readyFile.wstring() + L"\"";
        Check(SpawnChildProcess(args, pi), "8b: spawn child coord-lock holder");

        bool ready = false;
        for (int ms = 0; ms < 5000; ms += 20) {
            if (fs::is_regular_file(readyFile, ec) && fs::file_size(readyFile, ec) > 0) {
                ready = true;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        Check(ready, "8b: child holds cross-process CoordLockGuard");

        GetTestHooks().coordLockTimeoutMs = 80;
        const auto tl = TryLoad(rt, k);
        const auto sr = SweepAndPruneDetailed(cr);
        ResetTestHooks();

        TerminateProcess(pi.hProcess, 0);
        WaitForSingleObject(pi.hProcess, 5000);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);

        Check(!tl.hit && std::string(tl.missReason) == "coord_lock_timeout",
              "P0-01 (Win32 process): cross-process TryLoad fails closed on lock timeout");
        Check(sr.abortedFailClosed && sr.lockTimedOut && sr.removed == 0,
              "P0-01 (Win32 process): cross-process SweepAndPrune fails closed on lock timeout");
    }

    // 8c. Multi-process native Windows concurrency stress (2 readers + 1 publisher + 1 sweeper)
    {
        const fs::path rt = root / L"WinProc8c";
        const fs::path cr = rt / kCacheFolderName;
        fs::create_directories(rt, ec);
        ResetTestHooks();

        std::map<std::string, std::string> mpFiles{
            { "ivtank.odf", "[GameObjectClass]\nscrapCost = 55\n// mp\n" },
            { "vrv_runtime_probe.odf", "[VRV]\r\nvalue = 719\r\n" }
        };
        for (int i = 0; i < 6; ++i) {
            auto p = Publish(rt, "ver=0.4.9b|mp_stress=" + std::to_string(i), mpFiles, {}, {}, {}, false);
            Check(p.ok, "8c: seed stress key");
            p.lease.Release();
        }

        std::vector<PROCESS_INFORMATION> procs;
        const std::vector<std::wstring> specs{
            L"--worker stress-reader \"" + rt.wstring() + L"\" 40",
            L"--worker stress-reader \"" + rt.wstring() + L"\" 40",
            L"--worker stress-publisher \"" + rt.wstring() + L"\" 24",
            L"--worker stress-sweeper \"" + rt.wstring() + L"\" 40"
        };
        for (const auto &sp : specs) {
            PROCESS_INFORMATION pi{};
            Check(SpawnChildProcess(sp, pi), "8c: spawn multi-process worker");
            procs.push_back(pi);
        }
        for (auto &pi : procs) {
            const DWORD waitRes = WaitForSingleObject(pi.hProcess, 30000);
            DWORD exitCode = 999;
            if (waitRes == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &exitCode);
            else TerminateProcess(pi.hProcess, 999);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            Check(waitRes == WAIT_OBJECT_0 && exitCode == 0,
                  "P0-01 (Win32 process): multi-process stress worker exited cleanly with zero lost mounts");
        }

        const auto finalSweep = SweepAndPruneDetailed(cr);
        Check(!finalSweep.abortedFailClosed, "8c: final sweep succeeds");
        size_t finalCacheDirs = 0;
        for (const auto &e : fs::directory_iterator(cr, ec)) {
            const auto n = e.path().filename().u8string();
            if (e.is_directory(ec) && n.compare(0, 6, "cache-") == 0) ++finalCacheDirs;
        }
        Check(finalCacheDirs <= kMaxCacheEntries,
              "P0-01 (Win32 process): cache storage bounded <= kMaxCacheEntries after multi-process stress");
    }
#endif

    // 9. Audit IV live-bug regressions: real Workshop ODF leaf names with spaces &
    // parentheses ("slamburst(not used).odf", "xwormacar(unused).odf") must publish
    // and warm-load cleanly while still rejecting '|', slashes, '..', control chars,
    // leading/trailing spaces/dots, and case collisions.
    {
        const fs::path rt = root / L"RealNames9";
        fs::create_directories(rt, ec);
        std::map<std::string, std::string> realPackFiles{
            { "slamburst(not used).odf", "[WeaponClass]\nclassLabel = \"cannon\"\n" },
            { "xwormacar(unused).odf",   "[ExplosionClass]\nclassLabel = \"explosion\"\n" },
            { "xsalvocar(unused).odf",   "[ExplosionClass]\nclassLabel = \"explosion\"\n" },
            { "vrv_runtime_probe.odf",   "[VRV]\r\nvalue = 719\r\n" }
        };
        const std::string key9 = "ver=0.4.9b|real_workshop_odf_names=1";
        auto pub9 = Publish(rt, key9, realPackFiles, {}, {}, {}, false);
        Check(pub9.ok && pub9.writtenFiles == realPackFiles.size(),
              "P1-06: Publish accepts real Workshop ODF names containing spaces and parentheses");
        pub9.lease.Release();

        auto hit9 = TryLoad(rt, key9);
        Check(hit9.hit && hit9.reusedFiles == realPackFiles.size(),
              "P1-06: TryLoad verifies and hits cache containing spaces/parentheses leaf names");
        hit9.lease.Release();

        // Security invariants remain strict: '|', path separators, '..', edge spaces/dots rejected.
        for (const char *bad : {
                 "pipe|inject.odf", "sub/file.odf", "sub\\file.odf",
                 "bad..name.odf", " leading.odf", "trailing.odf ",
                 ".dotstart.odf", "dotend.", "bad:colon.odf", "bad*glob.odf" }) {
            Check(!detail::SafeLeafName(bad), "P1-06: SafeLeafName strictly rejects unsafe characters/delimiters");
        }
        // P1-C01: Reject Windows reserved DOS device names with extensions, case variations,
        // trailing spaces before '.', and DOS device aliases.
        for (const char *reserved : {
                 "CON", "con", "Con.odf", "CON.odf", "CON.tar.gz", "CON .odf",
                 "PRN", "prn.odf", "PRN.odf", "PRN   .cfg",
                 "AUX", "aux.odf", "AUX.odf",
                 "NUL", "nul", "NUL.dds", "Nul.odf",
                 "COM0", "COM0.odf", "COM1", "COM1.odf", "com2.dds", "Com9.cfg",
                 "LPT0", "LPT0.odf", "LPT1", "LPT1.odf", "lpt5.dds", "LPT9.cfg",
                 "CONIN$", "conin$.odf", "CONOUT$", "conout$.txt", "CLOCK$", "clock$.cfg",
                 "COM\xC2\xB9.odf", "LPT\xC2\xB2.cfg", " .odf" }) {
            Check(!detail::SafeLeafName(reserved),
                  (std::string("P1-C01: SafeLeafName rejects Windows reserved device name: ") + reserved).c_str());
        }
        // Verify Publish rejects reserved device filenames fail-closed.
        {
            std::map<std::string, std::string> badDev = { { "CON.odf", "x" } };
            auto pubBadDev = Publish(rt, "ver=0.4.9b|bad_dev_name=1", badDev, {}, {}, {}, false);
            Check(!pubBadDev.ok, "P1-C01: Publish rejects Windows reserved device filename");
        }
        for (const char *good : {
                 "slamburst(not used).odf", "xwormacar(unused).odf",
                 "console.odf", "nullify.odf", "com10.odf", "lpt10.cfg",
                 "aux_tank.odf", "prn_unit.odf", "my.con.odf", "ibcbun.odf" }) {
            Check(detail::SafeLeafName(good),
                  (std::string("P1-C01: SafeLeafName permits valid filename: ") + good).c_str());
        }

        // Fast Win32 FindFirstFileExW source root walk matches nested directories and is deterministic.
        const fs::path srcA = root / L"FastWalkSrc";
        fs::create_directories(srcA / L"Hadean" / L"Weapons" / L"CP Worm", ec);
        Check(WriteFileExact(srcA / L"Hadean" / L"Weapons" / L"CP Worm" / L"xwormacar(unused).odf", "odf-bytes-1"),
              "9: write nested ODF with spaces/parens");
        Check(WriteFileExact(srcA / L"Hadean" / L"Weapons" / L"test.aip", "aip-bytes-1"),
              "9: write nested AIP");
        const auto fwFp1 = FingerprintSourceRootsVerified({ srcA }, SourceScanMode::RuntimeDiscoveryAndArchives);
        const auto fwFp2 = FingerprintSourceRootsVerified({ srcA }, SourceScanMode::RuntimeDiscoveryAndArchives);
        Check(fwFp1.ok && fwFp2.ok && fwFp1.digest == fwFp2.digest && fwFp1.digest.size() == 64,
              "P1-06: FindFirstFileExW recursive source root fingerprint is deterministic");
        Check(WriteFileExact(srcA / L"Hadean" / L"Weapons" / L"CP Worm" / L"xwormacar(unused).odf", "odf-bytes-2"),
              "9: modify nested ODF");
        const auto fwFp3 = FingerprintSourceRootsVerified({ srcA }, SourceScanMode::RuntimeDiscoveryAndArchives);
        Check(fwFp3.ok && fwFp3.digest != fwFp1.digest,
              "P1-06: FindFirstFileExW source root fingerprint changes on nested file edit");
    }

    fs::remove_all(root, ec);
    std::printf("PASS RuntimeProjectionCacheTests (%d checks)\n", gChecks);
    return 0;
}
