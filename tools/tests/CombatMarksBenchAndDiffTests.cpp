// P1-A02 / P1-A03 / P1-A04 Differential Correctness Tests & Release Benchmarks.
// Compares the optimized vrv::combatvisuals::Marks implementation against the
// exact pre-optimization ReferenceMarks (std::map + eager RecomputeCellBounds +
// flat attached_ vector) across all required workloads, distributions, and scales.
#include "CombatVisuals.h"
#include "CombatVisualGeometry.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <tuple>
#include <unordered_map>
#include <vector>

using namespace vrv::combatvisuals;

namespace {

int gChecks = 0;
void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL CombatMarksBenchAndDiffTests: %s\n", why);
        std::exit(1);
    }
}

// Exact copy of pre-optimization Marks for differential parity & A/B benchmarking.
class ReferenceMarks {
    using Cell = std::pair<int, int>;
    struct CellBucket {
        int head = -1;
        int terrainCount = 0;
        float minY = 1e30f, maxY = -1e30f, maxRadius = 0.f;
        bool hasGrid = false;
    };
    std::vector<Mark> slots_;
    std::vector<int> free_;
    std::map<Cell, CellBucket> cells_;
    std::vector<int> attached_;
    using DensityKey = std::tuple<int, int, int, int, int, int, int, int>;
    struct DensityHash {
        size_t operator()(const DensityKey &k) const noexcept {
            size_t h = static_cast<size_t>(std::get<0>(k));
            const auto mix = [&](int v) { h ^= static_cast<size_t>(v) + 0x9e3779b9u + (h << 6) + (h >> 2); };
            mix(std::get<1>(k)); mix(std::get<2>(k)); mix(std::get<3>(k)); mix(std::get<4>(k));
            mix(std::get<5>(k)); mix(std::get<6>(k)); mix(std::get<7>(k));
            return h;
        }
    };
    std::unordered_map<DensityKey, int, DensityHash> density_;
    mutable std::vector<std::pair<float, int>> order_;
    int oldest_ = -1, newest_ = -1, count_ = 0;
    mutable std::uint64_t boundsRecomputes_ = 0;
    mutable std::uint64_t boundsVisitedMarks_ = 0;

    static Cell At(Point p) { return { static_cast<int>(std::floor(p.x / 32)), static_cast<int>(std::floor(p.z / 32)) }; }
    void RecomputeCellBounds(CellBucket &b) const {
        ++boundsRecomputes_;
        b.terrainCount = 0; b.minY = 1e30f; b.maxY = -1e30f; b.maxRadius = 0.f; b.hasGrid = false;
        for (int cur = b.head; cur >= 0; cur = slots_[cur].cellNext) {
            ++boundsVisitedMarks_;
            const auto &m = slots_[cur];
            if (m.parent) continue;
            ++b.terrainCount;
            if (m.point.y < b.minY) b.minY = m.point.y;
            if (m.point.y > b.maxY) b.maxY = m.point.y;
            if (m.radius > b.maxRadius) b.maxRadius = m.radius;
            if (m.grid) b.hasGrid = true;
        }
    }
    static DensityKey DensityAt(const Mark &m) {
        const Point p = m.parent ? m.localPoint : m.point, n = m.parent ? m.localNormal : m.normal;
        float cell = m.decal ? 1.f : .5f; int level = 0;
        while (cell < m.radius && cell < 16) { cell *= 2; ++level; }
        int face = 0; if (std::fabs(n.y) > std::fabs(n.x)) face = 1;
        if (std::fabs(n.z) > (face ? std::fabs(n.y) : std::fabs(n.x))) face = 2;
        const float component = face == 0 ? n.x : face == 1 ? n.y : n.z;
        return { m.ParentHandle(), static_cast<int>(m.profile) * 8 + m.decal * 2 + (m.metal ? 1 : 0), level,
            static_cast<int>(std::floor(p.x / cell)), static_cast<int>(std::floor(p.y / cell)), static_cast<int>(std::floor(p.z / cell)),
            2 * face + (component < 0 ? 1 : 0), m.skinTriangle };
    }
    void TouchAge(int id, double born) {
        auto &old = slots_[id];
        if (born <= old.born) return;
        old.born = born;
        if (id != newest_) {
            if (old.older >= 0) slots_[old.older].newer = old.newer; else oldest_ = old.newer;
            if (old.newer >= 0) slots_[old.newer].older = old.older;
            old.older = newest_; old.newer = -1; slots_[newest_].newer = id; newest_ = id;
        }
    }
public:
    int Count() const { return count_; }
    int Attached() const { return static_cast<int>(attached_.size()); }
    size_t Allocated() const { return slots_.size(); }
    std::uint64_t BoundsRecomputes() const { return boundsRecomputes_; }
    std::uint64_t BoundsVisitedMarks() const { return boundsVisitedMarks_; }
    void ResetStats() const { boundsRecomputes_ = boundsVisitedMarks_ = 0; }
    void Clear() { slots_.clear(); free_.clear(); cells_.clear(); attached_.clear(); density_.clear(); order_.clear(); oldest_ = newest_ = -1; count_ = 0; }
    int DropParent(unsigned parent) {
        if (!parent) return 0;
        std::vector<int> gone;
        for (int id : attached_) if (slots_[id].parent == parent) gone.push_back(id);
        for (int id : gone) Remove(id);
        return static_cast<int>(gone.size());
    }
    void Remove(int id) {
        if (id < 0 || static_cast<size_t>(id) >= slots_.size() || !slots_[id].active) return;
        auto &m = slots_[id]; const auto cell = At(m.point);
        if (m.sparse) { const auto at = density_.find(DensityAt(m)); if (at != density_.end() && at->second == id) density_.erase(at); }
        const auto at = cells_.find(cell);
        if (m.cellPrev >= 0) slots_[m.cellPrev].cellNext = m.cellNext;
        else if (at != cells_.end()) at->second.head = m.cellNext;
        if (m.cellNext >= 0) slots_[m.cellNext].cellPrev = m.cellPrev;
        if (at != cells_.end()) {
            auto &b = at->second;
            if (b.head < 0) cells_.erase(at);
            else if (!m.parent) {
                --b.terrainCount;
                if (b.terrainCount <= 0 || m.point.y <= b.minY || m.point.y >= b.maxY || m.radius >= b.maxRadius || m.grid)
                    RecomputeCellBounds(b);
            }
        }
        if (m.older >= 0) slots_[m.older].newer = m.newer; else oldest_ = m.newer;
        if (m.newer >= 0) slots_[m.newer].older = m.older; else newest_ = m.older;
        if (m.parentGroup >= 0) {
            const int last = attached_.back();
            attached_[m.parentGroup] = last;
            slots_[last].parentGroup = m.parentGroup;
            attached_.pop_back();
            m.parentGroup = -1;
        }
        m.active = false; free_.push_back(id); --count_;
    }
    void Expire(double now, float life) { while (oldest_ >= 0 && now - slots_[oldest_].born >= life) Remove(oldest_); }
    bool Push(Mark mark, int capacity) {
        if (capacity < 1 || capacity > 1048576 || !Finite(mark.point) || !Unit(mark.normal) ||
            !std::isfinite(mark.born) || mark.born < 0 || !std::isfinite(mark.radius) || mark.radius <= 0) return false;
        if (std::fabs(mark.point.x) > 1000000 || std::fabs(mark.point.z) > 1000000) return false;
        while (count_ >= capacity) Remove(oldest_);
        int id;
        if (free_.empty()) { id = static_cast<int>(slots_.size()); slots_.push_back({}); }
        else { id = free_.back(); free_.pop_back(); }
        const auto cell = At(mark.point); auto &bucket = cells_[cell];
        mark.cellPrev = -1; mark.cellNext = bucket.head; if (mark.cellNext >= 0) slots_[mark.cellNext].cellPrev = id;
        mark.older = newest_; mark.newer = -1; mark.active = true; mark.sparse = false;
        if (mark.parent) { mark.parentGroup = static_cast<int>(attached_.size()); attached_.push_back(id); } else mark.parentGroup = -1;
        if (newest_ >= 0) slots_[newest_].newer = id; else oldest_ = id;
        newest_ = id; slots_[id] = mark; bucket.head = id;
        if (!mark.parent) {
            ++bucket.terrainCount;
            if (mark.point.y < bucket.minY) bucket.minY = mark.point.y;
            if (mark.point.y > bucket.maxY) bucket.maxY = mark.point.y;
            if (mark.radius > bucket.maxRadius) bucket.maxRadius = mark.radius;
            if (mark.grid) bucket.hasGrid = true;
        }
        ++count_; return true;
    }
    bool PushSparse(Mark mark, int capacity) {
        const Point point = mark.parent ? mark.localPoint : mark.point, normal = mark.parent ? mark.localNormal : mark.normal;
        if (capacity < 1 || capacity > 1048576 || !Finite(point) || !Finite(normal) || !Finite(mark.point) || !std::isfinite(mark.radius) || mark.radius <= 0 ||
            !std::isfinite(mark.born) || mark.born < 0 || std::fabs(point.x) > 1e6f || std::fabs(point.y) > 1e6f || std::fabs(point.z) > 1e6f || !Unit(mark.normal)) return false;
        const auto key = DensityAt(mark); const auto at = density_.find(key);
        if (at != density_.end()) { TouchAge(at->second, mark.born); return true; }
        if (!Push(mark, (std::min)(capacity, 16384))) return false;
        slots_[newest_].sparse = true; density_.emplace(key, newest_); return true;
    }
    template<class Visit, class CellAccept> void Nearby(Point camera, float range, Visit visit, CellAccept acceptCell) const {
        for (int id : attached_) if (!visit(id, slots_[id])) return;
        if (!Finite(camera) || !std::isfinite(range) || range <= 0) return;
        const float square = range * range;
        order_.clear();
        const auto consider = [&](const std::pair<const Cell, CellBucket> &cell) {
            const auto &b = cell.second;
            if (b.terrainCount <= 0) return;
            const float x = static_cast<float>(cell.first.first * 32), z = static_cast<float>(cell.first.second * 32);
            const float dx = (std::max)({ x - camera.x, 0.f, camera.x - (x + 32) }), dz = (std::max)({ z - camera.z, 0.f, camera.z - (z + 32) });
            const float d = dx * dx + dz * dz;
            if (d <= square && acceptCell(x, b.minY, z, x + 32.f, b.maxY, z + 32.f, b.maxRadius, b.hasGrid, b.terrainCount))
                order_.emplace_back(d, b.head);
        };
        const double columns = 2 * std::ceil(static_cast<double>(range) / 32) + 2;
        if (std::fabs(camera.x) <= 2e6f && std::fabs(camera.z) <= 2e6f && range <= 2e6f && columns < static_cast<double>(cells_.size())) {
            const int x0 = static_cast<int>(std::floor((camera.x - range) / 32)), x1 = static_cast<int>(std::floor((camera.x + range) / 32));
            const int z0 = static_cast<int>(std::floor((camera.z - range) / 32)), z1 = static_cast<int>(std::floor((camera.z + range) / 32));
            for (int x = x0; x <= x1; ++x)
                for (auto at = cells_.lower_bound({ x, z0 }); at != cells_.end() && at->first.first == x && at->first.second <= z1; ++at) consider(*at);
        } else for (const auto &cell : cells_) consider(cell);
        std::sort(order_.begin(), order_.end());
        for (const auto &cell : order_)
            for (int id = cell.second; id >= 0; id = slots_[id].cellNext) {
                const auto &m = slots_[id];
                const float px = m.point.x - camera.x, pz = m.point.z - camera.z;
                if (!m.parent && px * px + pz * pz <= square) if (!visit(id, m)) return;
            }
    }
};

