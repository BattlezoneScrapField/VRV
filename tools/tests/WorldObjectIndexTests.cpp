#include "WorldObjectIndex.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <unordered_map>
#include <vector>

using Handle = int;
using namespace vrv::worldindex;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL WorldObjectIndex: %s\n", why);
        std::exit(1);
    }
}

struct MockWorld {
    std::vector<Handle> worlds[kMaxWorlds];
    int activeWorld = 0;
    int sdkCalls = 0;

    bool Fetch(size_t &count, Handle *out) {
        ++sdkCalls;
        const auto &w = worlds[activeWorld];
        if (!out) {
            count = w.size();
            return true;
        }
        const size_t n = count < w.size() ? count : w.size();
        for (size_t i = 0; i < n; ++i) out[i] = w[i];
        count = n;
        return true;
    }
};

// Phase II Differential Spatial Candidate Index Test Suite:
// Compares SpatialCandidateIndex-backed EnemyNear / EnemyPresentNear against a
// naive exhaustive reference across 100, 500, 1000, 2500, 5000 objects, sparse
// & dense distributions, cell boundaries, mid-turn spawn/delete, pre-removal
// DeleteObject ghost-handle guard, morphing, team changes, equal-distance ties,
// RNG consumption parity, negative handles, handle reuse, multiple worlds, and
// nested queries — while counting exact SDK call reductions!
struct SimObject {
    Handle h = 0;
    bool   craftOrPerson = false;
    bool   alive = true;
    int    team = 0;
    float  x = 0.0f, y = 0.0f, z = 0.0f;
    char   cls[32]{};
};

struct SimWorld {
    std::vector<SimObject> objects[kMaxWorlds];
    std::unordered_map<Handle, size_t> lookup[kMaxWorlds];
    int activeWorld = 0;

    // Exact SDK call counters
    std::uint64_t enumCalls = 0;
    std::uint64_t isCraftCalls = 0;
    std::uint64_t isAliveCalls = 0;
    std::uint64_t getPosCalls = 0;
    std::uint64_t getClassCalls = 0;
    std::uint64_t rngCalls = 0;
    std::uint64_t candidatesEvaluated = 0;

    void ResetCounters() {
        enumCalls = isCraftCalls = isAliveCalls = getPosCalls = getClassCalls = rngCalls = candidatesEvaluated = 0;
    }

    void RebuildLookup(int w) {
        lookup[w].clear();
        for (size_t i = 0; i < objects[w].size(); ++i) lookup[w][objects[w][i].h] = i;
    }

    const SimObject *Find(Handle h) const {
        const auto &m = lookup[activeWorld];
        auto it = m.find(h);
        if (it == m.end()) return nullptr;
        return &objects[activeWorld][it->second];
    }

    SimObject *FindMut(Handle h) {
        const auto &m = lookup[activeWorld];
        auto it = m.find(h);
        if (it == m.end()) return nullptr;
        return &objects[activeWorld][it->second];
    }

    bool Fetch(size_t &count, Handle *out) {
        ++enumCalls;
        const auto &w = objects[activeWorld];
        if (!out) { count = w.size(); return true; }
        const size_t n = count < w.size() ? count : w.size();
        for (size_t i = 0; i < n; ++i) out[i] = w[i].h;
        count = n;
        return true;
    }

    bool IsCraft(Handle h) {
        ++isCraftCalls;
        const SimObject *o = Find(h);
        return o ? o->craftOrPerson : false;
    }

    bool IsAlive(Handle h) {
        ++isAliveCalls;
        const SimObject *o = Find(h);
        return o ? o->alive : false;
    }

    int GetTeam(Handle h) const {
        const SimObject *o = Find(h);
        return o ? o->team : 0;
    }

    bool GetPos(Handle h, float &x, float &y, float &z) {
        ++getPosCalls;
        const SimObject *o = Find(h);
        if (!o) return false;
        x = o->x; y = o->y; z = o->z;
        return true;
    }

    void GetClass(Handle h, char out[32]) {
        ++getClassCalls;
        const SimObject *o = Find(h);
        if (o) std::memcpy(out, o->cls, 32);
        else out[0] = '\0';
    }

