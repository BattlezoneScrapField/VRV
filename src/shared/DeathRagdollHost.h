#pragma once
#include "DeathRagdoll.h"
#include "EngineApi.h"
#include "EngineApiProfile.h"
#include "EngineEvents.h"
#include "EngineMeshPose.h"
#include "VrvLog.h"
#include <array>
#include <cctype>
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
#ifdef VRV_TEST_HOOKS
    float firstDraw = 0;
    bool reported = false, reportedRest = false;
    float peakGroundLift = 0;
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
inline bool Enabled() { return image && (settings.pilot || settings.walker); }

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
    for(auto& corpse : corpses)
        if(corpse.supported && (corpse.walker ? settings.walker : settings.pilot)) Kick(corpse, blast);
    blasts[nextBlast] = blast;
    nextBlast = (nextBlast + 1) % blasts.size();
    blastCount = (std::min)(blastCount + 1, static_cast<unsigned>(blasts.size()));
}

inline bool ReadRig(const unsigned char* entity, std::vector<meshskin::Matrix>& raw,
                    std::vector<const unsigned char*>& nodes, std::vector<int>* parents = nullptr) {
    meshpose::ReadableRegions readable;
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

inline void Start(Corpse& corpse, const std::vector<meshskin::Matrix>& raw,
                  const std::vector<const unsigned char*>& nodes, const PendingBody* body, float now) {
    const auto* entity = corpse.entity;
    const auto& transform = *reinterpret_cast<const Matrix*>(entity + 0x50);
    const auto motion = *reinterpret_cast<const Vector*>(entity + 0x320);
    const auto omega = *reinterpret_cast<const Vector*>(entity + 0x32c);
    const auto spin = Scale(wreck::Rotate(transform, omega), -1);
    std::vector<Matrix> pose;
    pose.reserve(raw.size());
    const bool originalRig = body && body->parents == corpse.parents && body->bones.size() == raw.size();
    for(const auto& bone : originalRig ? body->bones : raw)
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
        roles.push_back(BoneRole(name, corpse.walker));
    }
    const float tuning = corpse.walker ? settings.walkerKick : settings.pilotKick;
    const bool ejected = body && !body->original;
    const auto attacker = body ? 0 : reinterpret_cast<Handle (__thiscall*)(const void*)>(image + 0x156ad3)(entity);
    const auto direction = body ? body->direction : HitDirection(attacker, pose[0].posit, transform.front);
    auto velocity = body ? body->velocity : motion;
    const auto forward = Unit(Vector(transform.front.x, 0, transform.front.z), Vector(0, 0, 1));
    const auto right = Cross(Vector(0, 1, 0), forward);
    const float fallSide = Dot(direction, right) < -0.05f ? -1.0f : 1.0f;
    const auto kick = corpse.walker ? Scale(Add(direction, Scale(right, fallSide)), tuning * 0.55f) :
        Scale(direction, tuning * (ejected ? 5.5f : 2.4f));
    velocity = Add(velocity, Add(kick, Vector(0, tuning * (ejected ? 2.5f : 0.35f), 0)));
    if(corpse.walker) corpse.supported = corpse.walkerFall.Start(pose, corpse.parents, roles, velocity,
        Scale(forward, -fallSide), now);
    else {
        const auto tip = Scale(Cross(Vector(0, 1, 0), direction), tuning * 1.9f);
        corpse.supported = corpse.pose.Start(pose, corpse.parents, velocity, Add(spin, tip), false, now, roles);
    }
    if(!corpse.supported) return;
    if(body && body->original) replaced[body->original] = now;
    for(unsigned i = 0; i < blastCount; ++i)
        if(now >= blasts[i].time && now - blasts[i].time <= 0.17f) Kick(corpse, blasts[i]);
    VrvLog("Death ragdoll: %s, %zu joints, inherited %.2f m/s",
        ejected ? "sniped pilot" : corpse.walker ? "walker" : "pilot", pose.size(), Length(body ? body->velocity : motion));
#ifdef VRV_TEST_HOOKS
    if(corpse.walker && body) VrvLog("Death ragdoll: walker carrier %s, %zu skin vertices",
        body->odf.c_str(), body->ground ? body->ground->vertices.size() : 0);
#endif
}

