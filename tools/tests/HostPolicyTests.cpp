#include "HostPolicy.h"
#include "HostPolicyMenu.h"
#include <cstdio>
#include <cstdlib>
#include <set>
#include <vector>

using namespace vrv::hostpolicy;
static int checks;
static void Check(bool ok, int line, const char* expression) {
    ++checks;
    if(!ok) { std::fprintf(stderr,"FAIL line %d: %s\n",line,expression); std::exit(1); }
}
#define CHECK(x) Check(bool(x), __LINE__, #x)

static std::string Snapshot(const Presets& bank) {
    std::string text;
    CHECK(FormatPresets(bank, text));
    return text;
}
static void Reject(const std::string& text) {
    Presets bank;
    bank.current = 0;
    CHECK(SavePreset(bank, 2, "Keep this slot"));
    const auto before = Snapshot(bank);
    CHECK(!ParsePresets(text, bank));
    CHECK(Snapshot(bank) == before);
}
struct MenuIo {
    Role role{true,true,false};
    Mask draft=DefaultMask;
    std::string name="Preset one",carrier,profile;
    bool draftOk=true,nameOk=true,draftWriteOk=true,profileOk=true,carrierOk=true,publishOk=true,launchOk=true;
    bool badReadback=false,loseRoleOnDraft=false,loseRoleOnCarrier=false,loseRoleOnPublish=false;
    int profileWrites=0,publishes=0,launches=0,draftWrites=0;
    std::vector<std::string> effects;
    Role CurrentRole() {return role;}
    bool ReadDraft(Mask& result) {result=draft;if(loseRoleOnDraft) role.server=false;return draftOk;}
    bool ReadName(int,std::string& result) {result=name;return nameOk;}
    bool WriteDraft(Mask value) {++draftWrites;if(!draftWriteOk) return false;draft=value;return true;}
    bool WriteProfile(const std::string& text) {++profileWrites;effects.push_back("profile");if(!profileOk) return false;profile=text;return true;}
    bool ReadCarrier(std::string& text) {text=carrier;if(loseRoleOnCarrier) role.server=false;return carrierOk;}
    bool WriteCarrier(const std::string& text) {
        ++publishes;effects.push_back("publish");if(!publishOk) return false;
        carrier=badReadback?"VRVHP1:80000000":text;if(loseRoleOnPublish) role.server=false;return true;
    }
    bool Launch() {++launches;effects.push_back("launch");return launchOk;}
};
static void MenuChecks() {
    using A=MenuAction;using R=MenuResult;
    for(int network=0;network<2;++network) for(int server=0;server<2;++server) for(int launched=0;launched<2;++launched) {
        Menu menu;CHECK(menu.Initialize("",true));MenuIo io;io.role={network!=0,server!=0,launched!=0};
        const bool denied=launched || (network && !server);
        CHECK(CanEdit(io.role)==!denied);
        for(const auto action:{A::Apply,A::Save,A::Reset,A::Load,A::Store,A::Launch}) {
            if(denied || (action==A::Launch && !network)) {
                CHECK(menu.Execute(action,io,0)==R::Denied);
                CHECK(!io.profileWrites && !io.publishes && !io.launches && !io.draftWrites);
            }
        }
    }
    Menu menu;CHECK(!menu.ProfileWritable());MenuIo io;
    CHECK(menu.Execute(A::Save,io)==R::ProfileProtected);CHECK(!io.profileWrites);
    CHECK(menu.Initialize("",true));CHECK(menu.ProfileWritable());
    CHECK(menu.Execute(A::Load,io,0)==R::MissingPreset);
    for(int slot:{-1,3,999}) {CHECK(menu.Execute(A::Load,io,slot)==R::InvalidSlot);CHECK(menu.Execute(A::Store,io,slot)==R::InvalidSlot);}
    io.draft=Bit(Jet)|Bit(HitSounds);
    CHECK(menu.Execute(A::Store,io,0)==R::Saved);CHECK(io.profileWrites==1 && !io.publishes && !io.launches);
    const std::string original=io.profile;
    CHECK(menu.Bank().slots[0].mask==io.draft && menu.Bank().slots[0].name==io.name);
    io.draft=0;CHECK(menu.Execute(A::Load,io,0)==R::DraftChanged);CHECK(io.draft==(Bit(Jet)|Bit(HitSounds)));
    CHECK(menu.Execute(A::Reset,io)==R::DraftChanged);CHECK(io.draft==DefaultMask);
    CHECK(Snapshot(menu.Bank())==original); // Draft edits/reset do not erase persisted slots.
    io.draftWriteOk=false;CHECK(menu.Execute(A::Reset,io)==R::WriteFailed);CHECK(menu.Execute(A::Load,io,0)==R::WriteFailed);io.draftWriteOk=true;
    io.profileOk=false;io.draft=0;
    CHECK(menu.Execute(A::Save,io)==R::WriteFailed);CHECK(Snapshot(menu.Bank())==original);CHECK(io.profile==original);
    io.name="Invalid|name";CHECK(menu.Execute(A::Store,io,1)==R::InvalidName);CHECK(Snapshot(menu.Bank())==original);
    io.nameOk=false;CHECK(menu.Execute(A::Store,io,1)==R::InvalidName);io.nameOk=true;io.name="Second";io.profileOk=true;
    io.loseRoleOnDraft=true;CHECK(menu.Execute(A::Save,io)==R::Denied);CHECK(Snapshot(menu.Bank())==original);
    io.loseRoleOnDraft=false;io.role.server=true;
    CHECK(menu.Execute(A::Store,io,1)==R::Saved);CHECK(menu.Bank().slots[1].present);
    Menu restored;CHECK(restored.Initialize(io.profile,false));CHECK(Snapshot(restored.Bank())==io.profile);
    CHECK(!restored.Initialize("VRV-HOST-PRESETS 99\n",false));CHECK(!restored.ProfileWritable());
    CHECK(!restored.Bank().slots[0].present && restored.Bank().current==DefaultMask);
    CHECK(restored.Execute(A::Save,io)==R::ProfileProtected);
    CHECK(restored.Initialize("",true));CHECK(restored.Execute(A::Save,io)==R::Saved);
    for(const Mask invalid:{Mask(0x00100000),Mask(0xffffffff)}) {
        io.draft=invalid;
        for(const auto action:{A::Apply,A::Save,A::Store,A::Launch}) CHECK(menu.Execute(action,io,0)==R::InvalidDraft);
    }
    io.draftOk=false;io.draft=0;CHECK(menu.Execute(A::Launch,io)==R::InvalidDraft);io.draftOk=true;
    {
        MenuIo start;start.draft=Bit(Jet);
        CHECK(menu.Execute(A::Launch,start)==R::LaunchRequested);
        CHECK(start.effects==std::vector<std::string>({"publish","launch"}));
        CHECK(start.carrier==Encode(Bit(Jet)) && !start.profileWrites);
        start.effects.clear();CHECK(menu.Execute(A::Apply,start)==R::Applied);CHECK(start.effects.empty());
        start.draft=0;CHECK(menu.Execute(A::Launch,start)==R::LaunchRequested);CHECK(start.carrier==Encode(0));
        CHECK(start.publishes==2 && start.launches==2); // Latest UI draft is flushed even without Apply/Save.
    }
    for(const auto bad:{std::string("VRVHP2:00000000"),std::string("VRVHP1:80000000")}) {
        MenuIo start;start.carrier=bad;
        CHECK(menu.Execute(A::Launch,start)==R::CarrierInvalid);CHECK(start.carrier==bad && !start.publishes && !start.launches);
    }
    {
        MenuIo start;start.carrier="foreign map payload";start.draft=0;
        CHECK(menu.Execute(A::Launch,start)==R::CarrierCollision);CHECK(!start.publishes && !start.launches);
        start.draft=DefaultMask;CHECK(menu.Execute(A::Launch,start)==R::LaunchRequested);
        CHECK(start.carrier=="foreign map payload" && !start.publishes && start.launches==1);
    }
    for(int fail=0;fail<6;++fail) {
        MenuIo start;start.draft=0;
        start.carrierOk=fail!=0;start.publishOk=fail!=1;start.badReadback=fail==2;
        start.loseRoleOnDraft=fail==3;start.loseRoleOnCarrier=fail==4;start.loseRoleOnPublish=fail==5;
        const R expected=fail==0?R::CarrierReadFailed:fail<3?R::PublishFailed:R::Denied;
        CHECK(menu.Execute(A::Launch,start)==expected);CHECK(!start.launches && !start.profileWrites);
        if(fail==0 || fail==3 || fail==4) CHECK(!start.publishes);
    }
    {
        MenuIo start;start.launchOk=false;CHECK(menu.Execute(A::Launch,start)==R::LaunchFailed);CHECK(start.launches==1);
        MenuIo offline;offline.role={false,false,false};offline.draft=0;
        CHECK(menu.Execute(A::Apply,offline)==R::Applied);CHECK(!offline.publishes && !offline.launches);
        CHECK(menu.Execute(A::Store,offline,2)==R::Saved);CHECK(offline.profileWrites==1 && !offline.publishes);
    }
}
int main() {
    MenuChecks();
    CHECK(FlagCount == 20 && KnownMask == 0x000fffffu);
    CHECK(Encode(DefaultMask) == "VRVHP1:000fffff");
    CHECK(Encode(0) == "VRVHP1:00000000");
    CHECK(Bit(static_cast<Flag>(255)) == 0);
    CHECK(!Valid(0x00100000u) && !Valid(0xffffffffu));
    CHECK(Encode(0xffffffffu).empty());

    // All advertised bit identities are stable, disjoint and attributable.
    Mask catalogue = 0;
    std::set<std::string> ids;
    int gameplay = 0, presentation = 0, required = 0, local = 0, deferred = 0, assets = 0;
    for(const auto& feature : Features) {
        CHECK(ids.insert(feature.id).second);
        CHECK(feature.label[0] && feature.source[0]);
        if(feature.scope == Scope::Gameplay || feature.scope == Scope::Presentation) {
            CHECK(feature.bit && !(feature.bit & (feature.bit - 1)));
            CHECK((feature.bit & ~KnownMask) == 0 && !(catalogue & feature.bit));
            catalogue |= feature.bit;
            if(feature.scope == Scope::Gameplay) ++gameplay; else ++presentation;
        } else {
            CHECK(feature.bit == 0); // Local preferences and mandatory guards have no host-off bit.
            if(feature.scope == Scope::Required) ++required;
            if(feature.scope == Scope::Local) ++local;
            if(feature.scope == Scope::Deferred) ++deferred;
            if(feature.scope == Scope::AssetBaseline) ++assets;
        }
    }
    CHECK(catalogue == KnownMask && gameplay == 11 && presentation == 9);
    CHECK(required == 5 && local == 6 && deferred == 2 && assets == 2);

    // Round-trip every individual flag, disabled flag, and independent pair.
    for(unsigned i = 0; i < FlagCount; ++i) {
        const auto flag = static_cast<Flag>(i);
        Mask mask = DefaultMask;
        CHECK(Set(mask, flag, false) && !Allowed(mask, flag));
        CHECK(mask == (DefaultMask ^ (Mask(1) << i)));
        CHECK(Set(mask, flag, true) && mask == DefaultMask);
        for(unsigned j = 0; j < FlagCount; ++j) {
            const Mask pair = (Mask(1) << i) | (Mask(1) << j);
            Mask decoded = 0;
            CHECK(Decode(Encode(pair), decoded) == CarrierStatus::Valid && decoded == pair);
        }
        Mask single = 0;
        CHECK(Decode(Encode(Bit(flag)), single) == CarrierStatus::Valid && single == Bit(flag));
    }
    Mask invalid = 0x80000000u;
    CHECK(!Set(invalid, Jet, true) && invalid == 0x80000000u);
    Mask intact = DefaultMask;
    CHECK(!Set(intact, static_cast<Flag>(32), true) && intact == DefaultMask);
    CHECK(!Allowed(DefaultMask, static_cast<Flag>(32)));
    CHECK(!Allowed(0xffffffffu, Jet));

    Mask visual = Bit(JetEffects) | Bit(ShieldEffects) | Bit(WreckAudio) | Bit(HitSounds);
    CHECK(!Effective(visual, JetEffects) && !Effective(visual, ShieldEffects) && !Effective(visual, WreckAudio));
    CHECK(Effective(visual, HitSounds)); // Visual hitmarkers are not a prerequisite for hit sounds.
    CHECK(Set(visual, Jet, true) && Effective(visual, JetEffects));
    CHECK(Set(visual, Shields, true) && Effective(visual, ShieldEffects));
    CHECK(Set(visual, Wrecks, true) && Effective(visual, WreckAudio));

    for(int network = 0; network < 2; ++network)
        for(int server = 0; server < 2; ++server)
            for(int launched = 0; launched < 2; ++launched)
                CHECK(CanPublish(network != 0, server != 0, launched != 0) == (network && server && !launched));

    Mask decoded = 0x13579;
    CHECK(Decode("", decoded) == CarrierStatus::Missing && decoded == 0x13579);
    CHECK(Decode("another-map-setting", decoded) == CarrierStatus::Foreign && decoded == 0x13579);
    CHECK(!MayReplaceCarrier("another-map-setting"));
    CHECK(MayReplaceCarrier("") && MayReplaceCarrier(Encode(0)));
    for(const std::string& bad : {
        "VRVHP2:00000000", "VRVHP1:FFFFFFFF", "VRVHP1:000FFFFF", "VRVHP1:00100000", "VRVHP1:80000000", "VRVHP1:ffffffff",
        "VRVHP1:0", "VRVHP1:000000000", "VRVHP1:-0000001", "VRVHP1:+0000001", "VRVHP1:0000000g",
        "VRVHP1:00000000 ", "VRVHP1:00000000\n", "VRVHP1: 0000000", "VRVHP", "VRVHP1:0000/000"}) {
        decoded = 0x13579;
        CHECK(Decode(bad, decoded) == CarrierStatus::Invalid && decoded == 0x13579);
        CHECK(!MayReplaceCarrier(bad));
    }
    const std::string embedded("VRVHP1:00000000\0", 16);
    CHECK(Decode(embedded, decoded) == CarrierStatus::Invalid);
    CHECK(PreparePublish(0, "", true, true, false) == PublishAction::Write);
    CHECK(PreparePublish(0, Encode(0), true, true, false) == PublishAction::Unchanged);
    CHECK(PreparePublish(DefaultMask, Encode(0), true, true, false) == PublishAction::Write);
    CHECK(PreparePublish(DefaultMask, "other-map-data", true, true, false) == PublishAction::KeepForeignDefaults);
    CHECK(PreparePublish(0, "other-map-data", true, true, false) == PublishAction::Collision);
    CHECK(PreparePublish(DefaultMask, "VRVHP2:00000000", true, true, false) == PublishAction::InvalidCarrier);
    CHECK(PreparePublish(0xffffffffu, "", true, true, false) == PublishAction::InvalidMask);
    for(const auto& existing : {std::string(), Encode(0), std::string("other-map-data"), std::string("VRVHP2:00000000")}) {
        CHECK(PreparePublish(0, existing, true, false, false) == PublishAction::Denied);
        CHECK(PreparePublish(0, existing, true, true, true) == PublishAction::Denied);
        CHECK(PreparePublish(0, existing, false, false, false) == PublishAction::Denied);
    }

    Presets bank;
    CHECK(bank.current == DefaultMask);
    CHECK(!LoadPreset(bank, 0) && bank.current == DefaultMask);
    const std::string empty = Snapshot(bank);
    CHECK(empty == "VRV-HOST-PRESETS 1\ncurrent=VRVHP1:000fffff\nslot1=-\nslot2=-\nslot3=-\n");
    for(int i = 0; i < PresetCount; ++i) {
        bank.current = Mask(1) << i;
        CHECK(SavePreset(bank, i, "Mode " + std::to_string(i + 1)));
    }
    CHECK(!SavePreset(bank, -1, "Bad slot") && !SavePreset(bank, 3, "Fourth slot"));
    CHECK(!LoadPreset(bank, -1) && !LoadPreset(bank, 3));
    const auto saved = Snapshot(bank);
    for(const std::string& badName : {"", " ", " leading", "trailing ", "a|b", "a'b", "a\"b", "a\\b", "a\nb", "a\tb"}) {
        CHECK(!SavePreset(bank, 0, badName));
        CHECK(Snapshot(bank) == saved);
    }
    CHECK(ValidName(std::string(31, 'a')) && !ValidName(std::string(32, 'a')));
    CHECK(!ValidName(std::string("null\0name", 9)) && !ValidName(std::string(1, static_cast<char>(-1))));
    CHECK(LoadPreset(bank, 0) && bank.current == 1);
    CHECK(LoadPreset(bank, 1) && bank.current == 2);
    CHECK(LoadPreset(bank, 2) && bank.current == 4);
    ResetCurrent(bank);
    CHECK(bank.current == DefaultMask);
    CHECK(bank.slots[0].mask == 1 && bank.slots[1].mask == 2 && bank.slots[2].mask == 4);
    CHECK(bank.slots[0].name == "Mode 1" && bank.slots[1].name == "Mode 2" && bank.slots[2].name == "Mode 3");

    Presets restored;
    const auto text = Snapshot(bank);
    CHECK(ParsePresets(text, restored) && Snapshot(restored) == text);
    std::string crlf;
    for(char c : text) crlf += c == '\n' ? "\r\n" : std::string(1, c);
    CHECK(ParsePresets(crlf, restored) && Snapshot(restored) == text);
    CHECK(ParsePresets(text.substr(0, text.size() - 1), restored) && Snapshot(restored) == text);
    CHECK(ParsePresets(empty, restored) && !restored.slots[0].present && !restored.slots[2].present);
    Reject(""); Reject("VRV-HOST-PRESETS 2\n"); Reject(std::string(1025, 'x'));
    Reject(text + "current=VRVHP1:00000000\n");
    Reject(text + "slot1=-\n"); Reject(text + "slot4=-\n"); Reject(text + "unknown=1\n"); Reject(text + "\n");
    Reject(text.substr(0, text.find("slot3=")));
    Reject(text + std::string("\0garbage", 8));
    auto bad = text;
    bad.replace(bad.find("Mode 1"), 6, "a|b"); Reject(bad);
    bad = text;
    bad.replace(bad.find("slot1="), 6, "slot0="); Reject(bad);
    bad = text;
    bad.replace(bad.find("VRVHP1:"), 7, "VRVHP9:"); Reject(bad);
    bad = text;
    bad.replace(bad.find("slot2="), 6, "slot1="); Reject(bad);
    bank.current = 0xffffffffu;
    std::string untouched = "preserve previous output";
    CHECK(!FormatPresets(bank, untouched) && untouched == "preserve previous output");
    bank.current = 0;
    bank.slots[1].mask = 0xffffffffu;
    CHECK(!FormatPresets(bank, untouched) && untouched == "preserve previous output");

    // T-1025: runtime session sync + fallback + dependency cascades across all 20 flags.
    ResetSession();
    CHECK(!SessionActive() && SessionMask() == DefaultMask);
    for(unsigned i = 0; i < FlagCount; ++i)
        CHECK(SessionEffective(static_cast<Flag>(i)));
    CHECK(SyncSession(false, Encode(0).c_str()) == CarrierStatus::Missing);
    CHECK(!SessionActive() && SessionMask() == DefaultMask && SessionEffective(Jet));
    CHECK(SyncSession(true, "") == CarrierStatus::Missing && SessionActive() && SessionMask() == DefaultMask);
    CHECK(SyncSession(true, "foreign-map-value") == CarrierStatus::Foreign && SessionMask() == DefaultMask);
    CHECK(SyncSession(true, "VRVHP2:00000000") == CarrierStatus::Invalid && SessionMask() == DefaultMask);
    for(unsigned i = 0; i < FlagCount; ++i) {
        const auto flag = static_cast<Flag>(i);
        Mask oneOff = DefaultMask;
        CHECK(Set(oneOff, flag, false));
        CHECK(SyncSession(true, Encode(oneOff).c_str()) == CarrierStatus::Valid && SessionMask() == oneOff);
        CHECK(!SessionEffective(flag));
        if(flag == Jet) CHECK(!SessionEffective(JetEffects));
        if(flag == Shields) CHECK(!SessionEffective(ShieldEffects));
        if(flag == Wrecks) CHECK(!SessionEffective(WreckAudio));
        for(unsigned j = 0; j < FlagCount; ++j) {
            const auto other = static_cast<Flag>(j);
            const bool dependent = (flag == Jet && other == JetEffects) ||
                (flag == Shields && other == ShieldEffects) || (flag == Wrecks && other == WreckAudio);
            if(j != i && !dependent) CHECK(SessionEffective(other));
        }
    }
    SetSessionMask(0xffffffffu);
    CHECK(SessionMask() == DefaultMask);
    ResetSession();
    CHECK(!SessionActive() && SessionMask() == DefaultMask);

    std::printf("PASS: %d host-policy carrier/catalogue/preset checks\n", checks);
}