    struct Cand {
        Handle h;
        int team;
        float x, y, z;
        char cls[32];
    };
    static bool Before(const Cand &a, const Cand &b) {
        if (a.team != b.team) return a.team < b.team;
        if (a.x != b.x) return a.x < b.x;
        if (a.z != b.z) return a.z < b.z;
        if (a.y != b.y) return a.y < b.y;
        return std::strcmp(a.cls, b.cls) < 0;
    }
    static bool Same(const Cand &a, const Cand &b) {
        return !Before(a, b) && !Before(b, a);
    }
    static float DistSq(float ax, float ay, float az, float bx, float by, float bz) {
        const float dx = ax - bx, dy = ay - by, dz = az - bz;
        return dx * dx + dy * dy + dz * dz;
    }

    // Exhaustive reference oracle (zero spatial index)
    Handle RefEnemyNear(int myTeam, float wx, float wy, float wz, float range, Handle exclude, bool random, std::uint32_t rngSeed) {
        std::vector<Handle> all;
        size_t c = 0; Fetch(c, nullptr); all.resize(c);
        if (c > 0) Fetch(c, all.data());
        const float rSq = range * range;
        std::vector<Cand> found;
        Cand best{};
        bool ambiguous = false;
        float bestDist = rSq;
        for (Handle h : all) {
            ++candidatesEvaluated;
            if (h == exclude || !IsCraft(h) || !IsAlive(h)) continue;
            const int t = GetTeam(h);
            if (t == 0 || t == myTeam) continue;
            float x = 0, y = 0, z = 0;
            if (!GetPos(h, x, y, z)) continue;
            const float d = DistSq(x, y, z, wx, wy, wz);
            if (!std::isfinite(d) || d > rSq) continue;
            if (!random && d > bestDist) continue;
            Cand cand{ h, t, x, y, z, {} };
            GetClass(h, cand.cls);
            if (random) found.push_back(cand);
            else if (!best.h || d < bestDist || (d == bestDist && Before(cand, best))) {
                bestDist = d; best = cand; ambiguous = false;
            } else if (d == bestDist && Same(cand, best)) {
                ambiguous = true;
            }
        }
        if (!random) return ambiguous ? 0 : best.h;
        if (found.empty()) return 0;
        std::sort(found.begin(), found.end(), Before);
        ++rngCalls;
        const size_t pick = static_cast<size_t>(rngSeed % found.size());
        if ((pick && Same(found[pick - 1], found[pick])) ||
            (pick + 1 < found.size() && Same(found[pick], found[pick + 1]))) return 0;
        return found[pick].h;
    }

    // Spatial-indexed query under test
    Handle SpatialEnemyNear(int myTeam, float wx, float wy, float wz, float range, Handle exclude, bool random, std::uint32_t rngSeed) {
        std::vector<Handle> cands;
        if (!QuerySpatialCandidates<Handle>(
                wx, wz, range, cands,
                [&](size_t &c, Handle *p) { return Fetch(c, p); },
                [&](Handle h) { return IsCraft(h); },
                [&](Handle h, float &ox, float &oz) { float oy = 0; return GetPos(h, ox, oy, oz); })) {
            return 0;
        }
        const float rSq = range * range;
        std::vector<Cand> found;
        Cand best{};
        bool ambiguous = false;
        float bestDist = rSq;
        for (Handle h : cands) {
            ++candidatesEvaluated;
            if (h == exclude || !IsCraft(h) || !IsAlive(h)) continue;
            const int t = GetTeam(h);
            if (t == 0 || t == myTeam) continue;
            float x = 0, y = 0, z = 0;
            if (!GetPos(h, x, y, z)) continue;
            const float d = DistSq(x, y, z, wx, wy, wz);
            if (!std::isfinite(d) || d > rSq) continue;
            if (!random && d > bestDist) continue;
            Cand cand{ h, t, x, y, z, {} };
            GetClass(h, cand.cls);
            if (random) found.push_back(cand);
            else if (!best.h || d < bestDist || (d == bestDist && Before(cand, best))) {
                bestDist = d; best = cand; ambiguous = false;
            } else if (d == bestDist && Same(cand, best)) {
                ambiguous = true;
            }
        }
        if (!random) return ambiguous ? 0 : best.h;
        if (found.empty()) return 0;
        std::sort(found.begin(), found.end(), Before);
        ++rngCalls;
        const size_t pick = static_cast<size_t>(rngSeed % found.size());
        if ((pick && Same(found[pick - 1], found[pick])) ||
            (pick + 1 < found.size() && Same(found[pick], found[pick + 1]))) return 0;
        return found[pick].h;
    }
};

