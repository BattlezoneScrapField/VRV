#pragma once
// P0-01 / P0-02 / P0-03 / P0-04 (Recursive Audit V):
// Cryptographically verified, immutable-generation dependency-manifest cache for
// the native runtime projection pipeline (WorkshopBootstrap.cpp).
//
// Security & correctness guarantees:
//   - Schema VRV_PROJCACHE_V2 under <profile>\Runtime\ProjectionCache-v2
//     (explicitly invalidates legacy ProjectionCache-v1).
//   - Portable streaming SHA-256 (bounded 64 KB read buffer) for every cached
//     output file, every manifest body, every external dependency, and every
//     source-root/VFS dependency.
//   - Exact output-set directory validation in TryLoad: whitelists only
//     manifest.bin and COMPLETE, rejects any extra file, nested directory,
//     symlink/reparse point, unsafe filename, duplicate or case-insensitive
//     collision.
//   - Immutable completed generations (cache-<keyHex>-g<genHex>) with atomic
//     single-rename publication (never delete-then-rename), cross-process
//     publication locking (.publish.lock), and active OS-enforced consumer &
//     producer leases stored OUTSIDE cache directories (ProjectionCache-v2/leases/)
//     so AddDirRecurse(cacheDir) never indexes lease metadata and SweepAndPrune
//     never deletes a generation mounted by any live process.

#include "PresentationDiskCache.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#else
#include <cerrno>
#include <dirent.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace vrv { namespace projcache {

inline constexpr const char *kSchemaHeader = "VRV_PROJCACHE_V2";
inline constexpr const wchar_t *kCacheFolderName = L"ProjectionCache-v2";
inline constexpr const char *kCacheFolderAscii = "ProjectionCache-v2";
inline constexpr size_t kMaxCacheEntries = 4;
inline constexpr size_t kStreamHashChunkBytes = 65536;
inline constexpr unsigned kDefaultCoordLockTimeoutMs = 5000;

#ifdef VRV_PROJCACHE_TEST_HOOKS
struct TestHooks {
    std::function<void()> afterSweepLeaseScan;
    std::function<void()> beforeSweepQuarantine;
    std::function<void()> afterSweepQuarantineBeforeDelete;
    std::function<void()> beforeReaderCoordLock;
    std::function<void()> afterReaderLeaseBeforeHash;
    std::function<void()> afterStageLeaseBeforeWrite;
    std::function<void()> beforePublishCommitLock;
    std::function<bool()> injectIncompleteLeaseEnum;
    std::function<bool(const std::filesystem::path &, const std::filesystem::path &)> injectRenameFailure;
    unsigned coordLockTimeoutMs = kDefaultCoordLockTimeoutMs;
};

inline TestHooks &GetTestHooks() {
    static TestHooks hooks;
    return hooks;
}

inline void ResetTestHooks() {
    GetTestHooks() = TestHooks{};
}
#endif

struct SweepResult {
    size_t removed = 0;
    size_t staleLeasesCleaned = 0;
    bool   abortedFailClosed = false;
    bool   lockTimedOut = false;
    const char *errorReason = "";
};

struct CachedFile {
    std::string name;
    std::uint64_t size = 0;
    std::string sha256;
};

struct CachedBlast {
    std::string name;
    float damage = 0.0f;
    float radius = 0.0f;
    bool  mortar = false;
    int   source = 0;
};

struct VfsDep {
    std::string name;
    bool exists = false;
    std::uint64_t size = 0;
    std::string sha256;
};

struct ExtDep {
    std::string pathUtf8;
    bool exists = false;
    std::uint64_t size = 0;
    std::string sha256;
};

struct CachedManifest {
    std::string depKey;
    std::string generationFolder;
    bool        lodStore = false;
    std::vector<CachedFile> files;
    std::vector<std::string> radioPurgeNames;
    std::vector<std::string> impactNames;
    std::vector<CachedBlast> blasts;
    std::vector<VfsDep> vfsDeps;
    std::vector<ExtDep> extDeps;
};

struct VfsProbeResult {
    bool readable = false;
    bool exists = false;
    std::uint64_t size = 0;
    std::string sha256;
};

using VfsVerifier = std::function<VfsProbeResult(const std::string &name)>;

enum class SourceScanMode {
    // Hash full content of all projection-relevant loose files & archives.
    ContentFull = 0,
    // Hash all discovery/config/script/archive/wireframe files in source roots;
    // large binary assets (audio/meshes/icons) actually consumed are additionally
    // verified by SHA-256 through the live engine VFS (VfsDep) and ExtDep lists.
    RuntimeDiscoveryAndArchives = 1
};

struct SourceFingerprintResult {
    bool ok = false;
    std::string digest;
    size_t filesHashed = 0;
    std::uint64_t bytesHashed = 0;
    size_t archiveFilesHashed = 0;
    std::uint64_t archiveBytesHashed = 0;
    std::uint64_t rootEnumUs = 0;
    std::uint64_t sourceContentHashUs = 0;
    std::uint64_t archiveHashUs = 0;
    size_t peakScratchBytes = 0;
    bool hardwareSha256 = false;
    std::string error;
};

namespace detail {

inline std::string LowerAscii(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

inline bool IsHex64(const std::string &s) {
    if (s.size() != 64) return false;
    for (char c : s) {
        const bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
        if (!ok) return false;
    }
    return true;
}

inline std::string HexEncode(const std::string &raw) {
    static const char kHex[] = "0123456789abcdef";
    std::string out;
    out.resize(raw.size() * 2);
    for (size_t i = 0; i < raw.size(); ++i) {
        const unsigned char b = static_cast<unsigned char>(raw[i]);
        out[i * 2] = kHex[(b >> 4) & 0x0Fu];
        out[i * 2 + 1] = kHex[b & 0x0Fu];
    }
    return out;
}

inline bool HexDecode(const std::string &hex, std::string &out) {
    out.clear();
    if ((hex.size() & 1u) != 0) return false;
    out.resize(hex.size() / 2);
    auto nib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < out.size(); ++i) {
        const int hi = nib(hex[i * 2]);
        const int lo = nib(hex[i * 2 + 1]);
        if (hi < 0 || lo < 0) { out.clear(); return false; }
        out[i] = static_cast<char>((hi << 4) | lo);
    }
    return true;
}

// Self-contained FIPS 180-4 SHA-256 streaming hasher (zero external dependencies,
// identical output on MSVC x86/x64 and POSIX g++).
class Sha256 {
public:
    Sha256() { Reset(); }

    void Reset() {
        h_[0] = 0x6a09e667u; h_[1] = 0xbb67ae85u; h_[2] = 0x3c6ef372u; h_[3] = 0xa54ff53au;
        h_[4] = 0x510e527fu; h_[5] = 0x9b05688cu; h_[6] = 0x1f83d9abu; h_[7] = 0x5be0cd19u;
        totalBytes_ = 0;
        bufLen_ = 0;
    }

    void Update(const void *data, size_t len) {
        const auto *p = static_cast<const unsigned char *>(data);
        totalBytes_ += static_cast<std::uint64_t>(len);
        if (bufLen_ > 0) {
            const size_t take = (std::min)(len, static_cast<size_t>(64) - bufLen_);
            std::memcpy(buf_ + bufLen_, p, take);
            bufLen_ += take;
            p += take;
            len -= take;
            if (bufLen_ == 64) {
                Compress(buf_);
                bufLen_ = 0;
            }
        }
        while (len >= 64) {
            Compress(p);
            p += 64;
            len -= 64;
        }
        if (len > 0) {
            std::memcpy(buf_, p, len);
            bufLen_ = len;
        }
    }

    void Update(const std::string &s) {
        if (!s.empty()) Update(s.data(), s.size());
    }

    std::string FinalHex() {
        const std::uint64_t totalBits = totalBytes_ * 8ull;
        unsigned char pad = 0x80u;
        Update(&pad, 1);
        unsigned char zero = 0x00u;
        while (bufLen_ != 56) {
            Update(&zero, 1);
        }
        unsigned char lenBe[8];
        for (int i = 0; i < 8; ++i) {
            lenBe[i] = static_cast<unsigned char>((totalBits >> (56 - i * 8)) & 0xFFu);
        }
        Update(lenBe, 8);

        static const char kHex[] = "0123456789abcdef";
        std::string hex(64, '0');
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                hex[static_cast<size_t>(i * 8 + j)] = kHex[(h_[i] >> (28 - j * 4)) & 0x0Fu];
            }
        }
        return hex;
    }

private:
    static inline std::uint32_t Rotr(std::uint32_t x, unsigned n) {
        return (x >> n) | (x << (32u - n));
    }

    void Compress(const unsigned char block[64]) {
        static constexpr std::uint32_t kK[64] = {
            0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
            0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
            0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
            0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
            0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
            0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
            0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
            0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
        };
        std::uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<std::uint32_t>(block[i * 4]) << 24) |
                   (static_cast<std::uint32_t>(block[i * 4 + 1]) << 16) |
                   (static_cast<std::uint32_t>(block[i * 4 + 2]) << 8) |
                   static_cast<std::uint32_t>(block[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = Rotr(w[i - 15], 7) ^ Rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = Rotr(w[i - 2], 17) ^ Rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3];
        std::uint32_t e = h_[4], f = h_[5], g = h_[6], h = h_[7];
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t S1 = Rotr(e, 6) ^ Rotr(e, 11) ^ Rotr(e, 25);
            const std::uint32_t ch = (e & f) ^ ((~e) & g);
            const std::uint32_t temp1 = h + S1 + ch + kK[i] + w[i];
            const std::uint32_t S0 = Rotr(a, 2) ^ Rotr(a, 13) ^ Rotr(a, 22);
            const std::uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const std::uint32_t temp2 = S0 + maj;
            h = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        h_[0] += a; h_[1] += b; h_[2] += c; h_[3] += d;
        h_[4] += e; h_[5] += f; h_[6] += g; h_[7] += h;
    }

    std::uint32_t h_[8]{};
    std::uint64_t totalBytes_ = 0;
    unsigned char buf_[64]{};
    size_t bufLen_ = 0;
};

#if defined(_WIN32)
// Dynamically loaded Windows CNG BCrypt SHA-256 (hardware SHA-NI / AVX2 where
// supported by the CPU; zero extra link libraries; bit-for-bit FIPS 180-4
// identical to portable C++ Sha256; transparent fallback if unavailable).
struct BcryptSha256Api {
    using AlgHandle = void *;
    using HashHandle = void *;
    using NtStatus = long;
    using FnOpenAlg = NtStatus (WINAPI *)(AlgHandle *, const wchar_t *, const wchar_t *, unsigned long);
    using FnGetProp = NtStatus (WINAPI *)(void *, const wchar_t *, unsigned char *, unsigned long, unsigned long *, unsigned long);
    using FnCreateHash = NtStatus (WINAPI *)(AlgHandle, HashHandle *, unsigned char *, unsigned long, unsigned char *, unsigned long, unsigned long);
    using FnHashData = NtStatus (WINAPI *)(HashHandle, unsigned char *, unsigned long, unsigned long);
    using FnFinishHash = NtStatus (WINAPI *)(HashHandle, unsigned char *, unsigned long, unsigned long);
    using FnDestroyHash = NtStatus (WINAPI *)(HashHandle);

    bool available = false;
    AlgHandle alg = nullptr;
    unsigned long objLen = 0;
    FnCreateHash createHash = nullptr;
    FnHashData hashData = nullptr;
    FnFinishHash finishHash = nullptr;
    FnDestroyHash destroyHash = nullptr;

    BcryptSha256Api() {
        HMODULE mod = LoadLibraryW(L"bcrypt.dll");
        if (!mod) return;
        auto openAlg = reinterpret_cast<FnOpenAlg>(GetProcAddress(mod, "BCryptOpenAlgorithmProvider"));
        auto getProp = reinterpret_cast<FnGetProp>(GetProcAddress(mod, "BCryptGetProperty"));
        createHash = reinterpret_cast<FnCreateHash>(GetProcAddress(mod, "BCryptCreateHash"));
        hashData = reinterpret_cast<FnHashData>(GetProcAddress(mod, "BCryptHashData"));
        finishHash = reinterpret_cast<FnFinishHash>(GetProcAddress(mod, "BCryptFinishHash"));
        destroyHash = reinterpret_cast<FnDestroyHash>(GetProcAddress(mod, "BCryptDestroyHash"));
        if (!openAlg || !getProp || !createHash || !hashData || !finishHash || !destroyHash) return;
        if (openAlg(&alg, L"SHA256", nullptr, 0) < 0 || !alg) return;
        unsigned long got = 0;
        if (getProp(alg, L"ObjectLength", reinterpret_cast<unsigned char *>(&objLen), sizeof(objLen), &got, 0) < 0 ||
            objLen == 0 || objLen > 4096) {
            return;
        }
        available = true;
    }
};