struct VisitRec { int id; unsigned seed; unsigned parent; };
struct CellAcceptRec { float x0, y0, z0, x1, y1, z1, maxR; bool hasGrid; int terrainCount; };
struct ParentAcceptRec { unsigned parent; int parentHandle, count; float maxRadius; };

void VerifyExactFullParity(const ReferenceMarks &ref, const Marks &opt, Point cam, float range, const DecalClip &clip, const char *label) {
    Check(ref.Count() == opt.Count(), label);
    Check(ref.Attached() == opt.Attached(), label);
    Check(ref.Allocated() == opt.Allocated(), label);
    std::vector<VisitRec> refAll, optAll;
    const auto accept = [&](float x0, float y0, float z0, float x1, float y1, float z1, float maxR, bool hasGrid, int) {
        if (!clip.valid) return true;
        const float pad = (std::max)(DecalBound(maxR, hasGrid), maxR * kATLAS_QUAD + .25f);
        return !clip.OutsideBox(x0 - pad, y0 - pad, z0 - pad, x1 + pad, y1 + pad, z1 + pad);
    };
    ref.Nearby(cam, range, [&](int id, const Mark &m) {
        refAll.push_back({ id, m.seed, m.parent });
        return true;
    }, accept);
    opt.Nearby(cam, range, [&](int id, const Mark &m) {
        optAll.push_back({ id, m.seed, m.parent });
        return true;
    }, accept);

    // Raw ordered sequence comparison: NEVER sort attached marks before comparing!
    Check(refAll.size() == optAll.size(), label);
    for (size_t i = 0; i < refAll.size(); ++i) {
        Check(refAll[i].id == optAll[i].id && refAll[i].seed == optAll[i].seed && refAll[i].parent == optAll[i].parent, label);
    }

    // Also verify early visitor termination under fixed small mark budgets!
    for (int budget : { 1, 2, 5, 17, 64 }) {
        std::vector<VisitRec> refCut, optCut;
        int rn = 0, on = 0;
        ref.Nearby(cam, range, [&](int id, const Mark &m) {
            refCut.push_back({ id, m.seed, m.parent });
            return ++rn < budget;
        }, accept);
        opt.Nearby(cam, range, [&](int id, const Mark &m) {
            optCut.push_back({ id, m.seed, m.parent });
            return ++on < budget;
        }, accept);
        Check(refCut.size() == optCut.size(), label);
        for (size_t i = 0; i < refCut.size(); ++i) {
            Check(refCut[i].id == optCut[i].id && refCut[i].seed == optCut[i].seed && refCut[i].parent == optCut[i].parent, label);
        }
    }
}

Mark MakeMark(unsigned seed, float x, float y, float z, double born, float r, bool grid, unsigned parent = 0, int fullHandle = 0) {
    Mark m;
    m.point = { x, y, z };
    m.normal = { 0, 1, 0 };
    m.localPoint = { 0.5f, 0.2f, 0.3f };
    m.localNormal = { 0, 1, 0 };
    m.born = born;
    m.radius = r;
    m.seed = seed;
    m.grid = grid;
    m.decal = grid ? kSCORCH_MARK : 0;
    m.parent = parent;
    m.parentHandle = fullHandle;
    return m;
}

double MedianMs(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}
double P95Ms(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    return v[(v.size() * 95) / 100];
}

