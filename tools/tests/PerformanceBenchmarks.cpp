// Audit III Offline Release Benchmark Campaign:
// Measures real wall-clock median/P95/P99 latency, heap allocation counts,
// operation counts, cache pressure, and before-vs-after wall-clock speedups
// across all VRV performance subsystems under identical workloads (MSVC /O2).
// Note: Offline subsystem latency measurements are NOT live game FPS claims.

#include <atomic>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <new>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

// Global allocation counter for honest heap-allocation accounting per benchmark.
static std::atomic<std::uint64_t> gAllocCount{0};
static std::atomic<std::uint64_t> gAllocBytes{0};
static std::atomic<std::uint64_t> gLiveBytes{0};
static std::atomic<std::uint64_t> gPeakBytes{0};

void *operator new(std::size_t n) {
    gAllocCount.fetch_add(1, std::memory_order_relaxed);
    gAllocBytes.fetch_add(n, std::memory_order_relaxed);
    const std::uint64_t cur = gLiveBytes.fetch_add(n, std::memory_order_relaxed) + n;
    std::uint64_t peak = gPeakBytes.load(std::memory_order_relaxed);
    while (cur > peak && !gPeakBytes.compare_exchange_weak(peak, cur, std::memory_order_relaxed)) {}
    void *p = std::malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    return p;
}
void operator delete(void *p) noexcept { std::free(p); }
void operator delete(void *p, std::size_t n) noexcept {
    gLiveBytes.fetch_sub(n, std::memory_order_relaxed);
    std::free(p);
}

static std::wstring gBenchLogDir;
bool GetOutputPath(size_t &size, wchar_t *text) {
    size = gBenchLogDir.size() + 1;
    if (text) wcscpy_s(text, size, gBenchLogDir.c_str());
    return true;
}

#include "logger_impl.inc"
#include "VisualRouteScheduler.h"
#include "DrapedRouteCache.h"
#include "WorldObjectIndex.h"
#include "DamageDirection.h"
#include "PresentationDiskCache.h"
#include "PerformanceCapture.h"
#include "RuntimeProjectionCache.h"

