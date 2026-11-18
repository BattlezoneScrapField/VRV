#pragma once
// T-335 (SRC-299, SRC-300): a computer-driven craft that carries combat mines
// (proximity, tripwire, magnet: the ones that go off on contact and hurt) and
// stands idle with no enemy about lays a few of them, 2 to 5, where the enemy
// really drives: the busiest cells of the enemy and scavenger traffic its team
// has seen, on its own side of the map, crossings and the ring round its base
// first. It keeps an ammo reserve and passes over cells the enemy seldom uses,
// cells that already hold the side's mines or were mined twice, and cells near
// a fight. Then it drives back to where it stood.
//
// Pure rules here, without the engine (tools/tests/IdleMinesTests.cpp);
// IdleMinesHost.cpp reads the world and gives the orders. Everything that
// decides is synchronized game state (positions, commands, ammo, visibility,
// the director's turn counter), observations are taken in an order that does
// not depend on handle values, and both tables are saved: every machine of a
// network game, a joining one too, decides the same. IA and MPI share it
// through CpuDirector.
#include <math.h>
#include <string.h>

namespace vrv { namespace idlemines {

constexpr int kTEAMS = 16;
constexpr int kCELLS = 64;            // remembered traffic cells per team
constexpr float kCELL = 40.f;         // cell size, metres
constexpr float kDECAY = 0.995f;      // per traffic sample (kSAMPLE_STEPS): half-life ~4.6 min
constexpr float kMOVING = 3.f;        // m/s: a slower craft is not traffic
constexpr float kMIN_HEAT = 4.f;      // fewer sure passes: the enemy hardly comes here
constexpr float kCROSSING = 0.55f;    // direction coherence under this: the traffic crosses
constexpr int kSITE_BATCHES = 2;      // a remembered cell is mined at most this often
constexpr float kREACH = 400.f;       // the site this far from the idle craft at most
constexpr float kFIGHT = 200.f;       // a visible enemy this near the craft or the site: no mining
constexpr float kMINED = 60.f;        // a live mine of the side this near: the site is mined
constexpr float kCLAIMED = 80.f;      // another craft mines this near
constexpr float kBASE_CLEAR = 60.f;   // not inside the own base
constexpr float kPERIMETER = 350.f;   // the ring round the own base is preferred
constexpr float kENEMY_BASE_CLEAR = 300.f;
constexpr float kAMMO_RESERVE = 0.3f; // of the craft's maximum ammo, always kept
constexpr int kMIN_BATCH = 2, kMAX_BATCH = 5;

constexpr int kJOBS = 48;
constexpr int kTEAM_JOBS = 3;         // craft of one side out laying at once
constexpr int kIDLE_SECONDS = 15;     // idle this long before it goes
constexpr int kLEG_SECONDS = 60;      // to reach one drop point
constexpr int kHOME_SECONDS = 90;
constexpr int kREST_SECONDS = 90;     // after a batch (or a give-up) before the next look
constexpr int kRETRY_SECONDS = 30;    // no site found: look again after this
constexpr int kFIRE_TRIES = 16;       // steps a mine is tried at one point (8 s)
constexpr int kGRACE_STEPS = 2;       // a fresh Go To may still read idle
constexpr float kARRIVE = 4.f;        // at the drop point while still driving
constexpr float kARRIVE_SHORT = 30.f; // a Go To that ended this near counts
constexpr float kHOME_NEAR = 25.f;

enum Phase { kFREE = 0, kWATCH, kGO, kDROP, kHOME, kREST };
enum Command { kIDLE = 0, kOURS, kOTHER };
enum Act { kNOTHING = 0, kPLAN, kGOTO, kFIRE };

inline float Distance(float ax, float az, float bx, float bz) {
    const float dx = ax - bx, dz = az - bz;
    return sqrtf(dx * dx + dz * dz);
}

inline int CellIndex(float v) { return (int)floorf(v / kCELL); }
inline int Key(int cx, int cz) { return ((cx + 32768) << 16) | ((cz + 32768) & 0xffff); }
inline int Key(float x, float z) { return Key(CellIndex(x), CellIndex(z)); }
inline float CentreX(int key) { return ((float)((key >> 16) & 0xffff) - 32768.f + 0.5f) * kCELL; }
inline float CentreZ(int key) { return ((float)(key & 0xffff) - 32768.f + 0.5f) * kCELL; }

// The traffic one team has seen: a bounded "space saving" table of the
// busiest cells. heat counts passes (decayed), error the part a cell took over
// from the entry it replaced, so heat - error is a sure lower bound. c and s
// sum the passes' direction folded to a line (cos 2a, sin 2a): their length
// over heat is 1 for a road one way and low where routes cross.
struct Traffic {
    int key[kCELLS];
    float heat[kCELLS], error[kCELLS], c[kCELLS], s[kCELLS];
    int batches[kCELLS];
};

inline void Clear(Traffic &t) { memset(&t, 0, sizeof(t)); }

inline void Decay(Traffic &t) {
    for (int i = 0; i < kCELLS; ++i) {
        if (t.heat[i] <= 0.f) continue;
        t.heat[i] *= kDECAY; t.error[i] *= kDECAY; t.c[i] *= kDECAY; t.s[i] *= kDECAY;
        if (t.heat[i] < 0.05f) { t.key[i] = 0; t.heat[i] = t.error[i] = t.c[i] = t.s[i] = 0.f; t.batches[i] = 0; }
    }
}

inline float Sure(const Traffic &t, int i) { const float v = t.heat[i] - t.error[i]; return v > 0.f ? v : 0.f; }
inline float Coherence(const Traffic &t, int i) {
    return t.heat[i] > 0.f ? sqrtf(t.c[i] * t.c[i] + t.s[i] * t.s[i]) / t.heat[i] : 1.f;
}
inline bool Crossing(const Traffic &t, int i) { return Sure(t, i) >= kMIN_HEAT && Coherence(t, i) < kCROSSING; }

// One moving enemy craft at (x, z) with ground velocity (vx, vz).
inline void Note(Traffic &t, float x, float z, float vx, float vz) {
    const float speed = sqrtf(vx * vx + vz * vz);
    if (!(speed >= kMOVING) || !(fabsf(x) < 1.0e6f) || !(fabsf(z) < 1.0e6f)) return;
    const float ux = vx / speed, uz = vz / speed;
    const float c2 = ux * ux - uz * uz, s2 = 2.f * ux * uz;
    const int key = Key(x, z);
    int slot = -1, empty = -1, least = 0;
    for (int i = 0; i < kCELLS; ++i) {
        if (t.heat[i] > 0.f && t.key[i] == key) { slot = i; break; }
        if (t.heat[i] <= 0.f) { if (empty < 0) empty = i; }
        else if (t.heat[i] < t.heat[least] || t.heat[least] <= 0.f) least = i;
    }
    if (slot < 0) {
        if (empty >= 0) {
            slot = empty;
            t.heat[slot] = t.error[slot] = t.c[slot] = t.s[slot] = 0.f;
        } else {
            // The least busy entry gives its place; its count stays as error.
            slot = least;
            t.error[slot] = t.heat[slot];
            t.c[slot] = t.s[slot] = 0.f;
        }
        t.key[slot] = key;
        t.batches[slot] = 0;
    }
    t.heat[slot] += 1.f;
    t.c[slot] += c2;
    t.s[slot] += s2;
}

struct Spot { float x, z; };

struct SiteQuery {
    float x = 0.f, z = 0.f;              // the idle craft
    bool ownBase = false; float ownX = 0.f, ownZ = 0.f;
    bool enemyBase = false; float enemyX = 0.f, enemyZ = 0.f;
    const Spot *dangers = nullptr; int numDangers = 0;  // visible enemy craft
    const Spot *mines = nullptr; int numMines = 0;      // live mines of the side
    const Spot *claimed = nullptr; int numClaimed = 0;  // sites other craft are mining
};

inline bool Near(const Spot *spots, int count, float x, float z, float range) {
    for (int i = 0; i < count; ++i) if (Distance(spots[i].x, spots[i].z, x, z) < range) return true;
    return false;
}

// The cell to mine, or -1. Ties keep the lower index (deterministic).
inline int BestSite(const Traffic &t, const SiteQuery &q, float *scoreOut = nullptr) {
    int best = -1;
    float bestScore = 0.f;
    for (int i = 0; i < kCELLS; ++i) {
        const float sure = Sure(t, i);
        if (t.heat[i] <= 0.f || sure < kMIN_HEAT || t.batches[i] >= kSITE_BATCHES) continue;
        const float x = CentreX(t.key[i]), z = CentreZ(t.key[i]);
        const float reach = Distance(q.x, q.z, x, z);
        if (reach > kREACH) continue;
        float weight = 1.f;
        if (q.ownBase) {
            const float own = Distance(q.ownX, q.ownZ, x, z);
            if (own < kBASE_CLEAR) continue;
            if (q.enemyBase && Distance(q.enemyX, q.enemyZ, x, z) <= own) continue; // their half
            if (own <= kPERIMETER) weight *= 1.25f;
        } else if (q.enemyBase && Distance(q.enemyX, q.enemyZ, x, z) < kENEMY_BASE_CLEAR) {
            continue;
        }
        if (Near(q.dangers, q.numDangers, x, z, kFIGHT) || Near(q.mines, q.numMines, x, z, kMINED) ||
            Near(q.claimed, q.numClaimed, x, z, kCLAIMED)) continue;
        if (Crossing(t, i)) weight *= 1.5f;
        const float score = sure * weight / (1.f + reach / 200.f);
        if (best < 0 || score > bestScore) { best = i; bestScore = score; }
    }
    if (scoreOut) *scoreOut = bestScore;
    return best;
}

// The ammo always kept, in whole units (0.3f * 3000 is 900.00004 in float).
inline float Reserve(float maxAmmo) { return maxAmmo > 0.f ? floorf(kAMMO_RESERVE * maxAmmo + 0.5f) : 0.f; }

// How many mines this batch: 2 to 5 by how busy the site is, never into the
// reserve; 0 when not even two can be spared.
inline int BatchSize(float ammo, float maxAmmo, float cost, float sure, bool crossing) {
    int want = kMIN_BATCH + (sure >= 8.f ? 1 : 0) + (sure >= 14.f ? 1 : 0) + (crossing ? 1 : 0);
    if (want > kMAX_BATCH) want = kMAX_BATCH;
    if (cost > 0.f) {
        const float spare = ammo - Reserve(maxAmmo);
        const int can = spare > 0.f ? (int)floorf(spare / cost) : 0;
        if (can < want) want = can;
    }
    return want >= kMIN_BATCH ? want : 0;
}

// The drop points: across the road (a line square to the traffic), or a cross
// over a crossing, `spacing` apart so the mines do not cover one another.
inline int DropPoints(const Traffic &t, int i, int count, float spacing, Spot *out) {
    if (count <= 0) return 0;
    if (count > kMAX_BATCH) count = kMAX_BATCH;
    const float cx = CentreX(t.key[i]), cz = CentreZ(t.key[i]);
    const float angle = 0.5f * atan2f(t.s[i], t.c[i]);
    const float ax = cosf(angle), az = sinf(angle);   // along the traffic
    const float px = -az, pz = ax;                     // across it
    if (Crossing(t, i)) {
        static const float kCROSS[kMAX_BATCH][2] = { {0.f, 0.f}, {1.f, 0.f}, {-1.f, 0.f}, {0.f, 1.f}, {0.f, -1.f} };
        for (int n = 0; n < count; ++n) {
            out[n].x = cx + spacing * (kCROSS[n][0] * ax + kCROSS[n][1] * px);
            out[n].z = cz + spacing * (kCROSS[n][0] * az + kCROSS[n][1] * pz);
        }
    } else {
        for (int n = 0; n < count; ++n) {
            const float k = (float)n - 0.5f * (float)(count - 1);
            out[n].x = cx + spacing * k * px;
            out[n].z = cz + spacing * k * pz;
        }
    }
    return count;
}

// The craft at work, one slot each. Handles are converted after a load.
struct Jobs {
    int handle[kJOBS];
    int phase[kJOBS], team[kJOBS], since[kJOBS], site[kJOBS];
    int count[kJOBS], next[kJOBS], laid[kJOBS], slot[kJOBS], ammo[kJOBS], tries[kJOBS], steps[kJOBS];
    float home[2 * kJOBS];
    float point[2 * kMAX_BATCH * kJOBS];
};

inline void Clear(Jobs &j) { memset(&j, 0, sizeof(j)); }
inline void Free(Jobs &j, int n) {
    j.handle[n] = 0; j.phase[n] = kFREE; j.team[n] = 0; j.since[n] = 0; j.site[n] = 0;
    j.count[n] = j.next[n] = j.laid[n] = j.slot[n] = j.ammo[n] = j.tries[n] = j.steps[n] = 0;
}
inline float PointX(const Jobs &j, int n, int p) { return j.point[2 * (kMAX_BATCH * n + p)]; }
inline float PointZ(const Jobs &j, int n, int p) { return j.point[2 * (kMAX_BATCH * n + p) + 1]; }
inline int Find(const Jobs &j, int handle) {
    if (!handle) return -1;
    for (int n = 0; n < kJOBS; ++n) if (j.phase[n] != kFREE && j.handle[n] == handle) return n;
    return -1;
}
inline int Open(const Jobs &j) {
    for (int n = 0; n < kJOBS; ++n) if (j.phase[n] == kFREE) return n;
    return -1;
}
inline bool Out(const Jobs &j, int n) { return j.phase[n] == kGO || j.phase[n] == kDROP || j.phase[n] == kHOME; }
inline int Working(const Jobs &j, int team) {
    int count = 0;
    for (int n = 0; n < kJOBS; ++n) if (j.team[n] == team && Out(j, n)) ++count;
    return count;
}

// Where the job's current Go To leads (the drop point, or home).
inline Spot Target(const Jobs &j, int n) {
    if (j.phase[n] == kHOME) return Spot{ j.home[2 * n], j.home[2 * n + 1] };
    const int p = j.next[n] < j.count[n] ? j.next[n] : j.count[n] - 1;
    return Spot{ PointX(j, n, p < 0 ? 0 : p), PointZ(j, n, p < 0 ? 0 : p) };
}

inline void Watch(Jobs &j, int n, int handle, int team, int turn) {
    Free(j, n);
    j.handle[n] = handle; j.team[n] = team; j.phase[n] = kWATCH; j.since[n] = turn;
}

inline void Rest(Jobs &j, int n, int turn, int tps, int seconds = kREST_SECONDS) {
    j.phase[n] = kREST;
    // REST ends kREST_SECONDS after since; a shorter wait starts it earlier.
    j.since[n] = turn - (kREST_SECONDS - seconds) * (tps > 0 ? tps : 1);
}

// A site was found: the batch starts with a Go To to its first point.
inline void Start(Jobs &j, int n, int siteKey, const Spot *points, int count, int slot,
                  float homeX, float homeZ, int turn) {
    j.phase[n] = kGO; j.since[n] = turn; j.site[n] = siteKey;
    j.count[n] = count; j.next[n] = 0; j.laid[n] = 0; j.slot[n] = slot; j.tries[n] = 0; j.steps[n] = 0;
    j.home[2 * n] = homeX; j.home[2 * n + 1] = homeZ;
    for (int p = 0; p < kMAX_BATCH; ++p) {
        j.point[2 * (kMAX_BATCH * n + p)] = p < count ? points[p].x : 0.f;
        j.point[2 * (kMAX_BATCH * n + p) + 1] = p < count ? points[p].z : 0.f;
    }
}

struct Seen {
    bool alive = false;
    int command = kIDLE;   // Command
    float x = 0.f, z = 0.f;
    bool enemyNear = false;
    bool airborne = false; // far off the ground: a dispenser would drop the mine in mid-air
    int ammo = 0, maxAmmo = 0;
};

// The next point, or home once the batch is through.
inline Act Advance(Jobs &j, int n, int turn) {
    ++j.next[n];
    j.since[n] = turn; j.tries[n] = 0; j.steps[n] = 0;
    if (j.next[n] >= j.count[n]) j.phase[n] = kHOME;
    else j.phase[n] = kGO;
    return kGOTO;
}

// One step of a job (every half second). kPLAN: the host looks for a site
// and calls Start or Rest; kGOTO: Go To Target(); kFIRE: lay the mine of
// slot[n] now.
inline Act Step(Jobs &j, int n, const Seen &s, int turn, int tps, float cost) {
    if (tps <= 0) tps = 1;
    const int phase = j.phase[n];
    if (phase == kFREE) return kNOTHING;
    if (!s.alive) { Free(j, n); return kNOTHING; }
    const int age = turn - j.since[n];
    ++j.steps[n];
    switch (phase) {
    case kWATCH:
        if (s.command != kIDLE || s.enemyNear) { Free(j, n); return kNOTHING; }
        return age >= kIDLE_SECONDS * tps ? kPLAN : kNOTHING;
    case kREST:
        if (age >= kREST_SECONDS * tps) Free(j, n);
        return kNOTHING;
    case kHOME: {
        if (s.command == kOTHER) { Rest(j, n, turn, tps); return kNOTHING; }
        const bool there = Distance(s.x, s.z, j.home[2 * n], j.home[2 * n + 1]) <= kHOME_NEAR;
        const bool stopped = s.command == kIDLE && j.steps[n] > kGRACE_STEPS;
        if (there || stopped || age >= kHOME_SECONDS * tps) Rest(j, n, turn, tps);
        return kNOTHING;
    }
    default: break;
    }
    // Out laying (kGO, kDROP): another order or an enemy ends it; the
    // craft's own AI takes over. A craft lifted off the ground cannot place a
    // mine: the dispenser would drop it in mid-air, wasting the round.
    if (s.command == kOTHER || s.enemyNear || s.airborne) { Rest(j, n, turn, tps); return kNOTHING; }
    if (phase == kDROP) {
        // The last step fired. Spent ammo says the mine is out (a mine that
        // costs no ammo is taken as laid at once).
        const bool spent = cost > 0.f ? (float)s.ammo <= (float)j.ammo[n] - 0.5f * cost : true;
        if (spent) { ++j.laid[n]; return Advance(j, n, turn); }
        if (++j.tries[n] >= kFIRE_TRIES) return Advance(j, n, turn);
    }
    // Never into the reserve: home with what is laid.
    if (s.maxAmmo > 0 && cost > 0.f && (float)s.ammo - cost < Reserve((float)s.maxAmmo)) {
        j.phase[n] = kHOME; j.since[n] = turn; j.steps[n] = 0;
        return kGOTO;
    }
    if (phase == kDROP) return kFIRE;
    const float px = PointX(j, n, j.next[n]), pz = PointZ(j, n, j.next[n]);
    const float distance = Distance(s.x, s.z, px, pz);
    const bool stopped = s.command == kIDLE && j.steps[n] > kGRACE_STEPS;
    if (distance <= kARRIVE || (stopped && distance <= kARRIVE_SHORT)) {
        j.phase[n] = kDROP; j.since[n] = turn; j.tries[n] = 0; j.ammo[n] = s.ammo;
        return kFIRE;
    }
    if (stopped || age >= kLEG_SECONDS * tps) return Advance(j, n, turn); // unreachable: the next one
    return kNOTHING;
}

} } // namespace vrv::idlemines