void RunDifferentialSuite() {
    const float identity[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    const float perspective[16] = { 1,0,0,0, 0,2,0,0, 0,0,0,1, 0,0,.01f,0 };
    const DecalClip clip(identity, perspective);
    const DecalClip noClip{};

    // 1. Differential parity across dense, sparse, flat, grid, simultaneous expiration,
    //    capacity eviction, parent deletion, mass repair, and mixed active/expired marks.
    for (int n : { 100, 1000, 5000 }) {
        for (int mode = 0; mode < 4; ++mode) {
            // mode 0: dense flat terrain, 1: dense terrain-grid, 2: sparse mixed, 3: parents + ground
            ReferenceMarks ref;
            Marks opt;
            std::mt19937 rng(1337u + static_cast<unsigned>(n * 17 + mode));
            for (int i = 0; i < n; ++i) {
                const float x = (mode < 2) ? static_cast<float>(rng() % 30) : static_cast<float>(int(rng() % 2000) - 1000);
                const float z = (mode < 2) ? static_cast<float>(rng() % 30) : static_cast<float>(int(rng() % 2000) - 1000);
                const float y = (mode == 0) ? 10.f : static_cast<float>(rng() % 40) * 0.5f;
                const bool grid = (mode == 1) || (mode >= 2 && (i % 3 == 0));
                const unsigned parent = (mode == 3 && (i % 4 == 0)) ? static_cast<unsigned>((i % 20) + 1) : 0u;
                const int fullH = parent ? static_cast<int>(parent | (0x300000u)) : 0;
                const double born = (i < n / 2) ? 10.0 : (10.0 + (i - n / 2) * 0.01);
                const float r = 0.25f + static_cast<float>(rng() % 10) * 0.2f;
                const Mark m = MakeMark(static_cast<unsigned>(i + 1), x, y, z, born, r, grid, parent, fullH);
                Check(ref.Push(m, n) == opt.Push(m, n), "diff push parity");
            }
            VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "post-push frustum parity");
            VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 2000.f, noClip, "post-push full parity");

            // Simultaneous expiration of first half (mixed active & expired)
            ref.Expire(610.0, 600.f);
            opt.Expire(610.0, 600.f);
            VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "post-simultaneous-expire parity");

            // Mass repair / parent deletion
            if (mode == 3) {
                for (unsigned p = 1; p <= 10; ++p) {
                    Check(ref.DropParent(p) == opt.DropParent(p), "drop parent count parity");
                }
                VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "post-mass-repair parity");
            }

            // Capacity eviction (shrink capacity sharply)
            const int smaller = (std::max)(16, n / 8);
            const Mark extra = MakeMark(999999u, 5.f, 10.f, 5.f, 700.0, 1.5f, true);
            Check(ref.Push(extra, smaller) == opt.Push(extra, smaller), "capacity eviction push parity");
            VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "post-capacity-evict parity");

            // Expire all remaining
            ref.Expire(2000.0, 600.f);
            opt.Expire(2000.0, 600.f);
            Check(ref.Count() == 0 && opt.Count() == 0 && opt.RegionCount() == 0 && opt.ParentGroupCount() == 0,
                  "full expire leaves zero marks, zero regions, zero parent groups");
        }
    }

    // 2. Generation-safe parent identity test (P1-A03):
    //    Two handles sharing masked 20-bit id 42 but different generation bits!
    {
        Marks m;
        const int hGen1 = 0x0010002a; // masked = 42, gen = 1
        const int hGen2 = 0x0020002a; // masked = 42, gen = 2
        for (int i = 0; i < 5; ++i) {
            Check(m.Push(MakeMark(100u + i, 0, 0, 0, 1.0 + i, 0.3f, false, 42u, hGen1), 64), "push gen1");
            Check(m.Push(MakeMark(200u + i, 0, 0, 0, 1.0 + i, 0.3f, false, 42u, hGen2), 64), "push gen2");
        }
        Check(m.ParentGroupCount() == 2 && m.Attached() == 10, "distinct generations form separate parent groups");
        // Drop only gen1 -> gen2 survives intact!
        Check(m.DropParentHandle(hGen1) == 5 && m.Attached() == 5 && m.ParentGroupCount() == 1,
              "DropParentHandle removes only exact generation");
        std::vector<unsigned> seenSeeds;
        m.Nearby({ 0, 0, 0 }, 100.f, [&](int, const Mark &mk) { seenSeeds.push_back(mk.seed); return true; });
        // Initial attached_: [100, 200, 101, 201, 102, 202, 103, 203, 104, 204]
        // Exact legacy swap-and-pop of gen1 (100..104) yields: [204, 200, 202, 201, 203]
        Check(seenSeeds == std::vector<unsigned>({ 204u, 200u, 202u, 201u, 203u }),
              "DropParentHandle preserves exact legacy swap-and-pop order for surviving generation");
        // DropParent(masked) still drops any remaining generations for that masked id.
        Check(m.DropParent(42u) == 5 && m.Attached() == 0 && m.ParentGroupCount() == 0, "DropParent(masked) cleans remaining");
    }

    // 3. Parent-level conservative rejection (P1-A03) and camera coherence (P1-A04)
    {
        Marks m;
        for (unsigned p = 1; p <= 10; ++p) {
            for (int k = 0; k < 50; ++k) {
                Check(m.Push(MakeMark(p * 1000u + k, 10.f, 0.f, 20.f, 1.0, 0.3f, false, p, static_cast<int>(p | 0x100000u)), 4096), "push parent marks");
            }
        }
        for (int i = 0; i < 500; ++i) {
            Check(m.Push(MakeMark(90000u + i, static_cast<float>((i % 20) * 16 - 160), 0.f, static_cast<float>((i / 20) * 16 + 10), 1.0, 1.0f, true), 4096), "push ground marks");
        }
        m.ResetStats();
        int visitedAttached = 0, visitedGround = 0;
        const auto acceptCell = [&](float x0, float y0, float z0, float x1, float y1, float z1, float maxR, bool hasGrid, int) {
            const float pad = (std::max)(DecalBound(maxR, hasGrid), maxR * kATLAS_QUAD + .25f);
            return !clip.OutsideBox(x0 - pad, y0 - pad, z0 - pad, x1 + pad, y1 + pad, z1 + pad);
        };
        const auto acceptParent = [&](unsigned parent, int, int, float) { return parent == 1u; }; // only 1 of 10 parents visible!
        m.Nearby({ 0, 5, 0 }, 600.f, [&](int, const Mark &mk) {
            if (mk.parent) ++visitedAttached; else ++visitedGround;
            return true;
        }, acceptCell, acceptParent, 0x12345678ULL);
        Check(visitedAttached == 50 && m.ParentRejects() == 450, "parent-level rejection skips 9 offscreen parents (450 marks) in O(1)");
        const int groundFirst = visitedGround;
        visitedGround = 0;
        m.Nearby({ 0, 5, 0 }, 600.f, [&](int, const Mark &mk) {
            if (!mk.parent) ++visitedGround;
            return true;
        }, acceptCell, acceptParent, 0x12345678ULL);
        Check(visitedGround == groundFirst && m.CoherenceHits() == 1, "camera coherence reuses sorted cell list identically");
    }

    // 4. Audit IX P0-01 Exact Reproducer + Adversarial Raw-Order Differential Suite:
    //    Interleaved parent insertion, parent removal, slot reuse, group swap-and-pop
    //    inversion, generation reuse, repair, mixed ground+attached, early termination,
    //    small draw budgets, overlapping transparent surfaces, and lazy acceptParent.
    {
        // 4a. Exact Audit IX P0-01 reproducer
        ReferenceMarks ref;
        Marks opt;
        for (int i = 1; i <= 3; ++i) {
            Mark x;
            x.seed = static_cast<unsigned>(i);
            x.parent = (i == 2) ? 2u : 1u;
            x.parentHandle = static_cast<int>(0x100000u | x.parent);
            x.born = i;
            x.radius = .3f;
            x.point = { 0, 0, 0 };
            x.normal = { 0, 1, 0 };
            Check(ref.Push(x, 64) && opt.Push(x, 64), "P0-01 reproducer push");
        }
        std::vector<unsigned> fullSeeds, budgetSeeds;
        opt.Nearby({ 0, 0, 0 }, 100.f, [&](int, const Mark &x) { fullSeeds.push_back(x.seed); return true; });
        Check(fullSeeds == std::vector<unsigned>({ 1u, 2u, 3u }), "P0-01 reproducer full visitation == 1 2 3");
        int n = 0;
        opt.Nearby({ 0, 0, 0 }, 100.f, [&](int, const Mark &x) { budgetSeeds.push_back(x.seed); return ++n < 2; });
        Check(budgetSeeds == std::vector<unsigned>({ 1u, 2u }), "P0-01 reproducer 2-mark budget == 1 2");
        VerifyExactFullParity(ref, opt, { 0, 0, 0 }, 100.f, noClip, "P0-01 reproducer exact parity");
    }
    {
        // 4b. Swap-and-pop internal order inversion within a parent group before DropParent:
        //     [A(p1), B(p2), C(p1), D(p1), E(p3), F(p4), G(p5)] -> Remove(A) swaps G->0,
        //     Remove(B) swaps F->1, etc.; plus explicit inversion [A(p1), E(p3), C(p1), D(p1)]
        //     -> Remove(A) swaps D(p1) to pos 0 ahead of C(p1) at pos 2, then push F(p4), G(p5),
        //     then DropParent(p1) -> must remove D first then C, matching ReferenceMarks bit-for-bit!
        ReferenceMarks ref;
        Marks opt;
        auto pushBoth = [&](unsigned seed, unsigned parent, int fullH, double born, bool ground = false) {
            Mark mk = MakeMark(seed, ground ? static_cast<float>(seed % 15) : 0.f, 0.f, ground ? 10.f : 0.f, born, 0.4f, ground, parent, fullH);
            Check(ref.Push(mk, 256) == opt.Push(mk, 256), "swap-and-pop push parity");
        };
        pushBoth(10, 1, 0x100001, 1.0); // id 0: A(p1)
        pushBoth(20, 3, 0x100003, 2.0); // id 1: E(p3)
        pushBoth(30, 1, 0x100001, 3.0); // id 2: C(p1)
        pushBoth(40, 1, 0x100001, 4.0); // id 3: D(p1)
        // Remove id 0 -> D(p1) swaps into pos 0 ahead of C(p1) at pos 2!
        ref.Remove(0); opt.Remove(0);
        VerifyExactFullParity(ref, opt, { 0, 0, 0 }, 200.f, noClip, "post-inversion Remove(0) parity");
        // Push F(p4), G(p5) (reusing slot 0!) + overlapping transparent surfaces + ground marks
        pushBoth(50, 4, 0x100004, 5.0);
        pushBoth(60, 5, 0x100005, 6.0);
        pushBoth(70, 0, 0, 7.0, true);
        pushBoth(80, 0, 0, 8.0, true);
        VerifyExactFullParity(ref, opt, { 0, 0, 0 }, 200.f, noClip, "post-slot-reuse + ground parity");
        // Now DropParent(1) while D(p1) is at pos 0 and C(p1) is at pos 2:
        Check(ref.DropParent(1) == opt.DropParent(1), "inverted DropParent count parity");
        VerifyExactFullParity(ref, opt, { 0, 0, 0 }, 200.f, noClip, "post-inverted DropParent(1) exact swap-and-pop parity");
    }
    {
        // 4c. Heavy randomized adversarial sequence: interleaved parents, slot reuse,
        //     individual removes, partial expirations, mass repairs, overlapping transparent
        //     surfaces, mixed ground + attached, small draw budgets, and conservative rejection!
        ReferenceMarks ref;
        Marks opt;
        std::mt19937 rng(0xA0D1709u);
        double t = 1.0;
        unsigned seed = 1;
        for (int step = 0; step < 400; ++step) {
            t += 0.25;
            const int op = static_cast<int>(rng() % 10);
            if (op < 5) {
                // Push attached (interleaved parents 1..12, overlapping at same coords) or ground
                const bool attached = (rng() % 3) != 0;
                const unsigned parent = attached ? static_cast<unsigned>((rng() % 12) + 1) : 0u;
                const int fullH = parent ? static_cast<int>(parent | 0x100000u) : 0;
                const float x = attached ? 0.f : static_cast<float>(int(rng() % 200) - 100);
                const float z = attached ? 0.f : static_cast<float>(int(rng() % 200) - 100);
                const Mark mk = MakeMark(seed++, x, 0.f, z, t, 0.3f + (rng() % 5) * 0.2f, !attached && (rng() % 2 == 0), parent, fullH);
                Check(ref.Push(mk, 128) == opt.Push(mk, 128), "adversarial push");
            } else if (op < 7) {
                // Random slot remove (triggers swap-and-pop + slot reuse!)
                if (ref.Allocated() > 0) {
                    const int id = static_cast<int>(rng() % ref.Allocated());
                    ref.Remove(id);
                    opt.Remove(id);
                }
            } else if (op < 9) {
                // Repair / parent death
                const unsigned p = static_cast<unsigned>((rng() % 12) + 1);
                Check(ref.DropParent(p) == opt.DropParent(p), "adversarial DropParent");
            } else {
                // Partial expire
                ref.Expire(t, 12.f);
                opt.Expire(t, 12.f);
            }
            if ((step % 25) == 0) {
                VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "adversarial step parity");
            }
        }
        VerifyExactFullParity(ref, opt, { 0, 5, -10 }, 600.f, clip, "adversarial final parity");

        // Conservative parent rejection vs fixed draw budget:
        // Rejected parents (odd parent IDs) must NOT consume budget and must NOT alter
        // the exact ordered sequence of visible marks compared to ReferenceMarks!
        for (int budget : { 1, 2, 4, 8, 25 }) {
            std::vector<VisitRec> refVis, optVis;
            int refUsed = 0, optUsed = 0;
            ref.Nearby({ 0, 5, -10 }, 600.f, [&](int id, const Mark &mk) {
                if (mk.parent && (mk.parent & 1u)) return true; // rejected parent does NOT consume budget
                refVis.push_back({ id, mk.seed, mk.parent });
                return ++refUsed < budget;
            }, [](float, float, float, float, float, float, float, bool, int) { return true; });

            int acceptCalls = 0;
            opt.Nearby({ 0, 5, -10 }, 600.f, [&](int id, const Mark &mk) {
                optVis.push_back({ id, mk.seed, mk.parent });
                return ++optUsed < budget;
            }, [](float, float, float, float, float, float, float, bool, int) { return true; },
            [&](unsigned parent, int, int, float) {
                ++acceptCalls;
                return (parent & 1u) == 0u;
            });
            Check(refVis.size() == optVis.size(), "budgeted conservative rejection count parity");
            for (size_t i = 0; i < refVis.size(); ++i) {
                Check(refVis[i].id == optVis[i].id && refVis[i].seed == optVis[i].seed && refVis[i].parent == optVis[i].parent,
                      "budgeted conservative rejection exact raw order parity");
            }
        }

        // Lazy acceptParent verification on early exit:
        // Parents that ONLY appear after the early-exit cutoff must NEVER invoke acceptParent!
        Marks lazyM;
        for (unsigned p = 1; p <= 20; ++p) {
            Check(lazyM.Push(MakeMark(p, 0, 0, 0, 1.0, 0.3f, false, p, static_cast<int>(p | 0x100000u)), 64), "lazy push");
        }
        int lazyAcceptCalls = 0;
        int lazySeen = 0;
        lazyM.Nearby({ 0, 0, 0 }, 100.f, [&](int, const Mark &) { return ++lazySeen < 2; },
            [](float, float, float, float, float, float, float, bool, int) { return true; },
            [&](unsigned, int, int, float) { ++lazyAcceptCalls; return true; });
        Check(lazySeen == 2 && lazyAcceptCalls == 2, "early exit evaluates acceptParent lazily only for reached parents");
    }
    {
        // 4d. Generation reuse interleaved with other parents:
        //     DropParentHandle drops only exact generation while preserving exact order of survivors.
        Marks m;
        const int hGen1 = 0x0010002a;
        const int hGen2 = 0x0020002a;
        const int hOther = 0x00100007;
        Check(m.Push(MakeMark(1, 0, 0, 0, 1.0, 0.3f, false, 42u, hGen1), 64), "gen1 a");
        Check(m.Push(MakeMark(2, 0, 0, 0, 2.0, 0.3f, false, 7u, hOther), 64), "other a");
        Check(m.Push(MakeMark(3, 0, 0, 0, 3.0, 0.3f, false, 42u, hGen2), 64), "gen2 a");
        Check(m.Push(MakeMark(4, 0, 0, 0, 4.0, 0.3f, false, 42u, hGen1), 64), "gen1 b");
        Check(m.Push(MakeMark(5, 0, 0, 0, 5.0, 0.3f, false, 42u, hGen2), 64), "gen2 b");
        Check(m.DropParentHandle(hGen1) == 2 && m.Attached() == 3 && m.ParentGroupCount() == 2, "DropParentHandle drops only gen1");
        std::vector<unsigned> seeds;
        m.Nearby({ 0, 0, 0 }, 100.f, [&](int, const Mark &mk) { seeds.push_back(mk.seed); return true; });
        // Initial attached: [1(g1), 2(oth), 3(g2), 4(g1), 5(g2)]
        // Drop 1 (pos 0): swap with 5 -> [5(g2), 2(oth), 3(g2), 4(g1)]
        // Drop 4 (pos 3): pop -> [5(g2), 2(oth), 3(g2)]
        Check(seeds == std::vector<unsigned>({ 5u, 2u, 3u }), "DropParentHandle preserves exact swap-and-pop order");
    }
}

