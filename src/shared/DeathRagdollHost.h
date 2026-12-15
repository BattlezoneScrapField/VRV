#pragma once
#include "DeathRagdoll.h"
#include "EngineApi.h"
#include "EngineApiProfile.h"
#include "EngineEvents.h"
#include "EngineMeshPose.h"
#include "FrameGuard.h"
#include "VrvLog.h"
#include <array>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <map>
#include <string>

namespace vrv { namespace ragdoll {
constexpr DWORD DrawCall = 0x219224;
constexpr DWORD SnipeSite = 0x140150;
constexpr unsigned char DrawOriginal[] = {0xff, 0x90, 0x9c, 0, 0, 0};
constexpr unsigned char SnipeOriginal[] = {0x8b, 0x86, 0xec, 0x02, 0, 0};
constexpr char CarrierPrefix[] = "vrv_body_";
constexpr size_t MaxBodies = 24;
static_assert(sizeof(Matrix) == sizeof(meshskin::Matrix), "Public185 bone matrix ABI");

constexpr bool DisjointFromApi(DWORD rva, size_t size) {
    for(const auto& api : engine185::ApiSites)
        if(rva < api.rva + api.size && api.rva < rva + size) return false;
    return true;
}
static_assert(DisjointFromApi(DrawCall, sizeof(DrawOriginal)) && DisjointFromApi(SnipeSite, sizeof(SnipeOriginal)),
    "Install must preserve verification windows used during mission Load");

struct Settings {
    bool pilot = false, walker = false;
    float pilotKick = 1, walkerKick = 1;
};
struct PendingBody {
    std::string odf;
    Matrix pose;
    Vector velocity, direction;
    float time;
    Handle original = 0;
    bool walker = false;
    std::vector<meshskin::Matrix> bones;
    std::vector<int> parents;
    const meshskin::Model* ground = nullptr;
    bool primed = false;
    Vector omega{0, 0, 0};
};
struct Corpse {
    Handle handle;
    const unsigned char* entity;
    bool walker, supported = false;
    float seen;
    Body pose;
    std::vector<int> parents;
    WalkerFall walkerFall;
    const meshskin::Model* ground = nullptr;
    float groundAt = -1;
    std::optional<Matrix> entityOffset, movedEntity;
    Vector lastEntityPos{0, 0, 0};
    bool hasLastEntityPos = false;
#ifdef VRV_TEST_HOOKS
    float firstDraw = 0;
    bool reported = false, reportedRest = false;
    float peakGroundLift = 0;
    float startChassisClearance = 0;
    Vector supportPoint{0, 0, 0};
    unsigned supportBone = 0;
    std::vector<std::pair<size_t, Matrix>> originalHinges;
    std::vector<float> originalBoneLengths;
    float peakHingeDegrees = 0;
    float peakBoneDrift = 0;
    float sampleAt = -1;
    bool reportedFrozen = false;
    std::vector<Matrix> previousPose;
#endif
};
struct Blast {
    Vector center;
    float radius, damage, time;
};
inline unsigned char* image = nullptr;
inline Settings settings;
inline engine185::EventHook snipeHook;
inline bool attempted = false;
inline std::array<unsigned char, sizeof(DrawOriginal)> drawPatch{};
inline std::vector<Corpse> corpses;
inline std::vector<PendingBody> pending;
inline std::map<Handle, PendingBody> carriers;
inline std::map<Handle, float> replaced;
inline std::map<std::string, meshskin::Model> walkerGround;
inline std::array<Blast, 32> blasts{};
inline unsigned blastCount = 0, nextBlast = 0;
inline float lastTurnTime = -1.0f;
inline bool Enabled() { return image && (settings.pilot || settings.walker); }

inline bool OwnsWalkerCrash(Handle original) {
    if(!image || !settings.walker || !original || GetCurWorld() != 0) return false;
    const auto found = [original](const PendingBody& body) { return body.walker && body.original == original; };
    const bool owned = std::any_of(pending.begin(), pending.end(), found) ||
        std::any_of(carriers.begin(), carriers.end(), [&](const auto& entry) { return found(entry.second); });
    if(owned && std::getenv("VRV_RAGDOLL_SETTLE")) VrvLog("Ragdoll stock crash suppressed for %d", original);
    return owned;
}

inline const unsigned char* Entity(Handle h) {
    return h ? reinterpret_cast<const unsigned char* (__fastcall*)(Handle)>(image + 0x1f0eb1)(h) : nullptr;
}
inline Vector HitDirection(Handle shooter, Vector target, Vector fallback) {
    const auto* source = Entity(shooter);
    if(messages::Readable(source, 0x90))
        fallback = Unit(Sub(target, *reinterpret_cast<const Vector*>(source + 0x80)), fallback);
    return fallback;
}

inline void Kick(Corpse& corpse, const Blast& blast) {
    const float tuning = corpse.walker ? settings.walkerKick : settings.pilotKick;
    const float speed = (std::min)(corpse.walker ? 4.0f : 12.0f, std::sqrt(blast.damage) * 0.50f);
    if(corpse.walker) corpse.walkerFall.Impulse(blast.center, tuning * speed, blast.radius);
    else corpse.pose.Impulse(blast.center, Vector(0, 1, 0), tuning * speed, blast.radius);
}
inline void OnBlast(Vector center, float radius, float damage) {
    if(!Enabled() || !(radius > 1 && damage > 0) ||
       !std::isfinite(damage) || !Finite(center)) return;
    const Blast blast{center, (std::min)(radius, 40.0f), damage, GetTime()};
    if(std::getenv("VRV_RAGDOLL_SETTLE"))
        VrvLog("Ragdoll blast %.3f %.2f %.2f %.2f radius %.2f damage %.2f",
            blast.time, center.x, center.y, center.z, blast.radius, damage);
    for(auto& corpse : corpses)
        if(corpse.supported && (corpse.walker ? settings.walker : settings.pilot)) Kick(corpse, blast);
    blasts[nextBlast] = blast;
    nextBlast = (nextBlast + 1) % blasts.size();
    blastCount = (std::min)(blastCount + 1, static_cast<unsigned>(blasts.size()));
}

// T-1100: every corpse drawn re-read its rig with a fresh region cache, so
// each draw paid its own VirtualQuery calls (~2 % of the main thread in a
// quarry battle). Corpses drawn in one render frame share one cache
// (`meshpose::BurstRegions`: dropped when the frame epoch moves or 1 ms after
// it was filled).
inline meshpose::ReadableRegions& DrawRegions() {
    static thread_local meshpose::BurstRegions burst;
    return burst.For(perf::RenderFrameEpoch(), std::chrono::steady_clock::now());
}

inline bool ReadRig(const unsigned char* entity, std::vector<meshskin::Matrix>& raw,
                    std::vector<const unsigned char*>& nodes, std::vector<int>* parents = nullptr,
                    meshpose::ReadableRegions* shared = nullptr) {
    meshpose::ReadableRegions own;
    auto& readable = shared ? *shared : own;
    if(!readable(entity, 0x26c)) return false;
    const auto count = *reinterpret_cast<const unsigned*>(entity + 0x260);
    if(count < 4 || count > Body::MaxJoints || !meshpose::ReadWith(entity, count, raw, readable, &nodes)) return false;
    if(!parents) return true;
    parents->assign(count, -1);
    for(unsigned i = 1; i < count; ++i) {
        // FamilyNode +0xf0 is its parent. A sibling inherits that pointer
        // from the preceding node in MeshObj::SetRoot (RVA 0x2b9a08).
        const auto* parent = *reinterpret_cast<const unsigned char* const*>(nodes[i] + 0xf0);
        const auto at = std::find(nodes.begin(), nodes.begin() + i, parent);
        if(at == nodes.begin() + i) return false;
        (*parents)[i] = static_cast<int>(std::distance(nodes.begin(), at));
    }
    return true;
}

inline std::optional<Vector> ChassisCenter(const meshskin::Model* skin,
        const std::vector<meshskin::Matrix>& bones, const std::vector<int>& parents,
        const std::vector<JointRole>& roles) {
    if(!skin) return {};
    std::array<bool, Body::MaxJoints> leg{};
    for(size_t i = 1; i < roles.size(); ++i)
        leg[i] = roles[i] == JointRole::Limb || leg[parents[i]];
    Vector low(1e30f, 1e30f, 1e30f), high(-1e30f, -1e30f, -1e30f);
    bool found = false;
    for(unsigned vertex = 0; vertex < skin->vertices.size(); ++vertex) {
        float legWeight = 0;
        for(const auto& weight : skin->vertices[vertex].weights)
            if(leg[weight.bone]) legWeight += weight.share;
        meshskin::Point point;
        if(legWeight >= 0.5f || !meshskin::Position(*skin, vertex, bones, point)) continue;
        low = Vector((std::min)(low.x, point[0]), (std::min)(low.y, point[1]), (std::min)(low.z, point[2]));
        high = Vector((std::max)(high.x, point[0]), (std::max)(high.y, point[1]), (std::max)(high.z, point[2]));
        found = true;
    }
    // Several rigs place their main_body pivot at the ground. Only the
    // part of the skin carried above the leg chains estimates chassis mass.
    if(!found) return {};
    return Scale(Add(low, high), 0.5f);
}

inline bool StartWalker(Corpse& corpse, const std::vector<Matrix>& pose, const std::vector<JointRole>& roles,
                        Vector velocity, Vector axis, float now, std::optional<Vector> chassis);

inline void Start(Corpse& corpse, const std::vector<meshskin::Matrix>& raw,
                  const std::vector<const unsigned char*>& nodes, const PendingBody* body, float now) {
    const auto* entity = corpse.entity;
    if(!messages::Readable(entity, 0x338)) return;
    const auto& transform = *reinterpret_cast<const Matrix*>(entity + 0x50);
    const auto motion = *reinterpret_cast<const Vector*>(entity + 0x320);
    const auto rawOmega = body ? body->omega : *reinterpret_cast<const Vector*>(entity + 0x32c);
    const auto omega = Finite(rawOmega) ? rawOmega : Vector(0, 0, 0);
    const auto spin = Scale(wreck::Rotate(transform, omega), -1);
    std::vector<Matrix> pose;
    pose.reserve(raw.size());
    const bool originalRig = body && body->parents == corpse.parents && body->bones.size() == raw.size();
    const auto& bones = originalRig ? body->bones : raw;
    for(const auto& bone : bones)
        pose.emplace_back(Vector(bone[0], bone[1], bone[2]), Vector(bone[4], bone[5], bone[6]),
            Vector(bone[8], bone[9], bone[10]), Vector(bone[12], bone[13], bone[14]));
    std::vector<JointRole> roles;
    roles.reserve(nodes.size());
    for(const auto* node : nodes) {
        const auto* model = *reinterpret_cast<const unsigned char* const*>(node + 0x150);
        // FamilyNode stores its name in the field before its local matrix.
        const auto* first = reinterpret_cast<const char*>(model + 4);
        const auto* last = std::find(first, first + 64, '\0');
        std::string name(first, last);
        for(auto& letter : name) letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        const auto role = BoneRole(name, corpse.walker);
#ifdef VRV_TEST_HOOKS
        if(body && corpse.walker && std::getenv("VRV_RAGDOLL_RIG"))
            VrvLog("Death ragdoll rig: %s joint %zu parent %d name %s role %d", body->odf.c_str(), roles.size(),
                corpse.parents[roles.size()], name.c_str(), static_cast<int>(role));
#endif
        roles.push_back(role);
    }
#ifdef VRV_TEST_HOOKS
    if(corpse.walker && std::getenv("VRV_SCENARIO")) {
        corpse.originalBoneLengths.resize(roles.size());
        for(size_t i = 1; i < roles.size(); ++i) {
            corpse.originalBoneLengths[i] = Length(Sub(pose[i].posit, pose[corpse.parents[i]].posit));
            if(roles[i] == JointRole::Hinge || roles[i] == JointRole::Ankle)
                corpse.originalHinges.emplace_back(i, ParentLocal(pose[i], pose[corpse.parents[i]]));
        }
    }
#endif
    const float tuning = corpse.walker ? settings.walkerKick : settings.pilotKick;
    const bool ejected = body && !body->original;
    const auto attacker = body ? 0 : reinterpret_cast<Handle (__thiscall*)(const void*)>(image + 0x156ad3)(entity);
    const auto direction = body ? body->direction : HitDirection(attacker, pose[0].posit, transform.front);
    auto velocity = body ? body->velocity : motion;
    const auto forward = Unit(Vector(transform.front.x, 0, transform.front.z), Vector(0, 0, 1));
    const auto right = Cross(Vector(0, 1, 0), forward);
    const float fallSide = Dot(direction, right) < -0.05f ? -1.0f : 1.0f;
    const auto kick = corpse.walker ? Scale(Add(direction, Scale(right, fallSide)), tuning * 0.55f) :
        Scale(direction, tuning * (ejected ? 5.5f : 1.05f));
    velocity = Add(velocity, Add(kick, Vector(0, tuning * (ejected ? 2.5f : 0.15f), 0)));
    if(corpse.walker) {
        const auto chassis = ChassisCenter(corpse.ground, bones, corpse.parents, roles);
        corpse.supported = StartWalker(corpse, pose, roles, velocity, Scale(forward, -fallSide), now, chassis);
        if(body && corpse.supported) corpse.entityOffset = ParentLocal(body->pose, pose.front());
    } else {
        const auto tip = Scale(Cross(Vector(0, 1, 0), direction), tuning * (ejected ? 2.0f : 1.15f));
        // Pass live facing so standing/running pilots get anatomical knee/elbow bends
        // and natural knee buckle, then pitch the upper torso over their planted feet.
        corpse.supported = corpse.pose.Start(pose, corpse.parents, velocity, Add(spin, tip), false, now, roles, {}, forward);
        if(corpse.supported && !ejected) corpse.pose.HitUpper(direction, tuning * 2.1f);
        // Track carrier bounding-box offset so blasted/sniped pilots stay frustum-visible.
        if(body && corpse.supported) corpse.entityOffset = ParentLocal(body->pose, pose.front());
    }
    if(!corpse.supported) return;
    if(body && body->original) replaced[body->original] = now;
    for(unsigned i = 0; i < blastCount; ++i)
        if(now >= blasts[i].time && now - blasts[i].time <= 0.17f) Kick(corpse, blasts[i]);
    VrvLog("Death ragdoll: %s, %zu joints, inherited %.2f m/s",
        ejected ? "sniped pilot" : corpse.walker ? "walker" : "pilot", pose.size(), Length(body ? body->velocity : motion));
#ifdef VRV_TEST_HOOKS
    if(corpse.walker && body) VrvLog("Death ragdoll: walker carrier %s, %zu skin vertices",
        body->odf.c_str(), corpse.ground ? corpse.ground->vertices.size() : 0);
    if(corpse.walker && body) VrvLog("Death ragdoll: walker solver %s chassis and independent legs", body->odf.c_str());
#endif
}

struct WalkerContact {
    float clearance = -1e30f;
    Vector support{0, 0, 0};
    unsigned bone = 0;
    std::array<WalkerFall::Contact, Body::MaxJoints> bones;
};

inline WalkerContact ReadWalkerContact(const meshskin::Model* skin, const Matrix* solved, size_t count, bool fastSample = false) {
    WalkerContact contact;
    const auto sample = [&](float x, float y, float z, unsigned bone) {
        const float floor = TerrainFindFloor(x, z);
        if(!std::isfinite(floor)) return;
        if(floor - y > contact.bones[bone].clearance) contact.bones[bone] = {floor - y, Vector(x, y, z)};
        if(floor - y > contact.clearance) {
            contact.clearance = floor - y;
            contact.support = Vector(x, y, z);
            contact.bone = bone;
        }
    };
    if(skin) {
        std::vector<meshskin::Matrix> bones(count);
        for(size_t i = 0; i < count; ++i) std::memcpy(bones[i].data(), &solved[i], sizeof(Matrix));
        const unsigned totalVerts = static_cast<unsigned>(skin->vertices.size());
        const unsigned stride = fastSample && totalVerts > 160 ? totalVerts / 128 :
            (!fastSample && totalVerts > 512 ? totalVerts / 256 : 1);
        for(unsigned vertex = 0; vertex < totalVerts; vertex += stride) {
            meshskin::Point p;
            if(meshskin::Position(*skin, vertex, bones, p)) {
                const auto& weights = skin->vertices[vertex].weights;
                const auto weight = std::max_element(weights.begin(), weights.end(),
                    [](const auto& a, const auto& b) {return a.share < b.share;});
                if(weight != weights.end()) sample(p[0], p[1], p[2], weight->bone);
            }
        }
    } else {
        for(size_t i = 0; i < count; ++i) {
            const auto p = solved[i].posit;
            sample(p.x, p.y, p.z, static_cast<unsigned>(i));
        }
    }
    return contact;
}

// SRC-843: local terrain normal at the support point. Three floor samples
// are cheap next to the existing contact pass and are only taken while a
// Walker corpse rests on the ground.
inline Vector TerrainNormal(float x, float z) {
    constexpr float span = 0.9f;
    const float centre = TerrainFindFloor(x, z);
    const float east = TerrainFindFloor(x + span, z);
    const float north = TerrainFindFloor(x, z + span);
    if(!std::isfinite(centre) || !std::isfinite(east) || !std::isfinite(north)) return Vector(0, 1, 0);
    return Unit(Vector((centre - east) / span, 1, (centre - north) / span), Vector(0, 1, 0));
}

inline bool StartWalker(Corpse& corpse, const std::vector<Matrix>& pose, const std::vector<JointRole>& roles,
                        Vector velocity, Vector axis, float now, std::optional<Vector> chassis) {
    if(!corpse.walkerFall.Start(pose, corpse.parents, roles, velocity, axis, now, chassis)) return false;
    if(!corpse.ground || !chassis) return true;

    // Compare where the hull would land after the hinges lose their load.
    // Wide rigs can prop themselves up on both feet when rolled sideways.
    // Prefer the impact direction unless another side lets the hull fall lower.
    const auto across = Cross(Vector(0, 1, 0), axis);
    const auto diagonal = Unit(Add(axis, across), axis);
    const auto otherDiagonal = Unit(Sub(axis, across), axis);
    const auto score = [&](WalkerFall& fall, Vector candidate) {
        fall.MeasureRest(corpse.parents, [&](const Matrix* bones) {
            return ReadWalkerContact(corpse.ground, bones, pose.size(), true).bones;
        });
        std::array<Matrix, Body::MaxJoints> rest;
        fall.Solve(corpse.parents, rest.data(), true);
        const auto contact = ReadWalkerContact(corpse.ground, rest.data(), pose.size(), true);
        const auto center = fall.ChassisCenter(rest.data());
        const float floorY = TerrainFindFloor(center.x, center.z);
        const float height = std::isfinite(floorY) ? (center.y + contact.clearance - floorY) : 0.0f;
        return height + 0.55f * (1.0f - Dot(axis, candidate));
    };
    float best = score(corpse.walkerFall, axis);
    for(const auto candidate : {diagonal, otherDiagonal, across, Scale(across, -1),
            Scale(diagonal, -1), Scale(otherDiagonal, -1), Scale(axis, -1)}) {
        WalkerFall trial;
        if(!trial.Start(pose, corpse.parents, roles, velocity, candidate, now, chassis)) continue;
        const float rank = score(trial, candidate);
        if(rank < best) {
            best = rank;
            corpse.walkerFall = std::move(trial);
        }
    }
    return true;
}

inline float WalkerGroundLift(Corpse& corpse, float now, Matrix* solved) {
    if(corpse.walkerFall.Frozen() || corpse.groundAt == now) return 0;
    corpse.groundAt = now;
    const size_t count = corpse.walkerFall.Size();
    const auto contact = ReadWalkerContact(corpse.ground, solved, count);
    corpse.walkerFall.GroundContacts(contact.bones, solved, contact.bone);
    // SRC-843: the terrain under the support point decides where a lying
    // hull stops rolling; a fixed world angle floats one end on a grade.
    corpse.walkerFall.GroundNormal(TerrainNormal(contact.support.x, contact.support.z));
    const float lift = corpse.walkerFall.GroundContact(contact.clearance, solved, contact.support);
#ifdef VRV_TEST_HOOKS
    corpse.peakGroundLift = (std::max)(corpse.peakGroundLift, lift);
    corpse.supportPoint = Add(contact.support, Vector(0, lift, 0));
    corpse.supportBone = contact.bone;
#endif
    return lift;
}

inline bool EvictOneCorpse(Handle keep = 0) {
    // Prefer evicting an uncarried corpse (e.g., already-replaced dying original
    // or oldest uncarried entry) before removing a live carrier object.
    auto uncarried = corpses.end();
    for(auto it = corpses.begin(); it != corpses.end(); ++it) {
        if(it->handle == keep || carriers.count(it->handle) != 0) continue;
        if(uncarried == corpses.end() || replaced.count(it->handle) > replaced.count(uncarried->handle) ||
           it->seen < uncarried->seen) {
            uncarried = it;
        }
    }
    if(uncarried != corpses.end()) {
        corpses.erase(uncarried);
        return true;
    }
    auto victim = carriers.end();
    bool victimSettled = false;
    for(auto it = carriers.begin(); it != carriers.end(); ++it) {
        if(it->first == keep) continue;
        const auto cIt = std::find_if(corpses.begin(), corpses.end(), [&](const Corpse& c) { return c.handle == it->first; });
        const bool settled = cIt != corpses.end() && (cIt->walker ? cIt->walkerFall.Frozen() : cIt->pose.Asleep());
        if(victim == carriers.end() || (settled && !victimSettled) ||
           (settled == victimSettled && it->second.time < victim->second.time)) {
            victim = it;
            victimSettled = settled;
        }
    }
    if(victim == carriers.end()) return false;
    const Handle old = victim->first;
    carriers.erase(victim);
    corpses.erase(std::remove_if(corpses.begin(), corpses.end(), [&](const Corpse& c) { return c.handle == old; }), corpses.end());
    RemoveObject(old);
    return true;
}

inline bool __fastcall Draw(unsigned char* entity, void*, void* context, void* camera) {
    const auto* table = *reinterpret_cast<const void* const* const*>(entity);
    const auto render = reinterpret_cast<bool (__thiscall*)(void*, void*, void*)>(table[0x9c / 4]);
    if(!Enabled()) return render(entity, context, camera);
    const bool person = table == reinterpret_cast<const void* const*>(image + 0x3c260c);
    const bool walker = table == reinterpret_cast<const void* const*>(image + 0x3c73dc);
    if(carriers.empty() && ((!person || !settings.pilot) && (!walker || !settings.walker)))
        return render(entity, context, camera);
    // Avoid VirtualQuery on every living non-dying entity every frame: the engine
    // is mid-render on `entity`, and only carriers / replaced / dying actors enter.
    const Handle h = *reinterpret_cast<const Handle*>(entity + 0x2e0);
    if(!h) return render(entity, context, camera);
    const bool dying = (*reinterpret_cast<const unsigned*>(entity + 0x2e8) & 0x400) != 0;
    if(carriers.empty() && replaced.empty() && !dying)
        return render(entity, context, camera);
    const auto carrier = carriers.find(h);
    if((person ? settings.pilot : settings.walker) && replaced.count(h)) return false;
    const bool carried = carrier != carriers.end() && (carrier->second.walker ? settings.walker : settings.pilot);
    if(!carried && (!dying || !((person && settings.pilot) || (walker && settings.walker))))
        return render(entity, context, camera);

    const float now = GetTime();
    auto at = std::find_if(corpses.begin(), corpses.end(), [&](const Corpse& corpse) {
        return corpse.entity == entity && corpse.handle == h;
    });
    const bool fresh = at == corpses.end();
    if(fresh && corpses.size() >= MaxBodies && (!carried || !EvictOneCorpse(h)))
        return carried ? false : render(entity, context, camera);
    if(!fresh && !at->supported)
        return carried ? false : render(entity, context, camera);
    std::vector<meshskin::Matrix> raw;
    std::vector<const unsigned char*> nodes;
    std::vector<int> parents;
    if(!ReadRig(entity, raw, nodes, fresh ? &parents : nullptr, &DrawRegions())) {
        if(!carried) return render(entity, context, camera);
        if(carrier->second.primed) return false;
        // Some carriers initialize their FamilyNode pose only when the
        // native renderer sees them. Give it one draw at the spawn pose.
        carrier->second.primed = true;
#ifdef VRV_TEST_HOOKS
        if(std::getenv("VRV_RAGDOLL_RIG"))
            VrvLog("Death ragdoll rig: priming %s handle %d", carrier->second.odf.c_str(), h);
#endif
        return render(entity, context, camera);
    }
    if(fresh) {
        corpses.push_back({h, entity, carried ? carrier->second.walker : walker, false, now, {}, std::move(parents)});
        at = std::prev(corpses.end());
        if(carried && carrier->second.ground && carrier->second.ground->bones == raw.size())
            at->ground = carrier->second.ground;
        Start(*at, raw, nodes, carried ? &carrier->second : nullptr, now);
        if(!at->supported) return carried ? false : render(entity, context, camera);
        // Immediately drop any uncarried corpse entry for the superseded original
        // entity so it never occupies a MaxBodies slot alongside its carrier.
        if(carried && carrier->second.original) {
            const Handle superseded = carrier->second.original;
            corpses.erase(std::remove_if(corpses.begin(), corpses.end(), [&](const Corpse& c) {
                return c.handle == superseded && carriers.count(c.handle) == 0;
            }), corpses.end());
            at = std::find_if(corpses.begin(), corpses.end(), [&](const Corpse& c) {
                return c.entity == entity && c.handle == h;
            });
            if(at == corpses.end()) return false;
        }
#ifdef VRV_TEST_HOOKS
        at->firstDraw = now;
#endif
    }
    if((at->walker ? at->walkerFall.Size() : at->pose.Size()) != nodes.size())
        return carried ? false : render(entity, context, camera);
    at->seen = now;
    // Rigid draws read world matrices. The skinned palette builds its own
    // matrices from FamilyNode +0x50 and the parent chain (RVA 0x2b7d70).
    std::array<Matrix, Body::MaxJoints> solved, originalLocal;
    const float gravity = (std::min)(Vrv185GetGravity(), 80.0f);
    float groundLift = 0;
    if(at->walker) {
        at->walkerFall.Advance(now, gravity);
        at->walkerFall.Solve(at->parents, solved.data());
    } else {
        at->pose.Advance(now, gravity, TerrainFindFloor);
        for(size_t i = 0; i < nodes.size(); ++i) solved[i] = at->pose.Pose(i);
    }
#ifdef VRV_TEST_HOOKS
    {
        // A corpse that has finished settling must stop changing: the owner
        // saw the corpses twitch at the end of the fall.
        const bool asleep = at->walker ? at->walkerFall.Frozen() : at->pose.Asleep();
        if(asleep && !at->reportedFrozen) {
            at->reportedFrozen = true;
            if(std::getenv("VRV_SCENARIO")) {
                if(at->walker) {
                    VrvLog("Death ragdoll: walker settled and frozen at %.2fs after death", now - at->firstDraw);
                } else {
                    const auto center = at->pose.Center();
                    VrvLog("Death ragdoll: pilot settled and frozen at %.2fs after death (rest upright %.2f, core %.2f m above terrain)",
                        now - at->firstDraw, at->pose.Upright(), center.y - TerrainFindFloor(center.x, center.z));
                }
            }
        }
    }
#endif
    if(at->walker) groundLift = WalkerGroundLift(*at, now, solved.data());
    for(size_t i = 0; i < nodes.size(); ++i) {
        solved[i].posit.y += groundLift;
        const int parent = at->parents[i];
        const auto local = parent < 0 ? solved[i] : ParentLocal(solved[i], solved[parent]);
        auto* node = const_cast<unsigned char*>(nodes[i]);
        if(!carried) std::memcpy(&originalLocal[i], node + 0x50, sizeof(Matrix));
        std::memcpy(node + 0x50, &local, sizeof(Matrix));
        std::memcpy(node + 0x90, &solved[i], sizeof(Matrix));
    }
    if(at->entityOffset) {
        const auto& root = solved[0];
        const auto& offset = *at->entityOffset;
        const Vector nextPos = Add(root.posit, wreck::Rotate(root, offset.posit));
        const bool settled = at->walker ? at->walkerFall.Frozen() : at->pose.Asleep();
        const float moved = at->hasLastEntityPos ? Length(Sub(nextPos, at->lastEntityPos)) : 1e30f;
        if(Finite(nextPos) && (!settled || moved > 0.05f) && (at->walker || moved > 0.15f)) {
            at->movedEntity = Matrix(wreck::Rotate(root, offset.right), wreck::Rotate(root, offset.up),
                wreck::Rotate(root, offset.front), nextPos);
            at->lastEntityPos = nextPos;
            at->hasLastEntityPos = true;
        }
    }
#ifdef VRV_TEST_HOOKS
    float chassisClearance = 0;
    if(at->walker && std::getenv("VRV_SCENARIO")) {
        const auto chassis = at->walkerFall.ChassisCenter(solved.data());
        chassisClearance = chassis.y - TerrainFindFloor(chassis.x, chassis.z);
        if(fresh) at->startChassisClearance = chassisClearance;
        if(carried && now != at->sampleAt && std::getenv("VRV_RAGDOLL_SETTLE")) {
            at->sampleAt = now;
            float movement = 0;
            for(size_t i = 0; i < at->previousPose.size(); ++i) {
                const auto& before = at->previousPose[i];
                movement = (std::max)({movement, Length(Sub(solved[i].posit, before.posit)),
                    Length(Sub(solved[i].up, before.up)), Length(Sub(solved[i].front, before.front))});
            }
            at->previousPose.assign(solved.begin(), solved.begin() + nodes.size());
            VrvLog("Ragdoll sample %s %.3f %.2f y %.3f x %.3f z %.3f up %.3f lift %.3f motion %.4f support %u",
                carrier->second.odf.c_str(), now, now - at->firstDraw, chassisClearance,
                chassis.x, chassis.z, solved[0].up.y, groundLift, movement, at->supportBone);
        }
        for(size_t i = 1; i < at->originalBoneLengths.size(); ++i) {
            const float length = Length(Sub(solved[i].posit, solved[at->parents[i]].posit));
            at->peakBoneDrift = (std::max)(at->peakBoneDrift, std::fabs(length - at->originalBoneLengths[i]));
        }
        for(const auto& [index, rest] : at->originalHinges) {
            const auto local = ParentLocal(solved[index], solved[at->parents[index]]);
            const float trace = Dot(Unit(local.right, rest.right), Unit(rest.right, local.right)) +
                Dot(Unit(local.up, rest.up), Unit(rest.up, local.up)) +
                Dot(Unit(local.front, rest.front), Unit(rest.front, local.front));
            const float degrees = std::acos((std::clamp)((trace - 1.0f) * 0.5f, -1.0f, 1.0f)) * 57.2957795f;
            at->peakHingeDegrees = (std::max)(degrees, at->peakHingeDegrees);
        }
    }
    if(!at->reported && now - at->firstDraw > 0.75f) {
        at->reported = true;
        if(std::getenv("VRV_SCENARIO")) {
            float minY = solved[0].posit.y, maxY = minY;
            for(size_t i = 1; i < nodes.size(); ++i) {
                minY = (std::min)(minY, solved[i].posit.y);
                maxY = (std::max)(maxY, solved[i].posit.y);
            }
            VrvLog("Death ragdoll: frame %d at %.2fs, origin %.2f %.2f %.2f, height %.2f, up %.2f %.2f %.2f", h,
                now - at->firstDraw, solved[0].posit.x, solved[0].posit.y, solved[0].posit.z, maxY - minY,
                solved[0].up.x, solved[0].up.y, solved[0].up.z);
            if(at->ground) VrvLog("Death ragdoll: walker ground contact, %zu vertices, peak lift %.2f m",
                at->ground->vertices.size(), at->peakGroundLift);
        }
    }
    if(carried && at->walker && !at->reportedRest && now - at->firstDraw > 2.35f &&
       std::getenv("VRV_SCENARIO")) {
        at->reportedRest = true;
        VrvLog("Death ragdoll: sample %s, up.y %.2f, chassis clearance %.2f -> %.2f m, peak joint bend %.1f deg, peak bone drift %.4f m, %zu ground vertices",
            carrier->second.odf.c_str(), solved[0].up.y, at->startChassisClearance, chassisClearance,
            at->peakHingeDegrees, at->peakBoneDrift, at->ground ? at->ground->vertices.size() : 0);
        if(at->ground && std::getenv("VRV_RAGDOLL_RIG")) {
            const Vector p = at->supportPoint;
            VrvLog("Death ragdoll rig: %s support bone %u, %.2f %.2f %.2f, floor %.2f",
                carrier->second.odf.c_str(), at->supportBone, p.x, p.y, p.z, TerrainFindFloor(p.x, p.z));
        }
    }
#endif
    const bool drawn = render(entity, context, camera);
    // MeshRoot submits a deferred skin draw that retains its node table.
    // A corpse carrier owns this pose for the rest of its short lifetime.
    if(carried) return drawn;
    for(size_t i = 0; i < nodes.size(); ++i) {
        auto* node = const_cast<unsigned char*>(nodes[i]);
        std::memcpy(node + 0x50, &originalLocal[i], sizeof(Matrix));
        std::memcpy(node + 0x90, raw[i].data(), sizeof(Matrix));
    }
    return drawn;
}

inline std::string CarrierName(const char* name) {
    std::string out = CarrierPrefix;
    for(size_t i = 0; i < 63 - sizeof(CarrierPrefix) - 4 && name[i]; ++i) {
        char ch = name[i];
        if(ch == '.' || ch == ':') break;
        if(ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
        if(!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) return {};
        out += ch;
    }
    return out.size() == sizeof(CarrierPrefix) - 1 ? std::string{} : out;
}

inline void CaptureDeath(Handle victim, Handle attacker, const unsigned char* entity) {
#ifdef VRV_TEST_HOOKS
    // T-960 probe tracing: gate-by-gate rejection reasons in VRV.log, only
    // when the probe environment asks for them.
    const bool traced = std::getenv("VRV_RAGDOLL_DEBUG") != nullptr;
    const auto refused = [&](const char* why) {
        if(traced) VrvLog("Death ragdoll debug: refused victim %d: %s", victim, why);
    };
#else
    const auto refused = [&](const char*) {};
#endif
    if(!Enabled()) {refused("disabled"); return;}
    if(GetCurWorld() != 0) {refused("world"); return;}
    if(pending.size() >= MaxBodies) {refused("pending full"); return;}
    if(replaced.count(victim)) {refused("already replaced"); return;}
    if(std::any_of(pending.begin(), pending.end(), [&](const PendingBody& body) {return body.original==victim;})) {refused("pending duplicate"); return;}
    if(std::any_of(carriers.begin(), carriers.end(), [&](const auto& body) {return body.second.original==victim;})) {refused("carrier duplicate"); return;}
    if(!messages::Readable(entity, 0x338)) {refused("entity not readable"); return;}
    const auto* table = *reinterpret_cast<const void* const* const*>(entity);
    const bool pilot = table == reinterpret_cast<const void* const*>(image + 0x3c260c);
    if(!(pilot ? settings.pilot : settings.walker)) {refused("kind switch"); return;}
    const int localTeam = GetLocalPlayerTeamNumber();
    if(localTeam > 0 && GetTeamNum(victim) != localTeam && !IsVisibleTo(victim, localTeam)) {refused("team"); return;}
    char name[64]{};
    if(!GetObjInfo(victim, Get_CFG, name)) {refused("objinfo"); return;}
    const auto odf = CarrierName(name);
    if(odf.empty()) {refused("carrier name"); return;}
    if(!DoesFileExist((odf + ".odf").c_str())) {refused("carrier odf"); return;}
    if(!attacker) attacker = reinterpret_cast<Handle (__thiscall*)(const void*)>(image + 0x156ad3)(entity);
    const auto& pose = *reinterpret_cast<const Matrix*>(entity + 0x50);
    const auto velocity = *reinterpret_cast<const Vector*>(entity + 0x320);
    const auto rawOmega = *reinterpret_cast<const Vector*>(entity + 0x32c);
    const auto omega = Finite(rawOmega) ? rawOmega : Vector(0, 0, 0);
    PendingBody body{odf, pose, velocity, HitDirection(attacker, pose.posit, pose.front), GetTime(), victim, !pilot, {}, {}, nullptr, false, omega};
    std::vector<const unsigned char*> nodes;
    ReadRig(entity, body.bones, nodes, &body.parents);
#ifdef VRV_TEST_HOOKS
    if(!pilot && std::getenv("VRV_WALKER_FAMILY"))
        VrvLog("Death ragdoll: captured %s (%zu joints)", odf.c_str(), nodes.size());
#endif
    pending.push_back(std::move(body));
}

inline void ObserveDeath(Handle victim, Handle attacker) {
    if(Enabled()) CaptureDeath(victim, attacker, Entity(victim));
}

// Boarding a craft removes/destroys the pilot entity; never spawn a corpse for it.
inline void NoteBoarding(Handle pilot) {
    if(!pilot) return;
    replaced[pilot] = GetTime();
    pending.erase(std::remove_if(pending.begin(), pending.end(),
        [pilot](const PendingBody& body) { return body.original == pilot; }), pending.end());
}

inline void __cdecl Sniped(const engine185::Registers* registers) {
    // This branch already passed Craft::SnipePilot's world and occupied seat
    // tests. Capture the pilot class and motion before the seat is cleared.
    if(!settings.pilot || pending.size() >= MaxBodies || GetCurWorld() != 0) return;
    const auto* craft = reinterpret_cast<const unsigned char*>(registers->esi);
    const Handle victim = *reinterpret_cast<const Handle*>(craft + 0x2e0);
    const int localTeam = GetLocalPlayerTeamNumber();
    if(localTeam > 0 && GetTeamNum(victim) != localTeam && !IsVisibleTo(victim, localTeam)) return;
    const auto* pilot = *reinterpret_cast<const unsigned char* const*>(craft + 0x7f0);
    if(!messages::Readable(pilot, 0x68)) return;
    const auto odf = CarrierName(reinterpret_cast<const char*>(pilot + 0x28));
    if(odf.empty()) return;
    const auto& transform = *reinterpret_cast<const Matrix*>(craft + 0x50);
    auto position = Add(transform.posit, Vector(0, 1.2f, 0));
    const auto* cockpit = *reinterpret_cast<const unsigned char* const*>(craft + 0x728);
    if(messages::Readable(cockpit, 0xd0)) {
        const auto point = *reinterpret_cast<const Vector*>(cockpit + 0xc0);
        if(Finite(point) && Length(Sub(point, transform.posit)) < 12.0f) position = point;
    }
    const auto front = Unit(Vector(transform.front.x, 0, transform.front.z), Vector(0, 0, 1));
    const auto direction = HitDirection(static_cast<Handle>(registers->edi), position, front);
    const auto velocity = *reinterpret_cast<const Vector*>(craft + 0x320);
    const auto rawOmega = *reinterpret_cast<const Vector*>(craft + 0x32c);
    const auto omega = Finite(rawOmega) ? rawOmega : Vector(0, 0, 0);
    const auto spawn = Add(position, Add(Scale(direction, 0.4f), Vector(0, 0.4f, 0)));
    if(Finite(spawn)) pending.push_back({odf,
        Matrix(Vector(front.z, 0, -front.x), Vector(0, 1, 0), front, spawn), velocity, direction, GetTime(), 0, false, {}, {}, nullptr, false, omega});
}

inline bool WriteCall(unsigned char* target, const unsigned char* bytes) {
    DWORD old = 0;
    if(!VirtualProtect(target, sizeof(DrawOriginal), PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(target, bytes, sizeof(DrawOriginal));
    const bool flushed = FlushInstructionCache(GetCurrentProcess(), target, sizeof(DrawOriginal)) != FALSE;
    DWORD ignored = 0;
    return VirtualProtect(target, sizeof(DrawOriginal), old, &ignored) != FALSE && flushed;
}
inline bool Install(HMODULE module) {
    auto* base = engine185::VerifiedApiImage(module);
    if(!base || !meshpose::Compatible(module)) return false;
    const auto* site = base + DrawCall;
    constexpr unsigned char parentLink[] = {0x8b, 0x8f, 0xf0, 0, 0, 0};
    constexpr unsigned char localMatrix[] = {0x8b, 0x41, 0x50, 0x89, 0x07};
    if(!messages::Readable(site, sizeof(DrawOriginal)) || std::memcmp(site, DrawOriginal, sizeof(DrawOriginal)) ||
       !messages::Readable(base + 0x2b9a08, sizeof(parentLink)) ||
       std::memcmp(base + 0x2b9a08, parentLink, sizeof(parentLink)) ||
       !messages::Readable(base + 0x2b7db3, sizeof(localMatrix)) ||
       std::memcmp(base + 0x2b7db3, localMatrix, sizeof(localMatrix))) return false;
    if(!snipeHook.Install(module, SnipeSite, SnipeOriginal, sizeof(SnipeOriginal), &Sniped)) return false;
    const auto relative = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Draw) -
        reinterpret_cast<std::uintptr_t>(site + 5));
    drawPatch[0] = 0xe8;
    std::memcpy(drawPatch.data() + 1, &relative, sizeof(relative));
    drawPatch[5] = 0x90;
    if(!WriteCall(base + DrawCall, drawPatch.data())) {
        if(!std::memcmp(site, drawPatch.data(), drawPatch.size())) WriteCall(base + DrawCall, DrawOriginal);
        snipeHook.Remove();
        return false;
    }
    image = base;
    Vrv185SetRagdollDeathCallback(&CaptureDeath);
    return true;
}
inline void Reset() {
    settings = {};
    corpses.clear();
    pending.clear();
    carriers.clear();
    replaced.clear();
    walkerGround.clear();
    blastCount = nextBlast = 0;
    lastTurnTime = -1.0f;
}
inline bool Remove() {
    Reset();
    Vrv185SetRagdollDeathCallback(nullptr);
    attempted = false;
    const bool call = !image || (!std::memcmp(image + DrawCall, drawPatch.data(), drawPatch.size()) &&
        WriteCall(image + DrawCall, DrawOriginal));
    if(call) image = nullptr;
    return snipeHook.Remove() && call;
}
inline void Turn(Settings next, bool (*loadSkin)(const std::string&, meshskin::Model&)) {
    if(IsNetworkOn()) { settings = {}; return; }
#ifdef VRV_TEST_HOOKS
    // GamePrefs omits experimental keys. Select the test mode independently
    // so restoring the player's preferences cannot disable it mid-mission.
    static const std::string testMode = []() -> std::string {
        if(const char* mode = std::getenv("VRV_TEST_RAGDOLL")) return mode;
        const char* scenario = std::getenv("VRV_SCENARIO");
        return scenario && !std::strcmp(scenario, "deathragdoll") ? "all" : "";
    }();
    if(!testMode.empty()) {
        next.pilot = testMode == "pilot" || testMode == "all";
        next.walker = testMode == "walker" || testMode == "all";
    }
#endif
    if(!image && !attempted && (next.pilot || next.walker)) {
        attempted = true;
        VrvLog("Death ragdoll: public185 render hooks %s", Install(GetModuleHandleW(nullptr)) ? "active" : "unavailable");
    }
    if(!image) return;
    settings = next;
    const float now = GetTime();
    if(lastTurnTime >= 0.0f && now < lastTurnTime) {
        // Save/load or mission time rewind: discard stale corpse clocks so new falls run cleanly.
        corpses.clear(); pending.clear(); carriers.clear(); replaced.clear();
        blastCount = nextBlast = 0;
    }
    lastTurnTime = now;
    for(auto it = replaced.begin(); it != replaced.end();)
        if(now - it->second > 8.0f) it = replaced.erase(it); else ++it;
    // Never evict a settled carried corpse just because the camera looked away for >5s;
    // doing so caused the carrier to re-spawn upright and fall a second time when seen again.
    // Unsupported carried rigs are pruned immediately so they do not hold carrier slots forever.
    for(auto it = corpses.begin(); it != corpses.end();) {
        if(Entity(it->handle) != it->entity) { it = corpses.erase(it); continue; }
        if(!it->supported) {
            const auto carrierIt = carriers.find(it->handle);
            if(carrierIt != carriers.end()) {
                const Handle h = carrierIt->first;
                carriers.erase(carrierIt);
                RemoveObject(h);
            }
            it = corpses.erase(it);
            continue;
        }
        if(carriers.count(it->handle) != 0) { ++it; continue; }
        if(now - it->seen > 5.0f) it = corpses.erase(it);
        else ++it;
    }
    // Native emitters and frustum culling follow the carrier transform between mesh draws.
    for(auto& corpse : corpses) if(corpse.movedEntity && (corpse.walker ? settings.walker : settings.pilot)) {
        SetPosition(corpse.handle, *corpse.movedEntity);
        corpse.movedEntity.reset();
    }
    for(auto it = carriers.begin(); it != carriers.end();) {
        if(!Entity(it->first)) {
            if(now - it->second.time > 0.5f) it = carriers.erase(it);
            else ++it;
        } else if(!(it->second.walker ? settings.walker : settings.pilot)) {
            const Handle h = it->first;
            it = carriers.erase(it);
            RemoveObject(h);
        } else {
            ++it;
        }
    }
    for(auto& shot : pending) {
        if(!(shot.walker ? settings.walker : settings.pilot)) continue;
        if(now - shot.time > 0.5f || !DoesFileExist((shot.odf + ".odf").c_str())) continue;
        while((carriers.size() >= MaxBodies || corpses.size() >= MaxBodies) && EvictOneCorpse()) {}
        if(carriers.size() >= MaxBodies) continue;
        const Handle h = BuildObject(shot.odf.c_str(), 0, shot.pose);
        if(!h) continue;
        if(shot.walker) {
            auto [cached, inserted] = walkerGround.try_emplace(shot.odf);
            auto& ground = cached->second;
            if(inserted) loadSkin(shot.odf.substr(sizeof(CarrierPrefix) - 1), ground);
            if(!ground.vertices.empty()) shot.ground = &ground;
        }
        // A newly spawned mesh can be initialized on the first visible draw.
        // Keep the stock model until that draw accepts the carrier's rig.
#ifdef VRV_TEST_HOOKS
        if(std::getenv("VRV_RAGDOLL_RIG"))
            VrvLog("Death ragdoll rig: built %s handle %d", shot.odf.c_str(), h);
#endif
        carriers.emplace(h, std::move(shot));
    }
    pending.clear();
}
} }