static void TestPhase2SpatialDifferential() {
    Arm(true);

    // 1. Scale sweep: 100, 500, 1000, 2500, 5000 objects, both sparse (4096 m) and dense (256 m)
    for (int n : {100, 500, 1000, 2500, 5000}) {
        for (int dense = 0; dense <= 1; ++dense) {
            SimWorld sw;
            std::mt19937 rng(static_cast<unsigned>(n * 31 + dense * 7 + 11));
            const float span = dense ? 256.0f : 4096.0f;
            sw.objects[0].reserve(static_cast<size_t>(n));
            for (int i = 0; i < n; ++i) {
                SimObject o{};
                o.h = (i % 3 == 0) ? -(i + 10) : (i + 100);
                o.craftOrPerson = (i % 5 == 0); // 20% craft/person, 80% buildings/scrap/props
                o.alive = (i % 11 != 0);
                o.team = (i % 7 == 0) ? 0 : ((i % 2) + 1);
                o.x = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * span;
                o.y = static_cast<float>(rng() % 50);
                o.z = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * span;
                std::snprintf(o.cls, sizeof(o.cls), "cls_%d", i % 6);
                sw.objects[0].push_back(o);
            }
            sw.RebuildLookup(0);
            sw.activeWorld = 0;
            BeginTurn(0);

            std::uint64_t refPos = 0, spPos = 0, refAlive = 0, spAlive = 0, refCand = 0, spCand = 0;
            for (int q = 0; q < 25; ++q) {
                const float qx = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * span;
                const float qz = (static_cast<float>(rng() % 10000) / 10000.0f - 0.5f) * span;
                const float range = (q % 3 == 0) ? 200.0f : ((q % 3 == 1) ? 350.0f : 128.0f);
                const bool random = (q & 1) != 0;
                const std::uint32_t seed = rng();

                sw.ResetCounters();
                const Handle rH = sw.RefEnemyNear(1, qx, 10.0f, qz, range, 0, random, seed);
                const std::uint64_t rRng = sw.rngCalls;
                refPos += sw.getPosCalls;
                refAlive += sw.isAliveCalls;
                refCand += sw.candidatesEvaluated;

                sw.ResetCounters();
                const Handle sH = sw.SpatialEnemyNear(1, qx, 10.0f, qz, range, 0, random, seed);
                const std::uint64_t sRng = sw.rngCalls;
                spPos += sw.getPosCalls;
                spAlive += sw.isAliveCalls;
                spCand += sw.candidatesEvaluated;

                Check(rH == sH, "Phase II spatial EnemyNear matches exhaustive reference bit-for-bit");
                Check(rRng == sRng, "Phase II spatial RNG draw count matches exhaustive reference identically");
            }
            if (!dense && n >= 1000) {
                Check(spCand * 5 < refCand && spPos * 3 < refPos && spAlive * 5 < refAlive,
                      "sparse large-world spatial index drastically reduces candidates, GetPosition and IsAlive calls");
            }
        }
    }

    // 2. Exact cell-boundary, equal-distance tie-breaking, morphing, team change, and cross-cell move
    {
        SimWorld sw;
        // Place two enemies right across the x=128.0 cell boundary at exact binary-float equal distance from (128, 0, 128)!
        SimObject a{ -50, true, true, 2, 127.5f, 0.0f, 128.0f, "ivtank" };
        SimObject b{  60, true, true, 2, 128.5f, 0.0f, 128.0f, "ivtank" };
        SimObject neutral{ 70, true, true, 0, 128.0f, 0.0f, 128.25f, "ivscout" };
        sw.objects[0] = { a, b, neutral };
        sw.RebuildLookup(0);
        sw.activeWorld = 0;
        BeginTurn(0);

        // Equal-distance tie-breaking across cell boundary: a.x < b.x -> a (-50) wins deterministically!
        Check(sw.SpatialEnemyNear(1, 128.0f, 0.0f, 128.0f, 10.0f, 0, false, 0) == -50,
              "equal-distance targets across cell boundary obey exact Before() tie-breaker");

        // Mid-turn team change (neutral craft boarded by enemy team 2 -> closer than a & b!)
        sw.FindMut(70)->team = 2;
        Check(sw.SpatialEnemyNear(1, 128.0f, 0.0f, 128.0f, 10.0f, 0, false, 0) ==
              sw.RefEnemyNear(1, 128.0f, 0.0f, 128.0f, 10.0f, 0, false, 0),
              "mid-turn neutral->hostile team change is immediately visible without rebuild");

        // Mid-turn morphing (class changes on same handle, affecting Before() tie-break!)
        sw.FindMut(70)->team = 0;
        sw.FindMut(60)->x = 127.5f; // exact same position & team as -50!
        std::snprintf(sw.FindMut(60)->cls, sizeof(sw.FindMut(60)->cls), "fvarch"); // 'f' < 'i' -> morphed unit 60 now wins tie!
        Check(sw.SpatialEnemyNear(1, 128.0f, 0.0f, 128.0f, 10.0f, 0, false, 0) == 60,
              "mid-turn morphing updates class tie-breaking accurately");

        // Mid-turn cross-cell teleport + InvalidateSpatial
        sw.FindMut(60)->x = 900.0f;
        sw.FindMut(60)->z = 900.0f;
        InvalidateSpatial(0);
        Check(sw.SpatialEnemyNear(1, 900.0f, 0.0f, 900.0f, 20.0f, 0, false, 0) == 60,
              "cross-cell teleport + InvalidateSpatial finds unit in new cell");
        Check(sw.SpatialEnemyNear(1, 128.0f, 0.0f, 128.0f, 10.0f, 0, false, 0) == -50,
              "old cell no longer returns teleported unit");
    }

    // 3. Pre-removal DeleteObject ghost-handle regression (BeginDeleteObject / EndDeleteObject)
    {
        SimWorld sw;
        sw.objects[0] = { {10, true, true, 2, 0.0f, 0.0f, 0.0f, "ivtank"},
                          {20, true, true, 2, 50.0f, 0.0f, 0.0f, "ivtank"} };
        sw.RebuildLookup(0);
        sw.activeWorld = 0;
        BeginTurn(0);
        Check(sw.SpatialEnemyNear(1, 0.0f, 0.0f, 0.0f, 100.0f, 0, false, 0) == 10, "pre-delete sees handle 10");

        // BZCC invokes DeleteObject(10) BEFORE erasing 10 from the engine list!
        BeginDeleteObject(0);
        // Simulate Mission->DeleteObject querying EnemyNear while 10 is STILL in engine list:
        Check(sw.SpatialEnemyNear(1, 0.0f, 0.0f, 0.0f, 100.0f, 0, false, 0) == 10,
              "query inside DeleteObject passes through safely");
        EndDeleteObject(0);
        // Engine now actually removes handle 10 after DeleteObject returns!
        sw.objects[0].erase(sw.objects[0].begin());
        sw.RebuildLookup(0);
        // Next query MUST NOT see ghost handle 10!
        Check(sw.SpatialEnemyNear(1, 0.0f, 0.0f, 0.0f, 100.0f, 0, false, 0) == 20,
              "BeginDeleteObject/EndDeleteObject prevents deleted ghost handle from poisoning cache");
    }

    // 4. Nested spatial queries + multi-world isolation
    {
        SimWorld sw;
        sw.objects[0] = { {101, true, true, 2, 10.0f, 0.0f, 10.0f, "ivtank"} };
        sw.objects[1] = { {202, true, true, 2, 10.0f, 0.0f, 10.0f, "fvtank"} };
        sw.RebuildLookup(0);
        sw.RebuildLookup(1);

        BeginTurn(0);
        sw.activeWorld = 0;
        std::vector<Handle> outerCands;
        QuerySpatialCandidates<Handle>(
            10.0f, 10.0f, 50.0f, outerCands,
            [&](size_t &c, Handle *p) { return sw.Fetch(c, p); },
            [&](Handle h) { return sw.IsCraft(h); },
            [&](Handle h, float &ox, float &oz) { float oy = 0; return sw.GetPos(h, ox, oy, oz); },
            /*preserveEnumOrder=*/true);
        // Nested query in world 1 while holding outerCands from world 0
        BeginTurn(1);
        sw.activeWorld = 1;
        std::vector<Handle> innerCands;
        QuerySpatialCandidates<Handle>(
            10.0f, 10.0f, 50.0f, innerCands,
            [&](size_t &c, Handle *p) { return sw.Fetch(c, p); },
            [&](Handle h) { return sw.IsCraft(h); },
            [&](Handle h, float &ox, float &oz) { float oy = 0; return sw.GetPos(h, ox, oy, oz); },
            /*preserveEnumOrder=*/true);
        Check(outerCands.size() == 1 && outerCands[0] == 101 &&
              innerCands.size() == 1 && innerCands[0] == 202,
              "nested spatial queries across worlds keep caller-owned candidate sets isolated");
    }

    Arm(false);
}