// Experimental batched dirty-bounds recompute: after a query the batched Marks
// must hand acceptCell and acceptParent bit-identical bounds, reject counters,
// visit order and early-exit sequences to the eager Marks.
void VerifyBatchedParity(const Marks &eager, const Marks &batched, Point cam, float range, const DecalClip &clip, const char *label) {
    const auto fail = [&](const char *what, long long a, long long b) {
        std::fprintf(stderr, "FAIL CombatMarksBenchAndDiffTests: %s (%s: %lld vs %lld, range=%.1f)\n", label, what, a, b, range);
        std::exit(1);
    };
    eager.ResetStats(); batched.ResetStats();
    std::vector<VisitRec> eagerAll, batchAll;
    std::vector<CellAcceptRec> eagerCells, batchCells;
    const auto makeAccept = [&](std::vector<CellAcceptRec> &out) {
        return [&out, &clip](float x0, float y0, float z0, float x1, float y1, float z1, float maxR, bool hasGrid, int terrainCount) {
            out.push_back({ x0, y0, z0, x1, y1, z1, maxR, hasGrid, terrainCount });
            if (!clip.valid) return true;
            const float pad = (std::max)(DecalBound(maxR, hasGrid), maxR * kATLAS_QUAD + .25f);
            return !clip.OutsideBox(x0 - pad, y0 - pad, z0 - pad, x1 + pad, y1 + pad, z1 + pad);
        };
    };
    eager.Nearby(cam, range, [&](int id, const Mark &m) { eagerAll.push_back({ id, m.seed, m.parent }); return true; }, makeAccept(eagerCells));
    batched.Nearby(cam, range, [&](int id, const Mark &m) { batchAll.push_back({ id, m.seed, m.parent }); return true; }, makeAccept(batchCells));
    // Structural counts are compared after the query flushed pending batched
    // work (empty regions are erased at the query in batched mode).
    if (eager.Count() != batched.Count()) fail("Count", eager.Count(), batched.Count());
    if (eager.Attached() != batched.Attached()) fail("Attached", eager.Attached(), batched.Attached());
    if (eager.Allocated() != batched.Allocated()) fail("Allocated", (long long)eager.Allocated(), (long long)batched.Allocated());
    if (eager.RegionCount() != batched.RegionCount()) fail("RegionCount", (long long)eager.RegionCount(), (long long)batched.RegionCount());
    if (eager.ParentGroupCount() != batched.ParentGroupCount()) fail("ParentGroupCount", (long long)eager.ParentGroupCount(), (long long)batched.ParentGroupCount());
    // Region erasure timing can reorder regions_ (and with it the acceptCell
    // call order); the bounds handed out and the final draw order are equal.
    const auto cellKey = [](const CellAcceptRec &c) {
        return std::tie(c.x0, c.y0, c.z0, c.x1, c.y1, c.z1, c.maxR, c.hasGrid, c.terrainCount);
    };
    std::sort(eagerCells.begin(), eagerCells.end(), [&](const CellAcceptRec &a, const CellAcceptRec &b) { return cellKey(a) < cellKey(b); });
    std::sort(batchCells.begin(), batchCells.end(), [&](const CellAcceptRec &a, const CellAcceptRec &b) { return cellKey(a) < cellKey(b); });
    if (eagerCells.size() != batchCells.size()) fail("acceptCell calls", (long long)eagerCells.size(), (long long)batchCells.size());
    for (size_t i = 0; i < eagerCells.size(); ++i) {
        const auto &p = eagerCells[i], &q = batchCells[i];
        if (!(p.x0 == q.x0 && p.y0 == q.y0 && p.z0 == q.z0 && p.x1 == q.x1 && p.y1 == q.y1 && p.z1 == q.z1 &&
              p.maxR == q.maxR && p.hasGrid == q.hasGrid && p.terrainCount == q.terrainCount)) {
            std::fprintf(stderr, "FAIL acceptCell[%zu] %s: E(%.2f %.2f %.2f)-(%.2f %.2f %.2f) r=%.3f g=%d n=%d | B(%.2f %.2f %.2f)-(%.2f %.2f %.2f) r=%.3f g=%d n=%d\n",
                i, label, p.x0, p.y0, p.z0, p.x1, p.y1, p.z1, p.maxR, p.hasGrid, p.terrainCount,
                q.x0, q.y0, q.z0, q.x1, q.y1, q.z1, q.maxR, q.hasGrid, q.terrainCount);
            std::exit(1);
        }
    }
    if (eagerAll.size() != batchAll.size()) fail("visited marks", (long long)eagerAll.size(), (long long)batchAll.size());
    for (size_t i = 0; i < eagerAll.size(); ++i) {
        if (!(eagerAll[i].id == batchAll[i].id && eagerAll[i].seed == batchAll[i].seed && eagerAll[i].parent == batchAll[i].parent)) {
            std::fprintf(stderr, "FAIL visit[%zu] %s: E(id=%d seed=%u p=%u) B(id=%d seed=%u p=%u)\n",
                i, label, eagerAll[i].id, eagerAll[i].seed, eagerAll[i].parent, batchAll[i].id, batchAll[i].seed, batchAll[i].parent);
            std::exit(1);
        }
    }
    if (eager.RegionRejects() != batched.RegionRejects()) fail("RegionRejects", (long long)eager.RegionRejects(), (long long)batched.RegionRejects());
    if (eager.CellRejects() != batched.CellRejects()) fail("CellRejects", (long long)eager.CellRejects(), (long long)batched.CellRejects());
    if (eager.CoherenceHits() != batched.CoherenceHits()) fail("CoherenceHits", (long long)eager.CoherenceHits(), (long long)batched.CoherenceHits());

    // Parent-group bounds handed to acceptParent must match too (maxRadius/count).
    std::vector<ParentAcceptRec> eagerParents, batchParents;
    const auto acceptAll = [](float, float, float, float, float, float, float, bool, int) { return true; };
    eager.Nearby(cam, range, [](int, const Mark &) { return true; }, acceptAll,
        [&](unsigned p, int h, int c, float r) { eagerParents.push_back({ p, h, c, r }); return true; });
    batched.Nearby(cam, range, [](int, const Mark &) { return true; }, acceptAll,
        [&](unsigned p, int h, int c, float r) { batchParents.push_back({ p, h, c, r }); return true; });
    if (eagerParents.size() != batchParents.size()) fail("acceptParent calls", (long long)eagerParents.size(), (long long)batchParents.size());
    for (size_t i = 0; i < eagerParents.size(); ++i) {
        if (!(eagerParents[i].parent == batchParents[i].parent && eagerParents[i].parentHandle == batchParents[i].parentHandle &&
              eagerParents[i].count == batchParents[i].count && eagerParents[i].maxRadius == batchParents[i].maxRadius)) {
            std::fprintf(stderr, "FAIL acceptParent[%zu] %s: E(p=%u h=%d c=%d r=%.3f) B(p=%u h=%d c=%d r=%.3f)\n",
                i, label, eagerParents[i].parent, eagerParents[i].parentHandle, eagerParents[i].count, eagerParents[i].maxRadius,
                batchParents[i].parent, batchParents[i].parentHandle, batchParents[i].count, batchParents[i].maxRadius);
            std::exit(1);
        }
    }

    // Early visitor termination under fixed small mark budgets.
    for (int budget : { 1, 2, 5, 17, 64 }) {
        std::vector<VisitRec> eagerCut, batchCut;
        int en = 0, bn = 0;
        eager.Nearby(cam, range, [&](int id, const Mark &m) {
            eagerCut.push_back({ id, m.seed, m.parent });
            return ++en < budget;
        }, acceptAll);
        batched.Nearby(cam, range, [&](int id, const Mark &m) {
            batchCut.push_back({ id, m.seed, m.parent });
            return ++bn < budget;
        }, acceptAll);
        if (eagerCut.size() != batchCut.size()) fail("budget cut size", (long long)eagerCut.size(), (long long)batchCut.size());
        for (size_t i = 0; i < eagerCut.size(); ++i) {
            if (!(eagerCut[i].id == batchCut[i].id && eagerCut[i].seed == batchCut[i].seed && eagerCut[i].parent == batchCut[i].parent))
                fail("budget cut order", i, i);
        }
    }
}