inline const BcryptSha256Api &GetBcryptSha256() {
    static const BcryptSha256Api api;
    return api;
}

class FastSha256 {
public:
    FastSha256() {
        const auto &api = GetBcryptSha256();
        if (api.available && api.objLen <= sizeof(objBuf_)) {
            if (api.createHash(api.alg, &hash_, objBuf_, api.objLen, nullptr, 0, 0) >= 0) {
                useBcrypt_ = true;
            }
        }
    }
    ~FastSha256() {
        if (useBcrypt_ && hash_) {
            GetBcryptSha256().destroyHash(hash_);
            hash_ = nullptr;
        }
    }
    FastSha256(const FastSha256 &) = delete;
    FastSha256 &operator=(const FastSha256 &) = delete;

    bool IsHardwareAccelerated() const noexcept { return useBcrypt_; }

    void Update(const void *data, size_t len) {
        if (len == 0) return;
        if (useBcrypt_) {
            const auto *p = static_cast<const unsigned char *>(data);
            const auto &api = GetBcryptSha256();
            size_t off = 0;
            while (off < len) {
                const unsigned long chunk = static_cast<unsigned long>((std::min)(len - off, static_cast<size_t>(16 * 1024 * 1024)));
                if (api.hashData(hash_, const_cast<unsigned char *>(p + off), chunk, 0) < 0) {
                    failed_ = true;
                    return;
                }
                off += chunk;
            }
            return;
        }
        fallback_.Update(data, len);
    }

    void Update(const std::string &s) {
        if (!s.empty()) Update(s.data(), s.size());
    }

    std::string FinalHex() {
        if (useBcrypt_) {
            unsigned char digest[32]{};
            const auto &api = GetBcryptSha256();
            const bool ok = !failed_ && api.finishHash(hash_, digest, 32, 0) >= 0;
            api.destroyHash(hash_);
            hash_ = nullptr;
            useBcrypt_ = false;
            if (!ok) return {};
            static const char kHex[] = "0123456789abcdef";
            std::string hex(64, '0');
            for (int i = 0; i < 32; ++i) {
                hex[static_cast<size_t>(i * 2)]     = kHex[(digest[i] >> 4) & 0x0Fu];
                hex[static_cast<size_t>(i * 2 + 1)] = kHex[digest[i] & 0x0Fu];
            }
            return hex;
        }
        return fallback_.FinalHex();
    }

private:
    bool useBcrypt_ = false;
    bool failed_ = false;
    BcryptSha256Api::HashHandle hash_ = nullptr;
    unsigned char objBuf_[1024]{};
    Sha256 fallback_;
};
#else
using FastSha256 = Sha256;
#endif

inline bool IsHardwareSha256Available() {
#if defined(_WIN32)
    return GetBcryptSha256().available;
#else
    return false;
#endif
}

inline std::uint64_t SteadyNowUs() {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(now).count());
}

inline std::string Sha256Bytes(const void *data, size_t len) {
    FastSha256 h;
    if (len > 0) h.Update(data, len);
    std::string out = h.FinalHex();
    if (out.size() == 64) return out;
    Sha256 fb;
    if (len > 0) fb.Update(data, len);
    return fb.FinalHex();
}

inline std::string Sha256Bytes(const std::string &s) {
    return Sha256Bytes(s.data(), s.size());
}

inline std::string KeyHex(const std::string &depKey) {
    // 128-bit prefix of SHA-256(depKey) for compact folder names; full depKey
    // is verified byte-for-byte against manifest.depKey on TryLoad.
    return Sha256Bytes(depKey).substr(0, 32);
}

inline std::uint64_t CurrentPid() {
#if defined(_WIN32)
    return static_cast<std::uint64_t>(GetCurrentProcessId());
#else
    return static_cast<std::uint64_t>(::getpid());
#endif
}

inline std::uint64_t CurrentTickMs() {
#if defined(_WIN32)
    return static_cast<std::uint64_t>(GetTickCount64());
#else
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
#endif
}

inline std::uint64_t NextProcessSeq() {
    static std::atomic<std::uint64_t> seq{0};
    return seq.fetch_add(1, std::memory_order_relaxed) + 1;
}

inline bool IsWindowsReservedDeviceName(const std::string &lowerName) {
    // Win32 DOS device name rules (RtlIsDosDeviceName_U): evaluate the stem
    // before the first '.' with any trailing ASCII spaces stripped.
    const size_t dot = lowerName.find('.');
    std::string stem = (dot == std::string::npos) ? lowerName : lowerName.substr(0, dot);
    while (!stem.empty() && stem.back() == ' ') stem.pop_back();
    if (stem.empty()) return true;
    if (stem == "con" || stem == "prn" || stem == "aux" || stem == "nul" ||
        stem == "conin$" || stem == "conout$" || stem == "clock$") {
        return true;
    }
    if (stem.size() == 4 &&
        ((stem[0] == 'c' && stem[1] == 'o' && stem[2] == 'm') ||
         (stem[0] == 'l' && stem[1] == 'p' && stem[2] == 't')) &&
        (stem[3] >= '0' && stem[3] <= '9')) {
        return true;
    }
    return false;
}

inline bool SafeLeafName(const std::string &name) {
    if (name.empty() || name.size() > 128) return false;
    if (name.front() == '.' || name.back() == '.' || name.front() == ' ' || name.back() == ' ') return false;
    for (unsigned char c : name) {
        // Match RuntimeAi.h SafeOdfName: installed packs include leaf ODFs with
        // spaces and parentheses (e.g. "slamburst(not used).odf", "xwormacar(unused).odf").
        // Strictly reject control chars, non-ASCII, path separators, Windows reserved
        // chars, and '|' (the manifest field delimiter).
        if (c < 0x20 || c >= 0x7F) return false;
        if (c == '<' || c == '>' || c == ':' || c == '"' ||
            c == '/' || c == '\\' || c == '|' || c == '?' || c == '*') {
            return false;
        }
    }
    if (name.find("..") != std::string::npos) return false;
    const std::string low = LowerAscii(name);
    if (low == "manifest.bin" || low == "complete") return false;
    if (IsWindowsReservedDeviceName(low)) return false;
    return true;
}

inline bool IsWhitelistedMetadataLeaf(const std::string &name) {
    const std::string low = LowerAscii(name);
    return low == "manifest.bin" || low == "complete";
}

inline bool SafeDepKey(const std::string &depKey) {
    if (depKey.empty() || depKey.size() > 65536) return false;
    for (char c : depKey) {
        if (c == '\n' || c == '\r' || c == '\0') return false;
    }
    return true;
}

