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
struct Settings {
    int on=0,apd=1,rwr=1,iff=1,banner=BannerArrow,audio=1,volume=70,hold=30,apdX=0,apdY=0,warnY=0,opacity=55;
    int mws=1,cms=0,cmsCharges=3,testFail=0;
};
struct Setting {const char* key;int Settings::* member;int low,high,initial;};
// M1 shows nine of the handoff's settings on the Combat HUD page; M3 adds the
// missile warning, the countermeasure, its charges and the local failure test
// on that page's rows 13-14 (the editor buttons move below them; Damage has no
// room). RLD/TSM mode and a threat-ring overlay await engine support (no
// world-to-screen projection in 2.0.185).
inline constexpr Setting Fields[]={
    {"avionics.on",&Settings::on,0,1,0},{"avionics.apd",&Settings::apd,0,1,1},
    {"avionics.rwr",&Settings::rwr,0,1,1},{"avionics.banner",&Settings::banner,BannerOff,BannerArrow,BannerArrow},
    {"avionics.audio",&Settings::audio,0,1,1},{"avionics.volume",&Settings::volume,0,100,70},
    {"avionics.apdx",&Settings::apdX,-800,800,0},{"avionics.apdy",&Settings::apdY,-800,800,0},
    {"avionics.warny",&Settings::warnY,-800,800,0},
    {"avionics.mws",&Settings::mws,0,1,1},{"avionics.cms",&Settings::cms,0,1,0},
    {"avionics.cmscharges",&Settings::cmsCharges,0,6,3},{"avionics.testfail",&Settings::testFail,0,5,0}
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
// What the presentation's files depend on: a change here rebuilds them.
inline bool SameLook(const Settings& a,const Settings& b) {return a.opacity==b.opacity;}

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
// The TAD contact list: the nearest visible contacts as text rows, in the
// same order the cycle key walks them. Text only: no screen position is
// claimed, so the picture cannot invent a target's place on the screen. The
// selected row starts with ">"; a LAST KNOWN selection keeps a row so its
// stale range stays visible and marked.
constexpr int kTAD_ROWS=4;
constexpr const char* kTAD_VAR[kTAD_ROWS]={"vrv.avx.tad0","vrv.avx.tad1","vrv.avx.tad2","vrv.avx.tad3"};
inline std::string TadRowName(const std::string& tadRoot,int row) {return tadRoot+".R"+std::to_string(row);}
inline std::string TargetRowText(const ContactEntry& e,bool iff,int clock) {
    const Identity shown=iff?e.identity:Unknown;
    std::string text=e.state==LastKnown?"LAST KNOWN  ":"";
    text+=shown==Hostile?"HOSTILE":shown==Friendly?"FRIENDLY":"UNKNOWN";
    const std::string metres=Metres(std::sqrt(Dot(e.offset,e.offset)));
    if(!metres.empty())text+="  "+metres;
    if(clock>=1&&clock<=12)text+="  "+std::to_string(clock)+" O'CLOCK";
    return text;
}
inline std::vector<std::string> TargetRowsForMode(const Contacts& contacts,const Panel& panel,int selected,
    Vec cameraRight,Vec cameraUp,Vec cameraFront,int mode,int maxRows=kTAD_ROWS) {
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
    std::vector<std::string> rows;
    const int limit=(std::max)(0,maxRows);
    for(const auto* e:live) {
        if(static_cast<int>(rows.size())>=limit)break;
        rows.push_back(std::string(e->handle==selected?"> ":"  ")+
            TargetRowText(*e,iff,Clock(e->offset,cameraRight,cameraUp,cameraFront)));
    }
    if(static_cast<int>(rows.size())<limit)
        if(const auto* e=contacts.Find(selected))
            if(e->state==LastKnown)rows.push_back("> "+TargetRowText(*e,iff,Clock(e->offset,cameraRight,cameraUp,cameraFront)));
    return rows;
}
inline std::vector<std::string> TargetRows(const Contacts& contacts,const Panel& panel,int selected,
    Vec cameraRight,Vec cameraUp,Vec cameraFront,int maxRows=kTAD_ROWS) {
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
// The TAD list sits directly above the APD row, same right edge, and grows up.
constexpr int kTAD_W=300,kTAD_ROW_H=12,kTAD_GAP=2,kTAD_H=kTAD_ROWS*kTAD_ROW_H;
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
inline Rect TadPlacement(const Settings& raw,float scale,int left,int top,int right,int bottom) {
    const Rect apd=ApdPlacement(raw,scale,left,top,right,bottom);
    if(!apd.w)return {};
    const int w=Pixels(kTAD_W,scale),h=Pixels(kTAD_H,scale);
    if(w>right-left||h>bottom-top)return {};
    const int y=apd.y-h-Pixels(kTAD_GAP,scale);
    const int x=apd.x+(apd.w-w); // same right edge as the APD row
    return {std::clamp(x,left,right-w),std::clamp(y,top,bottom-h),w,h};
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
// 3D world-to-screen target reticle brackets (T-1018): 0 = TAD cyan, 1 = Threat red-amber, 2 = Friendly green.
enum BracketKind {BracketTad,BracketThreat,BracketFriendly,BracketKindCount};
constexpr int kBOX_SIZE=28;
constexpr int kBRACKET_RGB[BracketKindCount][3]={{120,210,255},{255,80,50},{70,225,120}};
inline std::string BracketName(const std::string& boxRoot,int kind) {return boxRoot+".B"+std::to_string(kind);}
inline std::string BracketFile(const std::string& cfg,int kind) {
    const size_t dot=cfg.rfind('.');
    return (dot==std::string::npos?cfg:cfg.substr(0,dot))+"_b"+std::to_string(kind);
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
    text+="DefineColorGroup(\"VrvAvxBg\"){Foreground(0,8,10,8,"+std::to_string(shade)+");Background(0,8,10,8,"+
        std::to_string(shade)+");Gradient(0,8,10,8,"+std::to_string(shade)+");}\r\n";
    text+="}\r\nConfigureVarSys(){CreateString(\""+std::string(kWARN_VAR)+"\",\"\");";
    for(int row=0;row<kTAD_ROWS;++row)text+="CreateString(\""+std::string(kTAD_VAR[row])+"\",\"\");";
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
    window(tadRoot,kTAD_W,kTAD_H);
    if(shade>0)text+="CreateControl(\"Bg\",\"STATIC\"){Position(0,0);Size("+std::to_string(kTAD_W)+","+
        std::to_string(kTAD_H)+");Style(\"INERT\");ColorGroup(\"VrvAvxBg\");}\r\n";
    for(int row=0;row<kTAD_ROWS;++row)
        text+="CreateControl(\"R"+std::to_string(row)+"\",\"STATIC\"){Position(2,"+std::to_string(row*kTAD_ROW_H)+
            ");Size("+std::to_string(kTAD_W-4)+","+std::to_string(kTAD_ROW_H-1)+");Font(\"SMALL\");Text(\"%s\");UseVar(\""+
            std::string(kTAD_VAR[row])+"\");JustifyText(\"LEFT\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"VrvAvxW3\");}\r\n";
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
    for(int row=0;row<kTAD_ROWS;++row)text+="Cmd(\"iface.deactivate |"+TadRowName(tadRoot,row)+"\");\r\n";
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