void RunBatchedBoundsSuite() {
    const float identity[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    const float perspective[16] = { 1,0,0,0, 0,2,0,0, 0,0,0,1, 0,0,.01f,0 };
    const DecalClip clip(identity, perspective);
    const DecalClip noClip{};

    // 1. Off by default; the eager path keeps recomputing per eviction.
    {
        Marks fresh;
        Check(!fresh.DeferredBounds() && !fresh.HasPendingBounds(), "batched dirty bounds default off");
    }

    // 2. Dense single-cell capacity burst: eager recomputes every eviction, batched once at the query.
    {
        const int capacity = 128, burst = 400;
        Marks eager, batched;
        batched.SetDeferredBounds(true);
        Check(batched.DeferredBounds(), "batched dirty bounds can be enabled");
        for (int i = 0; i < capacity; ++i) {
            const Mark m = MakeMark(static_cast<unsigned>(i + 1), 5.f, 10.f, 5.f, static_cast<double>(i) * 0.01, 1.5f, true);
            Check(eager.Push(m, capacity) == batched.Push(m, capacity), "batch fill push parity");
        }
        eager.ResetStats(); batched.ResetStats();
        for (int i = 0; i < burst; ++i) {
            const Mark m = MakeMark(static_cast<unsigned>(1000 + i), 5.f, 10.f, 5.f, 10.0 + i * 0.01, 1.5f, (i % 2) == 0);
            Check(eager.Push(m, capacity) == batched.Push(m, capacity), "batch eviction push parity");
        }
        Check(eager.BoundsRecomputes() >= static_cast<std::uint64_t>(burst), "eager evictions recompute bounds per push");
        Check(batched.BoundsRecomputes() == 0, "batched eviction burst defers bounds until the query");
        Check(batched.HasPendingBounds(), "batched eviction burst leaves pending dirty bounds");
        const std::uint64_t eagerBurstRecomputes = eager.BoundsRecomputes();
        VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 600.f, clip, "batched dense eviction parity");
        Check(!batched.HasPendingBounds(), "query flushes pending batched bounds");
        Check(batched.BoundsRecomputes() == 1, "dense eviction burst recomputes its dirty cell once");
        Check(batched.BoundsRecomputes() < eagerBurstRecomputes, "batched recomputes fewer times than eager");
        VerifyBatchedParity(eager, batched, { 5, 5, 5 }, 50.f, noClip, "batched dense close-range parity");
    }

    // 3. Adversarial mixed sequence: removes, expirations, parent drops, sparse pushes, toggling.
    {
        Marks eager, batched;
        batched.SetDeferredBounds(true);
        std::mt19937 rng(0xB47C4EDu);
        double t = 1.0;
        unsigned seed = 1;
        for (int step = 0; step < 500; ++step) {
            t += 0.25;
            const int op = static_cast<int>(rng() % 12);
            if (op < 5) {
                const bool attached = (rng() % 3) != 0;
                const unsigned parent = attached ? static_cast<unsigned>((rng() % 12) + 1) : 0u;
                const int fullH = parent ? static_cast<int>(parent | 0x100000u) : 0;
                const float x = attached ? 0.f : static_cast<float>(int(rng() % 400) - 200);
                const float z = attached ? 0.f : static_cast<float>(int(rng() % 400) - 200);
                const float y = attached ? 0.f : static_cast<float>(rng() % 30) * 0.5f;
                const Mark mk = MakeMark(seed++, x, y, z, t, 0.3f + (rng() % 8) * 0.2f, !attached && (rng() % 2 == 0), parent, fullH);
                Check(eager.Push(mk, 160) == batched.Push(mk, 160), "batched adversarial push parity");
            } else if (op < 7) {
                const bool attached = (rng() % 4) == 0;
                const unsigned parent = attached ? static_cast<unsigned>((rng() % 8) + 1) : 0u;
                const int fullH = parent ? static_cast<int>(parent | 0x200000u) : 0;
                const float x = attached ? 0.f : static_cast<float>(int(rng() % 300) - 150);
                const float z = attached ? 0.f : static_cast<float>(int(rng() % 300) - 150);
                const Mark mk = MakeMark(seed++, x, 2.f, z, t, attached ? 0.4f : (1.f + (rng() % 4)), !attached, parent, fullH);
                Check(eager.PushSparse(mk, 160) == batched.PushSparse(mk, 160), "batched adversarial sparse push parity");
            } else if (op < 9 && eager.Allocated() > 0) {
                const int id = static_cast<int>(rng() % eager.Allocated());
                eager.Remove(id);
                batched.Remove(id);
            } else if (op < 11) {
                const unsigned p = static_cast<unsigned>((rng() % 12) + 1);
                if (rng() % 2 == 0) {
                    Check(eager.DropParent(p) == batched.DropParent(p), "batched adversarial DropParent parity");
                } else {
                    const int h = static_cast<int>(p | 0x100000u);
                    Check(eager.DropParentHandle(h) == batched.DropParentHandle(h), "batched adversarial DropParentHandle parity");
                }
            } else {
                eager.Expire(t, 15.f);
                batched.Expire(t, 15.f);
            }
            if ((step % 20) == 0) {
                VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 600.f, clip, "batched adversarial clip parity");
                VerifyBatchedParity(eager, batched, { 15, 5, 15 }, 2000.f, noClip, "batched adversarial full parity");
            }
            if (step == 240) {
                // Turning the switch off flushes any pending bounds and stays exact.
                batched.SetDeferredBounds(false);
                Check(!batched.DeferredBounds() && !batched.HasPendingBounds(), "disabling batching flushes pending bounds");
                VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 600.f, clip, "batched toggle-off parity");
                batched.SetDeferredBounds(true);
            }
        }
        VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 600.f, clip, "batched adversarial final parity");
        VerifyBatchedParity(eager, batched, { -80, 5, 90 }, 800.f, noClip, "batched adversarial final wide parity");
    }

    // 4. Remove and parent-radius dirty groups are deferred, then flushed to the same values.
    {
        Marks eager, batched;
        batched.SetDeferredBounds(true);
        const Mark g0 = MakeMark(1, 3.f, 10.f, 3.f, 1.0, 1.0f, true);
        Check(eager.Push(g0, 64) == batched.Push(g0, 64), "batch remove ground push");
        for (unsigned k = 0; k < 3; ++k) {
            const Mark pm = MakeMark(10u + k, 0, 0, 0, 1.0 + k, k == 1 ? 5.0f : 0.3f, false, 7u, 0x100007);
            Check(eager.Push(pm, 64) == batched.Push(pm, 64), "batch remove parent push");
        }
        eager.ResetStats(); batched.ResetStats();
        eager.Remove(0); batched.Remove(0);
        Check(batched.BoundsRecomputes() == 0 && batched.HasPendingBounds(), "Remove defers bounds in batched mode");
        eager.Remove(2); batched.Remove(2);
        Check(batched.HasPendingBounds(), "parent-radius removal leaves pending dirty group");
        VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 100.f, noClip, "batched remove and group-radius parity");
        Check(!batched.HasPendingBounds(), "query flushed the dirty group too");
    }

    // 5. Clear while bounds are pending: no stale dirty cell survives reuse.
    {
        Marks eager, batched;
        batched.SetDeferredBounds(true);
        for (int i = 0; i < 64; ++i) {
            const Mark m = MakeMark(static_cast<unsigned>(i + 1), static_cast<float>(i % 8) * 40.f, 10.f, static_cast<float>(i / 8) * 40.f, i, 1.0f, true);
            Check(eager.Push(m, 16) == batched.Push(m, 16), "batch clear push parity");
        }
        Check(batched.HasPendingBounds(), "batch clear has pending bounds");
        eager.Clear(); batched.Clear();
        Check(!batched.HasPendingBounds() && batched.Count() == 0 && batched.RegionCount() == 0, "Clear discards pending batched bounds");
        for (int i = 0; i < 40; ++i) {
            const Mark m = MakeMark(static_cast<unsigned>(500 + i), static_cast<float>(i % 5) * 32.f, 10.f, static_cast<float>(i / 5) * 32.f, 50.0 + i, 1.0f, (i % 2) == 0);
            Check(eager.Push(m, 16) == batched.Push(m, 16), "batch clear reuse push parity");
        }
        VerifyBatchedParity(eager, batched, { 0, 5, -10 }, 600.f, clip, "batched clear reuse parity");
    }
}