inline bool SafeFolderToken(const std::string &name) {
    if (name.empty() || name.size() > 128) return false;
    for (char c : name) {
        const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}

inline bool IsReparseOrSymlink(const std::filesystem::path &p) {
#if defined(_WIN32)
    const DWORD attr = GetFileAttributesW(p.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
#else
    struct stat st{};
    if (::lstat(p.c_str(), &st) != 0) return false;
    return S_ISLNK(st.st_mode);
#endif
}

inline bool IsPlainDirectory(const std::filesystem::path &p) {
#if defined(_WIN32)
    const DWORD attr = GetFileAttributesW(p.c_str());
    return attr != INVALID_FILE_ATTRIBUTES &&
           (attr & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
           (attr & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
#else
    struct stat st{};
    if (::lstat(p.c_str(), &st) != 0) return false;
    return S_ISDIR(st.st_mode);
#endif
}

inline bool IsPlainRegularFile(const std::filesystem::path &p) {
#if defined(_WIN32)
    const DWORD attr = GetFileAttributesW(p.c_str());
    return attr != INVALID_FILE_ATTRIBUTES &&
           (attr & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
           (attr & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
#else
    struct stat st{};
    if (::lstat(p.c_str(), &st) != 0) return false;
    return S_ISREG(st.st_mode);
#endif
}

enum class FileHashStatus {
    Ok = 0,
    NotFound,
    IsSymlink,
    NotRegular,
    ReadError
};

// Bounded-memory streaming SHA-256 of a plain regular file (rejects symlinks/reparse points).
inline FileHashStatus StreamHashFile(
    const std::filesystem::path &path,
    std::uint64_t &outSize,
    std::string &outHex,
    std::vector<unsigned char> &scratchBuf)
{
    outSize = 0;
    outHex.clear();
    if (scratchBuf.size() < kStreamHashChunkBytes) scratchBuf.resize(kStreamHashChunkBytes);

#if defined(_WIN32)
    HANDLE f = CreateFileW(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_SEQUENTIAL_SCAN,
        nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        const DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) return FileHashStatus::NotFound;
        return FileHashStatus::ReadError;
    }
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(f, &info)) {
        CloseHandle(f);
        return FileHashStatus::ReadError;
    }
    if ((info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
        CloseHandle(f);
        return FileHashStatus::IsSymlink;
    }
    if ((info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        CloseHandle(f);
        return FileHashStatus::NotRegular;
    }
    FastSha256 hasher;
    std::uint64_t total = 0;
    for (;;) {
        DWORD got = 0;
        if (!::ReadFile(f, scratchBuf.data(), static_cast<DWORD>(scratchBuf.size()), &got, nullptr)) {
            CloseHandle(f);
            return FileHashStatus::ReadError;
        }
        if (got == 0) break;
        hasher.Update(scratchBuf.data(), static_cast<size_t>(got));
        total += static_cast<std::uint64_t>(got);
    }
    CloseHandle(f);
    outSize = total;
    outHex = hasher.FinalHex();
    if (outHex.size() != 64) return FileHashStatus::ReadError;
    return FileHashStatus::Ok;
#else
    struct stat st{};
    if (::lstat(path.c_str(), &st) != 0) {
        if (errno == ENOENT || errno == ENOTDIR) return FileHashStatus::NotFound;
        return FileHashStatus::ReadError;
    }
    if (S_ISLNK(st.st_mode)) return FileHashStatus::IsSymlink;
    if (!S_ISREG(st.st_mode)) return FileHashStatus::NotRegular;
    const int fd = ::open(path.c_str(), O_RDONLY | O_NOFOLLOW);
    if (fd < 0) return FileHashStatus::ReadError;
    Sha256 hasher;
    std::uint64_t total = 0;
    for (;;) {
        const ssize_t n = ::read(fd, scratchBuf.data(), scratchBuf.size());
        if (n < 0) {
            if (errno == EINTR) continue;
            ::close(fd);
            return FileHashStatus::ReadError;
        }
        if (n == 0) break;
        hasher.Update(scratchBuf.data(), static_cast<size_t>(n));
        total += static_cast<std::uint64_t>(n);
    }
    ::close(fd);
    outSize = total;
    outHex = hasher.FinalHex();
    return FileHashStatus::Ok;
#endif
}

inline FileHashStatus StreamHashFile(const std::filesystem::path &path, std::uint64_t &outSize, std::string &outHex) {
    std::vector<unsigned char> scratch(kStreamHashChunkBytes);
    return StreamHashFile(path, outSize, outHex, scratch);
}

inline bool WriteAllFile(const std::filesystem::path &path, const std::string &data) {
#if defined(_WIN32)
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    size_t offset = 0;
    bool ok = true;
    while (offset < data.size()) {
        const size_t rem = data.size() - offset;
        const DWORD chunk = static_cast<DWORD>((std::min)(rem, static_cast<size_t>(64 * 1024 * 1024)));
        DWORD written = 0;
        if (!::WriteFile(f, data.data() + offset, chunk, &written, nullptr) || written != chunk) {
            ok = false;
            break;
        }
        offset += written;
    }
    CloseHandle(f);
    return ok;
#else
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    return out && out.write(data.data(), static_cast<std::streamsize>(data.size()));
#endif
}

inline bool ReadAllFile(const std::filesystem::path &path, std::string &out) {
    out.clear();
    if (!IsPlainRegularFile(path)) return false;
    FILE *f = nullptr;
#if defined(_WIN32)
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f) return false;
#else
    f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
#endif
    if (std::fseek(f, 0, SEEK_END) != 0) { std::fclose(f); return false; }
    const long sz = std::ftell(f);
    if (sz < 0 || sz > 64 * 1024 * 1024) { std::fclose(f); return false; }
    if (std::fseek(f, 0, SEEK_SET) != 0) { std::fclose(f); return false; }
    out.resize(static_cast<size_t>(sz));
    const size_t got = sz > 0 ? std::fread(&out[0], 1, static_cast<size_t>(sz), f) : 0;
    std::fclose(f);
    if (got != static_cast<size_t>(sz)) { out.clear(); return false; }
    return true;
}

inline bool ParseStrictUint64(const std::string &s, std::uint64_t &out) {
    if (s.empty() || s.size() > 20) return false;
    std::uint64_t v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        const std::uint64_t d = static_cast<std::uint64_t>(c - '0');
        if (v > (UINT64_MAX - d) / 10ull) return false;
        v = v * 10ull + d;
    }
    out = v;
    return true;
}

inline std::string SerializeManifest(const CachedManifest &m) {
    std::string out;
    out.reserve(m.files.size() * 96 + m.vfsDeps.size() * 96 + m.extDeps.size() * 128 + 4096);
    out += kSchemaHeader;
    out += "\nDEP ";
    out += m.depKey;
    out += "\nGEN ";
    out += m.generationFolder;
    out += "\nLOD ";
    out += m.lodStore ? "1" : "0";
    out += "\n";
    for (const auto &f : m.files) {
        out += "F ";
        out += f.name;
        out += "|";
        out += std::to_string(f.size);
        out += "|";
        out += f.sha256;
        out += "\n";
    }
    for (const auto &r : m.radioPurgeNames) {
        out += "R ";
        out += r;
        out += "\n";
    }
    for (const auto &imp : m.impactNames) {
        out += "I ";
        out += imp;
        out += "\n";
    }
    for (const auto &b : m.blasts) {
        char buf[128];
        std::snprintf(buf, sizeof(buf), "|%.9g|%.9g|%d|%d\n",
            static_cast<double>(b.damage), static_cast<double>(b.radius),
            b.mortar ? 1 : 0, b.source);
        out += "B ";
        out += b.name;
        out += buf;
    }
    for (const auto &v : m.vfsDeps) {
        out += "V ";
        out += HexEncode(v.name);
        out += "|";
        out += v.exists ? "1" : "0";
        out += "|";
        out += std::to_string(v.size);
        out += "|";
        out += v.sha256;
        out += "\n";
    }
    for (const auto &e : m.extDeps) {
        out += "E ";
        out += HexEncode(e.pathUtf8);
        out += "|";
        out += e.exists ? "1" : "0";
        out += "|";
        out += std::to_string(e.size);
        out += "|";
        out += e.sha256;
        out += "\n";
    }
    const std::string bodyHash = Sha256Bytes(out);
    out += "SHA256 ";
    out += bodyHash;
    out += "\n";
    return out;
}

inline bool ParseManifest(const std::string &text, CachedManifest &out, const char *&errReason) {
    out = CachedManifest{};
    errReason = "manifest_corrupt";

    const size_t firstNl = text.find('\n');
    if (firstNl == std::string::npos) return false;
    std::string header = text.substr(0, firstNl);
    if (!header.empty() && header.back() == '\r') header.pop_back();
    if (header != kSchemaHeader) {
        errReason = "manifest_version_mismatch";
        return false;
    }

    const size_t sigPos = text.rfind("\nSHA256 ");
    if (sigPos == std::string::npos) return false;
    const std::string body = text.substr(0, sigPos + 1);
    std::string sigLine = text.substr(sigPos + 8);
    while (!sigLine.empty() && (sigLine.back() == '\n' || sigLine.back() == '\r')) sigLine.pop_back();
    if (!IsHex64(sigLine)) return false;
    const std::string expectedHex = Sha256Bytes(body);
    if (sigLine != expectedHex) return false;

    std::istringstream in(body);
    std::string line;
    if (!std::getline(in, line)) return false; // already checked header

    bool seenDep = false, seenGen = false, seenLod = false;
    std::set<std::string> exactNames;
    std::set<std::string> foldedNames;

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.compare(0, 4, "DEP ") == 0) {
            if (seenDep) return false;
            seenDep = true;
            out.depKey = line.substr(4);
            if (!SafeDepKey(out.depKey)) return false;
        } else if (line.compare(0, 4, "GEN ") == 0) {
            if (seenGen) return false;
            seenGen = true;
            out.generationFolder = line.substr(4);
            if (!SafeFolderToken(out.generationFolder)) return false;
        } else if (line.compare(0, 4, "LOD ") == 0) {
            if (seenLod) return false;
            seenLod = true;
            const std::string val = line.substr(4);
            if (val != "0" && val != "1") return false;
            out.lodStore = (val == "1");
        } else if (line.compare(0, 2, "F ") == 0) {
            const size_t p1 = line.find('|', 2);
            const size_t p2 = (p1 == std::string::npos) ? std::string::npos : line.find('|', p1 + 1);
            if (p2 == std::string::npos || line.find('|', p2 + 1) != std::string::npos) return false;
            const std::string name = line.substr(2, p1 - 2);
            if (!SafeLeafName(name)) {
                errReason = "unsafe_manifest_filename";
                return false;
            }
            if (!exactNames.insert(name).second) {
                errReason = "duplicate_manifest_file";
                return false;
            }
            if (!foldedNames.insert(LowerAscii(name)).second) {
                errReason = "case_collision_manifest_file";
                return false;
            }
            std::uint64_t sz = 0;
            if (!ParseStrictUint64(line.substr(p1 + 1, p2 - p1 - 1), sz)) return false;
            const std::string sha = line.substr(p2 + 1);
            if (!IsHex64(sha)) return false;
            out.files.push_back({ name, sz, sha });
        } else if (line.compare(0, 2, "R ") == 0) {
            const std::string name = line.substr(2);
            if (name.empty()) return false;
            out.radioPurgeNames.push_back(name);
        } else if (line.compare(0, 2, "I ") == 0) {
            const std::string name = line.substr(2);
            if (name.empty()) return false;
            out.impactNames.push_back(name);
        } else if (line.compare(0, 2, "B ") == 0) {
            const std::string payload = line.substr(2);
            const size_t p1 = payload.find('|');
            const size_t p2 = p1 == std::string::npos ? std::string::npos : payload.find('|', p1 + 1);
            const size_t p3 = p2 == std::string::npos ? std::string::npos : payload.find('|', p2 + 1);
            const size_t p4 = p3 == std::string::npos ? std::string::npos : payload.find('|', p3 + 1);
            if (p4 == std::string::npos || payload.find('|', p4 + 1) != std::string::npos) return false;
            try {
                CachedBlast b{};
                b.name   = payload.substr(0, p1);
                b.damage = std::stof(payload.substr(p1 + 1, p2 - p1 - 1));
                b.radius = std::stof(payload.substr(p2 + 1, p3 - p2 - 1));
                b.mortar = std::stoi(payload.substr(p3 + 1, p4 - p3 - 1)) != 0;
                b.source = std::stoi(payload.substr(p4 + 1));
                if (b.name.empty()) return false;
                out.blasts.push_back(std::move(b));
            } catch (...) { return false; }
        } else if (line.compare(0, 2, "V ") == 0 || line.compare(0, 2, "E ") == 0) {
            const bool isVfs = (line[0] == 'V');
            const size_t p1 = line.find('|', 2);
            const size_t p2 = p1 == std::string::npos ? std::string::npos : line.find('|', p1 + 1);
            const size_t p3 = p2 == std::string::npos ? std::string::npos : line.find('|', p2 + 1);
            if (p3 == std::string::npos || line.find('|', p3 + 1) != std::string::npos) return false;
            std::string decoded;
            if (!HexDecode(line.substr(2, p1 - 2), decoded) || decoded.empty()) return false;
            const std::string exStr = line.substr(p1 + 1, p2 - p1 - 1);
            if (exStr != "0" && exStr != "1") return false;
            const bool exists = (exStr == "1");
            std::uint64_t sz = 0;
            if (!ParseStrictUint64(line.substr(p2 + 1, p3 - p2 - 1), sz)) return false;
            const std::string sha = line.substr(p3 + 1);
            if (exists) {
                if (!IsHex64(sha)) return false;
            } else {
                if (!sha.empty() || sz != 0) return false;
            }
            if (isVfs) out.vfsDeps.push_back({ std::move(decoded), exists, sz, sha });
            else       out.extDeps.push_back({ std::move(decoded), exists, sz, sha });
        } else {
            return false; // Reject unknown/injected lines
        }
    }
    if (!seenDep || !seenGen || !seenLod || out.files.empty()) return false;
    errReason = "";
    return true;
}

inline std::filesystem::path LeasesDir(const std::filesystem::path &cacheRoot) {
    return cacheRoot / L"leases";
}

inline std::filesystem::path LruMarkerPath(const std::filesystem::path &cacheRoot, const std::string &folderName) {
    return LeasesDir(cacheRoot) / std::filesystem::u8path("lru-" + folderName + ".ts");
}

inline void TouchLruMarker(const std::filesystem::path &cacheRoot, const std::string &folderName) {
    std::error_code ec;
    const auto dir = LeasesDir(cacheRoot);
    std::filesystem::create_directories(dir, ec);
    if (ec || !IsPlainDirectory(dir)) return;
    const auto path = LruMarkerPath(cacheRoot, folderName);
    const std::string data = std::to_string(CurrentTickMs()) + "\n";
#if defined(_WIN32)
    HANDLE f = CreateFileW(
        path.c_str(),
        GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
        nullptr);
    if (f != INVALID_HANDLE_VALUE) {
        BY_HANDLE_FILE_INFORMATION info{};
        if (GetFileInformationByHandle(f, &info) &&
            (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) == 0) {
            DWORD written = 0;
            ::WriteFile(f, data.data(), static_cast<DWORD>(data.size()), &written, nullptr);
        }
        CloseHandle(f);
    }
#else
    WriteAllFile(path, data);
#endif
}

inline bool ParseLeaseTarget(const std::string &leaseFileName, std::string &outTargetFolder) {
    // Format: lease-<targetFolder>-<pid>-<seq>.lock
    outTargetFolder.clear();
    if (leaseFileName.size() < 16) return false;
    if (leaseFileName.compare(0, 6, "lease-") != 0) return false;
    if (leaseFileName.compare(leaseFileName.size() - 5, 5, ".lock") != 0) return false;
    const std::string inner = leaseFileName.substr(6, leaseFileName.size() - 11);
    const size_t lastDash = inner.rfind('-');
    if (lastDash == std::string::npos || lastDash == 0) return false;
    const size_t prevDash = inner.rfind('-', lastDash - 1);
    if (prevDash == std::string::npos || prevDash == 0) return false;
    outTargetFolder = inner.substr(0, prevDash);
    return SafeFolderToken(outTargetFolder);
}

// Probe a lease file without blocking: returns true if an active owner still
// holds the OS lock/handle. If no owner holds it (stale lease from a crashed
// process), removes the stale lease file and returns false.
inline bool IsLeaseFileActiveOrCleanStale(const std::filesystem::path &leasePath) {
#if defined(_WIN32)
    HANDLE h = CreateFileW(
        leasePath.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0, // Exclusive open succeeds ONLY if no live handle holds the lease
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
        nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        const DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) return false;
        // Sharing violation / access denied => active lease holder exists (fail-safe: treat as active)
        return true;
    }
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(h, &info) ||
        (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) != 0) {
        CloseHandle(h);
        return true;
    }
    CloseHandle(h);
    DeleteFileW(leasePath.c_str());
    return false;
#else
    const int fd = ::open(leasePath.c_str(), O_RDWR | O_NOFOLLOW);
    if (fd < 0) {
        if (errno == ENOENT) return false;
        return true;
    }
    if (::flock(fd, LOCK_EX | LOCK_NB) != 0) {
        ::close(fd);
        return true; // Active lease held by another handle
    }
    ::unlink(leasePath.c_str());
    ::flock(fd, LOCK_UN);
    ::close(fd);
    return false;
#endif
}

// Fail-closed lease scanner: MUST be called while holding CoordLockGuard.
// Returns true ONLY when the leases directory either cleanly does not exist or
// was completely enumerated with zero I/O, permission, reparse, or format errors.
// Returns false on ANY ambiguity so SweepAndPrune aborts without deleting anything.
inline bool ScanActiveLeasesAndCleanStaleChecked(
    const std::filesystem::path &cacheRoot,
    std::set<std::string> &activeOut,
    size_t *staleCleaned = nullptr,
    const char **errorReason = nullptr)
{
    activeOut.clear();
    if (staleCleaned) *staleCleaned = 0;
    if (errorReason) *errorReason = "";

#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (GetTestHooks().injectIncompleteLeaseEnum && GetTestHooks().injectIncompleteLeaseEnum()) {
        if (errorReason) *errorReason = "lease_enum_incomplete";
        return false;
    }
#endif

    const auto dir = LeasesDir(cacheRoot);