inline float WalkerGroundLift(Corpse& corpse, float now, const Matrix* solved) {
    if(corpse.groundAt == now) return 0;
    corpse.groundAt = now;
    const auto* skin = corpse.ground;
    const size_t count = corpse.walkerFall.Size();
    float clearance = -1e30f;
    const auto sample = [&](float x, float y, float z) {
        const float floor = TerrainFindFloor(x, z);
        if(std::isfinite(floor)) clearance = (std::max)(clearance, floor - y);
    };
    if(skin) {
        std::vector<meshskin::Matrix> bones(count);
        for(size_t i = 0; i < count; ++i) std::memcpy(bones[i].data(), &solved[i], sizeof(Matrix));
        for(unsigned vertex = 0; vertex < skin->vertices.size(); ++vertex) {
            meshskin::Point p;
            if(meshskin::Position(*skin, vertex, bones, p)) sample(p[0], p[1], p[2]);
        }
    } else {
        for(size_t i = 0; i < count; ++i) {
            const auto p = solved[i].posit;
            sample(p.x, p.y, p.z);
        }
    }
    const float lift = corpse.walkerFall.GroundContact(clearance);
#ifdef VRV_TEST_HOOKS
    corpse.peakGroundLift = (std::max)(corpse.peakGroundLift, lift);
#endif
    return lift;
}

