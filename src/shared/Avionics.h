#pragma once
// VRV Tactical Avionics (T-812, T-834): the annunciator panel (APD), the
// radar-warning track alert, the M2 air-target picture (ATR contacts, IFF
// classification, TAD designation) and the M3 missile warning (MWS) with the
// experimental CMS. Local presentation only: no SDK calls, handles are plain
// ints, and the only world write is the CMS's verified engine-target clear.
// The host (AvionicsHost.cpp) feeds it what the local player's team
// legitimately knows and draws the result.
//
// Honesty rules (SAIHANDOFF VRV TACTICAL):
// - a subsystem's state comes from a real feature state, never a fake light;
// - TRACKING needs the engine's own target selection of a contact the team
//   sees (GetTarget(contact) == player); proximity alone is never a track;
// - ATR reports contacts, never omniscient positions: only handles the host
//   checked as team-visible enter the table, and a missing contact is held
//   as LAST KNOWN with its stale position marked uncertain;
// - IFF is GetTeamRelationship (team relations, alliance changes), never a
//   team number; off or unreadable means UNKNOWN in every overlay;
// - TAD is a local selection over that cached picture: it writes no engine
//   target and claims no radar emission or stealth effect;
// - no LOCK state exists here: the engine exposes no lock query, and enemy
//   proximity is never promoted into LOCK_CONFIRMED;
// - a missile warning needs a hostile guided projectile whose own engine
//   target is the player's craft: the class comes from Get_GOClass and
//   "approaching" is a linear closing test, not an intercept prediction;
// - CMS is an experimental ECM pulse that clears that projectile's engine
//   target. It is not a flare or chaff, it offers no immunity, it spends a
//   charge on every explicit activation, and it is refused in a network game
//   because no synchronized target-write contract exists.
#include "Hitmarker.h" // Existing sRGB DDS writer.
#include "NativeUiText.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace avionics {

enum Subsystem {TVL,IFF,TAD,RWR,CMS,SubsystemCount};
enum Status {Nominal,Disabled,Degraded,Failed,Unavailable,StatusCount};
// RLD display mode (Ctrl+Alt+R): native terrain DEM, Tactical Situation Mode
// (sparser terrain grid + 3D target bracket), or Threat-priority mode.
enum RadarMode {RadarDem,RadarTsm,RadarThreat,RadarModeCount};
constexpr const char* RadarModeName(int m) {
    return m==RadarTsm?"TSM":m==RadarThreat?"THR":"DEM";
}
constexpr int RadarModeGridDensity(int m) {
    return m==RadarTsm?50:m==RadarThreat?25:0;
}
constexpr const char* SubsystemName(int s) {
    return s==TVL?"TVL":s==IFF?"IFF":s==TAD?"TAD":s==RWR?"RWR":s==CMS?"CMS":"";
}
constexpr const char* StatusName(int s) {
    return s==Nominal?"NOMINAL":s==Disabled?"DISABLED":s==Degraded?"DEGRADED":s==Failed?"FAILED":
        s==Unavailable?"UNAVAILABLE":"";
}
// Colours by status, then the banner's (tracking amber, cleared green).
constexpr int kSTATUS_RGB[StatusCount][3]={{70,225,120},{150,150,150},{255,190,40},{255,60,50},{95,95,95}};
constexpr int kTRACK_RGB[3]={255,190,40};

// The warning line (avionics.banner): off, the bearing as "3 O'CLOCK" in the
// text, or as an arrow in a box left of the text (T-864, owner's choice).
enum BannerStyle {BannerOff,BannerClock,BannerArrow};
// TAD contact list presentation: short bearings, full bearings, or hidden.
enum TadStyle {TadCompact,TadFull,TadOff,TadStyleCount};
// 3D target bracket geometry style (pixel-crisp vector HUD overlay).
enum BracketStyle {StyleCorners,StyleBox,StyleDiamond,StyleCross,BracketStyleCount};
// Which visible targets receive 3D brackets.
enum BracketFilter {FilterPriority,FilterThreats,FilterHostiles,FilterAll,BracketFilterCount};
struct Settings {
    int on=0,apd=1,iff=1,rwr=1,mws=1,cms=0,cmsCharges=3;
    int banner=BannerArrow,audio=1,volume=70,hold=30;
    int tadStyle=TadCompact,tadRows=4,tadIdle=0,rlMode=RadarDem;
    int boxOn=1,boxStyle=StyleCorners,boxFilter=FilterThreats,boxMax=3;
    int boxScale=100,boxThick=2,boxAlpha=90,boxHp=1,leadPip=1,offScreen=1;
    int opacity=55,apdX=0,apdY=0,warnY=0,testFail=0;
};
struct Setting {const char* key;int Settings::* member;int low,high,initial;};
// Dedicated Tactical Radar settings page (Page 16, "Tac"): 30 live settings
// covering APD, IFF, RWR, MWS, CMS, TAD list layout, RLD default mode,
// render-synchronized 3D brackets, velocity lead pip, and off-screen arrows.
inline constexpr Setting Fields[]={
    {"avionics.on",&Settings::on,0,1,0},{"avionics.apd",&Settings::apd,0,1,1},
    {"avionics.iff",&Settings::iff,0,1,1},{"avionics.rwr",&Settings::rwr,0,1,1},
    {"avionics.mws",&Settings::mws,0,1,1},{"avionics.cms",&Settings::cms,0,1,0},
    {"avionics.banner",&Settings::banner,BannerOff,BannerArrow,BannerArrow},
    {"avionics.audio",&Settings::audio,0,1,1},{"avionics.tadstyle",&Settings::tadStyle,TadCompact,TadOff,TadCompact},
    {"avionics.rlmode",&Settings::rlMode,RadarDem,RadarThreat,RadarDem},
    {"avionics.boxon",&Settings::boxOn,0,1,1},{"avionics.boxstyle",&Settings::boxStyle,StyleCorners,StyleCross,StyleCorners},
    {"avionics.boxfilter",&Settings::boxFilter,FilterPriority,FilterAll,FilterThreats},
    {"avionics.boxhp",&Settings::boxHp,0,1,1},{"avionics.leadpip",&Settings::leadPip,0,1,1},
    {"avionics.offscreen",&Settings::offScreen,0,1,1},{"avionics.tadidle",&Settings::tadIdle,0,1,0},
    {"avionics.tadrows",&Settings::tadRows,1,6,4},{"avionics.boxmax",&Settings::boxMax,1,6,3},
    {"avionics.boxscale",&Settings::boxScale,50,200,100},{"avionics.boxthick",&Settings::boxThick,1,4,2},
    {"avionics.boxalpha",&Settings::boxAlpha,10,100,90},{"avionics.opacity",&Settings::opacity,0,100,55},
    {"avionics.volume",&Settings::volume,0,100,70},{"avionics.hold",&Settings::hold,5,100,30},
    {"avionics.cmscharges",&Settings::cmsCharges,0,6,3},{"avionics.apdx",&Settings::apdX,-800,800,0},
    {"avionics.apdy",&Settings::apdY,-800,800,0},{"avionics.warny",&Settings::warnY,-800,800,0},
    {"avionics.testfail",&Settings::testFail,0,5,0}
};
inline Settings Clamped(Settings s) {
    for(const auto& f:Fields)s.*(f.member)=std::clamp(s.*(f.member),f.low,f.high);
    return s;
}
inline Settings SettingsFromValues(const std::map<std::string,float>& values) {
    Settings s;
    for(const auto& f:Fields) {
        const auto found=values.find(f.key);
        if(found!=values.end()&&std::isfinite(found->second))
            s.*(f.member)=static_cast<int>(std::lround(std::clamp(found->second,static_cast<float>(f.low),static_cast<float>(f.high))));
    }
    return s;
}
inline bool SameSettings(const Settings& a,const Settings& b) {
    for(const auto& f:Fields)if(a.*(f.member)!=b.*(f.member))return false;
    return true;
}
// What the mounted IFace CFG depends on: a change here rebuilds it.
// 3D vector brackets apply every slider live at render FPS with zero rebuild.
inline bool SameLook(const Settings& a,const Settings& b) {
    return a.opacity==b.opacity&&a.tadStyle==b.tadStyle;
}

// The host's observations for one sample: each is a real, checked condition.
struct Facts {
    bool hud=false;    // native flight HUD up, local craft alive (the DEM radar draws)
    bool camera=false; // the view basis was read and is orthonormal (bearings possible)
    int contacts=0;    // craft the player's team sees now (ATR OBSERVED or TRACKED)
    int designation=0; // TAD's local selection handle, 0 for none
    bool designationLost=false; // a held selection expired within the readout window
    int missiles=0;    // hostile guided missiles whose engine target is the player
    int missilesClosing=0; // of those, missiles whose range is decreasing now
    bool cmsAvailable=false; // single-player: engine target writes are local-only but legal
    int cmsCharges=0;
    int injected=-1;   // subsystem failing under the local test control, -1 none
    bool restarted[SubsystemCount]{}; // the injected failure went through its one restart
};
struct Panel {
    std::array<int,SubsystemCount> status{};
    std::array<const char*,SubsystemCount> reason{};
};
inline Panel Evaluate(const Settings& raw,const Facts& facts) {
    const Settings s=Clamped(raw);Panel p;
    const auto put=[&](Subsystem at,Status status,const char* reason){p.status[at]=status;p.reason[at]=reason;};
    const auto injected=[&](Subsystem at){return facts.injected==at;};
    if(injected(TVL))put(TVL,Failed,"injected test failure (local diagnostics, no world damage)");
    else if(facts.hud)put(TVL,Nominal,"native DEM terrain radar on the flight HUD");
    else put(TVL,Unavailable,"no flight HUD (menu, Satellite, or no live craft)");
    if(injected(IFF))put(IFF,Failed,"injected test failure (local diagnostics, no world damage)");
    else if(s.iff)put(IFF,Nominal,"GetTeamRelationship of contacts the team sees (not team numbers)");
    else put(IFF,Disabled,"IFF switched off: contacts shown as UNKNOWN");
    if(injected(TAD))put(TAD,Failed,"injected test failure (local diagnostics, no world damage)");
    else if(!facts.hud)put(TAD,Unavailable,"no flight HUD (no live craft)");
    else if(facts.designation)put(TAD,Nominal,"local designation of a team-visible contact (no emission)");
    else if(facts.designationLost)put(TAD,Degraded,"designated contact lost; designate another");
    else if(facts.contacts>0)put(TAD,Nominal,"local target selection from visible contacts (no emission)");
    else put(TAD,Unavailable,"no team-visible contact to designate");
    if(injected(RWR))put(RWR,Failed,"injected test failure (local diagnostics, no world damage)");
    else if(!s.rwr)put(RWR,Disabled,"RWR switched off");
    else if(!facts.camera)put(RWR,Degraded,"view basis unreadable: tracks without a bearing");
    else if(facts.missiles>0&&facts.missilesClosing>0)put(RWR,Nominal,"MWS: guided missile targets you and is closing");
    else if(facts.missiles>0)put(RWR,Nominal,"MWS: guided missile targets you (range not closing)");
    else put(RWR,Nominal,"engine target selection of contacts the team sees; no missile threat");
    if(injected(CMS))put(CMS,Failed,"injected test failure (local diagnostics, no world damage)");
    else if(facts.restarted[CMS])put(CMS,Nominal,"restarted once after an injected test failure");
    else if(!s.cms)put(CMS,Disabled,"countermeasures switched off (explicit activation only)");
    else if(!facts.cmsAvailable)put(CMS,Unavailable,"network game: local engine-target writes are not synchronized");
    else if(facts.cmsCharges<=0)put(CMS,Degraded,"no charges left (reset on respawn)");
    else put(CMS,Nominal,"experimental ECM pulse: clears a confirmed guided missile's engine target (not flares or chaff)");
    return p;
}