#if defined(_WIN32)
    const DWORD attr = GetFileAttributesW(dir.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES) {
        const DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) return true;
        if (errorReason) *errorReason = "leases_dir_inaccessible";
        return false;
    }
    if ((attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0 || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0) {
        if (errorReason) *errorReason = "leases_dir_invalid";
        return false;
    }
    const std::wstring pattern = dir.wstring() + L"\\*";
    WIN32_FIND_DATAW fd{};
    HANDLE fh = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (fh == INVALID_HANDLE_VALUE) {
        if (errorReason) *errorReason = "leases_dir_enumerate_failed";
        return false;
    }
    bool ok = true;
    do {
        if ((fd.cFileName[0] == L'.' && fd.cFileName[1] == L'\0') ||
            (fd.cFileName[0] == L'.' && fd.cFileName[1] == L'.' && fd.cFileName[2] == L'\0')) {
            continue;
        }
        if ((fd.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) != 0) {
            if (errorReason) *errorReason = "leases_dir_unexpected_entry";
            ok = false;
            break;
        }
        std::string name;
        const int need = WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, nullptr, 0, nullptr, nullptr);
        if (need <= 1) {
            if (errorReason) *errorReason = "leases_dir_name_decode_failed";
            ok = false;
            break;
        }
        name.resize(static_cast<size_t>(need - 1));
        WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, &name[0], need - 1, nullptr, nullptr);

        if (name.compare(0, 4, "lru-") == 0 && name.size() > 7 && name.compare(name.size() - 3, 3, ".ts") == 0) {
            continue;
        }
        if (name.compare(0, 6, "lease-") == 0) {
            std::string target;
            if (!ParseLeaseTarget(name, target)) {
                if (errorReason) *errorReason = "leases_dir_malformed_lease";
                ok = false;
                break;
            }
            if (IsLeaseFileActiveOrCleanStale(dir / std::filesystem::path(fd.cFileName))) {
                activeOut.insert(target);
            } else if (staleCleaned) {
                ++(*staleCleaned);
            }
        }
    } while (FindNextFileW(fh, &fd));
    const DWORD lastErr = GetLastError();
    FindClose(fh);
    if (!ok) {
        activeOut.clear();
        return false;
    }
    if (lastErr != ERROR_NO_MORE_FILES) {
        activeOut.clear();
        if (errorReason) *errorReason = "leases_dir_enumerate_incomplete";
        return false;
    }
    return true;
#else
    struct stat st{};
    if (::lstat(dir.c_str(), &st) != 0) {
        if (errno == ENOENT) return true;
        if (errorReason) *errorReason = "leases_dir_inaccessible";
        return false;
    }
    if (!S_ISDIR(st.st_mode)) {
        if (errorReason) *errorReason = "leases_dir_invalid";
        return false;
    }
    DIR *dp = ::opendir(dir.c_str());
    if (!dp) {
        if (errorReason) *errorReason = "leases_dir_enumerate_failed";
        return false;
    }
    bool ok = true;
    for (;;) {
        errno = 0;
        struct dirent *ent = ::readdir(dp);
        if (!ent) {
            if (errno != 0) {
                if (errorReason) *errorReason = "leases_dir_enumerate_incomplete";
                ok = false;
            }
            break;
        }
        const std::string name(ent->d_name);
        if (name == "." || name == "..") continue;
        const auto entryPath = dir / std::filesystem::u8path(name);
        struct stat est{};
        if (::lstat(entryPath.c_str(), &est) != 0) {
            if (errno == ENOENT) continue;
            if (errorReason) *errorReason = "leases_dir_stat_failed";
            ok = false;
            break;
        }
        if (S_ISLNK(est.st_mode) || S_ISDIR(est.st_mode)) {
            if (errorReason) *errorReason = "leases_dir_unexpected_entry";
            ok = false;
            break;
        }
        if (name.compare(0, 4, "lru-") == 0 && name.size() > 7 && name.compare(name.size() - 3, 3, ".ts") == 0) {
            continue;
        }
        if (name.compare(0, 6, "lease-") == 0) {
            std::string target;
            if (!ParseLeaseTarget(name, target)) {
                if (errorReason) *errorReason = "leases_dir_malformed_lease";
                ok = false;
                break;
            }
            if (IsLeaseFileActiveOrCleanStale(entryPath)) {
                activeOut.insert(target);
            } else if (staleCleaned) {
                ++(*staleCleaned);
            }
        }
    }
    ::closedir(dp);
    if (!ok) {
        activeOut.clear();
        return false;
    }
    return true;
#endif
}

inline unsigned EffectiveCoordLockTimeoutMs(unsigned requestedMs) {
#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (requestedMs == kDefaultCoordLockTimeoutMs) {
        return GetTestHooks().coordLockTimeoutMs;
    }
#endif
    return requestedMs;
}

inline int &ThreadCoordLockDepth() noexcept {
    static thread_local int depth = 0;
    return depth;
}

// Single cross-process coordination lock serializing short metadata-only
// critical sections:
//   - Reader candidate selection + lease admission (TryLoad)
//   - Producer staging lease admission + stageDir creation (Publish step 1)
//   - Producer generation allocation + atomic rename + final lease (Publish step 2)
//   - Sweeper lease scan + victim selection + atomic quarantine rename (SweepAndPrune)
// NEVER held during expensive SHA-256 content hashing, file staging writes, or
// recursive directory deletion. Non-recursive by construction (re-entry fails
// closed instead of self-deadlocking).
class CoordLockGuard {
public:
    CoordLockGuard() = default;
    ~CoordLockGuard() { Release(); }
    CoordLockGuard(const CoordLockGuard &) = delete;
    CoordLockGuard &operator=(const CoordLockGuard &) = delete;

    bool Acquire(const std::filesystem::path &cacheRoot, unsigned timeoutMs = kDefaultCoordLockTimeoutMs) {
        Release();
        if (ThreadCoordLockDepth() > 0) {
            // Structural anti-deadlock guard: never re-acquire CoordLockGuard recursively on the same thread.
            return false;
        }
        if (!IsPlainDirectory(cacheRoot)) return false;
        const auto lockPath = cacheRoot / L".publish.lock";
        const unsigned effTimeout = EffectiveCoordLockTimeoutMs(timeoutMs);
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(effTimeout);
        for (;;) {
#if defined(_WIN32)
            HANDLE h = CreateFileW(
                lockPath.c_str(),
                GENERIC_READ | GENERIC_WRITE,
                0,
                nullptr,
                OPEN_ALWAYS,
                FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
                nullptr);
            if (h != INVALID_HANDLE_VALUE) {
                BY_HANDLE_FILE_INFORMATION info{};
                if (!GetFileInformationByHandle(h, &info) ||
                    (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) != 0) {
                    CloseHandle(h);
                    return false;
                }
                handle_ = h;
                ++ThreadCoordLockDepth();
                return true;
            }
            const DWORD err = GetLastError();
            if (err != ERROR_SHARING_VIOLATION && err != ERROR_ACCESS_DENIED) return false;
#else
            const int fd = ::open(lockPath.c_str(), O_CREAT | O_RDWR | O_NOFOLLOW, 0666);
            if (fd >= 0) {
                struct stat st{};
                if (::fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
                    ::close(fd);
                    return false;
                }
                if (::flock(fd, LOCK_EX | LOCK_NB) == 0) {
                    fd_ = fd;
                    ++ThreadCoordLockDepth();
                    return true;
                }
                ::close(fd);
            } else if (errno != EACCES && errno != EAGAIN && errno != EWOULDBLOCK) {
                return false;
            }
#endif
            if (std::chrono::steady_clock::now() >= deadline) return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }

    void Release() noexcept {
#if defined(_WIN32)
        if (handle_ != INVALID_HANDLE_VALUE) {
            CloseHandle(handle_);
            handle_ = INVALID_HANDLE_VALUE;
            --ThreadCoordLockDepth();
        }
#else
        if (fd_ >= 0) {
            ::flock(fd_, LOCK_UN);
            ::close(fd_);
            fd_ = -1;
            --ThreadCoordLockDepth();
        }
#endif
    }

private:
#if defined(_WIN32)
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int fd_ = -1;
#endif
};

using PublishLockGuard = CoordLockGuard;

struct TopLevelEntry {
    std::filesystem::path path;
    std::string name;
    bool isReparse = false;
    bool isDir = false;
};

// Fail-closed top-level directory enumerator (detects mid-walk errors on both Windows and POSIX).
inline bool EnumerateTopLevelChecked(
    const std::filesystem::path &dir,
    std::vector<TopLevelEntry> &out)
{
    out.clear();
#if defined(_WIN32)
    const std::wstring pattern = dir.wstring() + L"\\*";
    WIN32_FIND_DATAW fd{};
    HANDLE fh = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (fh == INVALID_HANDLE_VALUE) return false;
    bool ok = true;
    do {
        if ((fd.cFileName[0] == L'.' && fd.cFileName[1] == L'\0') ||
            (fd.cFileName[0] == L'.' && fd.cFileName[1] == L'.' && fd.cFileName[2] == L'\0')) {
            continue;
        }
        std::string name;
        const int need = WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, nullptr, 0, nullptr, nullptr);
        if (need <= 1) {
            ok = false;
            break;
        }
        name.resize(static_cast<size_t>(need - 1));
        WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, &name[0], need - 1, nullptr, nullptr);
        const bool isReparse = (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
        const bool isDir = !isReparse && (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        out.push_back({ dir / std::filesystem::path(fd.cFileName), std::move(name), isReparse, isDir });
    } while (FindNextFileW(fh, &fd));
    const DWORD lastErr = GetLastError();
    FindClose(fh);
    if (!ok || lastErr != ERROR_NO_MORE_FILES) {
        out.clear();
        return false;
    }
    return true;
#else
    DIR *dp = ::opendir(dir.c_str());
    if (!dp) return false;
    bool ok = true;
    for (;;) {
        errno = 0;
        struct dirent *ent = ::readdir(dp);
        if (!ent) {
            if (errno != 0) ok = false;
            break;
        }
        const std::string name(ent->d_name);
        if (name == "." || name == "..") continue;
        const auto p = dir / std::filesystem::u8path(name);
        struct stat st{};
        if (::lstat(p.c_str(), &st) != 0) {
            if (errno == ENOENT) continue;
            ok = false;
            break;
        }
        const bool isReparse = S_ISLNK(st.st_mode);
        const bool isDir = !isReparse && S_ISDIR(st.st_mode);
        out.push_back({ p, name, isReparse, isDir });
    }
    ::closedir(dp);
    if (!ok) {
        out.clear();
        return false;
    }
    return true;
#endif
}

inline bool ParseCacheGenFolder(const std::string &folderName, std::string &outKeyHex, std::uint64_t &outGenNum) {
    // Format: cache-<32hex>-g<16hex>
    outKeyHex.clear();
    outGenNum = 0;
    if (folderName.size() != 6 + 32 + 2 + 16) return false;
    if (folderName.compare(0, 6, "cache-") != 0) return false;
    if (folderName.compare(38, 2, "-g") != 0) return false;
    const std::string keyPart = folderName.substr(6, 32);
    const std::string genPart = folderName.substr(40, 16);
    for (char c : keyPart) {
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    }
    std::uint64_t genVal = 0;
    for (char c : genPart) {
        genVal <<= 4;
        if (c >= '0' && c <= '9') genVal |= static_cast<std::uint64_t>(c - '0');
        else if (c >= 'a' && c <= 'f') genVal |= static_cast<std::uint64_t>(c - 'a' + 10);
        else return false;
    }
    outKeyHex = keyPart;
    outGenNum = genVal;
    return true;
}

inline std::string FormatGenFolder(const std::string &keyHex, std::uint64_t genNum) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "-g%016llx", static_cast<unsigned long long>(genNum));
    return "cache-" + keyHex + buf;
}

inline bool RenameDirectoryNoReplace(const std::filesystem::path &from, const std::filesystem::path &to) {
#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (GetTestHooks().injectRenameFailure && GetTestHooks().injectRenameFailure(from, to)) {
        return false;
    }
#endif
#if defined(_WIN32)
    return MoveFileExW(from.c_str(), to.c_str(), 0) != 0;
#else
    std::error_code ec;
    if (std::filesystem::exists(to, ec)) return false;
    return ::rename(from.c_str(), to.c_str()) == 0;
#endif
}

inline bool ShouldHashSourceFile(const std::string &fileNameLower, const std::string &extLower, SourceScanMode mode) {
    if (extLower == ".odf" || extLower == ".aip" || extLower == ".lua" ||
        extLower == ".vrvpatch" || extLower == ".ini" || extLower == ".cfg" ||
        extLower == ".list" || extLower == ".pak" || extLower == ".zip" ||
        extLower == ".zix") {
        return true;
    }
    if (mode == SourceScanMode::RuntimeDiscoveryAndArchives) {
        // Wireframe icons and small UI control tables; full binary audio/mesh/icon
        // dependencies are verified via VfsDep directly through the engine VFS.
        if (extLower == ".dds" && fileNameLower.compare(0, 5, "wire_") == 0) return true;
        return false;
    }
    return extLower == ".wav" || extLower == ".msh" || extLower == ".dds" ||
           extLower == ".tga" || extLower == ".material" || extLower == ".stb";
}

} // namespace detail