void RunReleaseBenchmarks() {
    std::printf("\n=== P1-A02 / P1-A03 / P1-A04 BENCHMARKS ===\n");
    using Clock = std::chrono::steady_clock;

    // 1. P1-A02: Dense terrain-grid simultaneous expiration (100, 1000, 10000, 100000 marks)
    std::printf("\n[P1-A02] Dense terrain-grid simultaneous expiration:\n");
    for (int n : { 100, 1000, 10000, 100000 }) {
        const int trials = (n <= 1000) ? 15 : (n <= 10000 ? 5 : 3);
        std::vector<double> refTimes, optTimes;
        std::uint64_t refRecomp = 0, refVisits = 0, optRecomp = 0, optVisits = 0;
        // Skip ReferenceMarks at 100,000 in one dense cell because O(N^2) = 5e9 iterations (~seconds/trial).
        const bool runRef = (n <= 10000);
        for (int t = 0; t < trials; ++t) {
            if (runRef) {
                ReferenceMarks ref;
                for (int i = 0; i < n; ++i)
                    ref.Push(MakeMark(static_cast<unsigned>(i + 1), static_cast<float>(i % 30), 10.f, static_cast<float>((i / 30) % 30), 1.0, 1.5f, true), n + 1);
                ref.ResetStats();
                const auto t0 = Clock::now();
                ref.Expire(700.0, 600.f);
                const auto t1 = Clock::now();
                refTimes.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
                refRecomp = ref.BoundsRecomputes();
                refVisits = ref.BoundsVisitedMarks();
            }
            {
                Marks opt;
                for (int i = 0; i < n; ++i)
                    opt.Push(MakeMark(static_cast<unsigned>(i + 1), static_cast<float>(i % 30), 10.f, static_cast<float>((i / 30) % 30), 1.0, 1.5f, true), n + 1);
                opt.ResetStats();
                const auto t0 = Clock::now();
                opt.Expire(700.0, 600.f);
                const auto t1 = Clock::now();
                optTimes.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
                optRecomp = opt.BoundsRecomputes();
                optVisits = opt.BoundsVisitedMarks();
            }
        }
        if (runRef) {
            std::printf("  N=%6d | REF med=%7.3fms p95=%7.3fms recomp=%6llu visits=%10llu | OPT med=%7.3fms p95=%7.3fms recomp=%4llu visits=%6llu | speedup=%.1fx\n",
                n, MedianMs(refTimes), P95Ms(refTimes),
                static_cast<unsigned long long>(refRecomp), static_cast<unsigned long long>(refVisits),
                MedianMs(optTimes), P95Ms(optTimes),
                static_cast<unsigned long long>(optRecomp), static_cast<unsigned long long>(optVisits),
                MedianMs(optTimes) > 0 ? MedianMs(refTimes) / MedianMs(optTimes) : 0.0);
        } else {
            std::printf("  N=%6d | REF (O(N^2) skipped at 100k) | OPT med=%7.3fms p95=%7.3fms recomp=%4llu visits=%6llu\n",
                n, MedianMs(optTimes), P95Ms(optTimes),
                static_cast<unsigned long long>(optRecomp), static_cast<unsigned long long>(optVisits));
        }
    }

    // 2. P1-A02: Partial dense expiration (50% of 10,000 grid marks in one cell expire, 50% survive!)
    {
        const int n = 10000;
        ReferenceMarks ref; Marks opt;
        for (int i = 0; i < n; ++i) {
            const double born = (i < n / 2) ? 1.0 : 500.0;
            const Mark m = MakeMark(static_cast<unsigned>(i + 1), static_cast<float>(i % 30), 10.f, static_cast<float>((i / 30) % 30), born, 1.5f, true);
            ref.Push(m, n + 1); opt.Push(m, n + 1);
        }
        ref.ResetStats(); opt.ResetStats();
        const auto r0 = Clock::now(); ref.Expire(700.0, 600.f); const auto r1 = Clock::now();
        const auto o0 = Clock::now(); opt.Expire(700.0, 600.f); const auto o1 = Clock::now();
        const double rMs = std::chrono::duration<double, std::milli>(r1 - r0).count();
        const double oMs = std::chrono::duration<double, std::milli>(o1 - o0).count();
        std::printf("\n[P1-A02] Mixed 50%% expire (N=10000 in 1 dense cell, 5000 survive):\n");
        std::printf("  REF=%.3fms recomp=%llu visits=%llu | OPT=%.3fms recomp=%llu visits=%llu | speedup=%.1fx\n",
            rMs, static_cast<unsigned long long>(ref.BoundsRecomputes()), static_cast<unsigned long long>(ref.BoundsVisitedMarks()),
            oMs, static_cast<unsigned long long>(opt.BoundsRecomputes()), static_cast<unsigned long long>(opt.BoundsVisitedMarks()),
            oMs > 0 ? rMs / oMs : 0.0);
        Check(opt.BoundsRecomputes() <= 1, "dirty-cell batch recomputes surviving cell at most once");
    }

    // 3. P1-A03 / Audit IX P0-01: Parent visibility sweep (0%, 20%, 50%, 100%)
    //    across sparse (20x10) and dense (100x80) attachments, both contiguous
    //    and interleaved parent ordering, plus fixed draw limits.
    std::printf("\n[P0-01/P1-A03] Parent visibility sweep (0%%, 20%%, 50%%, 100%%; contiguous & interleaved; sparse & dense):\n");
    struct BenchCfg { const char *name; int parents; int perParent; bool interleaved; int budget; };
    const BenchCfg cfgs[] = {
        { "sparse-contig",   20, 10, false, 100000 },
        { "sparse-interlv",  20, 10, true,  100000 },
        { "dense-contig",   100, 80, false, 100000 },
        { "dense-interlv",  100, 80, true,  100000 },
        { "dense-budget64", 100, 80, true,  64     },
    };
    for (const auto &cfg : cfgs) {
        ReferenceMarks ref; Marks opt;
        if (!cfg.interleaved) {
            for (int p = 1; p <= cfg.parents; ++p)
                for (int k = 0; k < cfg.perParent; ++k) {
                    const Mark m = MakeMark(static_cast<unsigned>(p * 1000 + k), 0, 0, 0, 1.0, 0.3f, false, static_cast<unsigned>(p), p | 0x100000);
                    ref.Push(m, 32768); opt.Push(m, 32768);
                }
        } else {
            for (int k = 0; k < cfg.perParent; ++k)
                for (int p = 1; p <= cfg.parents; ++p) {
                    const Mark m = MakeMark(static_cast<unsigned>(k * 1000 + p), 0, 0, 0, 1.0, 0.3f, false, static_cast<unsigned>(p), p | 0x100000);
                    ref.Push(m, 32768); opt.Push(m, 32768);
                }
        }
        for (int visPct : { 0, 20, 50, 100 }) {
            const unsigned visLimit = static_cast<unsigned>((cfg.parents * visPct) / 100);
            const int iters = (cfg.parents * cfg.perParent <= 500) ? 2000 : 400;
            int refVisited = 0, optVisited = 0;
            const auto r0 = Clock::now();
            for (int it = 0; it < iters; ++it) {
                int used = 0;
                ref.Nearby({ 0, 0, 0 }, 600.f, [&](int, const Mark &m) {
                    if (m.parent > visLimit) return true;
                    ++refVisited;
                    return ++used < cfg.budget;
                }, [](float, float, float, float, float, float, float, bool, int) { return true; });
            }
            const auto r1 = Clock::now();
            const auto o0 = Clock::now();
            for (int it = 0; it < iters; ++it) {
                int used = 0;
                opt.Nearby({ 0, 0, 0 }, 600.f, [&](int, const Mark &) {
                    ++optVisited;
                    return ++used < cfg.budget;
                }, [](float, float, float, float, float, float, float, bool, int) { return true; },
                [&](unsigned parent, int, int, float) { return parent <= visLimit; });
            }
            const auto o1 = Clock::now();
            Check(refVisited == optVisited, "parent visibility sweep visits identical visible mark count");
            const double rUs = std::chrono::duration<double, std::micro>(r1 - r0).count() / iters;
            const double oUs = std::chrono::duration<double, std::micro>(o1 - o0).count() / iters;
            std::printf("  %-14s (%4d marks) vis=%3d%% | REF=%6.2fus | OPT=%6.2fus | ratio=%.2fx\n",
                cfg.name, cfg.parents * cfg.perParent, visPct, rUs, oUs, oUs > 0 ? rUs / oUs : 0.0);
        }
    }
    std::printf("\n[Memory] sizeof(Mark)=%zu bytes\n", sizeof(Mark));

    // 4. P1-A04: Hierarchical ground decal culling & traversal (16,384 ground marks across 1200x1200 m, frustum sees ~25%)
    std::printf("\n[P1-A04] Hierarchical 128m Region -> 32m Cell Nearby (16,384 ground marks, 600m range):\n");
    {
        const float identity[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
        const float perspective[16] = { 1,0,0,0, 0,2,0,0, 0,0,0,1, 0,0,.01f,0 };
        const DecalClip clip(identity, perspective);
        ReferenceMarks ref; Marks opt;
        std::mt19937 rng(42u);
        for (int i = 0; i < 16384; ++i) {
            const float x = static_cast<float>(int(rng() % 1200) - 600);
            const float z = static_cast<float>(int(rng() % 1200) - 600);
            const Mark m = MakeMark(static_cast<unsigned>(i + 1), x, 0.f, z, 1.0, 1.0f, (i % 3) == 0);
            ref.Push(m, 32768); opt.Push(m, 32768);
        }
        int refBoxTests = 0, optBoxTests = 0;
        const auto acceptRef = [&](float x0, float y0, float z0, float x1, float y1, float z1, float maxR, bool hasGrid, int) {
            ++refBoxTests;
            const float pad = (std::max)(DecalBound(maxR, hasGrid), maxR * kATLAS_QUAD + .25f);
            return !clip.OutsideBox(x0 - pad, y0 - pad, z0 - pad, x1 + pad, y1 + pad, z1 + pad);
        };
        const auto acceptOpt = [&](float x0, float y0, float z0, float x1, float y1, float z1, float maxR, bool hasGrid, int) {
            ++optBoxTests;
            const float pad = (std::max)(DecalBound(maxR, hasGrid), maxR * kATLAS_QUAD + .25f);
            return !clip.OutsideBox(x0 - pad, y0 - pad, z0 - pad, x1 + pad, y1 + pad, z1 + pad);
        };
        const int iters = 300;
        int refCount = 0, optCount = 0, cohCount = 0;
        const auto r0 = Clock::now();
        for (int it = 0; it < iters; ++it) {
            ref.Nearby({ 0, 5, 0 }, 600.f, [&](int, const Mark &) { ++refCount; return true; }, acceptRef);
        }
        const auto r1 = Clock::now();
        const auto o0 = Clock::now();
        for (int it = 0; it < iters; ++it) {
            opt.Nearby({ 0, 5, 0 }, 600.f, [&](int, const Mark &) { ++optCount; return true; }, acceptOpt);
        }
        const auto o1 = Clock::now();
        const auto c0 = Clock::now();
        for (int it = 0; it < iters; ++it) {
            opt.Nearby({ 0, 5, 0 }, 600.f, [&](int, const Mark &) { ++cohCount; return true; }, acceptOpt,
                [](unsigned, int, int, float) { return true; }, 0xABCDEF01ULL);
        }
        const auto c1 = Clock::now();
        Check(refCount == optCount && optCount == cohCount, "hierarchical & coherent Nearby visit exact same ground marks");
        const double rUs = std::chrono::duration<double, std::micro>(r1 - r0).count() / iters;
        const double oUs = std::chrono::duration<double, std::micro>(o1 - o0).count() / iters;
        const double cUs = std::chrono::duration<double, std::micro>(c1 - c0).count() / iters;
        std::printf("  REF=%.1fus/frame (boxTests/frame=%d) | OPT(moving)=%.1fus/frame (boxTests/frame=%d, %.2fx) | OPT(coherent)=%.1fus/frame (%.2fx)\n",
            rUs, refBoxTests / iters, oUs, optBoxTests / iters, oUs > 0 ? rUs / oUs : 0.0, cUs, cUs > 0 ? rUs / cUs : 0.0);
    }

    // 5. Experimental batched dirty-bounds recompute (off by default):
    //    one dense 1024-mark cell, 60 evicting pushes + one query per frame.
    std::printf("\n[BATCH] Batched dirty-bounds recompute (cell=1024 marks, %d pushes + query per frame, 200 frames):\n", 60);
    {
        const int capacity = 1024, frames = 200, perFrame = 60;
        for (int mode = 0; mode < 2; ++mode) {
            Marks m;
            m.SetDeferredBounds(mode == 1);
            for (int i = 0; i < capacity; ++i)
                m.Push(MakeMark(static_cast<unsigned>(i + 1), 5.f, 10.f, 5.f, static_cast<double>(i) * 0.001, 1.5f, true), capacity);
            m.ResetStats();
            unsigned next = 100000;
            int visited = 0, lastQuery = 0;
            const auto t0 = Clock::now();
            for (int f = 0; f < frames; ++f) {
                for (int k = 0; k < perFrame; ++k)
                    m.Push(MakeMark(next++, 5.f, 10.f, 5.f, 100.0 + f * 0.1 + k * 0.001, 1.5f, (k & 1) == 0), capacity);
                lastQuery = 0;
                m.Nearby({ 0, 5, -10 }, 600.f, [&](int, const Mark &) { ++lastQuery; return true; });
                visited += lastQuery;
            }
            const auto t1 = Clock::now();
            const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            std::printf("  %s: %7.2f ms  recompute=%6llu visits=%7llu drawn=%d\n", mode ? "BATCHED" : "EAGER  ", ms,
                static_cast<unsigned long long>(m.BoundsRecomputes()), static_cast<unsigned long long>(m.BoundsVisitedMarks()), visited);
            Check(lastQuery == capacity, "batch benchmark query visits every mark");
            if (mode == 1) Check(m.BoundsRecomputes() <= static_cast<std::uint64_t>(frames), "batched burst recomputes at most once per query");
            else Check(m.BoundsRecomputes() >= static_cast<std::uint64_t>(frames) * perFrame, "eager burst recomputes per eviction");
        }
    }
}

} // namespace

int main() {
    RunDifferentialSuite();
    RunBatchedBoundsSuite();
    RunReleaseBenchmarks();
    std::printf("\nPASS CombatMarksBenchAndDiffTests (%d differential checks)\n", gChecks);
    return 0;
}