struct Vec {float x=0,y=0,z=0;};
inline float Dot(Vec a,Vec b) {return a.x*b.x+a.y*b.y+a.z*b.z;}
inline bool Finite(Vec a) {return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
inline bool Unit(Vec a,Vec& out) {
    const float length=Dot(a,a);
    if(!Finite(a)||!std::isfinite(length)||length<1e-10f)return false;
    const float inverse=1/std::sqrt(length);out={a.x*inverse,a.y*inverse,a.z*inverse};return true;
}
// Clock position (1..12, 12 ahead, 3 right) of a direction in the viewing
// camera's plane; 0 when the basis is not orthonormal or the direction is
// along the camera's up axis. Camera roll is respected: right is the
// camera's own right, not a world-up cross product.
inline int Clock(Vec toward,Vec cameraRight,Vec cameraUp,Vec cameraFront) {
    Vec d,r,u,f;
    if(!Unit(toward,d)||!Unit(cameraRight,r)||!Unit(cameraUp,u)||!Unit(cameraFront,f)||
       std::fabs(Dot(r,f))>.05f||std::fabs(Dot(r,u))>.05f||std::fabs(Dot(u,f))>.05f)return 0;
    const float x=Dot(d,r),z=Dot(d,f);
    if(std::sqrt(x*x+z*z)<1e-4f)return 0;
    const double degrees=std::atan2(static_cast<double>(x),static_cast<double>(z))*57.29577951308232;
    int hour=static_cast<int>(std::lround(degrees/30.0));
    hour=((hour%12)+12)%12;
    return hour==0?12:hour;
}

// Affiliation from GetTeamRelationship only: a team number is not evidence,
// and INVALIDHANDLE stays UNKNOWN. IFF off masks this in every overlay.
enum Identity {Unknown,Friendly,Hostile};
// ATR states from the handoff: seen now, seen for long enough to be a track,
// held after the last sighting (stale position, visibly uncertain), expired.
enum ContactState {Observed,Tracked,LastKnown,Lost};
constexpr const char* ContactStateName(int s) {
    return s==Observed?"OBSERVED":s==Tracked?"TRACKED":s==LastKnown?"LAST KNOWN":s==Lost?"LOST":"";
}
// A contact the local player's team sees at this sample.
// offset = contact - player (world metres). team only separates a recycled
// handle from the actor that held it; identity never comes from it.
struct Contact {int handle=0;Vec offset;Identity identity=Unknown;int team=0;};
struct Track {int handle=0;double first=0,last=0;Vec offset;Identity identity=Unknown;};

// Tracks confirmed by sampled engine target selection. A track holds for
// `hold` seconds after its last confirmation, so one missed sample does not
// blink the alert, then expires; nothing is extrapolated.
class Tracker {
public:
    void Reset() {tracks_.clear();last_=-1;fresh_=0;clearedAt_=-1;}
    // False (and a reset) when the clock went back: a load or a new mission.
    bool Observe(double now,const std::vector<Contact>& contacts,double hold) {
        fresh_=0;
        if(!std::isfinite(now)||now<0||!std::isfinite(hold)||hold<=0){Reset();return false;}
        if(last_>=0&&now<last_){Reset();last_=now;return false;}
        last_=now;
        const bool had=!tracks_.empty();
        for(const auto& c:contacts) {
            if(!c.handle||!Finite(c.offset))continue;
            auto at=std::find_if(tracks_.begin(),tracks_.end(),[&](const Track& t){return t.handle==c.handle;});
            if(at==tracks_.end()){tracks_.push_back({c.handle,now,now,c.offset,c.identity});++fresh_;}
            else {at->last=now;at->offset=c.offset;at->identity=c.identity;}
        }
        tracks_.erase(std::remove_if(tracks_.begin(),tracks_.end(),[&](const Track& t){return now-t.last>hold;}),tracks_.end());
        if(had&&tracks_.empty())clearedAt_=now;
        if(!tracks_.empty())clearedAt_=-1;
        return true;
    }
    // A tracked contact's live offset between samples (bearing and range
    // follow the view each frame); confirmation times are unchanged.
    bool Move(int handle,Vec offset) {
        if(!Finite(offset))return false;
        for(auto& t:tracks_)if(t.handle==handle){t.offset=offset;return true;}
        return false;
    }
    // The handle ended (death, recycling): drop its track at once.
    void Forget(int handle) {
        const bool had=!tracks_.empty();
        tracks_.erase(std::remove_if(tracks_.begin(),tracks_.end(),[&](const Track& t){return t.handle==handle;}),tracks_.end());
        if(had&&tracks_.empty()&&last_>=0)clearedAt_=last_;
    }
    const std::vector<Track>& Tracks()const{return tracks_;}
    int Fresh()const{return fresh_;}
    double ClearedAt()const{return clearedAt_;}
    // The track to name: the nearest; ties to the earliest confirmed, then handle.
    const Track* Priority()const {
        const Track* best=nullptr;float bestDistance=0;
        for(const auto& t:tracks_) {
            const float d=Dot(t.offset,t.offset);
            if(!best||d<bestDistance||(d==bestDistance&&(t.first<best->first||(t.first==best->first&&t.handle<best->handle))))
                {best=&t;bestDistance=d;}
        }
        return best;
    }
private:
    std::vector<Track> tracks_;
    double last_=-1,clearedAt_=-1;
    int fresh_=0;
};

// ATR: the team's contact picture, rebuilt from the host's bounded 0.5 s scan.
// The host admits only craft the engine reports visible to the team, so this
// table never adds knowledge; a contact that stops being seen keeps its last
// position as LAST KNOWN (never extrapolated) and expires. The host never
// feeds the whole handle list here: it is already filtered by visibility,
// liveness and craft kind before it arrives.
constexpr int kTRACK_SAMPLES=3;
constexpr double kLAST_KNOWN=4.0;
struct ContactEntry {
    int handle=0;Vec offset;Identity identity=Unknown;int team=0;
    ContactState state=Observed;double first=0,last=0;int sightings=0;
};
class Contacts {
public:
    void Reset() {entries_.clear();last_=-1;}
    // False (and a reset) when the clock went back: a load or a new mission.
    bool Observe(double now,const std::vector<Contact>& seen,double lastKnown=kLAST_KNOWN) {
        if(!std::isfinite(now)||now<0||!std::isfinite(lastKnown)||lastKnown<=0){Reset();return false;}
        if(last_>=0&&now<last_){Reset();last_=now;return false;}
        last_=now;
        std::vector<int> handles;
        for(const auto& c:seen) {
            if(!c.handle||!Finite(c.offset))continue;
            handles.push_back(c.handle);
            auto at=std::find_if(entries_.begin(),entries_.end(),[&](const ContactEntry& e){return e.handle==c.handle;});
            if(at==entries_.end())entries_.push_back({c.handle,c.offset,c.identity,c.team,Observed,now,now,1});
            else if(at->team!=c.team) // the engine recycled the handle: a new actor
                *at={c.handle,c.offset,c.identity,c.team,Observed,now,now,1};
            else {
                at->offset=c.offset;at->identity=c.identity;at->last=now;
                at->state=++at->sightings>=kTRACK_SAMPLES?Tracked:Observed;
            }
        }
        for(auto& e:entries_)
            if(std::find(handles.begin(),handles.end(),e.handle)==handles.end())e.state=LastKnown;
        entries_.erase(std::remove_if(entries_.begin(),entries_.end(),
            [&](const ContactEntry& e){return e.state==LastKnown&&now-e.last>lastKnown;}),entries_.end());
        return true;
    }
    // A live contact's offset between samples: bearing and range follow the
    // view. A LAST KNOWN contact keeps its stale position.
    bool Move(int handle,Vec offset) {
        if(!Finite(offset))return false;
        for(auto& e:entries_)if(e.handle==handle) {
            if(e.state==LastKnown)return false;
            e.offset=offset;return true;
        }
        return false;
    }
    void Forget(int handle) {
        entries_.erase(std::remove_if(entries_.begin(),entries_.end(),
            [&](const ContactEntry& e){return e.handle==handle;}),entries_.end());
    }
    const ContactEntry* Find(int handle)const{
        for(const auto& e:entries_)if(e.handle==handle)return &e;
        return nullptr;
    }
    ContactState StateOf(int handle)const{
        const auto* e=Find(handle);return e?e->state:Lost;
    }
    int Visible()const{
        int n=0;for(const auto& e:entries_)if(e.state!=LastKnown)++n;return n;
    }
    const std::vector<ContactEntry>& Entries()const{return entries_;}
    // Cycling order over the currently visible contacts: near first, then
    // handle, so two clients resolve equal ranges the same way. LAST KNOWN
    // contacts are not valid targets. A current handle that is no longer
    // visible starts the cycle at its end (next: nearest, previous: farthest).
    bool Next(int current,int& next)const{return Step(current,next,1);}
    bool Previous(int current,int& next)const{return Step(current,next,-1);}
private:
    bool Step(int current,int& next,int direction)const{
        std::vector<const ContactEntry*> live;
        for(const auto& e:entries_)if(e.state!=LastKnown)live.push_back(&e);
        if(live.empty())return false;
        std::sort(live.begin(),live.end(),[](const ContactEntry* a,const ContactEntry* b){
            const float da=Dot(a->offset,a->offset),db=Dot(b->offset,b->offset);
            return da<db||(da==db&&a->handle<b->handle);
        });
        size_t at=live.size();
        for(size_t i=0;i<live.size();++i)if(live[i]->handle==current){at=i;break;}
        if(at==live.size())next=live[direction>0?0:live.size()-1]->handle;
        else next=live[(at+(direction>0?1:live.size()-1))%live.size()]->handle;
        return true;
    }
    std::vector<ContactEntry> entries_;
    double last_=-1;
};

// MWS: hostile guided projectiles whose own engine target is the player's
// craft, rebuilt from the same bounded 0.5 s handle scan. The class string is
// the engine's Get_GOClass (CLASS_MISSILE*) and the offset/velocity are
// relative to the player's craft, so "approaching" is a linear closing test:
// closing = -unit(offset) . relativeVelocity. It predicts no intercept and
// claims no hit. A missile that stops targeting, dies or leaves the scan is
// forgotten after a short hold; the cleared time feeds the transient banner.
constexpr double kMISSILE_HOLD=0.75;   // one missed sample is bridged, then gone
constexpr float kMISSILE_CLOSING=0.5f; // m/s of decreasing range to count as closing
constexpr float kMISSILE_JUMP=250.0f;  // one-sample jump that means a recycled handle
struct MissileContact {
    int handle=0;Vec offset;Vec velocity;int team=0;std::string kind;
    bool targeting=false;
};
struct MissileTrack {
    int handle=0;Vec offset;Vec velocity;int team=0;std::string kind;
    bool targeting=false;bool approaching=false;float closing=0;
    double first=0,last=0;
};
class Missiles {
public:
    void Reset() {tracks_.clear();last_=-1;clearedAt_=-1;}
    // False (and a reset) when the clock went back: a load or a new mission.
    bool Observe(double now,const std::vector<MissileContact>& seen,double hold=kMISSILE_HOLD) {
        if(!std::isfinite(now)||now<0||!std::isfinite(hold)||hold<=0){Reset();return false;}
        if(last_>=0&&now<last_){Reset();last_=now;return false;}
        last_=now;
        const bool had=Targeters()>0;
        for(const auto& c:seen) {
            if(!c.handle||!Finite(c.offset))continue;
            auto at=std::find_if(tracks_.begin(),tracks_.end(),[&](const MissileTrack& t){return t.handle==c.handle;});
            const bool recycled=at!=tracks_.end()&&
                (at->team!=c.team||at->kind!=c.kind||Dot(Vec{c.offset.x-at->offset.x,c.offset.y-at->offset.y,
                    c.offset.z-at->offset.z},Vec{c.offset.x-at->offset.x,c.offset.y-at->offset.y,
                    c.offset.z-at->offset.z})>kMISSILE_JUMP*kMISSILE_JUMP);
            if(at==tracks_.end()||recycled) {
                const MissileTrack fresh{c.handle,c.offset,c.velocity,c.team,c.kind,false,false,0,now,now};
                if(at==tracks_.end())tracks_.push_back(fresh);
                else *at=fresh;
            } else {
                at->offset=c.offset;at->velocity=c.velocity;at->team=c.team;at->last=now;
            }
        }
        for(auto& t:tracks_) {
            // A track not in this sample keeps its last state for the hold.
            const auto at=std::find_if(seen.begin(),seen.end(),[&](const MissileContact& c){return c.handle==t.handle;});
            if(at==seen.end())continue;
            t.targeting=at->targeting;
            Vec unit;
            t.closing=Unit(t.offset,unit)?-Dot(unit,t.velocity):0;
            t.approaching=t.targeting&&t.closing>kMISSILE_CLOSING;
        }
        tracks_.erase(std::remove_if(tracks_.begin(),tracks_.end(),[&](const MissileTrack& t){return now-t.last>hold;}),tracks_.end());
        const bool has=Targeters()>0;
        if(has)clearedAt_=-1;
        else if(had)clearedAt_=now;
        return true;
    }
    // A live missile's range and bearing follow the view between samples.
    bool Move(int handle,Vec offset,Vec velocity) {
        if(!Finite(offset)||!Finite(velocity))return false;
        for(auto& t:tracks_)if(t.handle==handle) {
            t.offset=offset;t.velocity=velocity;
            Vec unit;t.closing=Unit(t.offset,unit)?-Dot(unit,t.velocity):0;
            t.approaching=t.targeting&&t.closing>kMISSILE_CLOSING;
            return true;
        }
        return false;
    }
    void Forget(int handle) {
        const bool had=Targeters()>0;
        tracks_.erase(std::remove_if(tracks_.begin(),tracks_.end(),[&](const MissileTrack& t){return t.handle==handle;}),tracks_.end());
        if(had&&Targeters()==0&&last_>=0)clearedAt_=last_;
    }
    const std::vector<MissileTrack>& Tracks()const{return tracks_;}
    int Targeters()const{int n=0;for(const auto& t:tracks_)if(t.targeting)++n;return n;}
    int Closing()const{int n=0;for(const auto& t:tracks_)if(t.approaching)++n;return n;}
    double ClearedAt()const{return clearedAt_;}
    // The most imminent confirmed targeter: closing first, then the smallest
    // linear time-to-go (range/closing), then the nearest, then the handle.
    const MissileTrack* Priority()const {
        const MissileTrack* best=nullptr;float bestTime=0,bestRange=0;
        for(const auto& t:tracks_) {
            if(!t.targeting)continue;
            const float range=std::sqrt(Dot(t.offset,t.offset));
            const float time=t.approaching?range/(std::max)(t.closing,0.01f):3.4e38f;
            const bool better=!best||(t.approaching!=best->approaching?t.approaching:
                time!=bestTime?time<bestTime:range!=bestRange?range<bestRange:t.handle<best->handle);
            if(better){best=&t;bestTime=time;bestRange=range;}
        }
        return best;
    }
private:
    std::vector<MissileTrack> tracks_;
    double last_=-1,clearedAt_=-1;
};

// CMS: the handoff's countermeasure rules as a pure policy the host cannot
// bypass. Explicit activation only; each press spends one charge; the cooldown
// is measured from the last press; a network game refuses because a local
// target write would be a desync; zero charges refuse. "No threat" still
// spends: the player pressed, and the failure is reported, not hidden.
constexpr int kCMS_CHARGES=3;
constexpr double kCMS_COOLDOWN=8.0;
struct CmsOrder {bool allowed=false;bool spend=false;int charges=0;const char* reason="";};
inline CmsOrder TryCountermeasure(const Settings& raw,double now,int charges,double lastFired,bool network,
    int targeters) {
    const Settings s=Clamped(raw);
    const int left=std::clamp(charges,0,s.cmsCharges);
    if(!s.on||!s.cms)return {false,false,left,"countermeasures off"};
    if(network)return {false,false,left,"network game: local target writes are not synchronized"};
    if(left<=0)return {false,false,left,"no charges left"};
    if(lastFired>=0&&std::isfinite(now)&&now>=lastFired&&now-lastFired<kCMS_COOLDOWN)
        return {false,false,left,"cooldown"};
    if(!std::isfinite(now)||now<0)return {false,false,left,"no mission clock"};
    return {true,true,left-1,targeters>0?"confirmed missile threat":"no confirmed missile threat"};
}

enum Warning {NoWarning,Tracking,Cleared,Designation,DesignationLost,MissileInbound,MissileTargeted,MissileCleared};
constexpr double kCLEARED_SHOW=1.5;
// Amber track, green cleared, cool cyan local designation, grey lost, red
// inbound missile, deep orange targeted missile, green missile cleared.
constexpr int kWARN_RGB[7][3]={{255,190,40},{70,225,120},{120,210,255},{170,170,170},
    {255,60,50},{230,120,40},{70,225,120}};
// arrow: the clock hour the arrow points to (Arrow style, a bearing known), else 0.
struct Banner {int warning=NoWarning;std::string text;int arrow=0;};
// TAD's readout: the locally selected contact, or the brief loss of one. The
// bracket groups the affiliation token; it is not a position on the screen
// (there is no verified world-to-screen projection in this engine).
struct Selection {int handle=0;ContactState state=Lost;Identity identity=Unknown;Vec offset;double lostAt=-1;};
inline std::string Metres(float distance) {
    if(!std::isfinite(distance)||distance<0)return {};
    const long rounded=distance<1000?std::lround(distance/10)*10:std::lround(distance/100)*100;
    return std::to_string(rounded)+" M";
}
// The TAD contact list: nearest visible contacts in mode order, up to 6 rows.
// Each row carries its own tight background and affiliation colour so zero
// empty horizontal or vertical whitespace ever appears above the APD bar.
constexpr int kTAD_MAX_ROWS=6;
constexpr int kTAD_ROWS=kTAD_MAX_ROWS;
constexpr int kTAD_COLOR_COUNT=4; // 0 Unknown cyan, 1 Friendly green, 2 Hostile red-amber, 3 Designated bright
constexpr int kTAD_RGB[kTAD_COLOR_COUNT][3]={{120,210,255},{90,230,130},{255,110,75},{215,245,255}};
constexpr const char* kTAD_VAR[kTAD_MAX_ROWS]={"vrv.avx.tad0","vrv.avx.tad1","vrv.avx.tad2","vrv.avx.tad3","vrv.avx.tad4","vrv.avx.tad5"};
inline std::string TadRowName(const std::string& tadRoot,int row) {return tadRoot+".R"+std::to_string(row);}
inline std::string TadBgName(const std::string& tadRoot,int row,int width) {
    return tadRoot+".RBg"+std::to_string(row)+"W"+std::to_string(width);
}
inline std::string TadRowColorName(const std::string& tadRoot,int row,int color) {
    return tadRoot+".R"+std::to_string(row)+"C"+std::to_string(color);
}
struct TargetRow {std::string text;int color=0;};
inline std::string MetresCompact(float distance) {
    if(!std::isfinite(distance)||distance<0)return {};
    const long rounded=distance<1000?std::lround(distance/10)*10:std::lround(distance/100)*100;
    return std::to_string(rounded)+"M";
}
inline std::string TargetRowText(const ContactEntry& e,bool iff,int clock,bool compact=false) {
    const Identity shown=iff?e.identity:Unknown;
    if(compact) {
        std::string text=e.state==LastKnown?"LK ":"";
        text+=shown==Hostile?"HOSTILE":shown==Friendly?"FRIENDLY":"UNKNOWN";
        const std::string m=MetresCompact(std::sqrt(Dot(e.offset,e.offset)));
        if(!m.empty())text+=" "+m;
        if(clock>=1&&clock<=12)text+=" "+std::to_string(clock)+"h";
        return text;
    }
    std::string text=e.state==LastKnown?"LAST KNOWN  ":"";
    text+=shown==Hostile?"HOSTILE":shown==Friendly?"FRIENDLY":"UNKNOWN";
    const std::string metres=Metres(std::sqrt(Dot(e.offset,e.offset)));
    if(!metres.empty())text+="  "+metres;
    if(clock>=1&&clock<=12)text+="  "+std::to_string(clock)+" O'CLOCK";
    return text;
}
inline int TargetRowColor(const ContactEntry& e,bool iff,bool selected) {
    if(selected)return 3;
    const Identity shown=iff?e.identity:Unknown;
    return shown==Friendly?1:shown==Hostile?2:0;
}
inline std::vector<TargetRow> TargetRowsRich(const Contacts& contacts,const Panel& panel,int selected,
    Vec cameraRight,Vec cameraUp,Vec cameraFront,int mode,int maxRows=4,bool compact=true) {
    std::vector<const ContactEntry*> live;
    for(const auto& e:contacts.Entries())if(e.state!=LastKnown)live.push_back(&e);
    const bool iff=panel.status[IFF]==Nominal;
    std::sort(live.begin(),live.end(),[&](const ContactEntry* a,const ContactEntry* b){
        if(mode==RadarThreat&&iff) {
            const bool ah=a->identity==Hostile,bh=b->identity==Hostile;
            if(ah!=bh)return ah;
        }
        const float da=Dot(a->offset,a->offset),db=Dot(b->offset,b->offset);
        return da<db||(da==db&&a->handle<b->handle);
    });
    std::vector<TargetRow> rows;
    const int limit=std::clamp(maxRows,0,kTAD_MAX_ROWS);
    for(const auto* e:live) {
        if(static_cast<int>(rows.size())>=limit)break;
        const bool isSel=e->handle==selected;
        rows.push_back({std::string(isSel?"> ":"  ")+
            TargetRowText(*e,iff,Clock(e->offset,cameraRight,cameraUp,cameraFront),compact),
            TargetRowColor(*e,iff,isSel)});
    }
    if(static_cast<int>(rows.size())<limit)
        if(const auto* e=contacts.Find(selected))
            if(e->state==LastKnown)
                rows.push_back({"> "+TargetRowText(*e,iff,Clock(e->offset,cameraRight,cameraUp,cameraFront),compact),3});
    return rows;
}
inline std::vector<std::string> TargetRowsForMode(const Contacts& contacts,const Panel& panel,int selected,
    Vec cameraRight,Vec cameraUp,Vec cameraFront,int mode,int maxRows=4) {
    std::vector<std::string> out;
    for(auto& row:TargetRowsRich(contacts,panel,selected,cameraRight,cameraUp,cameraFront,mode,maxRows,false))
        out.push_back(std::move(row.text));
    return out;
}
inline std::vector<std::string> TargetRows(const Contacts& contacts,const Panel& panel,int selected,
    Vec cameraRight,Vec cameraUp,Vec cameraFront,int maxRows=4) {
    return TargetRowsForMode(contacts,panel,selected,cameraRight,cameraUp,cameraFront,RadarDem,maxRows);
}
// clock: the priority track's clock position (0 = no bearing available).
// designationClock: the same for the TAD selection. missiles/missileClock:
// the MWS picture; a confirmed targeter outranks every craft track.
inline Banner Compose(const Tracker& tracker,const Settings& raw,const Panel& panel,double now,int clock,
    const Selection& designation=Selection(),int designationClock=0,
    const Missiles* missiles=nullptr,int missileClock=0) {
    const Settings s=Clamped(raw);Banner b;
    if(!s.on||!s.banner)return b;
    const bool mws=missiles&&s.mws&&(panel.status[RWR]==Nominal||panel.status[RWR]==Degraded);
    if(mws) {
        if(const MissileTrack* m=missiles->Priority()) {
            b.warning=m->approaching?MissileInbound:MissileTargeted;
            b.text=m->approaching?"MISSILE INBOUND":"MISSILE TARGETED";
            if(missileClock>=1&&missileClock<=12) {
                if(s.banner==BannerArrow)b.arrow=missileClock;
                else b.text+="  "+std::to_string(missileClock)+" O'CLOCK";
            }
            b.text+="  "+Metres(std::sqrt(Dot(m->offset,m->offset)));
            if(m->approaching)b.text+="  CLOSING";
            const size_t more=static_cast<size_t>(missiles->Targeters()-1);
            if(more)b.text+="  +"+std::to_string(more);
            return b;
        }
    }
    if(panel.status[RWR]==Nominal||panel.status[RWR]==Degraded) {
        if(const Track* t=tracker.Priority()) {
            b.warning=Tracking;
            b.text=std::string("TRACKING  ")+(panel.status[IFF]==Nominal?(t->identity==Hostile?"HOSTILE":"UNKNOWN"):"UNKNOWN");
            if(clock>=1&&clock<=12) {
                if(s.banner==BannerArrow)b.arrow=clock;
                else b.text+="  "+std::to_string(clock)+" O'CLOCK";
            }
            b.text+="  "+Metres(std::sqrt(Dot(t->offset,t->offset)));
            const size_t more=tracker.Tracks().size()-1;
            if(more)b.text+="  +"+std::to_string(more);
            return b;
        }
        const double cleared=tracker.ClearedAt();
        if(cleared>=0&&now>=cleared&&now-cleared<kCLEARED_SHOW){b.warning=Cleared;b.text="THREAT CLEARED";return b;}
    }
    if(mws) {
        const double cleared=missiles->ClearedAt();
        if(cleared>=0&&now>=cleared&&now-cleared<kCLEARED_SHOW) {
            b.warning=MissileCleared;b.text="MISSILE THREAT CLEARED";return b;
        }
    }
    if(designation.handle) {
        b.warning=Designation;
        b.text=std::string("TAD  ")+(designation.state==LastKnown?"LAST KNOWN  ":"");
        const Identity shown=panel.status[IFF]==Nominal?designation.identity:Unknown;
        b.text+=shown==Hostile?"[HOSTILE]":shown==Friendly?"[FRIENDLY]":"[UNKNOWN]";
        if(designationClock>=1&&designationClock<=12)b.text+="  "+std::to_string(designationClock)+" O'CLOCK";
        const std::string metres=Metres(std::sqrt(Dot(designation.offset,designation.offset)));
        if(!metres.empty())b.text+="  "+metres;
        return b;
    }
    if(designation.lostAt>=0&&now>=designation.lostAt&&now-designation.lostAt<kCLEARED_SHOW) {
        b.warning=DesignationLost;b.text="TAD  DESIGNATION LOST";
    }
    return b;
}

// One alert per new track, at most one per cooldown: no tone every tick.
class AudioGate {
public:
    void Reset(){last_=-1;}
    bool Allow(double now,double cooldown) {
        if(!std::isfinite(now)||!std::isfinite(cooldown))return false;
        if(last_>=0&&now<last_)last_=-1;
        if(last_>=0&&now-last_<cooldown)return false;
        last_=now;return true;
    }
private:
    double last_=-1;
};
constexpr double kTONE_COOLDOWN=2.0;

// The track alert tone: two short 820 Hz pulses with soft edges, mono PCM16
// (the engine plays stereo WAVs on the left only, FACTS T-552). Original
// synthesis; no third-party asset.
constexpr int kTONE_RATE=22050;
inline std::string TrackTone() {
    const int pulse=kTONE_RATE*90/1000,gap=kTONE_RATE*70/1000,edge=kTONE_RATE*6/1000;
    std::vector<int16_t> samples;
    for(int p=0;p<2;++p) {
        for(int i=0;i<pulse;++i) {
            const double envelope=(std::min)({1.0,static_cast<double>(i)/edge,static_cast<double>(pulse-1-i)/edge});
            samples.push_back(static_cast<int16_t>(std::lround(9000*envelope*std::sin(2*3.141592653589793*820*i/kTONE_RATE))));
        }
        if(p==0)samples.insert(samples.end(),gap,0);
    }
    std::string out(44+samples.size()*2,'\0');
    const auto put32=[&](size_t at,uint32_t v){std::memcpy(&out[at],&v,4);};
    const auto put16=[&](size_t at,uint16_t v){std::memcpy(&out[at],&v,2);};
    std::memcpy(&out[0],"RIFF",4);put32(4,static_cast<uint32_t>(out.size()-8));std::memcpy(&out[8],"WAVEfmt ",8);
    put32(16,16);put16(20,1);put16(22,1);put32(24,kTONE_RATE);put32(28,kTONE_RATE*2);put16(32,2);put16(34,16);
    std::memcpy(&out[36],"data",4);put32(40,static_cast<uint32_t>(samples.size()*2));
    std::memcpy(&out[44],samples.data(),samples.size()*2);
    return out;
}
// The missile tone: three faster, higher pulses so it cannot be mistaken for
// the track tone. Short and bounded, never a continuous waveform.
inline std::string MissileTone() {
    const int pulse=kTONE_RATE*70/1000,gap=kTONE_RATE*45/1000,edge=kTONE_RATE*5/1000;
    std::vector<int16_t> samples;
    for(int p=0;p<3;++p) {
        for(int i=0;i<pulse;++i) {
            const double envelope=(std::min)({1.0,static_cast<double>(i)/edge,static_cast<double>(pulse-1-i)/edge});
            samples.push_back(static_cast<int16_t>(std::lround(9000*envelope*std::sin(2*3.141592653589793*1180*i/kTONE_RATE))));
        }
        if(p<2)samples.insert(samples.end(),gap,0);
    }
    std::string out(44+samples.size()*2,'\0');
    const auto put32=[&](size_t at,uint32_t v){std::memcpy(&out[at],&v,4);};
    const auto put16=[&](size_t at,uint16_t v){std::memcpy(&out[at],&v,2);};
    std::memcpy(&out[0],"RIFF",4);put32(4,static_cast<uint32_t>(out.size()-8));std::memcpy(&out[8],"WAVEfmt ",8);
    put32(16,16);put16(20,1);put16(22,1);put32(24,kTONE_RATE);put32(28,kTONE_RATE*2);put16(32,2);put16(34,16);
    std::memcpy(&out[36],"data",4);put32(40,static_cast<uint32_t>(samples.size()*2));
    std::memcpy(&out[44],samples.data(),samples.size()*2);
    return out;
}
// The missile tone's file lives beside the track tone in the same mounted
// stream: the one name the host passes carries both files.
inline std::string MissileToneName(const std::string& tone) {
    const std::string from="track";
    const size_t at=tone.rfind(from);
    if(at==std::string::npos)return tone+".missile.wav";
    std::string out=tone;out.replace(at,from.size(),"missile");return out;
}

// HUD units (the cfg's, before the HUD scale): five APD cells in a row.
constexpr int kCELL_W=30,kCELL_H=12,kCELL_GAP=2,kAPD_W=SubsystemCount*kCELL_W+(SubsystemCount-1)*kCELL_GAP,kAPD_H=kCELL_H;
constexpr int kWARN_W=300,kWARN_H=16;
// The banner window: the arrow box, a gap, then the text box. The text box
// stays centred on the screen; the arrow box sits left of it.
constexpr int kARROW_BOX=kWARN_H,kARROW_GAP=2,kWARN_TEXT_X=kARROW_BOX+kARROW_GAP,kWARN_SPAN=kWARN_TEXT_X+kWARN_W;
// Default APD place: right-aligned, above the target panel (probe 13.11.2026:
// at 128 units the row lay over the targeted unit's box, which tops out near 160).
constexpr int kAPD_MARGIN=8,kAPD_LIFT=168;
// The TAD list shares the APD's right edge. Its visible backgrounds cover
// the active rows and the widest text, rounded up to a native size step.
constexpr int kTAD_COMPACT_W=160,kTAD_FULL_W=256,kTAD_MIN_W=24,kTAD_WIDTH_STEP=4,kTAD_INSET=2;
constexpr int kTAD_ROW_H=11,kTAD_GAP=2,kTAD_H=kTAD_MAX_ROWS*kTAD_ROW_H;
inline int TadWidth(const Settings& raw) {
    return Clamped(raw).tadStyle==TadFull?kTAD_FULL_W:kTAD_COMPACT_W;
}
inline int FitTadRows(std::vector<TargetRow>& rows,int mode,int widthLimit) {
    const int limit=widthLimit-widthLimit%kTAD_WIDTH_STEP;
    if(rows.empty()||limit<kTAD_MIN_W)return 0;
    int used=kTAD_MIN_W;
    for(auto& row:rows) {
        const auto first=row.text.find_first_not_of(' ');
        if(first==std::string::npos)row.text.clear();
        else row.text.erase(0,first);
    }
    if(mode!=RadarDem)rows.front().text=std::string(RadarModeName(mode))+" "+rows.front().text;
    for(auto& row:rows) {
        row.text=uitext::Fit(row.text,limit-2*kTAD_INSET);
        used=(std::max)(used,uitext::Width(row.text)+2*kTAD_INSET);
    }
    return ((used+kTAD_WIDTH_STEP-1)/kTAD_WIDTH_STEP)*kTAD_WIDTH_STEP;
}
struct Rect {int x=0,y=0,w=0,h=0;};
inline int Pixels(int units,float scale) {return (std::max)(1,static_cast<int>(std::lround(units*scale)));}
inline Rect ApdPlacement(const Settings& raw,float scale,int left,int top,int right,int bottom) {
    const Settings s=Clamped(raw);
    if(!std::isfinite(scale)||scale<.5f||scale>8||right<=left||bottom<=top)return {};
    const int w=Pixels(kAPD_W,scale),h=Pixels(kAPD_H,scale);
    if(w>right-left||h>bottom-top)return {};
    const int x=right-Pixels(kAPD_MARGIN,scale)-w+static_cast<int>(std::lround(s.apdX*scale));
    const int y=bottom-Pixels(kAPD_LIFT,scale)-h+static_cast<int>(std::lround(s.apdY*scale));
    return {std::clamp(x,left,right-w),std::clamp(y,top,bottom-h),w,h};
}
inline Rect TadPlacement(const Settings& raw,float scale,int left,int top,int right,int bottom,int activeRows,int width) {
    const Rect apd=ApdPlacement(raw,scale,left,top,right,bottom);
    if(!apd.w||activeRows<1||activeRows>kTAD_MAX_ROWS||width<kTAD_MIN_W||width>TadWidth(raw))return {};
    const int w=Pixels(width,scale),h=Pixels(activeRows*kTAD_ROW_H,scale);
    const int y=apd.y-h-Pixels(kTAD_GAP,scale);
    if(w>right-left||y<top)return {};
    return {(std::max)(left,apd.x+apd.w-w),y,w,h};
}
inline Rect WarnPlacement(const Settings& raw,float scale,int left,int top,int right,int bottom) {
    const Settings s=Clamped(raw);
    if(!std::isfinite(scale)||scale<.5f||scale>8||right<=left||bottom<=top)return {};
    const int w=Pixels(kWARN_SPAN,scale),h=Pixels(kWARN_H,scale);
    if(w>right-left||h>bottom-top)return {};
    const int x=left+(right-left-Pixels(kWARN_W,scale))/2-Pixels(kWARN_TEXT_X,scale);
    const int y=top+static_cast<int>(std::lround((bottom-top)*.62))+static_cast<int>(std::lround(s.warnY*scale));
    return {std::clamp(x,left,right-w),std::clamp(y,top,bottom-h),w,h};
}
// Control names under the generation's roots.
inline std::string CellName(const std::string& apdRoot,int subsystem,int status) {
    return apdRoot+".S"+std::to_string(subsystem)+"C"+std::to_string(status);
}
inline std::string WarnName(const std::string& warnRoot,int warning) {return warnRoot+".W"+std::to_string(warning);}
inline std::string ArrowName(const std::string& warnRoot,int hour) {return warnRoot+".A"+std::to_string(hour);}
inline std::string ArrowBoxName(const std::string& warnRoot) {return warnRoot+".ABg";}
constexpr const char kWARN_VAR[]="vrv.avx.warn";

// The direction arrow: an original shape, amber with a dark rim, drawn for
// one HUD scale (pixel-sized like the incoming-damage textures). Box units
// run -0.5..0.5, y down; the arrow points up (12 o'clock) before rotation.
struct Point {float x,y;};
// Signed distance to a convex polygon (negative inside): its largest edge distance.
inline float ConvexDistance(const Point* v,int n,float x,float y) {
    float cx=0,cy=0;for(int i=0;i<n;++i){cx+=v[i].x;cy+=v[i].y;}cx/=n;cy/=n;
    float distance=-1e9f;
    for(int i=0;i<n;++i) {
        const Point a=v[i],b=v[(i+1)%n];
        const float ex=b.x-a.x,ey=b.y-a.y,length=std::sqrt(ex*ex+ey*ey);
        float side=(ex*(y-a.y)-ey*(x-a.x))/length;
        if(ex*(cy-a.y)-ey*(cx-a.x)>0)side=-side;
        distance=(std::max)(distance,side);
    }
    return distance;
}
inline float ArrowDistance(float x,float y) {
    static constexpr Point head[]={{0,-.36f},{.27f,-.02f},{-.27f,-.02f}};
    static constexpr Point shaft[]={{-.09f,-.05f},{.09f,-.05f},{.09f,.34f},{-.09f,.34f}};
    return (std::min)(ConvexDistance(head,3,x,y),ConvexDistance(shaft,4,x,y));
}
constexpr float kARROW_RIM=.07f;
// RGBA pixels of the arrow for a clock hour (1..12; 3 points right), side x side.
inline std::vector<unsigned char> ArrowPixels(int hour,int side) {
    std::vector<unsigned char> rgba;
    if(hour<1||hour>12||side<4||side>512)return rgba;
    rgba.assign(static_cast<size_t>(side)*side*4,0);
    const double turn=hour*30*3.141592653589793/180;
    const float c=static_cast<float>(std::cos(turn)),s=static_cast<float>(std::sin(turn));
    constexpr int kSUB=4;
    for(int py=0;py<side;++py)for(int px=0;px<side;++px) {
        int fill=0,rim=0;
        for(int sy=0;sy<kSUB;++sy)for(int sx=0;sx<kSUB;++sx) {
            const float u=(px+(sx+.5f)/kSUB)/side-.5f,v=(py+(sy+.5f)/kSUB)/side-.5f;
            // Screen point back into the arrow's own frame (clockwise turn on screen).
            const float d=ArrowDistance(u*c+v*s,-u*s+v*c);
            if(d<=0)++fill;else if(d<=kARROW_RIM)++rim;
        }
        if(!fill&&!rim)continue;
        auto* pixel=rgba.data()+(static_cast<size_t>(py)*side+px)*4;
        for(int k=0;k<3;++k)pixel[k]=static_cast<unsigned char>(kTRACK_RGB[k]*fill/(fill+rim));
        pixel[3]=static_cast<unsigned char>(255*(fill+rim)/(kSUB*kSUB));
    }
    return rgba;
}
inline std::string ArrowTexture(int hour,float scale) {
    if(!std::isfinite(scale)||scale<.5f||scale>8)return {};
    const int side=Pixels(kARROW_BOX,scale);
    const auto rgba=ArrowPixels(hour,side);
    return rgba.empty()?std::string():hitmarker::Dds(side,side,rgba);
}
// The arrow textures' names: the cfg's stem, "_a", the hour.
inline std::string ArrowFile(const std::string& cfg,int hour) {
    const size_t dot=cfg.rfind('.');
    return (dot==std::string::npos?cfg:cfg.substr(0,dot))+"_a"+std::to_string(hour);
}
// 3D world-to-screen target reticle brackets: 0 = TAD cyan, 1 = Threat red-amber, 2 = Friendly green.
enum BracketKind {BracketTad,BracketThreat,BracketFriendly,BracketKindCount};
constexpr int kBOX_SIZE=28;
constexpr int kMAX_BRACKETS=6;
constexpr int kBRACKET_RGB[BracketKindCount][3]={{120,210,255},{255,80,50},{70,225,120}};
inline unsigned Argb(int r,int g,int b,int a) {
    return (static_cast<unsigned>(std::clamp(a,0,255))<<24)|
        (static_cast<unsigned>(std::clamp(r,0,255))<<16)|
        (static_cast<unsigned>(std::clamp(g,0,255))<<8)|
        static_cast<unsigned>(std::clamp(b,0,255));
}
inline std::string BracketName(const std::string& boxRoot,int kind) {return boxRoot+".B"+std::to_string(kind);}
inline std::string BracketFile(const std::string& cfg,int kind) {
    const size_t dot=cfg.rfind('.');
    return (dot==std::string::npos?cfg:cfg.substr(0,dot))+"_b"+std::to_string(kind);
}
// Screen-space bounding box computed from projected 3D mesh corners.
// Scales cleanly with target distance and silhouette; centered accurately on the
// interpolated rendered mesh bounds with zero vertical skew.
struct ScreenBox {int l=0,t=0,r=0,b=0;bool valid=false;};
inline ScreenBox ComputeBracketRect(const Point* projected,int count,int scalePct,
    int minPx,int maxPx,int left,int top,int right,int bottom) {
    if(!projected||count<=0||right<=left||bottom<=top)return {};
    float minX=1e30f,minY=1e30f,maxX=-1e30f,maxY=-1e30f;
    int validCount=0;
    for(int i=0;i<count;++i) {
        if(!std::isfinite(projected[i].x)||!std::isfinite(projected[i].y))continue;
        minX=(std::min)(minX,projected[i].x);minY=(std::min)(minY,projected[i].y);
        maxX=(std::max)(maxX,projected[i].x);maxY=(std::max)(maxY,projected[i].y);
        ++validCount;
    }
    if(validCount==0)return {};
    const float cx=(minX+maxX)*0.5f,cy=(minY+maxY)*0.5f;
    if(cx<static_cast<float>(left)||cx>static_cast<float>(right)||
       cy<static_cast<float>(top)||cy>static_cast<float>(bottom))return {};
    const float factor=std::clamp(scalePct,50,200)*0.01f;
    const float lo=(std::max)(8.0f,static_cast<float>(minPx));
    const float hi=(std::max)(lo,static_cast<float>(maxPx));
    // Slight 12% visual breathing room around tight mesh bounds before scaling.
    const float w=std::clamp((maxX-minX)*1.12f*factor,lo,hi);
    const float h=std::clamp((maxY-minY)*1.12f*factor,lo,hi);
    // Keep the true silhouette center at viewport edges. The draw calls clip
    // individual strokes so no new vertical or horizontal edge is invented.
    const int l=static_cast<int>(std::lround(cx-w*0.5f));
    const int t=static_cast<int>(std::lround(cy-h*0.5f));
    const int r=static_cast<int>(std::lround(cx+w*0.5f));
    const int b=static_cast<int>(std::lround(cy+h*0.5f));
    return {l,t,r,b,true};
}
// First-order ballistic lead point: solves |d + v*t| = speed*t for smallest t > 0.
// Uses only visible target velocity and player's own weapon projectile speed.
inline bool LeadPoint(Vec shooterPos,Vec shooterVel,Vec targetPos,Vec targetVel,
    float projectileSpeed,Vec& outLead) {
    if(!Finite(shooterPos)||!Finite(shooterVel)||!Finite(targetPos)||!Finite(targetVel)||
       !std::isfinite(projectileSpeed)||projectileSpeed<20.0f)return false;
    const Vec d{targetPos.x-shooterPos.x,targetPos.y-shooterPos.y,targetPos.z-shooterPos.z};
    const Vec v{targetVel.x-shooterVel.x,targetVel.y-shooterVel.y,targetVel.z-shooterVel.z};
    const float dist2=Dot(d,d),rel2=Dot(v,v);
    if(dist2<100.0f||dist2>650.0f*650.0f||rel2<4.0f)return false; // <10m, >650m, or nearly stationary
    const float a=rel2-projectileSpeed*projectileSpeed;
    const float b=2.0f*Dot(d,v);
    const float c=dist2;
    float t=-1.0f;
    if(std::fabs(a)<1e-3f) {
        if(b<-1e-3f)t=-c/b;
    } else {
        const float disc=b*b-4.0f*a*c;
        if(disc<0.0f)return false;
        const float root=std::sqrt(disc);
        const float t1=(-b-root)/(2.0f*a),t2=(-b+root)/(2.0f*a);
        if(t1>0.0f&&t2>0.0f)t=(std::min)(t1,t2);
        else if(t1>0.0f)t=t1;
        else if(t2>0.0f)t=t2;
    }
    if(!std::isfinite(t)||t<0.04f||t>3.5f)return false;
    outLead={targetPos.x+v.x*t,targetPos.y+v.y*t,targetPos.z+v.z*t};
    return Finite(outLead);
}
// Elliptical screen-edge directional indicator for off-screen or behind-camera threats.
inline bool OffScreenEdge(Vec toTarget,Vec camRight,Vec camUp,Vec camFront,
    int left,int top,int right,int bottom,float& outX,float& outY,float& dirX,float& dirY) {
    if(!Finite(toTarget)||right-left<64||bottom-top<64)return false;
    Vec r,u,f;
    if(!Unit(camRight,r)||!Unit(camUp,u)||!Unit(camFront,f))return false;
    float sx=Dot(toTarget,r);
    float sy=-Dot(toTarget,u); // screen +Y is down
    const float sz=Dot(toTarget,f);
    float len=std::hypot(sx,sy);
    if(len<1e-4f) {
        if(sz>=0.0f)return false;
        sx=0.0f;sy=1.0f;len=1.0f; // directly behind: point bottom edge
    }
    dirX=sx/len;dirY=sy/len;
    const float cx=(left+right)*0.5f,cy=(top+bottom)*0.5f;
    const float rx=(right-left)*0.43f,ry=(bottom-top)*0.41f;
    outX=cx+dirX*rx;outY=cy+dirY*ry;
    return std::isfinite(outX)&&std::isfinite(outY);
}
// Pixel-crisp 2D vector HUD painters (take any fill(l,t,r,b,argb) backend).
template<class Fill>
inline void DrawClippedRect(Fill&& fill,int l,int t,int r,int b,unsigned argb,int vl,int vt,int vr,int vb) {
    l=(std::max)(l,vl);t=(std::max)(t,vt);r=(std::min)(r,vr);b=(std::min)(b,vb);
    if(r>l&&b>t)fill(l,t,r,b,argb);
}
template<class Fill>
inline void DrawBracket2D(Fill&& fill,int l,int t,int r,int b,int style,int thick,
    unsigned color,unsigned shadow,bool designated,float hpRatio,float shieldRatio,bool drawHp,
    int vl,int vt,int vr,int vb) {
    const int w=r-l,h=b-t;
    if(w<6||h<6)return;
    const int th=std::clamp(thick,1,4);
    const auto box=[&](int x0,int y0,int x1,int y1) {
        if(shadow&0xff000000u) {
            DrawClippedRect(fill,x0-1,y0-1,x1+1,y1+1,shadow,vl,vt,vr,vb);
        }
        DrawClippedRect(fill,x0,y0,x1,y1,color,vl,vt,vr,vb);
    };
    const int cx=(l+r)/2,cy=(t+b)/2;
    if(style==StyleBox) {
        if(shadow&0xff000000u) {
            DrawClippedRect(fill,l-1,t-1,r+1,t+th+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,b-th-1,r+1,b+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,t+th-1,l+th+1,b-th+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-th-1,t+th-1,r+1,b-th+1,shadow,vl,vt,vr,vb);
        }
        DrawClippedRect(fill,l,t,r,t+th,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,b-th,r,b,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,t+th,l+th,b-th,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-th,t+th,r,b-th,color,vl,vt,vr,vb);
    } else if(style==StyleDiamond) {
        const int rx=(std::max)(6,w/2),ry=(std::max)(6,h/2);
        const int steps=std::clamp((std::max)(rx,ry)/(std::max)(1,th),6,90);
        if(shadow&0xff000000u) {
            for(int i=0;i<=steps;++i) {
                const float f=static_cast<float>(i)/steps;
                const int dx=static_cast<int>(std::lround(rx*f));
                const int dy=static_cast<int>(std::lround(ry*(1.0f-f)));
                DrawClippedRect(fill,cx+dx-th/2-1,cy-dy-th/2-1,cx+dx+(th+1)/2+1,cy-dy+(th+1)/2+1,shadow,vl,vt,vr,vb);
                DrawClippedRect(fill,cx-dx-th/2-1,cy-dy-th/2-1,cx-dx+(th+1)/2+1,cy-dy+(th+1)/2+1,shadow,vl,vt,vr,vb);
                DrawClippedRect(fill,cx+dx-th/2-1,cy+dy-th/2-1,cx+dx+(th+1)/2+1,cy+dy+(th+1)/2+1,shadow,vl,vt,vr,vb);
                DrawClippedRect(fill,cx-dx-th/2-1,cy+dy-th/2-1,cx-dx+(th+1)/2+1,cy+dy+(th+1)/2+1,shadow,vl,vt,vr,vb);
            }
        }
        for(int i=0;i<=steps;++i) {
            const float f=static_cast<float>(i)/steps;
            const int dx=static_cast<int>(std::lround(rx*f));
            const int dy=static_cast<int>(std::lround(ry*(1.0f-f)));
            DrawClippedRect(fill,cx+dx-th/2,cy-dy-th/2,cx+dx+(th+1)/2,cy-dy+(th+1)/2,color,vl,vt,vr,vb);
            DrawClippedRect(fill,cx-dx-th/2,cy-dy-th/2,cx-dx+(th+1)/2,cy-dy+(th+1)/2,color,vl,vt,vr,vb);
            DrawClippedRect(fill,cx+dx-th/2,cy+dy-th/2,cx+dx+(th+1)/2,cy+dy+(th+1)/2,color,vl,vt,vr,vb);
            DrawClippedRect(fill,cx-dx-th/2,cy+dy-th/2,cx-dx+(th+1)/2,cy+dy+(th+1)/2,color,vl,vt,vr,vb);
        }
    } else if(style==StyleCross) {
        const int legX=std::clamp(w/4,4,22),legY=std::clamp(h/4,4,22);
        if(shadow&0xff000000u) {
            DrawClippedRect(fill,cx-th/2-1,t-1,cx+(th+1)/2+1,t+legY+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,cx-th/2-1,b-legY-1,cx+(th+1)/2+1,b+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,cy-th/2-1,l+legX+1,cy+(th+1)/2+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-legX-1,cy-th/2-1,r+1,cy+(th+1)/2+1,shadow,vl,vt,vr,vb);
        }
        DrawClippedRect(fill,cx-th/2,t,cx+(th+1)/2,t+legY,color,vl,vt,vr,vb);
        DrawClippedRect(fill,cx-th/2,b-legY,cx+(th+1)/2,b,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,cy-th/2,l+legX,cy+(th+1)/2,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-legX,cy-th/2,r,cy+(th+1)/2,color,vl,vt,vr,vb);
    } else {
        // StyleCorners (default): crisp 4-corner L-brackets proportional to target box.
        const int legX=std::clamp(w*28/100,4,28);
        const int legY=std::clamp(h*28/100,4,28);
        // Shadows first so bright corner strokes never clip each other.
        if(shadow&0xff000000u) {
            DrawClippedRect(fill,l-1,t-1,l+legX+1,t+th+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,t-1,l+th+1,t+legY+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-legX-1,t-1,r+1,t+th+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-th-1,t-1,r+1,t+legY+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,b-th-1,l+legX+1,b+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,l-1,b-legY-1,l+th+1,b+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-legX-1,b-th-1,r+1,b+1,shadow,vl,vt,vr,vb);
            DrawClippedRect(fill,r-th-1,b-legY-1,r+1,b+1,shadow,vl,vt,vr,vb);
        }
        DrawClippedRect(fill,l,t,l+legX,t+th,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,t,l+th,t+legY,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-legX,t,r,t+th,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-th,t,r,t+legY,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,b-th,l+legX,b,color,vl,vt,vr,vb);
        DrawClippedRect(fill,l,b-legY,l+th,b,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-legX,b-th,r,b,color,vl,vt,vr,vb);
        DrawClippedRect(fill,r-th,b-legY,r,b,color,vl,vt,vr,vb);
    }
    if(designated) {
        // Subtle center-side lock pips distinguish the TAD-designated target at a glance.
        const int pip=(std::max)(3,th+2);
        box(l-pip-2,cy-th/2,l-2,cy+(th+1)/2);
        box(r+2,cy-th/2,r+pip+2,cy+(th+1)/2);
    }
    if(drawHp&&hpRatio>=0.0f&&hpRatio<=1.0f) {
        const int barW=std::clamp(w,16,96);
        const int barX=cx-barW/2,barY=b+3,barH=(std::max)(2,th);
        const unsigned alpha=color&0xff000000u;
        DrawClippedRect(fill,barX-1,barY-1,barX+barW+1,barY+barH+1,shadow?shadow:(alpha|0x00080a08u),vl,vt,vr,vb);
        const int fillW=static_cast<int>(std::lround(barW*hpRatio));
        const int hr=hpRatio<0.5f?255:static_cast<int>(std::lround(255*(1.0f-(hpRatio-0.5f)*2.0f)));
        const int hg=hpRatio>0.5f?225:static_cast<int>(std::lround(225*(hpRatio*2.0f)));
        if(fillW>0)DrawClippedRect(fill,barX,barY,barX+fillW,barY+barH,alpha|(static_cast<unsigned>(hr)<<16)|(static_cast<unsigned>(hg)<<8)|55u,vl,vt,vr,vb);
        if(shieldRatio>0.01f) {
            const int shW=static_cast<int>(std::lround(barW*std::clamp(shieldRatio,0.0f,1.0f)));
            const int shY=barY+barH+1;
            DrawClippedRect(fill,barX-1,shY,barX+barW+1,shY+2,shadow?shadow:(alpha|0x00080a08u),vl,vt,vr,vb);
            if(shW>0)DrawClippedRect(fill,barX,shY,barX+shW,shY+2,alpha|0x0050c8ffu,vl,vt,vr,vb);
        }
    }
}
template<class Fill>
inline void DrawLeadPip2D(Fill&& fill,int px,int py,int targetCx,int targetCy,int thick,
    unsigned color,unsigned shadow,int vl,int vt,int vr,int vb) {
    const int th=std::clamp(thick,1,3);
    const int rad=4+th;
    // Dotted guide line between target center and ballistic intercept pip.
    const float dx=static_cast<float>(px-targetCx),dy=static_cast<float>(py-targetCy);
    const float dist=std::hypot(dx,dy);
    if(dist>static_cast<float>(rad*2+8)&&dist<600.0f) {
        const int dots=std::clamp(static_cast<int>(dist/14.0f),2,12);
        const unsigned dim=(color&0x00ffffffu)|((((color>>24)&0xffu)*55u/100u)<<24);
        for(int i=1;i<dots;++i) {
            const float f=static_cast<float>(i)/dots;
            const int x=targetCx+static_cast<int>(std::lround(dx*f));
            const int y=targetCy+static_cast<int>(std::lround(dy*f));
            DrawClippedRect(fill,x,y,x+th,y+th,dim,vl,vt,vr,vb);
        }
    }
    // Hollow tactical aim pip + tiny center dot.
    DrawClippedRect(fill,px-rad-1,py-rad-1,px+rad+1,py-rad+th+1,shadow,vl,vt,vr,vb);
    DrawClippedRect(fill,px-rad-1,py+rad-th-1,px+rad+1,py+rad+1,shadow,vl,vt,vr,vb);
    DrawClippedRect(fill,px-rad-1,py-rad-1,px-rad+th+1,py+rad+1,shadow,vl,vt,vr,vb);
    DrawClippedRect(fill,px+rad-th-1,py-rad-1,px+rad+1,py+rad+1,shadow,vl,vt,vr,vb);
    DrawClippedRect(fill,px-rad,py-rad,px+rad,py-rad+th,color,vl,vt,vr,vb);
    DrawClippedRect(fill,px-rad,py+rad-th,px+rad,py+rad,color,vl,vt,vr,vb);
    DrawClippedRect(fill,px-rad,py-rad,px-rad+th,py+rad,color,vl,vt,vr,vb);
    DrawClippedRect(fill,px+rad-th,py-rad,px+rad,py+rad,color,vl,vt,vr,vb);
    DrawClippedRect(fill,px-1,py-1,px+1,py+1,color,vl,vt,vr,vb);
}
template<class Fill>
inline void DrawOffScreenArrow2D(Fill&& fill,float x,float y,float dx,float dy,int sizePx,int thick,
    unsigned color,unsigned shadow,int vl,int vt,int vr,int vb) {
    const int th=std::clamp(thick,1,4);
    const float sz=static_cast<float>(std::clamp(sizePx,8,28));
    const float px=-dy,py=dx; // perpendicular
    const float tipX=x+dx*sz*0.55f,tipY=y+dy*sz*0.55f;
    const float leftX=x-dx*sz*0.45f+px*sz*0.55f,leftY=y-dy*sz*0.45f+py*sz*0.55f;
    const float rightX=x-dx*sz*0.45f-px*sz*0.55f,rightY=y-dy*sz*0.45f-py*sz*0.55f;
    const int steps=static_cast<int>(sz)+2;
    const auto stroke=[&](float ax,float ay,float bx,float by,unsigned col,int pad) {
        for(int i=0;i<=steps;++i) {
            const float f=static_cast<float>(i)/steps;
            const int cx=static_cast<int>(std::lround(ax+(bx-ax)*f));
            const int cy=static_cast<int>(std::lround(ay+(by-ay)*f));
            DrawClippedRect(fill,cx-th/2-pad,cy-th/2-pad,cx+(th+1)/2+pad,cy+(th+1)/2+pad,col,vl,vt,vr,vb);
        }
    };
    if(shadow&0xff000000u) {
        stroke(tipX,tipY,leftX,leftY,shadow,1);
        stroke(tipX,tipY,rightX,rightY,shadow,1);
    }
    stroke(tipX,tipY,leftX,leftY,color,0);
    stroke(tipX,tipY,rightX,rightY,color,0);
}
inline std::vector<unsigned char> BracketPixels(int kind,int side) {
    std::vector<unsigned char> rgba;
    if(kind<0||kind>=BracketKindCount||side<8||side>256)return rgba;
    rgba.assign(static_cast<size_t>(side)*side*4,0);
    const int leg=(std::max)(3,side*30/100);
    const int thick=(std::max)(2,side/12);
    const auto corner=[&](int x,int y,int pad) {
        const int dx=(std::min)(x,side-1-x),dy=(std::min)(y,side-1-y);
        return (dx<thick+pad&&dy<leg+pad)||(dy<thick+pad&&dx<leg+pad);
    };
    for(int y=0;y<side;++y)for(int x=0;x<side;++x) {
        const bool fill=corner(x,y,0),rim=!fill&&corner(x,y,1);
        if(!fill&&!rim)continue;
        auto* p=rgba.data()+(static_cast<size_t>(y)*side+x)*4;
        if(fill) {
            p[0]=static_cast<unsigned char>(kBRACKET_RGB[kind][0]);
            p[1]=static_cast<unsigned char>(kBRACKET_RGB[kind][1]);
            p[2]=static_cast<unsigned char>(kBRACKET_RGB[kind][2]);
            p[3]=235;
        } else {
            p[0]=p[1]=p[2]=0;p[3]=185;
        }
    }
    return rgba;
}
inline std::string BracketTexture(int kind,float scale) {
    if(!std::isfinite(scale)||scale<.5f||scale>8)return {};
    const int side=Pixels(kBOX_SIZE,scale);
    const auto rgba=BracketPixels(kind,side);
    return rgba.empty()?std::string():hitmarker::Dds(side,side,rgba);
}

// The generated cfg: colour groups, the APD row, the TAD contact list and the
// banner with its twelve arrows (textures for this HUD scale), plus optional
// 3D world-to-screen target reticle brackets when boxRoot is non-empty. Every
// control is INERT (never takes the mouse) and starts hidden.
inline std::map<std::string,std::string> PresentationFiles(const Settings& raw,const std::string& apdRoot,
    const std::string& warnRoot,const std::string& tadRoot,const std::string& cfg,const std::string& tone,float scale=1,
    const std::string& boxRoot="") {
    std::map<std::string,std::string> files;
    if(apdRoot.empty()||warnRoot.empty()||tadRoot.empty()||cfg.empty()||tone.empty()||ArrowTexture(12,scale).empty())return files;
    const Settings s=Clamped(raw);
    const int shade=s.opacity*255/100;
    std::string text="// VRV Tactical Avionics (local presentation only).\r\nConfigureInterface(){\r\n";
    for(int c=0;c<StatusCount;++c)
        text+="DefineColorGroup(\"VrvAvxS"+std::to_string(c)+"\"){Foreground(0,"+std::to_string(kSTATUS_RGB[c][0])+","+
            std::to_string(kSTATUS_RGB[c][1])+","+std::to_string(kSTATUS_RGB[c][2])+",255);Background(0,0,0,0,0);}\r\n";
    for(int w=Tracking;w<=MissileCleared;++w)
        text+="DefineColorGroup(\"VrvAvxW"+std::to_string(w)+"\"){Foreground(0,"+std::to_string(kWARN_RGB[w-1][0])+","+
            std::to_string(kWARN_RGB[w-1][1])+","+std::to_string(kWARN_RGB[w-1][2])+",255);Background(0,0,0,0,0);}\r\n";
    for(int c=0;c<kTAD_COLOR_COUNT;++c)
        text+="DefineColorGroup(\"VrvAvxT"+std::to_string(c)+"\"){Foreground(0,"+std::to_string(kTAD_RGB[c][0])+","+
            std::to_string(kTAD_RGB[c][1])+","+std::to_string(kTAD_RGB[c][2])+",255);Background(0,0,0,0,0);}\r\n";
    text+="DefineColorGroup(\"VrvAvxBg\"){Foreground(0,8,10,8,"+std::to_string(shade)+");Background(0,8,10,8,"+
        std::to_string(shade)+");Gradient(0,8,10,8,"+std::to_string(shade)+");}\r\n";
    text+="}\r\nConfigureVarSys(){CreateString(\""+std::string(kWARN_VAR)+"\",\"\");";
    for(int row=0;row<kTAD_MAX_ROWS;++row)text+="CreateString(\""+std::string(kTAD_VAR[row])+"\",\"\");";
    text+="}\r\n";
    const auto window=[&](const std::string& name,int w,int h) {
        text+="CreateControl(\""+name+"\",\"STATIC\"){Geometry(\"LEFT\",\"TOP\");Position(0,0);Size("+std::to_string(w)+","+
            std::to_string(h)+");Style(\"TRANSPARENT\",\"INERT\");\r\n";
    };
    window(apdRoot,kAPD_W,kAPD_H);
    for(int i=0;i<SubsystemCount;++i) {
        const int x=i*(kCELL_W+kCELL_GAP);
        if(shade>0)text+="CreateControl(\"Bg"+std::to_string(i)+"\",\"STATIC\"){Position("+std::to_string(x)+",0);Size("+
            std::to_string(kCELL_W)+","+std::to_string(kCELL_H)+");Style(\"INERT\");ColorGroup(\"VrvAvxBg\");}\r\n";
        for(int c=0;c<StatusCount;++c)
            text+="CreateControl(\"S"+std::to_string(i)+"C"+std::to_string(c)+"\",\"STATIC\"){Position("+std::to_string(x)+",0);Size("+
                std::to_string(kCELL_W)+","+std::to_string(kCELL_H)+");Font(\"SMALL\");Text(\""+SubsystemName(i)+
                "\");JustifyText(\"CENTER\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"VrvAvxS"+std::to_string(c)+"\");}\r\n";
    }
    text+="}\r\n";
    window(warnRoot,kWARN_SPAN,kWARN_H);
    const std::string textX=std::to_string(kWARN_TEXT_X),box=std::to_string(kARROW_BOX)+","+std::to_string(kWARN_H);
    if(shade>0) {
        text+="CreateControl(\"ABg\",\"STATIC\"){Position(0,0);Size("+box+");Style(\"INERT\");ColorGroup(\"VrvAvxBg\");}\r\n";
        text+="CreateControl(\"Bg\",\"STATIC\"){Position("+textX+",0);Size("+std::to_string(kWARN_W)+","+std::to_string(kWARN_H)+
            ");Style(\"INERT\");ColorGroup(\"VrvAvxBg\");}\r\n";
    }
    for(int hour=1;hour<=12;++hour) {
        const auto file=ArrowFile(cfg,hour);
        files[file+".dds"]=ArrowTexture(hour,scale);
        text+="CreateControl(\"A"+std::to_string(hour)+"\",\"STATIC\"){Position(0,0);Size("+box+");Style(\"INERT\");ColorGroup(\"WHITE\");Image(\""+
            file+".tga\");}\r\n";
    }
    for(int w=Tracking;w<=MissileCleared;++w)
        text+="CreateControl(\"W"+std::to_string(w)+"\",\"STATIC\"){Position("+textX+",1);Size("+std::to_string(kWARN_W)+","+
            std::to_string(kWARN_H-2)+");Font(\"MEDIUM\");Text(\"%s\");UseVar(\""+std::string(kWARN_VAR)+
            "\");JustifyText(\"CENTER\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"VrvAvxW"+std::to_string(w)+"\");}\r\n";
    text+="}\r\n";
    const int tadW=TadWidth(s);
    window(tadRoot,tadW,kTAD_H);
    for(int row=0;row<kTAD_MAX_ROWS;++row) {
        const int ry=row*kTAD_ROW_H;
        if(shade>0)for(int width=kTAD_MIN_W;width<=tadW;width+=kTAD_WIDTH_STEP)
            text+="CreateControl(\"RBg"+std::to_string(row)+"W"+std::to_string(width)+"\",\"STATIC\"){Position(0,"+std::to_string(ry)+
                ");Size("+std::to_string(width)+","+std::to_string(kTAD_ROW_H)+");Style(\"INERT\");ColorGroup(\"VrvAvxBg\");}\r\n";
        for(int c=0;c<kTAD_COLOR_COUNT;++c)
            text+="CreateControl(\"R"+std::to_string(row)+"C"+std::to_string(c)+"\",\"STATIC\"){Position("+std::to_string(kTAD_INSET)+","+std::to_string(ry)+
                ");Size("+std::to_string(tadW-2*kTAD_INSET)+","+std::to_string(kTAD_ROW_H-1)+");Font(\"TINY\");Text(\"%s\");UseVar(\""+
                std::string(kTAD_VAR[row])+"\");JustifyText(\"LEFT\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"VrvAvxT"+std::to_string(c)+"\");}\r\n";
    }
    text+="}\r\n";
    if(!boxRoot.empty()) {
        window(boxRoot,kBOX_SIZE,kBOX_SIZE);
        const std::string bsize=std::to_string(kBOX_SIZE)+","+std::to_string(kBOX_SIZE);
        for(int kind=0;kind<BracketKindCount;++kind) {
            const auto file=BracketFile(cfg,kind);
            files[file+".dds"]=BracketTexture(kind,scale);
            text+="CreateControl(\"B"+std::to_string(kind)+"\",\"STATIC\"){Position(0,0);Size("+bsize+
                ");Style(\"INERT\");ColorGroup(\"WHITE\");Image(\""+file+".tga\");}\r\n";
        }
        text+="}\r\n";
    }
    for(int i=0;i<SubsystemCount;++i)for(int c=0;c<StatusCount;++c)
        text+="Cmd(\"iface.deactivate |"+CellName(apdRoot,i,c)+"\");\r\n";
    for(int w=Tracking;w<=MissileCleared;++w)text+="Cmd(\"iface.deactivate |"+WarnName(warnRoot,w)+"\");\r\n";
    for(int hour=1;hour<=12;++hour)text+="Cmd(\"iface.deactivate |"+ArrowName(warnRoot,hour)+"\");\r\n";
    if(shade>0)text+="Cmd(\"iface.deactivate |"+ArrowBoxName(warnRoot)+"\");\r\n";
    for(int row=0;row<kTAD_MAX_ROWS;++row) {
        if(shade>0)for(int width=kTAD_MIN_W;width<=tadW;width+=kTAD_WIDTH_STEP)
            text+="Cmd(\"iface.deactivate |"+TadBgName(tadRoot,row,width)+"\");\r\n";
        for(int c=0;c<kTAD_COLOR_COUNT;++c)text+="Cmd(\"iface.deactivate |"+TadRowColorName(tadRoot,row,c)+"\");\r\n";
    }
    if(!boxRoot.empty()) {
        for(int kind=0;kind<BracketKindCount;++kind)text+="Cmd(\"iface.deactivate |"+BracketName(boxRoot,kind)+"\");\r\n";
        text+="Cmd(\"iface.deactivate |"+boxRoot+"\");\r\n";
    }
    text+="Cmd(\"iface.deactivate |"+apdRoot+"\");\r\nCmd(\"iface.deactivate |"+warnRoot+"\");\r\n";
    text+="Cmd(\"iface.deactivate |"+tadRoot+"\");\r\n";
    files[cfg]=std::move(text);
    files[tone]=TrackTone();
    files[MissileToneName(tone)]=MissileTone();
    return files;
}

} }