// Move-only RAII lease protecting a cache generation or staging directory from
// concurrent eviction/cleanup while this process mounts or writes it.
class CacheLease {
public:
    CacheLease() = default;
    ~CacheLease() { Release(); }

    CacheLease(const CacheLease &) = delete;
    CacheLease &operator=(const CacheLease &) = delete;

    CacheLease(CacheLease &&other) noexcept { MoveFrom(other); }
    CacheLease &operator=(CacheLease &&other) noexcept {
        if (this != &other) {
            Release();
            MoveFrom(other);
        }
        return *this;
    }

    bool Valid() const noexcept {
#if defined(_WIN32)
        return handle_ != INVALID_HANDLE_VALUE;
#else
        return fd_ >= 0;
#endif
    }

    const std::string &Folder() const noexcept { return folder_; }
    const std::filesystem::path &LeasePath() const noexcept { return leasePath_; }

    // Internal lease creation when the caller ALREADY holds detail::CoordLockGuard.
    bool AcquireLocked(const std::filesystem::path &cacheRoot, const std::string &targetFolder) {
        Release();
        if (!detail::SafeFolderToken(targetFolder)) return false;
        std::error_code ec;
        const auto dir = detail::LeasesDir(cacheRoot);
        std::filesystem::create_directories(dir, ec);
        if (ec || !detail::IsPlainDirectory(dir)) return false;

        const std::string payload = targetFolder + "\n" + std::to_string(detail::CurrentPid()) + "\n";

        for (int attempt = 0; attempt < 16; ++attempt) {
            const std::string fileName = "lease-" + targetFolder + "-" +
                std::to_string(detail::CurrentPid()) + "-" +
                std::to_string(detail::NextProcessSeq()) + ".lock";
            const auto path = dir / std::filesystem::u8path(fileName);

#if defined(_WIN32)
            HANDLE h = CreateFileW(
                path.c_str(),
                GENERIC_READ | GENERIC_WRITE,
                0, // Exclusive lock while held open
                nullptr,
                CREATE_NEW,
                FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
                nullptr);
            if (h == INVALID_HANDLE_VALUE) {
                if (GetLastError() == ERROR_FILE_EXISTS) continue;
                return false;
            }
            DWORD written = 0;
            if (!::WriteFile(h, payload.data(), static_cast<DWORD>(payload.size()), &written, nullptr) || written != payload.size()) {
                CloseHandle(h);
                DeleteFileW(path.c_str());
                return false;
            }
            handle_ = h;
#else
            const int fd = ::open(path.c_str(), O_CREAT | O_EXCL | O_RDWR | O_NOFOLLOW, 0666);
            if (fd < 0) {
                if (errno == EEXIST) continue;
                return false;
            }
            if (::flock(fd, LOCK_EX | LOCK_NB) != 0) {
                ::close(fd);
                ::unlink(path.c_str());
                return false;
            }
            const ssize_t w = ::write(fd, payload.data(), payload.size());
            if (w != static_cast<ssize_t>(payload.size())) {
                ::flock(fd, LOCK_UN);
                ::close(fd);
                ::unlink(path.c_str());
                return false;
            }
            fd_ = fd;
#endif
            folder_ = targetFolder;
            leasePath_ = path;
            return true;
        }
        return false;
    }

    // Public lease admission participating in the cross-process CoordLockGuard protocol.
    bool Acquire(
        const std::filesystem::path &cacheRoot,
        const std::string &targetFolder,
        unsigned timeoutMs = kDefaultCoordLockTimeoutMs)
    {
        Release();
        std::error_code ec;
        std::filesystem::create_directories(cacheRoot, ec);
        if (ec || !detail::IsPlainDirectory(cacheRoot)) return false;
        detail::CoordLockGuard coordLock;
        if (!coordLock.Acquire(cacheRoot, timeoutMs)) return false;
        return AcquireLocked(cacheRoot, targetFolder);
    }

    void Release() noexcept {
#if defined(_WIN32)
        if (handle_ != INVALID_HANDLE_VALUE) {
            CloseHandle(handle_);
            handle_ = INVALID_HANDLE_VALUE;
            if (!leasePath_.empty()) DeleteFileW(leasePath_.c_str());
        }
#else
        if (fd_ >= 0) {
            ::flock(fd_, LOCK_UN);
            ::close(fd_);
            fd_ = -1;
            if (!leasePath_.empty()) ::unlink(leasePath_.c_str());
        }
#endif
        folder_.clear();
        leasePath_.clear();
    }

private:
    void MoveFrom(CacheLease &other) noexcept {
#if defined(_WIN32)
        handle_ = other.handle_;
        other.handle_ = INVALID_HANDLE_VALUE;
#else
        fd_ = other.fd_;
        other.fd_ = -1;
#endif
        folder_ = std::move(other.folder_);
        leasePath_ = std::move(other.leasePath_);
        other.folder_.clear();
        other.leasePath_.clear();
    }

#if defined(_WIN32)
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int fd_ = -1;
#endif
    std::string folder_;
    std::filesystem::path leasePath_;
};

struct LookupStats {
    bool          hit = false;
    std::filesystem::path cacheDir;
    std::string   folderAscii;
    CachedManifest manifest;
    CacheLease    lease;
    size_t        reusedFiles = 0;
    std::uint64_t reusedBytes = 0;
    const char   *missReason = "";
    // P1-04 per-stage microsecond breakdown
    std::uint64_t coordLockUs = 0;
    std::uint64_t outputSetEnumUs = 0;
    std::uint64_t cachedOutputHashUs = 0;
    std::uint64_t externalDepVerifyUs = 0;
    std::uint64_t effectiveVfsVerifyUs = 0;
    size_t        peakScratchBytes = 0;
};

struct PublishStats {
    bool          ok = false;
    std::filesystem::path cacheDir;
    std::string   folderAscii;
    CacheLease    lease;
    size_t        writtenFiles = 0;
    std::uint64_t writtenBytes = 0;
    const char   *errorReason = "";
};

// Compute verified content-based dependency identity across ordered source roots.
// Never trusts mtime alone: every relevant file & archive is hashed by streaming
// SHA-256 in bounded 64 KB chunks (up to 4 parallel workers = <=256 KB scratch).
// Preserves exact root precedence order, instruments root enumeration / source
// content hashing / archive hashing separately, and fails closed on unreadable
// directories, reparse points, or files.
inline SourceFingerprintResult FingerprintSourceRootsVerified(
    const std::vector<std::filesystem::path> &roots,
    SourceScanMode mode = SourceScanMode::ContentFull)
{
    SourceFingerprintResult res{};
    res.hardwareSha256 = detail::IsHardwareSha256Available();
    detail::FastSha256 overall;
    const std::string header = std::string("ROOTS_V2|mode=") +
        (mode == SourceScanMode::ContentFull ? "full" : "runtime") + "\n";
    overall.Update(header);

    auto isArchiveExt = [](const std::string &extLower) {
        return extLower == ".pak" || extLower == ".zip" || extLower == ".zix";
    };

    for (size_t idx = 0; idx < roots.size(); ++idx) {
        const auto &root = roots[idx];
        overall.Update("ROOT#" + std::to_string(idx) + ":" + detail::HexEncode(root.u8string()) + "\n");

        const std::uint64_t tEnum0 = detail::SteadyNowUs();
        std::error_code ec;
        if (!std::filesystem::exists(root, ec)) {
            res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
            if (ec) {
                res.error = "root_stat_failed:" + root.u8string();
                return res;
            }
            overall.Update("(missing)\n");
            continue;
        }
        if (detail::IsReparseOrSymlink(root) || !detail::IsPlainDirectory(root)) {
            res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
            res.error = "root_not_plain_dir:" + root.u8string();
            return res;
        }

        struct Candidate {
            std::string relLower;
            std::filesystem::path fullPath;
            bool isArchive = false;
        };
        std::vector<Candidate> candidates;

#if defined(_WIN32)
        {
            struct DirWork {
                std::wstring absDir;
                std::string  relPrefix; // lowercase, ends with '/' when non-empty
            };
            std::vector<DirWork> stack;
            stack.reserve(64);
            std::wstring rootW = root.wstring();
            while (rootW.size() > 3 && (rootW.back() == L'\\' || rootW.back() == L'/')) rootW.pop_back();
            stack.push_back({ std::move(rootW), {} });

            auto wideToUtf8Fast = [](const wchar_t *ws, std::string &out) {
                out.clear();
                bool ascii = true;
                size_t len = 0;
                for (; ws[len] != L'\0'; ++len) {
                    if (ws[len] >= 0x80) ascii = false;
                }
                if (ascii) {
                    out.resize(len);
                    for (size_t i = 0; i < len; ++i) out[i] = static_cast<char>(ws[i]);
                    return;
                }
                const int need = WideCharToMultiByte(CP_UTF8, 0, ws, static_cast<int>(len), nullptr, 0, nullptr, nullptr);
                if (need > 0) {
                    out.resize(static_cast<size_t>(need));
                    WideCharToMultiByte(CP_UTF8, 0, ws, static_cast<int>(len), &out[0], need, nullptr, nullptr);
                }
            };

            std::string leafUtf8;
            while (!stack.empty()) {
                DirWork cur = std::move(stack.back());
                stack.pop_back();
                const std::wstring pattern = cur.absDir + L"\\*";
                WIN32_FIND_DATAW fd{};
                HANDLE fh = FindFirstFileExW(
                    pattern.c_str(), FindExInfoBasic, &fd,
                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
                if (fh == INVALID_HANDLE_VALUE) {
                    const DWORD err = GetLastError();
                    if (err == ERROR_FILE_NOT_FOUND) continue;
                    res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                    res.error = "root_enumerate_failed:" + root.u8string();
                    return res;
                }
                bool walkOk = true;
                do {
                    if ((fd.cFileName[0] == L'.' && fd.cFileName[1] == L'\0') ||
                        (fd.cFileName[0] == L'.' && fd.cFileName[1] == L'.' && fd.cFileName[2] == L'\0')) {
                        continue;
                    }
                    const std::wstring childW = cur.absDir + L"\\" + fd.cFileName;
                    if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
                        FindClose(fh);
                        res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                        res.error = "source_symlink_rejected:" + std::filesystem::path(childW).u8string();
                        return res;
                    }
                    wideToUtf8Fast(fd.cFileName, leafUtf8);
                    const std::string leafLower = detail::LowerAscii(leafUtf8);
                    if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                        std::string nextPrefix = cur.relPrefix;
                        nextPrefix += leafLower;
                        nextPrefix.push_back('/');
                        stack.push_back({ childW, std::move(nextPrefix) });
                        continue;
                    }
                    const size_t dot = leafLower.rfind('.');
                    const std::string extLower = (dot != std::string::npos && dot > 0)
                        ? leafLower.substr(dot)
                        : std::string();
                    if (!detail::ShouldHashSourceFile(leafLower, extLower, mode)) continue;
                    std::string relStr = cur.relPrefix;
                    relStr += leafLower;
                    candidates.push_back({ std::move(relStr), std::filesystem::path(childW), isArchiveExt(extLower) });
                } while (FindNextFileW(fh, &fd));
                const DWORD lastErr = GetLastError();
                FindClose(fh);
                if (lastErr != ERROR_NO_MORE_FILES) walkOk = false;
                if (!walkOk) {
                    res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                    res.error = "root_walk_error:" + root.u8string();
                    return res;
                }
            }
        }
#else
        std::filesystem::recursive_directory_iterator it(root, std::filesystem::directory_options::none, ec);
        if (ec) {
            res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
            res.error = "root_enumerate_failed:" + root.u8string();
            return res;
        }
        std::filesystem::recursive_directory_iterator end;
        for (; it != end; it.increment(ec)) {
            if (ec) {
                res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                res.error = "root_walk_error:" + root.u8string();
                return res;
            }
            const auto entryPath = it->path();
            if (detail::IsReparseOrSymlink(entryPath)) {
                res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                res.error = "source_symlink_rejected:" + entryPath.u8string();
                return res;
            }
            if (it->is_directory(ec)) {
                if (ec) {
                    res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                    res.error = "dir_stat_error:" + entryPath.u8string();
                    return res;
                }
                continue;
            }
            if (ec || !it->is_regular_file(ec)) {
                if (ec) {
                    res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                    res.error = "file_stat_error:" + entryPath.u8string();
                    return res;
                }
                continue;
            }
            const std::string leafLower = detail::LowerAscii(entryPath.filename().u8string());
            const std::string extLower = detail::LowerAscii(entryPath.extension().u8string());
            if (!detail::ShouldHashSourceFile(leafLower, extLower, mode)) continue;

            const auto rel = std::filesystem::relative(entryPath, root, ec);
            if (ec) {
                res.rootEnumUs += detail::SteadyNowUs() - tEnum0;
                res.error = "relative_path_error:" + entryPath.u8string();
                return res;
            }
            std::string relStr = detail::LowerAscii(rel.generic_u8string());
            candidates.push_back({ std::move(relStr), entryPath, isArchiveExt(extLower) });
        }
#endif

        std::sort(candidates.begin(), candidates.end(), [](const Candidate &a, const Candidate &b) {
            return a.relLower < b.relLower;
        });
        res.rootEnumUs += detail::SteadyNowUs() - tEnum0;

        if (candidates.empty()) continue;

        struct HashedItem {
            std::uint64_t sz = 0;
            std::string sha;
            bool ok = false;
        };
        std::vector<HashedItem> results(candidates.size());

        const unsigned hw = (std::max)(1u, std::thread::hardware_concurrency());
        const size_t workerCount = (candidates.size() >= 16)
            ? (std::min)(static_cast<size_t>(4), static_cast<size_t>(hw))
            : 1u;
        const size_t scratchUsed = workerCount * kStreamHashChunkBytes;
        if (scratchUsed > res.peakScratchBytes) res.peakScratchBytes = scratchUsed;

        if (workerCount == 1) {
            std::vector<unsigned char> scratch(kStreamHashChunkBytes);
            for (size_t i = 0; i < candidates.size(); ++i) {
                const std::uint64_t t0 = detail::SteadyNowUs();
                const auto st = detail::StreamHashFile(candidates[i].fullPath, results[i].sz, results[i].sha, scratch);
                const std::uint64_t dt = detail::SteadyNowUs() - t0;
                if (candidates[i].isArchive) res.archiveHashUs += dt;
                else res.sourceContentHashUs += dt;
                if (st != detail::FileHashStatus::Ok) {
                    res.error = "source_file_unreadable:" + candidates[i].fullPath.u8string();
                    return res;
                }
                results[i].ok = true;
            }
        } else {
            // Hash loose source files and archive files in separate bounded parallel passes
            // so wall-clock timings for source content vs archive hashing are cleanly measured.
            auto runGroup = [&](bool archiveGroup, std::uint64_t &wallUsOut) -> std::string {
                std::vector<size_t> indices;
                for (size_t i = 0; i < candidates.size(); ++i) {
                    if (candidates[i].isArchive == archiveGroup) indices.push_back(i);
                }
                if (indices.empty()) return {};
                const size_t groupWorkers = (std::min)(workerCount, indices.size());
                const std::uint64_t t0 = detail::SteadyNowUs();
                std::atomic<size_t> nextIdx{0};
                std::atomic<bool> aborted{false};
                std::vector<std::string> workerErr(groupWorkers);
                std::vector<std::thread> threads;
                threads.reserve(groupWorkers);
                for (size_t w = 0; w < groupWorkers; ++w) {
                    threads.emplace_back([&, w]() {
                        std::vector<unsigned char> localScratch(kStreamHashChunkBytes);
                        for (;;) {
                            if (aborted.load(std::memory_order_relaxed)) return;
                            const size_t pos = nextIdx.fetch_add(1, std::memory_order_relaxed);
                            if (pos >= indices.size()) return;
                            const size_t ci = indices[pos];
                            const auto st = detail::StreamHashFile(candidates[ci].fullPath, results[ci].sz, results[ci].sha, localScratch);
                            if (st != detail::FileHashStatus::Ok) {
                                workerErr[w] = "source_file_unreadable:" + candidates[ci].fullPath.u8string();
                                aborted.store(true, std::memory_order_relaxed);
                                return;
                            }
                            results[ci].ok = true;
                        }
                    });
                }
                for (auto &t : threads) t.join();
                wallUsOut += detail::SteadyNowUs() - t0;
                for (const auto &e : workerErr) {
                    if (!e.empty()) return e;
                }
                return {};
            };
            std::string err = runGroup(false, res.sourceContentHashUs);
            if (!err.empty()) { res.error = err; return res; }
            err = runGroup(true, res.archiveHashUs);
            if (!err.empty()) { res.error = err; return res; }
        }

        for (size_t i = 0; i < candidates.size(); ++i) {
            overall.Update("F:" + candidates[i].relLower + "|" + std::to_string(results[i].sz) + "|" + results[i].sha + "\n");
            ++res.filesHashed;
            res.bytesHashed += results[i].sz;
            if (candidates[i].isArchive) {
                ++res.archiveFilesHashed;
                res.archiveBytesHashed += results[i].sz;
            }
        }
    }

    res.digest = overall.FinalHex();
    if (res.digest.size() != 64) {
        res.error = "source_digest_final_failed";
        return res;
    }
    res.ok = true;
    return res;
}

