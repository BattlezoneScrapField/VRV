#pragma once
#include "HostPolicy.h"

namespace vrv { namespace hostpolicy {
struct Role {bool network=false,server=false,launched=false;};
inline bool CanEdit(const Role& role) {return !role.launched && (!role.network || role.server);}
enum class MenuAction {Apply,Save,Reset,Load,Store,Launch};
enum class MenuResult {
    Applied,Saved,DraftChanged,LaunchRequested,Denied,InvalidDraft,InvalidName,
    MissingPreset,InvalidSlot,ProfileProtected,WriteFailed,CarrierInvalid,
    CarrierCollision,CarrierReadFailed,PublishFailed,LaunchFailed
};

// The native shell adapter supplies bounded UI reads, actual engine roles,
// the existing profile atomic writer, and the native network/launch calls.
// Save/Store write LOCAL presets only; Apply publishes lobby policy. Launch
// publishes the latest draft synchronously before the native launch command.
class Menu {
    Presets bank_;
    bool profileWritable_=false;
public:
    const Presets& Bank() const {return bank_;}
    bool ProfileWritable() const {return profileWritable_;}
    // Invalid/future-version profiles are retained, not silently overwritten
    // with defaults. A missing file is a valid new profile.
    bool Initialize(const std::string& text,bool missing) {
        Presets candidate;
        if(!missing && !ParsePresets(text,candidate)) {bank_=Presets{};profileWritable_=false;return false;}
        bank_=std::move(candidate);profileWritable_=true;return true;
    }
    template<class Backend> MenuResult Execute(MenuAction action,Backend& io,int slot=-1) {
        const Role role=io.CurrentRole();
        if(!CanEdit(role) || (action==MenuAction::Launch && !role.network)) return MenuResult::Denied;
        if(action==MenuAction::Load || action==MenuAction::Store) {
            if(slot<0 || slot>=PresetCount) return MenuResult::InvalidSlot;
        }
        if(action==MenuAction::Reset) {
            return io.WriteDraft(DefaultMask)?MenuResult::DraftChanged:MenuResult::WriteFailed;
        }
        if(action==MenuAction::Load) {
            const auto& preset=bank_.slots[slot];
            if(!preset.present) return MenuResult::MissingPreset;
            return io.WriteDraft(preset.mask)?MenuResult::DraftChanged:MenuResult::WriteFailed;
        }
        Mask draft=DefaultMask;
        if(!io.ReadDraft(draft) || !Valid(draft)) return MenuResult::InvalidDraft;
        if(action==MenuAction::Save || action==MenuAction::Store) {
            if(!profileWritable_) return MenuResult::ProfileProtected;
            Presets candidate=bank_;candidate.current=draft;
            if(action==MenuAction::Store) {
                std::string name;
                if(!io.ReadName(slot,name) || !SavePreset(candidate,slot,name)) return MenuResult::InvalidName;
            }
            std::string text;
            if(!FormatPresets(candidate,text)) return MenuResult::InvalidDraft;
            // Recheck authority after UI reads and before any durable change.
            if(!CanEdit(io.CurrentRole())) return MenuResult::Denied;
            if(!io.WriteProfile(text)) return MenuResult::WriteFailed;
            bank_=std::move(candidate);
            return MenuResult::Saved;
        }
        if(action!=MenuAction::Apply && action!=MenuAction::Launch) return MenuResult::Denied;
        if(!role.network) return MenuResult::Applied;
        std::string existing;
        if(!io.ReadCarrier(existing)) return MenuResult::CarrierReadFailed;
        const auto decision=PreparePublish(draft,existing,role.network,role.server,role.launched);
        if(decision==PublishAction::Collision) return MenuResult::CarrierCollision;
        if(decision==PublishAction::InvalidCarrier) return MenuResult::CarrierInvalid;
        if(decision!=PublishAction::Write && decision!=PublishAction::Unchanged &&
           decision!=PublishAction::KeepForeignDefaults) return MenuResult::Denied;
        if(!CanPublishNow(io)) return MenuResult::Denied;
        if(decision==PublishAction::Write) {
            const std::string encoded=Encode(draft);
            if(!io.WriteCarrier(encoded)) return MenuResult::PublishFailed;
            std::string readback;
            if(!io.ReadCarrier(readback) || readback!=encoded) return MenuResult::PublishFailed;
        }
        if(!CanPublishNow(io)) return MenuResult::Denied;
        if(action==MenuAction::Launch) return io.Launch()?MenuResult::LaunchRequested:MenuResult::LaunchFailed;
        return MenuResult::Applied;
    }
private:
    template<class Backend> static bool CanPublishNow(Backend& io) {
        const Role role=io.CurrentRole();return CanPublish(role.network,role.server,role.launched);
    }
};
} }