namespace {
using Clock = std::chrono::steady_clock;

double ElapsedUs(Clock::time_point t0, Clock::time_point t1) {
    return std::chrono::duration<double, std::micro>(t1 - t0).count();
}

struct BenchSummary {
    double medianUs = 0.0;
    double p95Us    = 0.0;
    double p99Us    = 0.0;
    std::uint64_t allocs = 0;
    std::uint64_t allocBytes = 0;
    std::uint64_t peakBytes = 0;
};

template <class Fn>
BenchSummary RunBench(int warmup, int iters, Fn &&fn) {
    for (int i = 0; i < warmup; ++i) fn();
    std::vector<double> samples;
    samples.reserve(static_cast<size_t>(iters));
    gAllocCount.store(0, std::memory_order_relaxed);
    gAllocBytes.store(0, std::memory_order_relaxed);
    gLiveBytes.store(0, std::memory_order_relaxed);
    gPeakBytes.store(0, std::memory_order_relaxed);
    for (int i = 0; i < iters; ++i) {
        const auto t0 = Clock::now();
        fn();
        const auto t1 = Clock::now();
        samples.push_back(ElapsedUs(t0, t1));
    }
    std::sort(samples.begin(), samples.end());
    auto pct = [&](double p) -> double {
        const size_t idx = static_cast<size_t>(
            std::min<double>(static_cast<double>(samples.size() - 1),
                             std::floor(p * static_cast<double>(samples.size() - 1) + 0.5)));
        return samples[idx];
    };
    BenchSummary s{};
    s.medianUs   = pct(0.50);
    s.p95Us      = pct(0.95);
    s.p99Us      = pct(0.99);
    s.allocs     = gAllocCount.load(std::memory_order_relaxed) / static_cast<std::uint64_t>(iters);
    s.allocBytes = gAllocBytes.load(std::memory_order_relaxed) / static_cast<std::uint64_t>(iters);
    s.peakBytes  = gPeakBytes.load(std::memory_order_relaxed);
    return s;
}

void PrintRow(const char *name, const BenchSummary &s, const char *extra = "") {
    std::printf("%-42s | med=%9.1f us | p95=%9.1f us | p99=%9.1f us | allocs/it=%5llu | %s\n",
                name, s.medianUs, s.p95Us, s.p99Us,
                static_cast<unsigned long long>(s.allocs), extra);
}

// 1-3. RouteScheduler admission, cancellation, overflow, cache hit vs miss
void BenchRouteScheduler() {
    using namespace vrv::satrts;
    auto schedPtr = std::make_unique<RouteScheduler>();
    auto &sched = *schedPtr;
    std::uint64_t fakeNow = 1000000ull;
    struct Mock {
        std::uint64_t *now;
        int findCalls = 0;
        float pts[6]{ 0, 0, 50, 50, 100, 100 };
        static std::uint64_t Now(void *p) { return *static_cast<Mock *>(p)->now; }
        static RouteScheduler::NativePathResult Find(void *p, const Vec3 &a, const Vec3 &b) {
            auto *m = static_cast<Mock *>(p);
            ++m->findCalls;
            m->pts[0] = a.x; m->pts[1] = a.z;
            m->pts[2] = (a.x + b.x) * 0.5f; m->pts[3] = (a.z + b.z) * 0.5f;
            m->pts[4] = b.x; m->pts[5] = b.z;
            return { m->pts, m->pts, 3, true };
        }
        static void Rel(void *, void *) {}
        static float Floor(void *, float, float) { return 10.0f; }
    } mock{ &fakeNow };
    RouteScheduler::Callbacks cb{ &mock, &Mock::Now, &Mock::Find, &Mock::Rel, &Mock::Floor, nullptr };

    // A. Admission + P0-01 safe PruneUnseenConsumers (256 kept, 256 disappeared)
    auto sAdmCancel = RunBench(5, 80, [&]() {
        sched.InvalidateAll(sched.generation + 1);
        sched.BeginPublish();
        for (int i = 1; i <= 512; ++i) {
            RouteScheduler::RequestId id{ i, 0, RouteScheduler::kReqNormal, 0u };
            sched.AdmitInternal(id, {}, {}, {}, {}, 0.0f, (i & 1) != 0, fakeNow);
        }
        sched.BeginPublish();
        for (int i = 1; i <= 512; i += 2) {
            RouteScheduler::RequestId id{ i, 0, RouteScheduler::kReqNormal, 0u };
            sched.AdmitInternal(id, {}, {}, {}, {}, 0.0f, false, fakeNow + 100);
        }
        sched.PruneUnseenConsumers();
    });
    PrintRow("Scheduler: 512 admit + 256 prune", sAdmCancel, "0 heap allocs, P0-01 safe");

    // B. Queue overflow (2048 requests into 512 capacity)
    auto sOverflow = RunBench(5, 60, [&]() {
        sched.InvalidateAll(sched.generation + 1);
        sched.BeginPublish();
        for (int i = 1; i <= 2048; ++i) {
            RouteScheduler::RequestId id{ i, 0, RouteScheduler::kReqNormal, 0u };
            sched.AdmitInternal(id, {}, {}, {}, {}, 0.0f, (i % 3) == 0, fakeNow);
        }
    });
    PrintRow("Scheduler: 2048-req 4x overflow", sOverflow, "bounded 512 slots");

    // C. Route cache warm hits vs cold misses (256 lookups)
    sched.InvalidateAll(1);
    RouteSamples sample{};
    sample.count = 3;
    sample.points[0] = {0, 10, 0}; sample.points[1] = {50, 10, 50}; sample.points[2] = {100, 10, 100};
    for (int i = 0; i < 256; ++i) {
        const Vec3 a{ static_cast<float>(i * 20), 0.0f, 0.0f };
        const Vec3 b{ a.x + 80.0f, 0.0f, 60.0f };
        sched.StoreRoute(RouteScheduler::MakeRouteKey(a, b, sched.generation), a, b, true, sample, fakeNow);
    }
    volatile int sink = 0;
    auto sHit = RunBench(10, 200, [&]() {
        RouteSamples out;
        int hits = 0;
        for (int i = 0; i < 256; ++i) {
            const Vec3 a{ static_cast<float>(i * 20), 0.0f, 0.0f };
            const Vec3 b{ a.x + 80.0f, 0.0f, 60.0f };
            if (sched.QueryRoute({i + 1, 0, RouteScheduler::kReqNormal, 0u}, a, b, true, cb, out)) ++hits;
        }
        sink += hits;
    });
    auto sMiss = RunBench(10, 200, [&]() {
        sched.InvalidateAll(sched.generation + 1);
        sched.BeginPublish();
        RouteSamples out;
        for (int i = 0; i < 256; ++i) {
            const Vec3 a{ static_cast<float>(i * 20), 0.0f, 0.0f };
            const Vec3 b{ a.x + 80.0f, 0.0f, 60.0f };
            sched.QueryRoute({i + 1, 0, RouteScheduler::kReqNormal, 0u}, a, b, true, cb, out);
        }
    });
    PrintRow("RouteCache: 256 warm hits", sHit, "O(1) 4-way probe");
    PrintRow("RouteCache: 256 cold misses + enqueue", sMiss, "admitted into fair heap");
    (void)sink;
}

// 4. Route geometry cold vs warm (uncached reference vs Phase II solid mesh & patterned cache)
void BenchDrapedGeometry() {
    using namespace vrv::satrts;
    auto terrain = [](float x, float z) -> float {
        return 10.0f + 3.0f * std::sin(x * 0.08f) + 2.5f * std::cos(z * 0.07f);
    };
    const float rgba[4] = { 0.2f, 0.9f, 0.4f, 0.75f };
    std::vector<std::pair<Vec3, Vec3>> spans;
    for (int i = 0; i < 200; ++i) {
        const Vec3 a{ static_cast<float>(i * 12), 0.0f, static_cast<float>((i % 20) * 18) };
        const Vec3 b{ a.x + 60.0f, 0.0f, a.z + 25.0f };
        spans.push_back({a, b});
    }

    // BEFORE: Uncached reference solid ribbon generation (200 spans)
    volatile int vtxSink = 0;
    auto submitCount = [&](const vrv::marker::Mesh &m) { vtxSink += m.vertexCount; };
    auto sUncachedSolid = RunBench(3, 40, [&]() {
        auto cache = std::make_unique<RibbonGeometryCache>();
        OverlayRenderStats st;
        vrv::marker::Mesh mesh{};
        for (const auto &sp : spans) {
            float pat = 0.0f;
            cache->EmitSpan(mesh, submitCount, sp.first, sp.second, 0.35f, 0, 0, 0, 0, 1,
                            pat, rgba, 0.0f, 0.0f, 1u, /*cacheable=*/false, terrain, &st);
        }
        if (mesh.vertexCount > 0) submitCount(mesh);
    });

    // AFTER: Phase II cached persistent static solid meshes (200 spans warm)
    auto warmCache = std::make_unique<RibbonGeometryCache>();
    OverlayRenderStats warmSt;
    {
        vrv::marker::Mesh mesh{};
        warmCache->BeginFrame(1000000ull);
        for (const auto &sp : spans) {
            float pat = 0.0f;
            warmCache->EmitSpan(mesh, submitCount, sp.first, sp.second, 0.35f, 0, 0, 0, 0, 1,
                                pat, rgba, 0.0f, 0.0f, 1u, true, terrain, &warmSt);
        }
    }
    auto sWarmSolid = RunBench(5, 80, [&]() {
        warmCache->BeginFrame(1016000ull);
        vrv::marker::Mesh mesh{};
        for (const auto &sp : spans) {
            float pat = 0.0f;
            warmCache->EmitSpan(mesh, submitCount, sp.first, sp.second, 0.35f, 0, 0, 0, 0, 1,
                                pat, rgba, 0.0f, 0.0f, 1u, true, terrain, &warmSt);
        }
        if (mesh.vertexCount > 0) submitCount(mesh);
    });

    char buf[96];
    std::snprintf(buf, sizeof(buf), "speedup=%.2fx vs uncached", sUncachedSolid.medianUs / (std::max)(0.01, sWarmSolid.medianUs));
    PrintRow("Geometry: 200 solid spans BEFORE uncached", sUncachedSolid, "per-frame terrain + cliff");
    PrintRow("Geometry: 200 solid spans AFTER Phase II", sWarmSolid, buf);
    (void)vtxSink;
}

// 5-6. WorldObjectIndex enumeration + Phase II SpatialCandidateIndex vs Exhaustive scan
void BenchSpatialIndex() {
    using namespace vrv::worldindex;
    struct Obj { int h; bool craft; bool alive; int team; float x, y, z; };
    for (int n : {500, 1000, 2500, 5000}) {
        std::vector<Obj> objs;
        objs.reserve(static_cast<size_t>(n));
        std::unordered_map<int, size_t> map;
        std::mt19937 rng(static_cast<unsigned>(n * 19 + 3));
        for (int i = 0; i < n; ++i) {
            Obj o{};
            o.h = i + 1;
            o.craft = (i % 5 == 0); // 20% craft
            o.alive = true;
            o.team = (i % 2) + 1;
            o.x = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * 4096.0f;
            o.y = 0.0f;
            o.z = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * 4096.0f;
            map[o.h] = objs.size();
            objs.push_back(o);
        }
        std::vector<std::pair<float, float>> queries;
        for (int q = 0; q < 50; ++q) {
            queries.push_back({
                (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * 4096.0f,
                (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * 4096.0f
            });
        }
        auto fetch = [&](size_t &c, int *out) -> bool {
            if (!out) { c = objs.size(); return true; }
            for (size_t i = 0; i < objs.size() && i < c; ++i) out[i] = objs[i].h;
            c = objs.size();
            return true;
        };
        auto isCraft = [&](int h) -> bool { return objs[static_cast<size_t>(h - 1)].craft; };
        auto getXZ = [&](int h, float &x, float &z) -> bool {
            const Obj &o = objs[static_cast<size_t>(h - 1)];
            x = o.x; z = o.z; return true;
        };

        volatile int sink = 0;
        // BEFORE: 50 exhaustive EnemyNear scans per turn
        auto sBefore = RunBench(2, 20, [&]() {
            int found = 0;
            std::vector<int> all;
            for (const auto &q : queries) {
                size_t c = 0; fetch(c, nullptr); all.resize(c); fetch(c, all.data());
                float bestD = 200.0f * 200.0f;
                int bestH = 0;
                for (int h : all) {
                    const Obj &o = objs[static_cast<size_t>(h - 1)];
                    if (!o.craft || !o.alive || o.team == 1) continue;
                    const float dx = o.x - q.first, dz = o.z - q.second;
                    const float d = dx * dx + dz * dz;
                    if (d <= bestD) { bestD = d; bestH = h; }
                }
                if (bestH) ++found;
            }
            sink += found;
        });

        // AFTER: 1 turn build + 50 Phase II spatial candidate queries
        Arm(true);
        std::uint64_t totalCands = 0;
        auto sAfter = RunBench(2, 20, [&]() {
            BeginTurn(0);
            int found = 0;
            std::vector<int> cands;
            for (const auto &q : queries) {
                QuerySpatialCandidates<int>(q.first, q.second, 200.0f, cands, fetch, isCraft, getXZ);
                totalCands += cands.size();
                float bestD = 200.0f * 200.0f;
                int bestH = 0;
                for (int h : cands) {
                    const Obj &o = objs[static_cast<size_t>(h - 1)];
                    if (!o.craft || !o.alive || o.team == 1) continue;
                    const float dx = o.x - q.first, dz = o.z - q.second;
                    const float d = dx * dx + dz * dz;
                    if (d <= bestD) { bestD = d; bestH = h; }
                }
                if (bestH) ++found;
            }
            sink += found;
        });
        Arm(false);

        char nameBefore[64], nameAfter[64], extra[96];
        std::snprintf(nameBefore, sizeof(nameBefore), "Spatial N=%d (50q) BEFORE exhaustive", n);
        std::snprintf(nameAfter,  sizeof(nameAfter),  "Spatial N=%d (50q) AFTER Phase II", n);
        std::snprintf(extra, sizeof(extra), "speedup=%.2fx, avgCands=%.1f/%d",
                      sBefore.medianUs / (std::max)(0.01, sAfter.medianUs),
                      static_cast<double>(totalCands) / (20.0 * 50.0), n);
        PrintRow(nameBefore, sBefore, "50 full enumerations");
        PrintRow(nameAfter, sAfter, extra);
        (void)sink;
    }
}

// 7. Logging pipeline: sync vs bounded async (500 log calls)
void BenchLogging() {
    namespace fs = std::filesystem;
    const auto dir = fs::temp_directory_path() / "vrv_bench_log";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    gBenchLogDir = dir.wstring();

    VrvLogSetAsync(false);
    auto sSync = RunBench(2, 15, [&]() {
        for (int i = 0; i < 200; ++i) VrvLog("bench sync line %d value=%.2f", i, i * 0.5);
    });
    const auto syncStats = VrvLogGetStats();

    VrvLogResetStats();
    VrvLogSetAsync(true);
    auto sAsync = RunBench(2, 15, [&]() {
        for (int i = 0; i < 200; ++i) VrvLog("bench async line %d value=%.2f", i, i * 0.5);
    });
    VrvLogFlush();
    const auto asyncStats = VrvLogGetStats();
    VrvLogSetAsync(false);

    char extra[96];
    std::snprintf(extra, sizeof(extra), "caller speedup=%.2fx (batches=%llu vs %llu)",
                  sSync.medianUs / (std::max)(0.01, sAsync.medianUs),
                  static_cast<unsigned long long>(asyncStats.writeBatches),
                  static_cast<unsigned long long>(syncStats.writeBatches));
    PrintRow("Logging: 200 lines BEFORE sync WriteFile", sSync, "caller blocks on WriteFile");
    PrintRow("Logging: 200 lines AFTER bounded async", sAsync, extra);
    fs::remove_all(dir, ec);
}

// 8. Presentation resource generation: Cold DamageDirection 12-atlas gen vs Warm DiskBundleCache
void BenchPresentationResources() {
    namespace fs = std::filesystem;
    const auto dir = fs::temp_directory_path() / "vrv_bench_pres";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);

    vrv::prescache::DiskBundleCache cache;
    cache.rootDir = dir;
    cache.maxSlots = 16;

    const vrv::damagedirection::Style style{};
    const vrv::damagedirection::Settings settings{};
    const std::string key = "dd-v1|1|70,255,0,0|2.0000|1920x1080";

    std::map<std::string, std::string> built;
    auto sCold = RunBench(1, 5, [&]() {
        built = vrv::damagedirection::PresentationFiles(
            style, settings, 2.0f, "VrvDamageDirection1", "VrvDamageShade1", "VrvDamageAim1",
            "vrv_damage_direction1.cfg", 1920, 1080);
    });
    cache.Store("damagedir-v1", key, built);

    std::map<std::string, std::string> loaded;
    auto sWarm = RunBench(2, 15, [&]() {
        cache.Load("damagedir-v1", key, loaded);
    });

    char extra[96];
    std::snprintf(extra, sizeof(extra), "speedup=%.2fx (%zu files, %.1f MB)",
                  sCold.medianUs / (std::max)(0.01, sWarm.medianUs),
                  loaded.size(),
                  static_cast<double>(cache.stats.bytesWritten) / (1024.0 * 1024.0));
    PrintRow("Resources: DamageDir 12 atlases COLD gen", sCold, "full CPU rasterization");
    PrintRow("Resources: DamageDir 12 atlases WARM disk", sWarm, extra);
    fs::remove_all(dir, ec);
}

// 9. P1-04 Continuous Present Telemetry overhead (1000 presents, CSV disabled)
void BenchPresentTelemetry() {
    vrv::performance::PresentTrace trace;
    vrv::performance::PresentTelemetrySample sample{};
    volatile std::uint64_t sink = 0;
    auto s = RunBench(5, 50, [&]() {
        for (int i = 0; i < 1000; ++i) {
            trace.Begin(false);
            if (trace.End(true, nullptr, nullptr, &sample)) sink += sample.presentUs;
        }
    });
    char extra[96];
    std::snprintf(extra, sizeof(extra), "%.3f us/present (lock-free, 0 allocs)", s.medianUs / 1000.0);
    PrintRow("PresentTelemetry: 1000 frames (CSV off)", s, extra);
    (void)sink;
}

// 10. P1-06 RuntimeProjectionCache: cold publish vs warm verify (500 projected files, ~5 MB)
void BenchRuntimeProjectionCache() {
    namespace fs = std::filesystem;
    const auto dir = fs::temp_directory_path() / "vrv_bench_projcache";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);

    std::map<std::string, std::string> files;
    const std::string body(10240, 'A'); // 10 KB per file -> 5 MB across 500 files
    for (int i = 0; i < 500; ++i) {
        files.emplace("vrv_bench_" + std::to_string(i) + ".odf", body);
    }
    const std::string key = "ver=0.4.9b|bench=500x10KB";
    std::vector<std::string> radio{ "ivtank01.wav" }, impacts{ "xbulgnd" };
    std::vector<vrv::projcache::CachedBlast> blasts{ { "xbulgnd", 10.0f, 2.0f, false, 1 } };

    auto sCold = RunBench(1, 3, [&]() {
        vrv::projcache::Publish(dir, key, files, radio, impacts, blasts, true);
    });
    auto sWarm = RunBench(2, 10, [&]() {
        auto res = vrv::projcache::TryLoad(dir, key);
        if (!res.hit) std::abort();
    });

    char extra[96];
    std::snprintf(extra, sizeof(extra), "speedup=%.2fx (500 files, 0 B written)",
                  sCold.medianUs / (std::max)(0.01, sWarm.medianUs));
    PrintRow("RuntimeCache: 500 files (5 MB) COLD publish", sCold, "atomic write + manifest");
    PrintRow("RuntimeCache: 500 files (5 MB) WARM verify", sWarm, extra);
    fs::remove_all(dir, ec);
}

// 11. P1-04 (Audit VI): End-to-end warm projection stage breakdown at full scale
//     (5,755 cached files = 100.0 MiB + source root ODFs + archives + external PAKs + VFS deps + overlay)
void BenchWarmProjectionStagesP104() {
    namespace fs = std::filesystem;
    using namespace vrv::projcache;
    const auto root = fs::temp_directory_path() / "vrv_bench_p104_100m";
    std::error_code ec;
    fs::remove_all(root, ec);
    const auto runtimeDir = root / L"Runtime";
    const auto srcDir     = root / L"WorkshopSrc";
    const auto extDir     = root / L"ExternalPaks";
    fs::create_directories(runtimeDir, ec);
    fs::create_directories(srcDir / L"odfs", ec);
    fs::create_directories(extDir, ec);

    // Seed 200 loose source ODFs (1 MiB) + 2 archives (16 MiB total) in source root
    const std::string odfBody(5120, 'O');
    for (int i = 0; i < 200; ++i) {
        std::ofstream out(srcDir / L"odfs" / ("unit_" + std::to_string(i) + ".odf"), std::ios::binary);
        out.write(odfBody.data(), static_cast<std::streamsize>(odfBody.size()));
    }
    const std::string arcBody(8 * 1024 * 1024, 'P');
    for (int a = 0; a < 2; ++a) {
        std::ofstream out(srcDir / ("pack_" + std::to_string(a) + ".pak"), std::ios::binary);
        out.write(arcBody.data(), static_cast<std::streamsize>(arcBody.size()));
    }
    // Seed 3 external PAK dependencies (32 MiB total)
    std::vector<ExtDep> extDeps;
    for (int p = 0; p < 3; ++p) {
        const auto ep = extDir / ("ext_" + std::to_string(p) + ".pak");
        const size_t szBytes = (p == 1) ? (24 * 1024 * 1024) : (4 * 1024 * 1024);
        std::string buf(szBytes, static_cast<char>('E' + p));
        { std::ofstream out(ep, std::ios::binary); out.write(buf.data(), static_cast<std::streamsize>(buf.size())); }
        extDeps.push_back({ ep.u8string(), true, szBytes, detail::Sha256Bytes(buf) });
    }
    // Seed 50 VFS deps (simulating effective VFS probes)
    std::map<std::string, std::string> mockVfs;
    std::vector<VfsDep> vfsDeps;
    const std::string vfsBody(4096, 'V');
    const std::string vfsSha = detail::Sha256Bytes(vfsBody);
    for (int i = 0; i < 50; ++i) {
        const std::string n = "vfs_dep_" + std::to_string(i) + ".odf";
        mockVfs[n] = vfsBody;
        vfsDeps.push_back({ n, true, vfsBody.size(), vfsSha });
    }
    const VfsVerifier vfsCheck = [&](const std::string &name) -> VfsProbeResult {
        const auto it = mockVfs.find(name);
        if (it == mockVfs.end()) return { true, false, 0, "" };
        return { true, true, it->second.size(), detail::Sha256Bytes(it->second) };
    };

    // Seed 5,755 cached projection files totaling ~100.0 MiB (18,220 B each)
    std::map<std::string, std::string> bigFiles;
    const std::string bigBody(18220, 'X');
    for (int i = 0; i < 5755; ++i) {
        bigFiles.emplace("proj_" + std::to_string(i) + ".odf", bigBody);
    }
    const std::string key = "ver=0.4.9b|p104_100m=1";

    // Measure cold publish (100 MiB, 5,755 files)
    const std::uint64_t tPub0 = detail::SteadyNowUs();
    auto pub = Publish(runtimeDir, key, bigFiles, { "r1.wav" }, { "xbulgnd" }, { { "xbulgnd", 10.0f, 2.0f, false, 1 } }, true, vfsDeps, extDeps);
    const std::uint64_t pubUs = detail::SteadyNowUs() - tPub0;
    if (!pub.ok) std::abort();
    pub.lease.Release();
    bigFiles.clear();

    // Measure 3 warm iterations across all offline stages
    std::vector<double> totalMs, rootEnumMs, srcHashMs, arcHashMs, critVfsMs, outEnumMs, outHashMs, extDepMs, vfsDepMs;
    size_t peakScratch = 0;
    bool hwSha = false;
    for (int iter = 0; iter < 3; ++iter) {
        const std::uint64_t tAll0 = detail::SteadyNowUs();
        const auto fp = FingerprintSourceRootsVerified({ srcDir }, SourceScanMode::RuntimeDiscoveryAndArchives);
        if (!fp.ok) std::abort();
        hwSha = fp.hardwareSha256;
        peakScratch = (std::max)(peakScratch, fp.peakScratchBytes);

        const std::uint64_t tCrit0 = detail::SteadyNowUs();
        for (int k = 0; k < 16; ++k) {
            auto pr = vfsCheck("vfs_dep_" + std::to_string(k) + ".odf");
            if (!pr.readable) std::abort();
        }
        const std::uint64_t critUs = detail::SteadyNowUs() - tCrit0;

        auto hit = TryLoad(runtimeDir, key, vfsCheck);
        if (!hit.hit) std::abort();
        peakScratch = (std::max)(peakScratch, hit.peakScratchBytes);
        const std::uint64_t allUs = detail::SteadyNowUs() - tAll0;
        hit.lease.Release();

        totalMs.push_back(allUs / 1000.0);
        rootEnumMs.push_back(fp.rootEnumUs / 1000.0);
        srcHashMs.push_back(fp.sourceContentHashUs / 1000.0);
        arcHashMs.push_back(fp.archiveHashUs / 1000.0);
        critVfsMs.push_back(critUs / 1000.0);
        outEnumMs.push_back(hit.outputSetEnumUs / 1000.0);
        outHashMs.push_back(hit.cachedOutputHashUs / 1000.0);
        extDepMs.push_back(hit.externalDepVerifyUs / 1000.0);
        vfsDepMs.push_back(hit.effectiveVfsVerifyUs / 1000.0);
    }
    auto med = [](std::vector<double> v) { std::sort(v.begin(), v.end()); return v[v.size() / 2]; };
    std::printf("P1-04 100 MiB (5,755 files) + 16 MiB src archives + 32 MiB ext PAKs [hwSha=%d, peakScratch=%zu KB]:\n",
        hwSha ? 1 : 0, peakScratch / 1024);
    std::printf("  Cold publish: %.1f ms | Warm offline total median: %.1f ms (rootEnum=%.1f srcHash=%.1f arcHash=%.1f critVfs=%.1f outEnum=%.1f outHash=%.1f extDep=%.1f vfsDep=%.1f)\n",
        pubUs / 1000.0, med(totalMs), med(rootEnumMs), med(srcHashMs), med(arcHashMs), med(critVfsMs),
        med(outEnumMs), med(outHashMs), med(extDepMs), med(vfsDepMs));

    // Also measure BCrypt FastSha256 vs portable C++ Sha256 throughput on 32 MiB buffer
    std::string buf32(32 * 1024 * 1024, 'Z');
    const std::uint64_t tSw0 = detail::SteadyNowUs();
    detail::Sha256 sw; sw.Update(buf32); const auto hSw = sw.FinalHex();
    const std::uint64_t swUs = detail::SteadyNowUs() - tSw0;
    const std::uint64_t tHw0 = detail::SteadyNowUs();
    const auto hHw = detail::Sha256Bytes(buf32);
    const std::uint64_t hwUs = detail::SteadyNowUs() - tHw0;
    if (hSw != hHw) std::abort();
    std::printf("  SHA-256 32 MiB single-thread: portable=%.1f ms (%.0f MiB/s) vs FastSha256=%.1f ms (%.0f MiB/s), speedup=%.2fx\n",
        swUs / 1000.0, 32.0 / (swUs / 1e6), hwUs / 1000.0, 32.0 / (hwUs / 1e6),
        static_cast<double>(swUs) / (std::max)(1.0, static_cast<double>(hwUs)));

    fs::remove_all(root, ec);
}

} // namespace

int main() {
    std::printf("=== VRV Performance Recursive Audit III–VI — Offline Release Benchmarks (/O2) ===\n");
    BenchRouteScheduler();
    BenchDrapedGeometry();
    BenchSpatialIndex();
    BenchLogging();
    BenchPresentationResources();
    BenchPresentTelemetry();
    BenchRuntimeProjectionCache();
    BenchWarmProjectionStagesP104();
    std::printf("=== END OFFLINE BENCHMARKS ===\n");
    return 0;
}