// Convenience wrapper returning empty string on fail-closed error.
inline std::string FingerprintSourceRoots(
    const std::vector<std::filesystem::path> &roots,
    SourceScanMode mode = SourceScanMode::ContentFull)
{
    const auto r = FingerprintSourceRootsVerified(roots, mode);
    return r.ok ? r.digest : std::string();
}

// Sweep abandoned stage-* / evict-* directories, incomplete/corrupt cache-*
// directories, superseded unleased generations for the same depKey, and LRU
// overflow entries.
//
// Two-phase coherent cross-process eviction protocol (P0-01):
//   Phase 1 (under CoordLockGuard):
//     - Fail-closed scan of leases/ (any error aborts sweep; nothing deleted).
//     - Fail-closed scan of cacheRoot top-level entries.
//     - Select unleased victims strictly excluding keepFolder & activeLeases.
//     - Atomically quarantine each victim by renaming it to evict-<...> under
//       an active sweeper lease BEFORE releasing CoordLockGuard. Once renamed,
//       eviction is irreversible and no reader can ever discover or lease it.
//   Phase 2 (OUTSIDE CoordLockGuard):
//     - Recursively delete quarantined evict-* directories while holding their
//       sweeper leases, so slow disk deletion never blocks readers/publishers.
inline SweepResult SweepAndPruneDetailed(
    const std::filesystem::path &cacheRoot,
    const std::string &keepFolder = {},
    unsigned lockTimeoutMs = kDefaultCoordLockTimeoutMs)
{
    SweepResult result{};
    if (!detail::IsPlainDirectory(cacheRoot)) return result;

    struct QuarantinedDir {
        std::filesystem::path path;
        CacheLease lease;
    };
    std::vector<QuarantinedDir> quarantined;

    {
        detail::CoordLockGuard coordLock;
        if (!coordLock.Acquire(cacheRoot, lockTimeoutMs)) {
            result.abortedFailClosed = true;
            result.lockTimedOut = true;
            result.errorReason = "coord_lock_timeout";
            return result;
        }

        std::set<std::string> activeLeases;
        const char *leaseErr = nullptr;
        if (!detail::ScanActiveLeasesAndCleanStaleChecked(cacheRoot, activeLeases, &result.staleLeasesCleaned, &leaseErr)) {
            result.abortedFailClosed = true;
            result.errorReason = (leaseErr && leaseErr[0]) ? leaseErr : "lease_scan_failed";
            return result;
        }

#ifdef VRV_PROJCACHE_TEST_HOOKS
        if (GetTestHooks().afterSweepLeaseScan) GetTestHooks().afterSweepLeaseScan();
#endif

        const auto isProtected = [&](const std::string &folderName) -> bool {
            return (!keepFolder.empty() && folderName == keepFolder) || activeLeases.count(folderName) != 0;
        };

        std::vector<detail::TopLevelEntry> entries;
        if (!detail::EnumerateTopLevelChecked(cacheRoot, entries)) {
            result.abortedFailClosed = true;
            result.errorReason = "cache_root_enumerate_failed";
            return result;
        }

        auto quarantineDir = [&](const std::filesystem::path &dirPath, const std::string &folderName) {
            if (!detail::IsPlainDirectory(dirPath)) return;
#ifdef VRV_PROJCACHE_TEST_HOOKS
            if (GetTestHooks().beforeSweepQuarantine) GetTestHooks().beforeSweepQuarantine();
#endif
            const std::string evictName = "evict-" + std::to_string(detail::CurrentPid()) + "-" +
                std::to_string(detail::CurrentTickMs()) + "-" + std::to_string(detail::NextProcessSeq());
            CacheLease evictLease;
            if (!evictLease.AcquireLocked(cacheRoot, evictName)) return;
            const auto evictPath = cacheRoot / std::filesystem::u8path(evictName);
            if (!detail::RenameDirectoryNoReplace(dirPath, evictPath)) {
                // Fail-safe: e.g. external open handle on Windows -> leave victim intact.
                evictLease.Release();
                return;
            }
            std::error_code rmEc;
            std::filesystem::remove(detail::LruMarkerPath(cacheRoot, folderName), rmEc);
            quarantined.push_back({ evictPath, std::move(evictLease) });
        };

        struct ValidEntry {
            std::filesystem::path path;
            std::string folderName;
            std::string keyHex;
            std::uint64_t genNum = 0;
            std::filesystem::file_time_type lruTime{};
        };
        std::vector<ValidEntry> valid;

        for (const auto &ent : entries) {
            if (ent.isReparse || !ent.isDir) continue;
            const std::string &name = ent.name;
            if (name == "leases") continue;

            if (name.compare(0, 6, "evict-") == 0) {
                // Leftover quarantined directory from a crashed previous sweeper.
                if (!isProtected(name)) {
                    CacheLease evictLease;
                    if (evictLease.AcquireLocked(cacheRoot, name)) {
                        quarantined.push_back({ ent.path, std::move(evictLease) });
                    }
                }
                continue;
            }
            if (name.compare(0, 6, "stage-") == 0) {
                if (!isProtected(name)) {
                    quarantineDir(ent.path, name);
                }
                continue;
            }
            if (name.compare(0, 6, "cache-") == 0) {
                std::string keyHex;
                std::uint64_t genNum = 0;
                const bool validName = detail::ParseCacheGenFolder(name, keyHex, genNum);
                const auto complete = ent.path / L"COMPLETE";
                const auto manifest = ent.path / L"manifest.bin";
                if (!validName || !detail::IsPlainRegularFile(complete) || !detail::IsPlainRegularFile(manifest)) {
                    if (!isProtected(name)) {
                        quarantineDir(ent.path, name);
                    }
                    continue;
                }
                std::error_code tEc;
                const auto lruPath = detail::LruMarkerPath(cacheRoot, name);
                std::filesystem::file_time_type t{};
                if (detail::IsPlainRegularFile(lruPath)) {
                    t = std::filesystem::last_write_time(lruPath, tEc);
                }
                if (tEc || t == std::filesystem::file_time_type{}) {
                    tEc.clear();
                    t = std::filesystem::last_write_time(complete, tEc);
                }
                valid.push_back({ ent.path, name, keyHex, genNum, t });
            }
            // Any other folder name is unrelated to VRV cache ownership and left untouched.
        }

        // 1. Quarantine superseded unleased generations of the same depKey (keep newest gen per key).
        std::map<std::string, std::uint64_t> newestGenByKey;
        for (const auto &v : valid) {
            auto it = newestGenByKey.find(v.keyHex);
            if (it == newestGenByKey.end() || v.genNum > it->second) {
                newestGenByKey[v.keyHex] = v.genNum;
            }
        }
        std::vector<ValidEntry> survivors;
        for (const auto &v : valid) {
            if (v.genNum < newestGenByKey[v.keyHex] && !isProtected(v.folderName)) {
                quarantineDir(v.path, v.folderName);
            } else {
                survivors.push_back(v);
            }
        }

        // 2. Enforce LRU cap kMaxCacheEntries while NEVER evicting protected/leased entries.
        if (survivors.size() > kMaxCacheEntries) {
            std::sort(survivors.begin(), survivors.end(), [](const ValidEntry &a, const ValidEntry &b) {
                if (a.lruTime != b.lruTime) return a.lruTime > b.lruTime;
                return a.genNum > b.genNum;
            });
            size_t kept = 0;
            for (const auto &v : survivors) {
                if (isProtected(v.folderName)) {
                    ++kept;
                }
            }
            for (const auto &v : survivors) {
                if (isProtected(v.folderName)) continue;
                if (kept < kMaxCacheEntries) {
                    ++kept;
                } else {
                    quarantineDir(v.path, v.folderName);
                }
            }
        }
        // CoordLockGuard releases here BEFORE slow recursive remove_all!
    }

#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (!quarantined.empty() && GetTestHooks().afterSweepQuarantineBeforeDelete) {
        GetTestHooks().afterSweepQuarantineBeforeDelete();
    }
