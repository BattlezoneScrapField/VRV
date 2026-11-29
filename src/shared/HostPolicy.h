#pragma once
// Host feature policy for MPI/PVP. This header contains no engine calls or I/O.
// The launch adapter owns publication; local preferences never own gameplay.
#include <array>
#include <cstdint>
#include <sstream>
#include <string>
#include <utility>

namespace vrv { namespace hostpolicy {

enum class Scope { Gameplay, Presentation, Local, Required, AssetBaseline, Deferred };
enum Flag : unsigned {
    Jet, Shields, TacticalOrders, AutoBuild, AutoPods, AutoRepair,
    CpuTactics, HoverAces, Wrecks, SatelliteOrders, PilotDescent,
    Hitmarkers, HitSounds, Announcer, Killfeed, TargetHud, ScreenEffects,
    JetEffects, ShieldEffects, WreckAudio, FlagCount
};
using Mask = std::uint32_t;
static_assert(FlagCount < 32, "The version-1 carrier has a 32-bit feature mask");
constexpr Mask Bit(Flag flag) {
    return static_cast<unsigned>(flag) < FlagCount ? Mask(1) << static_cast<unsigned>(flag) : Mask(0);
}
constexpr Mask KnownMask = (Mask(1) << FlagCount) - 1;
constexpr Mask DefaultMask = KnownMask;
constexpr int PresetCount = 3;
// Below 32 is shared session storage in public185. Higher string indices are
// player-remapped, even though the engine has a larger backing array.
constexpr const char* CarrierVar = "network.session.svar15";
constexpr const char* CarrierPrefix = "VRVHP1:";

struct Feature {
    const char* id;
    const char* label;
    Scope scope;
    Mask bit;
    const char* source;
};
// Host flags are usable only once the launch adapter and their actual consumers
// are wired. This catalogue alone does not implement or advertise a switch.
inline constexpr Feature Features[] = {
    {"jet", "Craft jet", Scope::Gameplay, Bit(Jet), "UnitOrders.cpp/EngineJet.h"},
    {"shields", "Craft shields", Scope::Gameplay, Bit(Shields), "UnitOrders.cpp/ShieldCore.h"},
    {"orders", "VRV tactical commands", Scope::Gameplay, Bit(TacticalOrders), "UnitOrders.cpp"},
    {"autobuild", "Automatic production", Scope::Gameplay, Bit(AutoBuild), "UnitOrders.cpp"},
    {"autopods", "Automatic repair pods", Scope::Gameplay, Bit(AutoPods), "UnitOrders.cpp"},
    {"repair", "Automatic repair trips", Scope::Gameplay, Bit(AutoRepair), "UnitOrders.cpp/HuntTactics.cpp/UnitDefense.cpp"},
    {"cpu", "VRV computer tactics", Scope::Gameplay, Bit(CpuTactics), "CpuDirector.cpp/CpuTactics.h"},
    {"aces", "Hover aces", Scope::Gameplay, Bit(HoverAces), "UnitOrders.cpp/NativeHover.h"},
    {"wrecks", "VRV wreck motion", Scope::Gameplay, Bit(Wrecks), "ClassicWrecks.cpp"},
    {"satorders", "Satellite order queues", Scope::Gameplay, Bit(SatelliteOrders), "UnitOrders.cpp/SatelliteRtsHost.cpp"},
    {"descent", "Pilot descent correction", Scope::Gameplay, Bit(PilotDescent), "PilotFallingPhysics.h"},
    {"hitmarkers", "Hitmarkers", Scope::Presentation, Bit(Hitmarkers), "HitmarkerHost.cpp"},
    {"hitsounds", "Hit sounds", Scope::Presentation, Bit(HitSounds), "HitmarkerHost.cpp"},
    {"announcer", "Announcer", Scope::Presentation, Bit(Announcer), "AnnouncerHost.cpp"},
    {"killfeed", "Killfeed", Scope::Presentation, Bit(Killfeed), "KillfeedHost.cpp"},
    {"targethud", "VRV target information", Scope::Presentation, Bit(TargetHud), "UnitOrders.cpp/TargetHud.h"},
    {"screenfx", "VRV screen effects", Scope::Presentation, Bit(ScreenEffects), "UnitOrders.cpp"},
    {"jetfx", "VRV jet effects", Scope::Presentation, Bit(JetEffects), "UnitOrders.cpp"},
    {"shieldfx", "Shield effects", Scope::Presentation, Bit(ShieldEffects), "UnitOrders.cpp"},
    {"wreckaudio", "VRV wreck audio", Scope::Presentation, Bit(WreckAudio), "ClassicWrecks.cpp"},
    {"camera", "Camera and input preferences", Scope::Local, 0, "GamePrefs.h/SatelliteViewSettings.h"},
    {"theme", "Themes and crosshairs", Scope::Local, 0, "GamePrefs.h/CrosshairHost.cpp"},
    {"audiofiles", "Local sound packs", Scope::Local, 0, "Extras.h/Prepare-LocalCombatSounds.ps1"},
    {"graphics", "Graphics and native audio", Scope::Local, 0, "VrvPreferences.h/ClassicAudioHost.h"},
    {"nativeabi", "Native callback ABI guards", Scope::Required, 0, "EngineCommandInput.h/EngineEvents.h"},
    {"transport", "Shared command transport", Scope::Required, 0, "EngineOrderStream.h/NativeOrderStream.h"},
    {"prediction", "Prediction and snapshot integrity", Scope::Required, 0, "EngineJet.h/EngineWorldMotion.h"},
    {"saveformat", "Save and join compatibility", Scope::Required, 0, "UnitOrders.cpp/MapCompatibility.h"},
    {"assets", "VSR unit and weapon assets", Scope::AssetBaseline, 0, "WorkshopBootstrap.cpp/Get-PackageData.ps1"},
    {"laser", "Laser launcher asset integration", Scope::AssetBaseline, 0, "EngineLaserRocket.h/ibarmo.odf"},
    {"facing", "Automatic building facing", Scope::Deferred, 0, "T-569"},
    {"snipehop", "Complete native snipe-hop", Scope::Deferred, 0, "T-574"},
    {"pilotfps", "Native pilot steering transport", Scope::Required, 0, "EnginePilotSteer.h"},
    {"radar", "Cockpit radar density and airborne line", Scope::Local, 0, "GamePrefs.h/EngineRadarGrid.h"},
    {"campod", "Camera pod view of allied players", Scope::Local, 0, "CamPodWatch.h"}
};

inline bool Valid(Mask mask) { return (mask & ~KnownMask) == 0; }
inline bool Allowed(Mask mask, Flag flag) {
    const unsigned index = static_cast<unsigned>(flag);
    return index < FlagCount && Valid(mask) && (mask & Bit(flag)) != 0;
}
inline bool Set(Mask& mask, Flag flag, bool enabled) {
    if(static_cast<unsigned>(flag) >= FlagCount || !Valid(mask)) return false;
    mask = enabled ? mask | Bit(flag) : mask & ~Bit(flag);
    return true;
}
inline bool Effective(Mask mask, Flag flag) {
    if(!Allowed(mask, flag)) return false;
    if(flag == JetEffects) return Allowed(mask, Jet);
    if(flag == ShieldEffects) return Allowed(mask, Shields);
    if(flag == WreckAudio) return Allowed(mask, Wrecks);
    return true;
}
inline bool CanPublish(bool network, bool server, bool launched) {
    return network && server && !launched;
}

// Exact syntax and fixed width keep the shared string small and unambiguous.
// Parse failure never changes the caller's previous policy.
inline std::string Encode(Mask mask) {
    if(!Valid(mask)) return {};
    static constexpr char hex[] = "0123456789abcdef";
    std::string out = CarrierPrefix;
    for(int shift = 28; shift >= 0; shift -= 4) out += hex[(mask >> shift) & 15];
    return out;
}
enum class CarrierStatus { Valid, Missing, Foreign, Invalid };
inline CarrierStatus Decode(const std::string& text, Mask& result) {
    if(text.empty()) return CarrierStatus::Missing;
    if(text.compare(0, 5, "VRVHP") != 0) return CarrierStatus::Foreign;
    if(text.size() != 15 || text.compare(0, 7, CarrierPrefix) != 0) return CarrierStatus::Invalid;
    Mask parsed = 0;
    for(size_t i = 7; i < text.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(text[i]);
        const unsigned digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : 16;
        if(digit >= 16) return CarrierStatus::Invalid;
        parsed = (parsed << 4) | digit;
    }
    if(!Valid(parsed)) return CarrierStatus::Invalid;
    result = parsed;
    return CarrierStatus::Valid;
}
inline bool MayReplaceCarrier(const std::string& existing) {
    Mask ignored = DefaultMask;
    const auto status = Decode(existing, ignored);
    return status == CarrierStatus::Missing || status == CarrierStatus::Valid;
}
enum class PublishAction { Write, Unchanged, KeepForeignDefaults, Denied, InvalidMask, InvalidCarrier, Collision };
inline PublishAction PreparePublish(Mask desired, const std::string& existing, bool network, bool server, bool launched) {
    if(!CanPublish(network, server, launched)) return PublishAction::Denied;
    if(!Valid(desired)) return PublishAction::InvalidMask;
    Mask previous = DefaultMask;
    switch(Decode(existing, previous)) {
    case CarrierStatus::Missing: return PublishAction::Write;
    case CarrierStatus::Valid: return previous == desired ? PublishAction::Unchanged : PublishAction::Write;
    // A legacy map using this slot can still start with unmodified VRV
    // defaults. An actual feature override cannot overwrite that map's data.
    case CarrierStatus::Foreign: return desired == DefaultMask ? PublishAction::KeepForeignDefaults : PublishAction::Collision;
    case CarrierStatus::Invalid: return PublishAction::InvalidCarrier;
    }
    return PublishAction::InvalidCarrier;
}

inline bool ValidName(const std::string& name) {
    if(name.empty() || name.size() > 31 || name.front() == ' ' || name.back() == ' ') return false;
    for(unsigned char c : name)
        if(c < 32 || c > 126 || c == '|' || c == '\'' || c == '"' || c == '\\') return false;
    return true;
}
struct Preset { bool present = false; std::string name; Mask mask = DefaultMask; };
struct Presets { Mask current = DefaultMask; std::array<Preset, PresetCount> slots; };
inline bool SavePreset(Presets& bank, int slot, const std::string& name) {
    if(slot < 0 || slot >= PresetCount || !ValidName(name) || !Valid(bank.current)) return false;
    bank.slots[slot] = Preset{true, name, bank.current};
    return true;
}
inline bool LoadPreset(Presets& bank, int slot) {
    if(slot < 0 || slot >= PresetCount) return false;
    const auto& preset = bank.slots[slot];
    if(!preset.present || !ValidName(preset.name) || !Valid(preset.mask)) return false;
    bank.current = preset.mask;
    return true;
}
inline void ResetCurrent(Presets& bank) { bank.current = DefaultMask; }

// The host adapter reuses the existing profile's atomic writer. No filename,
// script or shell command from a preset name is ever executed.
inline bool FormatPresets(const Presets& bank, std::string& result) {
    if(!Valid(bank.current)) return false;
    std::string text = "VRV-HOST-PRESETS 1\ncurrent=" + Encode(bank.current) + "\n";
    for(int i = 0; i < PresetCount; ++i) {
        const auto& preset = bank.slots[i];
        text += "slot" + std::to_string(i + 1) + "=";
        if(preset.present) {
            if(!ValidName(preset.name) || !Valid(preset.mask)) return false;
            text += Encode(preset.mask) + "|" + preset.name;
        } else text += "-";
        text += "\n";
    }
    result = std::move(text);
    return true;
}
inline bool ParsePresets(const std::string& text, Presets& result) {
    if(text.size() > 1024 || text.find('\0') != text.npos) return false;
    std::istringstream stream(text);
    std::string line;
    const auto next = [&]() {
        if(!std::getline(stream, line)) return false;
        if(!line.empty() && line.back() == '\r') line.pop_back();
        return true;
    };
    if(!next() || line != "VRV-HOST-PRESETS 1") return false;
    Presets parsed;
    unsigned seen = 0;
    while(next()) {
        if(line.compare(0, 8, "current=") == 0) {
            if((seen & 1) || Decode(line.substr(8), parsed.current) != CarrierStatus::Valid) return false;
            seen |= 1;
            continue;
        }
        if(line.size() < 6 || line.compare(0, 4, "slot") != 0 || line[4] < '1' || line[4] > '3' || line[5] != '=') return false;
        const int slot = line[4] - '1';
        const unsigned mark = 2u << slot;
        if(seen & mark) return false;
        seen |= mark;
        const std::string value = line.substr(6);
        if(value == "-") continue;
        const auto split = value.find('|');
        if(split == value.npos || Decode(value.substr(0, split), parsed.slots[slot].mask) != CarrierStatus::Valid ||
            !ValidName(value.substr(split + 1))) return false;
        parsed.slots[slot].present = true;
        parsed.slots[slot].name = value.substr(split + 1);
    }
    if(seen != 15) return false;
    result = std::move(parsed);
    return true;
}

// Runtime session policy synchronized from the host carrier (network.session.svar15)
// on mission start/load and persisted across late joins via UnitOrders' tail.
// Local games (!active) always keep all features effective; missing/foreign/invalid
// carriers fail safe to DefaultMask so legacy maps never lock out VRV features.
struct SessionState {
    bool active = false;
    Mask mask = DefaultMask;
};
inline SessionState& Session() {
    static SessionState state;
    return state;
}
inline Mask SessionMask() { return Session().mask; }
inline bool SessionActive() { return Session().active; }
inline void ResetSession() { Session() = SessionState{}; }
inline void SetSessionMask(Mask mask) {
    Session().mask = Valid(mask) ? mask : DefaultMask;
}
inline CarrierStatus SyncSession(bool network, const char* rawCarrier) {
    auto& state = Session();
    state.active = network;
    if(!network) {
        state.mask = DefaultMask;
        return CarrierStatus::Missing;
    }
    Mask parsed = DefaultMask;
    const auto status = Decode(rawCarrier ? std::string(rawCarrier) : std::string(), parsed);
    state.mask = (status == CarrierStatus::Valid) ? parsed : DefaultMask;
    return status;
}
inline bool SessionEffective(Flag flag) {
    const auto& state = Session();
    return !state.active || Effective(state.mask, flag);
}

}} // namespace vrv::hostpolicy
