#include "PresentationDiskCache.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>

using namespace vrv::prescache;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL PresentationPipeline: %s\n", why);
        std::exit(1);
    }
}

int main() {
    namespace fs = std::filesystem;
    const auto tempRoot = fs::temp_directory_path() / "vrv_pres_cache_test";
    std::error_code ec;
    fs::remove_all(tempRoot, ec);
    fs::create_directories(tempRoot, ec);

    DiskBundleCache cache;
    cache.rootDir = tempRoot;
    cache.maxSlots = 16;

    // 1. Cold miss -> Store -> Warm hit with byte-for-byte parity
    std::map<std::string, std::string> payload;
    payload["atlas0.dds"] = std::string("DDS ") + std::string(4096, 'A');
    payload["atlas1.dds"] = std::string("DDS ") + std::string(2048, 'B');
    payload["hud.cfg"]    = "CreateControl(\"VrvTest\", \"STATIC\") {}";

    const std::string keyA = "dd-v1|1|100,255,0,0|scale=2.0|1920x1080";
    std::map<std::string, std::string> loaded;
    Check(!cache.Load("damagedir-v1", keyA, loaded) && cache.stats.coldMisses == 1,
          "cold cache reports clean miss");
    Check(cache.Store("damagedir-v1", keyA, payload) && cache.stats.stores == 1,
          "atomic bundle store succeeds");
    Check(cache.Load("damagedir-v1", keyA, loaded) && cache.stats.warmHits == 1,
          "warm cache loads dependency-matched bundle");
    Check(loaded == payload,
          "warm bundle matches cold generated files byte-for-byte");

    // 2. Dependency change invalidates cleanly (different key -> cold miss, never stale hit!)
    const std::string keyB = "dd-v1|1|100,0,255,0|scale=2.0|1920x1080";
    Check(!cache.Load("damagedir-v1", keyB, loaded),
          "changed dependency key misses cache cleanly");
    Check(loaded.empty(), "missed load clears output map");

    // 3. Corruption rejection (single bit flip in stored file -> rejected, not blindly served!)
    const auto slotFile = cache.SlotPath("damagedir-v1", keyA);
    {
        std::fstream f(slotFile, std::ios::in | std::ios::out | std::ios::binary);
        Check(static_cast<bool>(f), "stored bundle file exists on disk");
        f.seekp(20);
        char b = 0;
        f.read(&b, 1);
        b ^= 0x5A;
        f.seekp(20);
        f.write(&b, 1);
    }
    const auto prevReject = cache.stats.corruptReject;
    Check(!cache.Load("damagedir-v1", keyA, loaded) && cache.stats.corruptReject == prevReject + 1,
          "corrupted bundle checksum rejected cleanly");

    // 4. Truncated file rejected cleanly
    {
        std::ofstream f(slotFile, std::ios::binary | std::ios::trunc);
        f.write("VRPC", 4);
    }
    Check(!cache.Load("damagedir-v1", keyA, loaded) && cache.stats.corruptReject == prevReject + 2,
          "truncated bundle rejected cleanly");

    // 5. Re-storing overwrites corrupted slot atomically and restores warm hit
    Check(cache.Store("damagedir-v1", keyA, payload), "re-store overwrites corrupted slot cleanly");
    Check(cache.Load("damagedir-v1", keyA, loaded) && loaded == payload,
          "warm hit succeeds again after atomic overwrite");

    // 6. Bounded slot cap: 100 distinct keys write into at most maxSlots (16) files on disk!
    for (int i = 0; i < 100; ++i) {
        std::map<std::string, std::string> p;
        p["frame.dds"] = "DDS " + std::to_string(i);
        Check(cache.Store("hitmarker-v1", "hm-key-" + std::to_string(i), p),
              "bounded slot store succeeds");
    }
    int diskFiles = 0;
    for (const auto &entry : fs::directory_iterator(tempRoot / "hitmarker-v1")) {
        if (entry.is_regular_file()) ++diskFiles;
    }
    Check(diskFiles <= 16, "disk cache strictly enforces bounded slot count (<= 16 files)");

    // 7. Bounded recovery pacer: first mount always allowed; secondary mounts spaced >= 250 ms
    RecoveryPacer pacer;
    pacer.Reset();
    Check(pacer.TryAcquire(1000000ull, /*firstMount=*/true), "first mount always bypasses recovery pacer");
    Check(pacer.TryAcquire(1000000ull, /*firstMount=*/false), "first secondary mount acquires pacer");
    Check(!pacer.TryAcquire(1100000ull, /*firstMount=*/false), "second family mount 100 ms later deferred to prevent recovery spike");
    Check(pacer.TryAcquire(1260000ull, /*firstMount=*/false), "next family mount allowed cleanly after 250 ms cooldown");

    fs::remove_all(tempRoot, ec);
    std::printf("PASS: %d P1-06 presentation disk cache & bounded recovery checks\n", gChecks);
    return 0;
}