#endif

    for (auto &q : quarantined) {
        std::error_code rmEc;
        std::filesystem::remove_all(q.path, rmEc);
        if (!rmEc || !std::filesystem::exists(q.path, rmEc)) {
            ++result.removed;
        }
        q.lease.Release();
    }
    return result;
}

inline size_t SweepAndPrune(
    const std::filesystem::path &cacheRoot,
    const std::string &keepFolder = {},
    size_t *staleLeasesCleaned = nullptr)
{
    const auto res = SweepAndPruneDetailed(cacheRoot, keepFolder);
    if (staleLeasesCleaned) *staleLeasesCleaned = res.staleLeasesCleaned;
    return res.removed;
}

inline LookupStats TryLoad(
    const std::filesystem::path &runtimeRoot,
    const std::string &depKey,
    const VfsVerifier &vfsVerifier = {})
{
    LookupStats out{};
    if (!detail::SafeDepKey(depKey)) {
        out.missReason = "invalid_dep_key";
        return out;
    }
    const std::filesystem::path cacheRoot = runtimeRoot / kCacheFolderName;
    std::error_code ec;
    if (!std::filesystem::exists(cacheRoot, ec)) {
        out.missReason = ec ? "cache_root_inaccessible" : "cache_root_absent";
        return out;
    }
    if (!detail::IsPlainDirectory(cacheRoot)) {
        out.missReason = "cache_root_invalid";
        return out;
    }

    const std::string keyHex = detail::KeyHex(depKey);
    struct CandidateGen {
        std::filesystem::path path;
        std::string folderName;
        std::uint64_t genNum = 0;
        bool isReparse = false;
        bool isDir = false;
    };

    std::vector<unsigned char> scratch(kStreamHashChunkBytes);
    std::set<std::string> triedFolders;
    const char *newestMissReason = "key_miss";
    bool recordedNewestMiss = false;
    constexpr int kMaxAttempts = 16;

    for (int attempt = 0; attempt < kMaxAttempts; ++attempt) {
#ifdef VRV_PROJCACHE_TEST_HOOKS
        if (GetTestHooks().beforeReaderCoordLock) GetTestHooks().beforeReaderCoordLock();
#endif
        CandidateGen cand{};
        CacheLease lease;
        bool foundCandidate = false;
        const char *admitErr = nullptr;

        {
            const std::uint64_t tLock0 = detail::SteadyNowUs();
            detail::CoordLockGuard coordLock;
            if (!coordLock.Acquire(cacheRoot)) {
                out.coordLockUs += detail::SteadyNowUs() - tLock0;
                out.missReason = "coord_lock_timeout";
                return out;
            }
            std::vector<detail::TopLevelEntry> entries;
            if (!detail::EnumerateTopLevelChecked(cacheRoot, entries)) {
                out.coordLockUs += detail::SteadyNowUs() - tLock0;
                out.missReason = "cache_root_enumerate_failed";
                return out;
            }
            std::vector<CandidateGen> candidates;
            for (const auto &ent : entries) {
                std::string foundKey;
                std::uint64_t genNum = 0;
                if (detail::ParseCacheGenFolder(ent.name, foundKey, genNum) &&
                    foundKey == keyHex &&
                    triedFolders.count(ent.name) == 0) {
                    candidates.push_back({ ent.path, ent.name, genNum, ent.isReparse, ent.isDir });
                }
            }
            if (candidates.empty()) {
                out.coordLockUs += detail::SteadyNowUs() - tLock0;
                break;
            }
            std::sort(candidates.begin(), candidates.end(), [](const CandidateGen &a, const CandidateGen &b) {
                return a.genNum > b.genNum;
            });
            cand = std::move(candidates.front());
            foundCandidate = true;

            if (cand.isReparse || !cand.isDir || detail::IsReparseOrSymlink(cand.path) || !detail::IsPlainDirectory(cand.path)) {
                admitErr = "unexpected_cache_symlink";
                triedFolders.insert(cand.folderName);
            } else if (!lease.AcquireLocked(cacheRoot, cand.folderName)) {
                admitErr = "lease_acquire_failed";
                triedFolders.insert(cand.folderName);
            } else if (!detail::IsPlainDirectory(cand.path)) {
                // External deletion raced between enumeration and lease acquisition: retry cleanly.
                lease.Release();
                admitErr = "generation_disappeared";
            }
            out.coordLockUs += detail::SteadyNowUs() - tLock0;
            // CoordLockGuard releases here BEFORE expensive manifest/SHA-256 verification!
        }

        if (!foundCandidate) break;
        if (admitErr) {
            if (!recordedNewestMiss && std::strcmp(admitErr, "generation_disappeared") != 0) {
                newestMissReason = admitErr;
                recordedNewestMiss = true;
            }
            continue;
        }

#ifdef VRV_PROJCACHE_TEST_HOOKS
        if (GetTestHooks().afterReaderLeaseBeforeHash) GetTestHooks().afterReaderLeaseBeforeHash();
#endif

        const char *failReason = nullptr;
        auto fail = [&](const char *reason) {
            if (!recordedNewestMiss) {
                newestMissReason = reason;
                recordedNewestMiss = true;
            }
            failReason = reason;
            triedFolders.insert(cand.folderName);
            lease.Release();
        };

        // Verify COMPLETE commit marker
        const auto completePath = cand.path / L"COMPLETE";
        if (detail::IsReparseOrSymlink(completePath)) {
            fail("unexpected_cache_symlink");
            continue;
        }
        std::string completeText;
        if (!detail::ReadAllFile(completePath, completeText)) {
            fail("incomplete_entry");
            continue;
        }
        while (!completeText.empty() && (completeText.back() == '\n' || completeText.back() == '\r')) completeText.pop_back();
        if (completeText != (keyHex + "|" + cand.folderName)) {
            fail("incomplete_entry");
            continue;
        }

        // Verify & parse manifest.bin
        const auto manifestPath = cand.path / L"manifest.bin";
        if (detail::IsReparseOrSymlink(manifestPath)) {
            fail("unexpected_cache_symlink");
            continue;
        }
        std::string rawManifest;
        if (!detail::ReadAllFile(manifestPath, rawManifest)) {
            fail("manifest_unreadable");
            continue;
        }
        CachedManifest manifest{};
        const char *parseErr = nullptr;
        if (!detail::ParseManifest(rawManifest, manifest, parseErr)) {
            fail(parseErr ? parseErr : "manifest_corrupt");
            continue;
        }
        if (manifest.depKey != depKey) {
            fail("key_collision_mismatch");
            continue;
        }
        if (manifest.generationFolder != cand.folderName) {
            fail("generation_mismatch");
            continue;
        }

        // Build lookup map of manifested files (folded lowercase -> index)
        std::map<std::string, size_t> expectedByLower;
        for (size_t i = 0; i < manifest.files.size(); ++i) {
            expectedByLower[detail::LowerAscii(manifest.files[i].name)] = i;
        }

        // Exact directory enumeration (P0-02): whitelist ONLY manifest.bin + COMPLETE + manifest.files.
        const std::uint64_t tEnum0 = detail::SteadyNowUs();
        std::set<std::string> seenDiskLower;
        std::vector<bool> foundManifestFile(manifest.files.size(), false);
        auto inspectEntry = [&](const std::string &leaf, bool isReparse, bool isDir, bool isReg) -> bool {
            if (isReparse) { fail("unexpected_cache_symlink"); return false; }
            if (isDir)     { fail("unexpected_cache_subdir"); return false; }
            if (!isReg)    { fail("unmanifested_cache_file"); return false; }
            const std::string leafLow = detail::LowerAscii(leaf);
            if (!seenDiskLower.insert(leafLow).second) { fail("case_collision_cache_dir"); return false; }
            if (detail::IsWhitelistedMetadataLeaf(leaf)) return true;
            if (!detail::SafeLeafName(leaf)) { fail("unmanifested_cache_file"); return false; }
            const auto itExp = expectedByLower.find(leafLow);
            if (itExp == expectedByLower.end()) { fail("unmanifested_cache_file"); return false; }
            foundManifestFile[itExp->second] = true;
            return true;
        };
#if defined(_WIN32)
        {
            const std::wstring pattern = cand.path.wstring() + L"\\*";
            WIN32_FIND_DATAW fd{};
            HANDLE fh = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
            if (fh == INVALID_HANDLE_VALUE) {
                fail("cache_dir_enumerate_failed");
                continue;
            }
            bool enumErr = false;
            do {
                if ((fd.cFileName[0] == L'.' && fd.cFileName[1] == L'\0') ||
                    (fd.cFileName[0] == L'.' && fd.cFileName[1] == L'.' && fd.cFileName[2] == L'\0')) {
                    continue;
                }
                const bool isReparse = (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
                const bool isDir     = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                const bool isReg     = !isDir && !isReparse;
                std::string leaf;
                const int need = WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, nullptr, 0, nullptr, nullptr);
                if (need > 1) {
                    leaf.resize(static_cast<size_t>(need - 1));
                    WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, &leaf[0], need - 1, nullptr, nullptr);
                }
                if (!inspectEntry(leaf, isReparse, isDir, isReg)) break;
            } while (FindNextFileW(fh, &fd));
            const DWORD lastErr = GetLastError();
            FindClose(fh);
            if (!failReason && lastErr != ERROR_NO_MORE_FILES) enumErr = true;
            if (failReason) continue;
            if (enumErr) { fail("cache_dir_enumerate_failed"); continue; }
        }
#else
        std::error_code dirEc;
        for (std::filesystem::directory_iterator dit(cand.path, dirEc), dend; !dirEc && dit != dend; dit.increment(dirEc)) {
            const auto ep = dit->path();
            const bool isReparse = detail::IsReparseOrSymlink(ep);
            const bool isDir     = !isReparse && detail::IsPlainDirectory(ep);
            const bool isReg     = !isReparse && !isDir && detail::IsPlainRegularFile(ep);
            if (!inspectEntry(ep.filename().u8string(), isReparse, isDir, isReg)) break;
        }
        if (failReason) continue;
        if (dirEc) {
            fail("cache_dir_enumerate_failed");
            continue;
        }
#endif
        bool anyMissing = false;
        for (bool seen : foundManifestFile) {
            if (!seen) { anyMissing = true; break; }
        }
        out.outputSetEnumUs += detail::SteadyNowUs() - tEnum0;
        if (anyMissing) {
            fail("missing_cached_file");
            continue;
        }

        // Verify exact size & streaming SHA-256 content digest of every cached output file (P0-01).
        // Uses up to 4 bounded-buffer (64 KB/worker = <=256 KB) worker threads on large
        // projections to amortize NTFS open/read latency without relaxing integrity.
        const std::uint64_t tOutHash0 = detail::SteadyNowUs();
        std::uint64_t totalBytes = 0;
        const size_t fileCount = manifest.files.size();
        const unsigned hw = (std::max)(1u, std::thread::hardware_concurrency());
        const size_t workerCount = (fileCount >= 64) ? (std::min)(static_cast<size_t>(4), static_cast<size_t>(hw)) : 1u;
        out.peakScratchBytes = (std::max)(out.peakScratchBytes, workerCount * kStreamHashChunkBytes);
        if (workerCount == 1) {
            for (const auto &item : manifest.files) {
                const auto fp = cand.path / std::filesystem::u8path(item.name);
                std::uint64_t actualSize = 0;
                std::string actualSha;
                const auto st = detail::StreamHashFile(fp, actualSize, actualSha, scratch);
                if (st == detail::FileHashStatus::NotFound) { fail("missing_cached_file"); break; }
                if (st == detail::FileHashStatus::IsSymlink) { fail("symlink_cached_file"); break; }
                if (st != detail::FileHashStatus::Ok) { fail("unreadable_cached_file"); break; }
                if (actualSize != item.size) { fail("size_mismatch_cached_file"); break; }
                if (actualSha != item.sha256) { fail("digest_mismatch_cached_file"); break; }
                totalBytes += actualSize;
            }
        } else {
            std::atomic<bool> aborted{false};
            std::vector<const char *> workerErr(workerCount, nullptr);
            std::vector<std::uint64_t> workerBytes(workerCount, 0);
            std::vector<std::thread> threads;
            threads.reserve(workerCount);
            for (size_t w = 0; w < workerCount; ++w) {
                const size_t beginIdx = (fileCount * w) / workerCount;
                const size_t endIdx   = (fileCount * (w + 1)) / workerCount;
                threads.emplace_back([&, w, beginIdx, endIdx]() {
                    std::vector<unsigned char> localScratch(kStreamHashChunkBytes);
                    std::uint64_t localBytes = 0;
                    for (size_t i = beginIdx; i < endIdx; ++i) {
                        if (aborted.load(std::memory_order_relaxed)) return;
                        const auto &item = manifest.files[i];
                        const auto fp = cand.path / std::filesystem::u8path(item.name);
                        std::uint64_t actualSize = 0;
                        std::string actualSha;
                        const auto st = detail::StreamHashFile(fp, actualSize, actualSha, localScratch);
                        const char *err = nullptr;
                        if (st == detail::FileHashStatus::NotFound)       err = "missing_cached_file";
                        else if (st == detail::FileHashStatus::IsSymlink) err = "symlink_cached_file";
                        else if (st != detail::FileHashStatus::Ok)        err = "unreadable_cached_file";
                        else if (actualSize != item.size)                 err = "size_mismatch_cached_file";
                        else if (actualSha != item.sha256)                err = "digest_mismatch_cached_file";
                        if (err) {
                            workerErr[w] = err;
                            aborted.store(true, std::memory_order_relaxed);
                            return;
                        }
                        localBytes += actualSize;
                    }
                    workerBytes[w] = localBytes;
                });
            }
            for (auto &t : threads) t.join();
            for (size_t w = 0; w < workerCount; ++w) {
                if (workerErr[w]) { fail(workerErr[w]); break; }
                totalBytes += workerBytes[w];
            }
        }
        out.cachedOutputHashUs += detail::SteadyNowUs() - tOutHash0;
        if (failReason) continue;

        // Verify external file dependencies (P0-03, P1-03, P1-04: LodCache, BZ2 paks, loose files, stock wav).
        // Uses up to 4 bounded-buffer workers when >= 2 external deps are present.
        const std::uint64_t tExt0 = detail::SteadyNowUs();
        const size_t extCount = manifest.extDeps.size();
        const size_t extWorkers = (extCount >= 2) ? (std::min)(static_cast<size_t>(4), (std::min)(static_cast<size_t>(hw), extCount)) : 1u;
        if (extCount > 0) out.peakScratchBytes = (std::max)(out.peakScratchBytes, extWorkers * kStreamHashChunkBytes);
        auto checkOneExt = [](const ExtDep &ed, std::vector<unsigned char> &buf) -> const char * {
            const auto ep = std::filesystem::u8path(ed.pathUtf8);
            std::uint64_t sz = 0;
            std::string sha;
            const auto st = detail::StreamHashFile(ep, sz, sha, buf);
            if (!ed.exists) {
                if (st == detail::FileHashStatus::NotFound) return nullptr;
                if (st == detail::FileHashStatus::Ok || st == detail::FileHashStatus::IsSymlink || st == detail::FileHashStatus::NotRegular) {
                    return "ext_dependency_changed";
                }
                return "ext_dependency_unreadable";
            }
            if (st == detail::FileHashStatus::NotFound) return "ext_dependency_changed";
            if (st != detail::FileHashStatus::Ok) return "ext_dependency_unreadable";
            if (sz != ed.size || sha != ed.sha256) return "ext_dependency_changed";
            return nullptr;
        };
        if (extWorkers == 1) {
            for (const auto &ed : manifest.extDeps) {
                if (const char *err = checkOneExt(ed, scratch)) { fail(err); break; }
            }
        } else {
            std::atomic<size_t> nextExt{0};
            std::atomic<bool> aborted{false};
            std::vector<const char *> workerErr(extWorkers, nullptr);
            std::vector<std::thread> threads;
            threads.reserve(extWorkers);
            for (size_t w = 0; w < extWorkers; ++w) {
                threads.emplace_back([&, w]() {
                    std::vector<unsigned char> localScratch(kStreamHashChunkBytes);
                    for (;;) {
                        if (aborted.load(std::memory_order_relaxed)) return;
                        const size_t i = nextExt.fetch_add(1, std::memory_order_relaxed);
                        if (i >= extCount) return;
                        if (const char *err = checkOneExt(manifest.extDeps[i], localScratch)) {
                            workerErr[w] = err;
                            aborted.store(true, std::memory_order_relaxed);
                            return;
                        }
                    }
                });
            }
            for (auto &t : threads) t.join();
            for (size_t w = 0; w < extWorkers; ++w) {
                if (workerErr[w]) { fail(workerErr[w]); break; }
            }
        }
        out.externalDepVerifyUs += detail::SteadyNowUs() - tExt0;
        if (failReason) continue;

        // Verify effective VFS resource dependencies (P0-03)
        const std::uint64_t tVfs0 = detail::SteadyNowUs();
        if (!manifest.vfsDeps.empty()) {
            if (!vfsVerifier) {
                out.effectiveVfsVerifyUs += detail::SteadyNowUs() - tVfs0;
                fail("vfs_dependency_unreadable");
                continue;
            }
            for (const auto &vd : manifest.vfsDeps) {
                const VfsProbeResult probe = vfsVerifier(vd.name);
                if (!probe.readable) {
                    fail("vfs_dependency_unreadable");
                    break;
                }
                if (probe.exists != vd.exists) {
                    fail("vfs_dependency_changed");
                    break;
                }
                if (vd.exists && (probe.size != vd.size || probe.sha256 != vd.sha256)) {
                    fail("vfs_dependency_changed");
                    break;
                }
            }
            out.effectiveVfsVerifyUs += detail::SteadyNowUs() - tVfs0;
            if (failReason) continue;
        }

        // Update external LRU marker without mutating any file inside immutable cacheDir!
        detail::TouchLruMarker(cacheRoot, cand.folderName);

        out.hit         = true;
        out.cacheDir    = cand.path;
        out.folderAscii = cand.folderName;
        out.manifest    = std::move(manifest);
        out.lease       = std::move(lease);
        out.reusedFiles = out.manifest.files.size();
        out.reusedBytes = totalBytes;
        out.missReason  = "";
        return out;
    }

    out.missReason = newestMissReason;
    return out;
}