int main() {
    MockWorld mock;
    auto fetch = [&](size_t &c, Handle *p) { return mock.Fetch(c, p); };

    // 1. Disarmed (standalone test fixtures): passes through directly every time.
    Arm(false);
    mock.worlds[0] = { 10, -20, 30 };
    {
        const auto &a = ReadHandles<Handle>(fetch);
        Check(a == mock.worlds[0], "disarmed passthrough preserves exact handles including negative handles");
        const int callsAfter1 = mock.sdkCalls;
        mock.worlds[0].push_back(40);
        const auto &b = ReadHandles<Handle>(fetch);
        Check(b.size() == 4 && mock.sdkCalls > callsAfter1,
              "disarmed mode always queries live SDK without needing lifecycle hooks");
    }

    // 2. Armed differential equivalence & counted-call reduction across 0, 1, 100, 500, 1000 handles
    Arm(true);
    for (int n : {0, 1, 100, 500, 1000}) {
        mock.worlds[0].clear();
        for (int i = 0; i < n; ++i) {
            // Mix positive and negative handles in non-sorted order to prove exact order preservation!
            const Handle h = (i & 1) ? -(10000 - i) : (500 + (i * 37) % 997 + i * 1000);
            mock.worlds[0].push_back(h);
        }
        mock.activeWorld = 0;
        mock.sdkCalls = 0;
        TakeStats();
        BeginTurn(0);

        for (int q = 0; q < 20; ++q) {
            std::vector<Handle> copy;
            CopyHandles(copy, fetch);
            Check(copy == mock.worlds[0], "cached snapshot equals exhaustive enumeration in exact order");
        }
        const Stats st = TakeStats();
        Check(st.builds == 1 && st.hits == 19,
              "20 queries in one turn execute exactly 1 SDK build and 19 O(1) cache hits");
        Check(mock.sdkCalls == (n == 0 ? 1 : 2),
              "raw GetAllGameObjectHandles invoked once per turn instead of 20 times");
    }

    // 3. Immediate mid-turn spawn / delete / handle-reuse visibility
    mock.worlds[0] = { 1, 2, 3 };
    mock.activeWorld = 0;
    BeginTurn(0);
    {
        std::vector<Handle> v;
        CopyHandles(v, fetch);
        Check(v.size() == 3, "initial 3 handles");

        // Mid-turn spawn triggers OnObjectAdded -> immediate visibility!
        mock.worlds[0].push_back(-99);
        OnObjectAdded(0);
        CopyHandles(v, fetch);
        Check(v.size() == 4 && v[3] == -99, "mid-turn AddObject is visible immediately");

        // Mid-turn delete triggers OnObjectDeleted -> immediate visibility!
        mock.worlds[0].erase(mock.worlds[0].begin() + 1); // remove 2
        OnObjectDeleted(0);
        CopyHandles(v, fetch);
        Check(v.size() == 3 && v[0] == 1 && v[1] == 3 && v[2] == -99,
              "mid-turn DeleteObject is visible immediately");

        // Handle reuse (delete 3, add 3 at tail)
        mock.worlds[0].erase(mock.worlds[0].begin() + 1);
        OnObjectDeleted(0);
        mock.worlds[0].push_back(3);
        OnObjectAdded(0);
        CopyHandles(v, fetch);
        Check(v.size() == 3 && v[0] == 1 && v[1] == -99 && v[2] == 3,
              "handle reuse preserves exact new enumeration order");
    }

    // 4. Multi-world isolation (world 0 vs prediction worlds 1 & 2)
    mock.worlds[0] = { 100, 101 };
    mock.worlds[1] = { 200, 201, 202 };
    mock.worlds[2] = { 300 };
    BeginTurn(0);
    mock.activeWorld = 0;
    Check(ReadHandles<Handle>(fetch) == mock.worlds[0], "world 0 snapshot built");
    BeginTurn(1);
    mock.activeWorld = 1;
    Check(ReadHandles<Handle>(fetch) == mock.worlds[1], "world 1 snapshot isolated from world 0");
    BeginTurn(2);
    mock.activeWorld = 2;
    Check(ReadHandles<Handle>(fetch) == mock.worlds[2], "world 2 snapshot isolated from worlds 0 and 1");
    // Switch back to world 0 without rebuilding: world 0 snapshot stays intact & separate!
    SetActiveWorld(0);
    mock.activeWorld = 0;
    const int callsBeforeW0 = mock.sdkCalls;
    Check(ReadHandles<Handle>(fetch) == mock.worlds[0] && mock.sdkCalls == callsBeforeW0,
          "prediction-world turns do not invalidate or overwrite world 0 snapshot");

    // 5. Re-entrancy safety: mid-loop AddObject + nested ReadHandles must not corrupt outer copy
    mock.worlds[0] = { 10, 20, 30 };
    BeginTurn(0);
    {
        std::vector<Handle> outer;
        CopyHandles(outer, fetch);
        int visited = 0;
        for (Handle h : outer) {
            ++visited;
            if (h == 20) {
                for (int k = 0; k < 500; ++k) mock.worlds[0].push_back(1000 + k);
                OnObjectAdded(0);
                const auto &nested = ReadHandles<Handle>(fetch);
                Check(nested.size() == 503, "nested query sees 500 mid-loop spawns");
            }
        }
        Check(visited == 3 && outer[0] == 10 && outer[1] == 20 && outer[2] == 30,
              "CopyHandles protects outer iteration from nested invalidation/reallocation");
    }

    // 6. Save/Load InvalidateAll clears every world
    InvalidateAll();
    const int callsBeforeReload = mock.sdkCalls;
    mock.worlds[0] = { 777 };
    Check(ReadHandles<Handle>(fetch) == mock.worlds[0] && mock.sdkCalls > callsBeforeReload,
          "InvalidateAll forces fresh enumeration after save/load or mission restart");

    Arm(false);
    TestPhase2SpatialDifferential();

    // 7. Phase III: Separated Membership, Classification Revisions, Spatial Updates & Multi-Class Isolation
    {
        SimWorld sw;
        sw.activeWorld = 0;
        for (int i = 0; i < 1000; ++i) {
            SimObject o{};
            o.h = 100 + i;
            o.craftOrPerson = (i < 250); // 250 craft/pilots, 750 static props/buildings
            o.alive = true;
            o.team = (i % 2) + 1;
            o.x = static_cast<float>((i % 50) * 20);
            o.z = static_cast<float>((i / 50) * 20);
            std::snprintf(o.cls, sizeof(o.cls), o.craftOrPerson ? "ivtank" : "ibpgen");
            sw.objects[0].push_back(o);
        }
        sw.RebuildLookup(0);
        auto fetchW = [&](size_t &c, Handle *p) { return sw.Fetch(c, p); };
        auto isCraft = [&](Handle h) { return sw.IsCraft(h); };
        auto isNonCraft = [&](Handle h) { return !sw.IsCraft(h); };
        auto getXZ = [&](Handle h, float &x, float &z) { float y = 0; return sw.GetPos(h, x, y, z); };

        Arm(true);
        BeginTurn(0);
        TakeStats();
        sw.ResetCounters();

        // Turn 0: initial build (1 membership build, 1 classification build, 1 spatial build)
        std::vector<Handle> cands;
        QuerySpatialCandidates<Handle>(100.f, 100.f, 150.f, cands, fetchW, isCraft, getXZ);
        Check(sw.isCraftCalls == 1000, "Phase III turn 0 classifies all 1000 handles once");

        // Multi-class isolation: querying MendableNonPerson must NOT poison CraftOrPerson!
        std::vector<Handle> bldCands;
        QuerySpatialCandidates<Handle>(100.f, 100.f, 150.f, bldCands, fetchW, isNonCraft, getXZ, false, SpatialClass::MendableNonPerson);
        Check(!bldCands.empty(), "Phase III MendableNonPerson lane returns buildings");
        for (Handle h : bldCands) Check(!sw.Find(h)->craftOrPerson, "Phase III MendableNonPerson contains only non-craft");
        std::vector<Handle> craftAgain;
        QuerySpatialCandidates<Handle>(100.f, 100.f, 150.f, craftAgain, fetchW, isCraft, getXZ, false, SpatialClass::CraftOrPerson);
        Check(craftAgain == cands, "Phase III CraftOrPerson lane completely unaffected by MendableNonPerson queries");

        // Same-turn InvalidateSpatial refreshes moving craft positions while reusing
        // the current turn's membership and named-lane classification!
        const std::uint64_t craftCallsBefore = sw.isCraftCalls;
        const std::uint64_t enumCallsBefore = sw.enumCalls;
        sw.objects[0][0].x = 700.f;
        sw.objects[0][0].z = 500.f;
        InvalidateSpatial(0);
        std::vector<Handle> moved;
        QuerySpatialCandidates<Handle>(700.f, 500.f, 50.f, moved, fetchW, isCraft, getXZ);
        Check(std::find(moved.begin(), moved.end(), sw.objects[0][0].h) != moved.end(),
              "same-turn InvalidateSpatial refreshes moving craft positions");
        const Stats stSpatial = TakeStats();
        Check(stSpatial.classificationHits == 1 && sw.isCraftCalls == craftCallsBefore && sw.enumCalls == enumCallsBefore,
              "same-turn InvalidateSpatial reuses same-turn membership and named-lane classification");

        // Audit IX P0-02: Authoritative turn boundary (both BeginTurn and BeginTurnStable)
        // conservatively refreshes membership and classification across turns so equal-count
        // replacements, missed callbacks, enumeration-order changes, and predicate flips can
        // never produce stale results.
        sw.objects[0][0].x = 900.f;
        BeginTurnStable(0, sw.objects[0].size());
        QuerySpatialCandidates<Handle>(900.f, 500.f, 50.f, moved, fetchW, isCraft, getXZ);
        const Stats stTurn = TakeStats();
        Check(stTurn.builds == 1 && stTurn.classificationBuilds == 1 &&
              std::find(moved.begin(), moved.end(), sw.objects[0][0].h) != moved.end(),
              "Audit IX P0-02 BeginTurnStable conservatively refreshes authoritative membership and classification");
        Arm(false);
    }

    // 8. Audit IX P0-02 Exact Reproducer & Adversarial Suite:
    //    - Exact reproducer: predicate flip without count change + equal-count handle replacement
    //    - Missed AddObject/DeleteObject callbacks with equal handle count
    //    - Handle generation reuse with equal count
    //    - Enumeration-order changes with identical handle set & count
    //    - Mid-turn InvalidateClassification
    //    - SpatialClass::Custom same-turn isolation (incompatible predicates must NOT share spatial index)
    {
        // 8a. Exact Audit IX P0-02 reproducer
        Index idx;
        idx.Arm(true);
        idx.BeginTurn(0);

        bool eligible = false;
        int handle = 1;
        std::vector<int> out;
        auto fetch1 = [&](size_t &n, int *p) { n = 1; if (p) *p = handle; return true; };
        auto pred1 = [&](int h) { return eligible && h == handle; };
        auto pos1 = [](int, float &x, float &z) { x = z = 0.f; return true; };

        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.empty(), "P0-02 reproducer step 1: count=0");

        eligible = true;
        idx.BeginTurnStable(0, 1);
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.size() == 1 && out[0] == 1, "P0-02 reproducer step 2: predicate flip visible after BeginTurnStable");

        idx.BeginTurn(0);
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.size() == 1 && out[0] == 1, "P0-02 reproducer step 3: count=1 handle=1");

        handle = 2;
        idx.BeginTurnStable(0, 1);
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.size() == 1 && out[0] == 2, "P0-02 reproducer step 4: equal-count replacement visible after BeginTurnStable");

        idx.BeginTurn(0);
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.size() == 1 && out[0] == 2, "P0-02 reproducer step 5: count=1 handle=2");

        // 8b. Mid-turn classification change via InvalidateClassification (e.g. SetMaxHealth 0 -> 100)
        eligible = false;
        idx.InvalidateClassification(0);
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetch1, pred1, pos1);
        Check(out.empty(), "P0-02 mid-turn InvalidateClassification refreshes named-lane eligibility immediately");
    }
    {
        // 8c. Handle generation reuse + enumeration-order change with identical count & preserveEnumOrder=true
        Index idx;
        idx.Arm(true);
        std::vector<int> live = { 0x00100001, 0x00100002, 0x00100003 };
        auto fetchM = [&](size_t &n, int *p) {
            n = live.size();
            if (p) for (size_t i = 0; i < n; ++i) p[i] = live[i];
            return true;
        };
        auto allOk = [](int) { return true; };
        auto posZero = [](int, float &x, float &z) { x = z = 0.f; return true; };

        idx.BeginTurn(0);
        std::vector<int> out;
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetchM, allOk, posZero, /*preserveEnumOrder=*/true);
        Check(out == std::vector<int>({ 0x00100001, 0x00100002, 0x00100003 }), "initial enum order preserved");

        // Same count (3), same masked IDs, new generation on slot 2 + reversed enum order, missed callbacks!
        live = { 0x00100003, 0x00200002, 0x00100001 };
        idx.BeginTurnStable(0, live.size());
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, out, fetchM, allOk, posZero, /*preserveEnumOrder=*/true);
        Check(out == std::vector<int>({ 0x00100003, 0x00200002, 0x00100001 }),
              "P0-02 generation reuse and enumeration-order change with equal count reflected immediately");
    }
    {
        // 8d. SpatialClass::Custom same-turn isolation contract:
        //     Two incompatible custom predicates within the SAME turn must NEVER share a cached
        //     spatial index, must NOT poison CraftOrPerson or MendableNonPerson lanes, and still
        //     reuse the current turn's handle snapshot.
        Index idx;
        idx.Arm(true);
        std::vector<int> live = { 10, 11, 12, 13, 14, 15 };
        int fetchCalls = 0;
        auto fetchM = [&](size_t &n, int *p) {
            ++fetchCalls;
            n = live.size();
            if (p) for (size_t i = 0; i < n; ++i) p[i] = live[i];
            return true;
        };
        auto posZero = [](int, float &x, float &z) { x = z = 0.f; return true; };

        idx.BeginTurn(0);
        std::vector<int> craftOut, customEven, customOdd, customSmall, craftAfter;
        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, craftOut, fetchM, [](int h) { return h >= 13; }, posZero, true, SpatialClass::CraftOrPerson);
        Check(craftOut == std::vector<int>({ 13, 14, 15 }), "CraftOrPerson lane built");
        const int fetchAfterCraft = fetchCalls;

        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, customEven, fetchM, [](int h) { return (h % 2) == 0; }, posZero, true, SpatialClass::Custom);
        Check(customEven == std::vector<int>({ 10, 12, 14 }), "Custom lane predicate A returns exact even handles");

        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, customOdd, fetchM, [](int h) { return (h % 2) != 0; }, posZero, true, SpatialClass::Custom);
        Check(customOdd == std::vector<int>({ 11, 13, 15 }), "Custom lane predicate B in SAME turn does NOT reuse predicate A spatial index");

        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, customSmall, fetchM, [](int h) { return h == 10; }, posZero, true, SpatialClass::Custom);
        Check(customSmall == std::vector<int>({ 10 }), "Custom lane predicate C in SAME turn returns exact singleton");

        idx.QuerySpatialCandidates(0.f, 0.f, 20.f, craftAfter, fetchM, [](int h) { return h >= 13; }, posZero, true, SpatialClass::CraftOrPerson);
        Check(craftAfter == craftOut, "CraftOrPerson lane remains isolated and intact after Custom queries");
        Check(fetchCalls == fetchAfterCraft, "Custom queries reuse same-turn handle snapshot without redundant SDK enumerations");
    }

    std::printf("PASS: %d Wave 2 + Phase II + Audit IX WorldObjectIndex differential, adversarial, isolation & call-reduction checks\n", gChecks);
    return 0;
}