inline bool __fastcall Draw(unsigned char* entity, void*, void* context, void* camera) {
    const auto* table = *reinterpret_cast<const void* const* const*>(entity);
    const auto render = reinterpret_cast<bool (__thiscall*)(void*, void*, void*)>(table[0x9c / 4]);
    if(!Enabled()) return render(entity, context, camera);
    const bool person = table == reinterpret_cast<const void* const*>(image + 0x3c260c);
    const bool walker = table == reinterpret_cast<const void* const*>(image + 0x3c73dc);
    if(carriers.empty() && ((!person || !settings.pilot) && (!walker || !settings.walker)))
        return render(entity, context, camera);
    if(!messages::Readable(entity, 0x334 + sizeof(float))) return render(entity, context, camera);
    const Handle h = *reinterpret_cast<const Handle*>(entity + 0x2e0);
    const auto carrier = carriers.find(h);
    if((person ? settings.pilot : settings.walker) && replaced.count(h)) return false;
    const bool carried = carrier != carriers.end() && (carrier->second.walker ? settings.walker : settings.pilot);
    const bool dying = (*reinterpret_cast<const unsigned*>(entity + 0x2e8) & 0x400) != 0;
    if(!h || (!carried && (!dying || !((person && settings.pilot) || (walker && settings.walker)))))
        return render(entity, context, camera);

    const float now = GetTime();
    auto at = std::find_if(corpses.begin(), corpses.end(), [&](const Corpse& corpse) {
        return corpse.entity == entity && corpse.handle == h;
    });
    const bool fresh = at == corpses.end();
    if((fresh && corpses.size() >= MaxBodies) || (!fresh && !at->supported)) return render(entity, context, camera);
    std::vector<meshskin::Matrix> raw;
    std::vector<const unsigned char*> nodes;
    std::vector<int> parents;
    if(!ReadRig(entity, raw, nodes, fresh ? &parents : nullptr)) return render(entity, context, camera);
    if(fresh) {
        corpses.push_back({h, entity, carried ? carrier->second.walker : walker, false, now, {}, std::move(parents)});
        at = std::prev(corpses.end());
        if(carried) at->ground = carrier->second.ground;
        Start(*at, raw, nodes, carried ? &carrier->second : nullptr, now);
        if(!at->supported) return render(entity, context, camera);
#ifdef VRV_TEST_HOOKS
        at->firstDraw = now;
#endif
    }
    if((at->walker ? at->walkerFall.Size() : at->pose.Size()) != nodes.size()) return render(entity, context, camera);
    at->seen = now;
    // Rigid draws read world matrices. The skinned palette builds its own
    // matrices from FamilyNode +0x50 and the parent chain (RVA 0x2b7d70).
    std::array<Matrix, Body::MaxJoints> solved, originalLocal;
    const float gravity = (std::min)(Vrv185GetGravity(), 80.0f);
    float groundLift = 0;
    if(at->walker) {
        at->walkerFall.Advance(now, gravity);
        at->walkerFall.Solve(at->parents, solved.data());
        groundLift = WalkerGroundLift(*at, now, solved.data());
    } else {
        at->pose.Advance(now, gravity, TerrainFindFloor);
        for(size_t i = 0; i < nodes.size(); ++i) solved[i] = at->pose.Pose(i);
    }
    for(size_t i = 0; i < nodes.size(); ++i) {
        solved[i].posit.y += groundLift;
        const int parent = at->parents[i];
        const auto local = parent < 0 ? solved[i] : ParentLocal(solved[i], solved[parent]);
        auto* node = const_cast<unsigned char*>(nodes[i]);
        if(!carried) std::memcpy(&originalLocal[i], node + 0x50, sizeof(Matrix));
        std::memcpy(node + 0x50, &local, sizeof(Matrix));
        std::memcpy(node + 0x90, &solved[i], sizeof(Matrix));
    }
#ifdef VRV_TEST_HOOKS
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
       std::getenv("VRV_WALKER_FAMILY")) {
        at->reportedRest = true;
        VrvLog("Death ragdoll: resting %s, up.y %.2f, ground sample %zu vertices",
            carrier->second.odf.c_str(), solved[0].up.y, at->ground ? at->ground->vertices.size() : 0);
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
    if(!Enabled() || GetCurWorld() != 0 || pending.size() >= MaxBodies ||
       replaced.count(victim) || std::any_of(pending.begin(), pending.end(), [&](const PendingBody& body) {return body.original==victim;}) ||
       std::any_of(carriers.begin(), carriers.end(), [&](const auto& body) {return body.second.original==victim;})) return;
    if(!messages::Readable(entity, 0x334)) return;
    const auto* table = *reinterpret_cast<const void* const* const*>(entity);
    const bool pilot = table == reinterpret_cast<const void* const*>(image + 0x3c260c);
    if(!(pilot ? settings.pilot : settings.walker)) return;
    const int localTeam = GetLocalPlayerTeamNumber();
    if(localTeam > 0 && GetTeamNum(victim) != localTeam && !IsVisibleTo(victim, localTeam)) return;
    char name[64]{};
    if(!GetObjInfo(victim, Get_CFG, name)) return;
    const auto odf = CarrierName(name);
    if(odf.empty() || !DoesFileExist((odf + ".odf").c_str())) return;
    const auto& pose = *reinterpret_cast<const Matrix*>(entity + 0x50);
    const auto velocity = *reinterpret_cast<const Vector*>(entity + 0x320);
    PendingBody body{odf, pose, velocity, HitDirection(attacker, pose.posit, pose.front), GetTime(), victim, !pilot, {}, {}};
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
    const auto spawn = Add(position, Add(Scale(direction, 0.4f), Vector(0, 0.4f, 0)));
    if(Finite(spawn)) pending.push_back({odf,
        Matrix(Vector(front.z, 0, -front.x), Vector(0, 1, 0), front, spawn), velocity, direction, GetTime(), 0, false, {}, {}});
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
    if(!image && !attempted && (next.pilot || next.walker)) {
        attempted = true;
        VrvLog("Death ragdoll: public185 render hooks %s", Install(GetModuleHandleW(nullptr)) ? "active" : "unavailable");
    }
    if(!image) return;
    settings = next;
    const float now = GetTime();
    for(auto it = replaced.begin(); it != replaced.end();)
        if(now - it->second > 5.0f) it = replaced.erase(it); else ++it;
    corpses.erase(std::remove_if(corpses.begin(), corpses.end(), [&](const Corpse& corpse) {
        return Entity(corpse.handle) != corpse.entity || now - corpse.seen > 5.0f;
    }), corpses.end());
    for(auto it = carriers.begin(); it != carriers.end();) {
        if(!Entity(it->first)) {
            it = carriers.erase(it);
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
        if(carriers.size() >= MaxBodies || now - shot.time > 0.5f || !DoesFileExist((shot.odf + ".odf").c_str())) continue;
        const Handle h = BuildObject(shot.odf.c_str(), 0, shot.pose);
        const auto* entity = Entity(h);
        std::vector<meshskin::Matrix> raw;
        std::vector<const unsigned char*> nodes;
        std::vector<int> parents;
        if(!ReadRig(entity, raw, nodes, &parents)) {
#ifdef VRV_TEST_HOOKS
            if(shot.walker && std::getenv("VRV_WALKER_FAMILY"))
                VrvLog("Death ragdoll: rejected carrier %s (handle %d, %zu joints)", shot.odf.c_str(), h, nodes.size());
#endif
            if(h) RemoveObject(h);
            continue;
        }
        if(shot.walker) {
            auto [cached, inserted] = walkerGround.try_emplace(shot.odf);
            auto& ground = cached->second;
            if(inserted) loadSkin(shot.odf.substr(sizeof(CarrierPrefix) - 1), ground);
            if(!ground.vertices.empty() && ground.bones == raw.size()) shot.ground = &ground;
#ifdef VRV_TEST_HOOKS
            else VrvLog("Death ragdoll: walker ground unavailable for %s (%u mesh bones, %zu live)",
                shot.odf.c_str(), ground.bones, raw.size());
#endif
        }
        carriers.emplace(h, std::move(shot));
    }
    pending.clear();
}
} }