inline PublishStats Publish(
    const std::filesystem::path &runtimeRoot,
    const std::string &depKey,
    const std::map<std::string, std::string> &files,
    const std::vector<std::string> &radioPurgeNames,
    const std::vector<std::string> &impactNames,
    const std::vector<CachedBlast> &blasts,
    bool lodStore,
    const std::vector<VfsDep> &vfsDeps = {},
    const std::vector<ExtDep> &extDeps = {})
{
    PublishStats out{};
    if (!detail::SafeDepKey(depKey)) {
        out.errorReason = "invalid_dep_key";
        return out;
    }
    if (files.empty()) {
        out.errorReason = "empty_projection";
        return out;
    }

    // Validate all output names upfront, including case-insensitive collisions on Windows.
    std::set<std::string> seenLower;
    for (const auto &kv : files) {
        if (!detail::SafeLeafName(kv.first)) {
            out.errorReason = "unsafe_filename_publish";
            return out;
        }
        if (!seenLower.insert(detail::LowerAscii(kv.first)).second) {
            out.errorReason = "case_collision_publish";
            return out;
        }
    }

    std::error_code ec;
    const std::filesystem::path cacheRoot = runtimeRoot / kCacheFolderName;
    std::filesystem::create_directories(cacheRoot, ec);
    if (ec || !detail::IsPlainDirectory(cacheRoot)) {
        out.errorReason = "cache_root_create_failed";
        return out;
    }

    const std::string keyHex = detail::KeyHex(depKey);
    const std::string stageTag = "stage-" + std::to_string(detail::CurrentPid()) + "-" +
        std::to_string(detail::CurrentTickMs()) + "-" + std::to_string(detail::NextProcessSeq());
    const std::filesystem::path stageDir = cacheRoot / std::filesystem::u8path(stageTag);

    // Phase 1 (under CoordLockGuard): atomically admit stageLease + create stageDir
    // so SweepAndPrune can NEVER observe stageDir without seeing its active lease.
    CacheLease stageLease;
    {
        detail::CoordLockGuard stageLock;
        if (!stageLock.Acquire(cacheRoot)) {
            out.errorReason = "coord_lock_timeout";
            return out;
        }
        if (!stageLease.AcquireLocked(cacheRoot, stageTag)) {
            out.errorReason = "stage_lease_failed";
            return out;
        }
        std::filesystem::create_directory(stageDir, ec);
        if (ec) {
            stageLease.Release();
            out.errorReason = "stage_create_failed";
            return out;
        }
    }

#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (GetTestHooks().afterStageLeaseBeforeWrite) GetTestHooks().afterStageLeaseBeforeWrite();
#endif

    auto abortStage = [&](const char *reason) {
        std::error_code rmEc;
        std::filesystem::remove_all(stageDir, rmEc);
        stageLease.Release();
        out.errorReason = reason;
    };

    // Phase 2 (OUTSIDE CoordLockGuard): write output files and compute SHA-256 digests.
    CachedManifest manifest{};
    manifest.depKey          = depKey;
    manifest.lodStore        = lodStore;
    manifest.radioPurgeNames = radioPurgeNames;
    manifest.impactNames     = impactNames;
    manifest.blasts          = blasts;
    manifest.vfsDeps         = vfsDeps;
    manifest.extDeps         = extDeps;
    manifest.files.reserve(files.size());

    std::uint64_t totalBytes = 0;
    for (const auto &kv : files) {
        if (!detail::WriteAllFile(stageDir / std::filesystem::u8path(kv.first), kv.second)) {
            abortStage("stage_file_write_failed");
            return out;
        }
        manifest.files.push_back({
            kv.first,
            static_cast<std::uint64_t>(kv.second.size()),
            detail::Sha256Bytes(kv.second)
        });
        totalBytes += static_cast<std::uint64_t>(kv.second.size());
    }

#ifdef VRV_PROJCACHE_TEST_HOOKS
    if (GetTestHooks().beforePublishCommitLock) GetTestHooks().beforePublishCommitLock();
#endif

    // Phase 3 (under CoordLockGuard): allocate guaranteed-unique immutable
    // generation folder, acquire finalLease BEFORE visibility, and rename atomically.
    std::string finalFolder;
    std::filesystem::path finalDir;
    CacheLease finalLease;
    {
        detail::CoordLockGuard pubLock;
        if (!pubLock.Acquire(cacheRoot)) {
            abortStage("publish_lock_timeout");
            return out;
        }

        std::vector<detail::TopLevelEntry> entries;
        if (!detail::EnumerateTopLevelChecked(cacheRoot, entries)) {
            pubLock.Release();
            abortStage("cache_root_enumerate_failed");
            return out;
        }

        std::uint64_t maxExistingGen = 0;
        for (const auto &ent : entries) {
            std::string foundKey;
            std::uint64_t genNum = 0;
            if (detail::ParseCacheGenFolder(ent.name, foundKey, genNum) && foundKey == keyHex) {
                if (genNum > maxExistingGen) maxExistingGen = genNum;
            }
        }

        std::uint64_t nextGen = (std::max)(maxExistingGen + 1, (detail::CurrentTickMs() << 16) | (detail::NextProcessSeq() & 0xFFFFu));
        finalFolder = detail::FormatGenFolder(keyHex, nextGen);
        finalDir = cacheRoot / std::filesystem::u8path(finalFolder);
        ec.clear();
        while (std::filesystem::exists(finalDir, ec)) {
            ++nextGen;
            finalFolder = detail::FormatGenFolder(keyHex, nextGen);
            finalDir = cacheRoot / std::filesystem::u8path(finalFolder);
            ec.clear();
        }

        manifest.generationFolder = finalFolder;
        const std::string manifestBytes = detail::SerializeManifest(manifest);
        if (!detail::WriteAllFile(stageDir / L"manifest.bin", manifestBytes) ||
            !detail::WriteAllFile(stageDir / L"COMPLETE", keyHex + "|" + finalFolder + "\n")) {
            pubLock.Release();
            abortStage("stage_manifest_write_failed");
            return out;
        }

        if (!finalLease.AcquireLocked(cacheRoot, finalFolder)) {
            pubLock.Release();
            abortStage("final_lease_failed");
            return out;
        }

        if (!detail::RenameDirectoryNoReplace(stageDir, finalDir)) {
            finalLease.Release();
            pubLock.Release();
            abortStage("atomic_rename_failed");
            return out;
        }

        detail::TouchLruMarker(cacheRoot, finalFolder);
        stageLease.Release();
        // CoordLockGuard releases here BEFORE SweepAndPrune (no recursive acquisition).
    }

    SweepAndPrune(cacheRoot, finalFolder);

    out.ok           = true;
    out.cacheDir     = finalDir;
    out.folderAscii  = finalFolder;
    out.lease        = std::move(finalLease);
    out.writtenFiles = files.size();
    out.writtenBytes = totalBytes;
    out.errorReason  = "";
    return out;
}

} } // namespace vrv::projcache
