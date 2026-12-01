// VRV Tactical Avionics M3 (T-834): the M2 APD/track/ATR/IFF/TAD core plus
// the MWS missile state machine, the CMS policy and the local failure test.
// Pure core only; the host is exercised live.
#include "GamePrefs.h"
#include "Avionics.h"
#include "ExperimentalPrefs.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace vrv::avionics;
static int checks=0;
static void Check(bool ok,int line,const char* expression) {++checks;if(!ok){std::fprintf(stderr,"FAIL line %d: %s\n",line,expression);std::exit(1);}}
#define CHECK(x) Check(bool(x),__LINE__,#x)
static unsigned U32(const std::string& t,size_t at){unsigned v=0;std::memcpy(&v,t.data()+at,4);return v;}
static unsigned U16(const std::string& t,size_t at){unsigned short v=0;std::memcpy(&v,t.data()+at,2);return v;}
static bool Has(const std::string& text,const std::string& part){return text.find(part)!=std::string::npos;}
static Settings On(){Settings s;s.on=1;return s;}
static Settings ClockStyle(){Settings s=On();s.banner=BannerClock;return s;}
static Facts Flying(){Facts f;f.hud=true;f.camera=true;return f;}
static std::vector<Contact> One(int handle,float x,float z){return {Contact{handle,Vec{x,0,z},Hostile}};}

int main() {
    // Settings: off by default; every key is one settings line with the same
    // range and default, live on the dedicated Tactical Radar page (Page 16,
    // "Tac"), never a game variable.
    CHECK(Settings().on==0);
    const std::map<std::string,int> leftRows={{"avionics.on",0},{"avionics.apd",1},{"avionics.iff",2},
        {"avionics.rwr",3},{"avionics.mws",4},{"avionics.cms",5},{"avionics.banner",6},
        {"avionics.audio",7},{"avionics.tadstyle",8},{"avionics.rlmode",9},{"avionics.boxon",10},
        {"avionics.boxstyle",11},{"avionics.boxfilter",12},{"avionics.boxhp",13},{"avionics.leadpip",14},
        {"avionics.boxshield",15},{"avionics.tadarrow",16},{"avionics.tadx",17}};
    const std::map<std::string,int> rightRows={{"avionics.offscreen",0},{"avionics.tadidle",1},
        {"avionics.tadrows",2},{"avionics.boxmax",3},{"avionics.boxscale",4},{"avionics.boxthick",5},
        {"avionics.boxalpha",6},{"avionics.opacity",7},{"avionics.volume",8},{"avionics.hold",9},
        {"avionics.cmscharges",10},{"avionics.apdx",11},{"avionics.apdy",12},{"avionics.warny",13},
        {"avionics.testfail",14},{"avionics.aimlength",15},{"avionics.warnx",16},{"avionics.tady",17}};
    for(const auto& f:Fields) {
        const int line=vrv::gameprefs::LineOf(f.key);
        CHECK(line>=0);
        const auto& l=vrv::gameprefs::kLINES[line];
        CHECK(l.target==vrv::gameprefs::kLIVE&&vrv::gameprefs::IsVrvLive(l)&&vrv::gameprefs::IsAvionics(l));
        const bool left=l.column==0;
        const auto& rows=left?leftRows:rightRows;
        const auto at=rows.find(f.key);
        CHECK(at!=rows.end()&&l.page==16&&l.row==at->second&&
            l.low==f.low&&l.high==f.high&&l.game==f.initial);
        CHECK(Settings().*(f.member)==f.initial);
    }
    CHECK(leftRows.size()+rightRows.size()==sizeof(Fields)/sizeof(Fields[0]));
    {
        // T-864: the banner is a choice Off / Clock / Arrow; an old profile's 1 stays Clock, new ones get the arrow.
        const auto& l=vrv::gameprefs::kLINES[vrv::gameprefs::LineOf("avionics.banner")];
        const auto& set=vrv::gameprefs::kSETS[l.set];
        CHECK(l.kind==vrv::gameprefs::kCHOICE&&set.count==3&&std::string(set.labels[1])=="Clock"&&std::string(set.labels[2])=="Arrow");
        CHECK(set.values[0]==BannerOff&&set.values[1]==BannerClock&&set.values[2]==BannerArrow&&Settings().banner==BannerArrow);
        CHECK(SettingsFromValues({{"avionics.banner",1.f}}).banner==BannerClock&&SettingsFromValues({{"avionics.banner",9.f}}).banner==BannerArrow);
    }
    {
        const auto s=SettingsFromValues({{"avionics.on",1.f},{"avionics.volume",500.f},{"avionics.warny",-3000.f},{"avionics.apdx",std::numeric_limits<float>::quiet_NaN()}});
        CHECK(s.on==1&&s.volume==100&&s.warnY==-800&&s.hold==30&&s.apdX==0);
        CHECK(!SameSettings(s,Settings())&&SameSettings(Settings(),Settings()));
        CHECK(SettingsFromValues({{"avionics.cmscharges",9.f}}).cmsCharges==6&&
            SettingsFromValues({{"avionics.testfail",-3.f}}).testFail==0&&
            SettingsFromValues({{"avionics.mws",0.f}}).mws==0);
        Settings a,b;b.volume=10;CHECK(SameLook(a,b));b.opacity=0;CHECK(!SameLook(a,b));
    }

    // APD: every state from a real condition; no fake fault lights.
    {
        const auto p=Evaluate(On(),Flying());
        CHECK(p.status[TVL]==Nominal&&p.status[IFF]==Nominal&&p.status[RWR]==Nominal);
        // Adversarial 11/12: no lock source and no countermeasure activation
        // are not shown as working. TAD is honest too: with nothing visible
        // it has nothing to designate.
        CHECK(p.status[TAD]==Unavailable&&p.status[CMS]==Disabled);
        for(int i=0;i<SubsystemCount;++i){CHECK(p.reason[i]&&*p.reason[i]);CHECK(p.status[i]!=Failed);}
        // CMS: on in a network game is UNAVAILABLE (no synchronized target
        // write); on in single player with no charge is DEGRADED; otherwise
        // NOMINAL as the documented experimental pulse.
        Settings cmsOn=On();cmsOn.cms=1;
        Facts single=Flying();single.cmsAvailable=true;single.cmsCharges=3;
        const auto cmsPanel=Evaluate(cmsOn,single);
        CHECK(cmsPanel.status[CMS]==Nominal&&Has(cmsPanel.reason[CMS],"ECM pulse")&&
            Has(cmsPanel.reason[CMS],"not flares"));
        Facts network=single;network.cmsAvailable=false;
        CHECK(Evaluate(cmsOn,network).status[CMS]==Unavailable&&Has(Evaluate(cmsOn,network).reason[CMS],"network game"));
        Facts empty=single;empty.cmsCharges=0;
        CHECK(Evaluate(cmsOn,empty).status[CMS]==Degraded);
        Facts cmsFailed=single;cmsFailed.injected=CMS;
        CHECK(Evaluate(cmsOn,cmsFailed).status[CMS]==Failed);
        Facts restarted=single;restarted.restarted[CMS]=true;
        const auto restartedPanel=Evaluate(cmsOn,restarted);
        CHECK(restartedPanel.status[CMS]==Nominal&&Has(restartedPanel.reason[CMS],"restarted"));
        // MWS is a real state: a confirmed missile targeting the player is
        // NOMINAL, and the reason says whether the range is closing.
        Facts inbound=Flying();inbound.missiles=2;inbound.missilesClosing=1;
        const auto inboundPanel=Evaluate(On(),inbound);
        CHECK(inboundPanel.status[RWR]==Nominal&&Has(inboundPanel.reason[RWR],"MWS")&&
            Has(inboundPanel.reason[RWR],"closing"));
        Facts notClosing=Flying();notClosing.missiles=1;
        CHECK(Has(Evaluate(On(),notClosing).reason[RWR],"not closing"));
        Settings off=On();off.iff=0;off.rwr=0;
        const auto q=Evaluate(off,Flying());
        CHECK(q.status[IFF]==Disabled&&q.status[RWR]==Disabled);           // switched off is DISABLED, not FAILED
        Facts blind=Flying();blind.camera=false;
        CHECK(Evaluate(On(),blind).status[RWR]==Degraded);
        Facts menu;CHECK(Evaluate(On(),menu).status[TVL]==Unavailable);
        // TAD: healthy when it can select, degraded while a lost selection is owed, and never tied to IFF.
        Facts visible=Flying();visible.contacts=2;
        CHECK(Evaluate(On(),visible).status[TAD]==Nominal);
        Facts designated=visible;designated.designation=7;
        const auto d=Evaluate(On(),designated);
        CHECK(d.status[TAD]==Nominal&&std::string(d.reason[TAD]).find("local designation")!=std::string::npos);
        CHECK(std::string(d.reason[TAD]).find("emission")!=std::string::npos);
        Facts lost=visible;lost.designationLost=true;lost.contacts=0;
        CHECK(Evaluate(On(),lost).status[TAD]==Degraded);
        CHECK(Evaluate(off,designated).status[TAD]==Nominal);              // IFF off hides identity, not the selection
        CHECK(Evaluate(On(),menu).status[TAD]==Unavailable);
        CHECK(std::string(SubsystemName(TVL))=="TVL"&&std::string(SubsystemName(CMS))=="CMS"&&!*SubsystemName(SubsystemCount));
        CHECK(std::string(StatusName(Degraded))=="DEGRADED"&&!*StatusName(StatusCount));
    }

    // Clock bearing in the viewing camera, roll respected.
    {
        const Vec r{1,0,0},u{0,1,0},f{0,0,1};
        CHECK(Clock({0,0,10},r,u,f)==12);CHECK(Clock({10,0,0},r,u,f)==3);
        CHECK(Clock({0,0,-10},r,u,f)==6);CHECK(Clock({-10,0,0},r,u,f)==9);
        CHECK(Clock({17.32f,0,10},r,u,f)==2);CHECK(Clock({-10,0,17.32f},r,u,f)==11);CHECK(Clock({10,0,17.32f},r,u,f)==1);
        CHECK(Clock({0,50,0.001f},r,u,f)==0);                               // straight above: no clock
        CHECK(Clock({10,0,0},{-1,0,0},{0,-1,0},f)==9);                      // rolled upside down
        CHECK(Clock({0,0,10},{0,0,-1},u,{1,0,0})==9);                       // looking along +x
        CHECK(Clock({10,0,0},{1,0,0},{1,0,0},f)==0);                        // not orthonormal
        CHECK(Clock({std::numeric_limits<float>::infinity(),0,1},r,u,f)==0);
    }

    // Tracks: confirmed by samples, held, expired, never extrapolated.
    {
        Tracker t;
        // Adversarial 1/2/3: nothing targets the player -> nothing (the host passes only engine targets = player).
        CHECK(t.Observe(10,{},3)&&t.Tracks().empty()&&t.Fresh()==0&&!t.Priority());
        CHECK(t.Observe(10.5,One(7,0,100),3)&&t.Tracks().size()==1&&t.Fresh()==1);
        CHECK(t.Observe(11,One(7,0,90),3)&&t.Fresh()==0&&t.Tracks()[0].offset.z==90&&t.Tracks()[0].first==10.5);
        CHECK(t.Observe(11.5,{},3)&&t.Tracks().size()==1);                 // one missed sample: held
        CHECK(t.Observe(13.9,{},3)&&t.Tracks().size()==1&&t.ClearedAt()<0);
        CHECK(t.Observe(14.1,{},3)&&t.Tracks().empty()&&t.ClearedAt()==14.1);// hold over: expired, cleared
        CHECK(t.Observe(14.5,One(7,0,80),3)&&t.Fresh()==1&&t.ClearedAt()<0);// a new track after expiry is fresh again
        // Adversarial 5/6/7: the contact died or its handle was recycled -> the host forgets it at once.
        t.Forget(7);CHECK(t.Tracks().empty()&&t.ClearedAt()==14.5);
        // Adversarial 18: the clock went back (load): reset, nothing carried over.
        CHECK(t.Observe(20,One(8,5,5),3));CHECK(!t.Observe(19,One(8,5,5),3)&&t.Tracks().empty());
        CHECK(t.Observe(19.5,One(8,5,5),3)&&t.Fresh()==1);
        CHECK(!t.Observe(std::numeric_limits<double>::quiet_NaN(),One(8,5,5),3)&&t.Tracks().empty());
        Tracker bad;CHECK(bad.Observe(1,{Contact{0,Vec{1,1,1},Hostile},Contact{3,Vec{std::numeric_limits<float>::quiet_NaN(),0,0},Hostile}},3)&&bad.Tracks().empty());
        // Priority: nearest; equal range -> earliest confirmed, then lower handle.
        Tracker p;p.Observe(1,{Contact{5,Vec{0,0,300},Hostile},Contact{6,Vec{0,0,100},Hostile}},3);
        CHECK(p.Priority()->handle==6);
        CHECK(p.Move(5,Vec{0,0,50})&&p.Priority()->handle==5&&!p.Move(99,Vec{})&&!p.Move(5,Vec{0,std::numeric_limits<float>::infinity(),0}));
        Tracker tie;tie.Observe(1,One(9,0,100),3);tie.Observe(2,{Contact{9,Vec{0,0,100},Hostile},Contact{4,Vec{100,0,0},Hostile}},3);
        CHECK(tie.Priority()->handle==9);
        Tracker same;same.Observe(1,{Contact{9,Vec{0,0,100},Hostile},Contact{4,Vec{100,0,0},Hostile}},3);
        CHECK(same.Priority()->handle==4);
    }

    // MWS: the missile state machine. Only a hostile guided projectile whose
    // engine target is the player is a targeter; a track that stops targeting
    // or disappears is cleared after the hold, never tracked forever.
    {
        const auto missile=[](int handle,float z,float vz,bool targeting){
            return MissileContact{handle,Vec{0,0,z},Vec{0,0,vz},2,"missile",targeting};};
        Missiles m;
        CHECK(m.Observe(10,{})&&m.Tracks().empty()&&m.Targeters()==0&&!m.Priority());
        CHECK(m.Observe(10.5,{missile(9,500,-30,false),missile(7,400,-20,true)})&&
            m.Tracks().size()==2&&m.Targeters()==1&&m.Closing()==1&&m.Priority()->handle==7);
        // Adversarial: a missile fired at another unit, passing nearby, is
        // never a targeter: the engine target, not proximity, decides.
        CHECK(!m.Tracks()[0].targeting&&m.Tracks()[0].approaching==false);
        CHECK(m.Observe(11,{missile(9,20,-40,false)})&&m.Targeters()==1&&m.Priority()->handle==7);
        // Adversarial: the missile loses its target -> no targeter, and the
        // banner's clear starts from that sample.
        CHECK(m.Observe(11.5,{missile(7,380,0,false)})&&m.Targeters()==0&&m.ClearedAt()==11.5);
        CHECK(m.Observe(12.2,{})&&m.Tracks().size()==1);                    // still inside the hold
        CHECK(m.Observe(12.3,{})&&m.Tracks().empty());                       // hold over: forgotten
        // Adversarial: a recycled handle (different kind/team, or a jump) is
        // a new actor, not the old confirmed track.
        Missiles recycled;recycled.Observe(20,{missile(5,100,-10,true)});
        CHECK(recycled.Observe(21,{MissileContact{5,Vec{0,0,900},Vec{0,0,0},3,"radarmissile",false}})&&
            recycled.Tracks().size()==1&&recycled.Tracks()[0].kind=="radarmissile"&&
            recycled.Tracks()[0].team==3&&!recycled.Tracks()[0].targeting);
        // Adversarial: the clock went back (load): everything resets.
        CHECK(!recycled.Observe(19,{missile(5,100,-10,true)})&&recycled.Tracks().empty());
        // Priority: closing first, then the linear time-to-go, then range.
        Missiles p;
        p.Observe(1,{missile(3,600,0,true),missile(4,300,-30,true)});
        CHECK(p.Priority()->handle==4);                                      // closing beats not closing
        p.Observe(2,{missile(3,50,0,true),missile(4,400,0,true)});
        CHECK(p.Priority()->handle==3);                                      // neither closing: nearest
        p.Observe(3,{missile(3,800,-10,true),missile(4,40,-1,true)});
        CHECK(p.Priority()->handle==4);                                      // smaller time-to-go
        // Between samples the host moves a live missile; bad input is ignored.
        CHECK(p.Move(4,Vec{0,0,20},Vec{0,0,-5})&&p.Priority()->handle==4&&!p.Move(99,Vec{},Vec{}));
        CHECK(!p.Move(4,Vec{std::numeric_limits<float>::quiet_NaN(),0,0},Vec{}));
        // A destroyed missile ends the warning at once (the host's IsAround).
        p.Forget(4);p.Forget(3);CHECK(p.Targeters()==0&&p.ClearedAt()>=3);
        CHECK(!p.Observe(std::numeric_limits<double>::quiet_NaN(),{missile(3,10,0,true)})&&p.Tracks().empty());
    }

    // CMS policy: explicit, limited, cooled down, single-player only. A press
    // with no confirmed threat still spends and reports failure; no automation.
    {
        Settings cms=On();cms.cms=1;
        const auto o=TryCountermeasure(cms,10,3,-1,false,1);
        CHECK(o.allowed&&o.spend&&o.charges==2&&std::string(o.reason)=="confirmed missile threat");
        CHECK(!TryCountermeasure(cms,10,0,-1,false,1).allowed);             // no charges
        CHECK(!TryCountermeasure(cms,10,3,-1,true,1).allowed);              // network: no local target writes
        CHECK(!TryCountermeasure(On(),10,3,-1,false,1).allowed);            // CMS off
        CHECK(!TryCountermeasure(cms,10,3,5,false,1).allowed);              // inside the cooldown
        CHECK(TryCountermeasure(cms,13,3,5,false,0).allowed);               // cooled down, even with no threat
        CHECK(TryCountermeasure(cms,10,99,-1,false,1).charges==2);          // clamps to the pref
        CHECK(!TryCountermeasure(cms,std::numeric_limits<double>::quiet_NaN(),3,-1,false,1).allowed);
        Settings off=On();
        CHECK(!TryCountermeasure(off,10,3,-1,false,1).allowed);             // avionics off
    }

    // ATR: the sampled contact picture; OBSERVED -> TRACKED -> LAST KNOWN -> LOST.
    {
        int next=0;
        Contacts c;
        CHECK(c.Observe(10,{})&&c.Visible()==0&&!c.Next(0,next)&&!c.Previous(0,next));
        const Contact a{7,Vec{0,0,100},Hostile};
        CHECK(c.Observe(10.5,{a})&&c.Visible()==1&&c.StateOf(7)==Observed&&c.Find(7)&&c.Find(7)->sightings==1);
        CHECK(c.Observe(11,{a})&&c.StateOf(7)==Observed);
        CHECK(c.Observe(11.5,{a})&&c.StateOf(7)==Tracked);
        // One missed sample: LAST KNOWN with the stale position, not a track.
        CHECK(c.Observe(12,{})&&c.StateOf(7)==LastKnown&&c.Find(7)->offset.z==100&&c.Visible()==0&&!c.Next(0,next));
        CHECK(!c.Move(7,Vec{0,0,5})&&c.Find(7)->offset.z==100);           // no extrapolation
        // A live contact moves between samples; identity follows the relation.
        Contacts m;m.Observe(1,{a});
        CHECK(m.Move(7,Vec{0,0,90})&&m.Find(7)->offset.z==90);
        CHECK(m.Observe(2,{Contact{7,Vec{0,0,80},Friendly}})&&m.Find(7)->identity==Friendly);
        // A recycled handle is a new actor, even on the same team slot.
        CHECK(m.Find(7)->sightings==2&&m.Observe(3,{Contact{7,Vec{0,0,70},Hostile,2}})&&
            m.Find(7)->sightings==1&&m.StateOf(7)==Observed&&m.Find(7)->team==2);
        // Expiry is four seconds after the last sighting, then the row is gone.
        CHECK(c.Observe(15.4,{})&&c.StateOf(7)==LastKnown);
        CHECK(c.Observe(15.6,{})&&c.StateOf(7)==Lost&&!c.Find(7));
        // A designating handle that dies is forgotten at once; a reload resets.
        Contacts f;f.Observe(1,{a});f.Forget(7);CHECK(f.StateOf(7)==Lost&&f.Visible()==0);
        Contacts r;r.Observe(5,{a});CHECK(!r.Observe(4,{a})&&r.Visible()==0&&r.StateOf(7)==Lost);
        Contacts bad;CHECK(bad.Observe(1,{Contact{0,Vec{1,1,1},Hostile},
            Contact{3,Vec{std::numeric_limits<float>::quiet_NaN(),0,0},Hostile}})&&bad.Visible()==0);
        CHECK(!bad.Observe(std::numeric_limits<double>::quiet_NaN(),{a}));
        // Cycling: near first, equal ranges by handle, wrapping both ways; a
        // selection that vanished starts at the near (next) or far (previous) end.
        Contacts t;
        const std::vector<Contact> three={Contact{9,Vec{0,0,100},Hostile},
            Contact{4,Vec{100,0,0},Unknown},Contact{5,Vec{0,0,1000},Friendly}};
        CHECK(t.Observe(1,three));
        CHECK(t.Next(0,next)&&next==4);CHECK(t.Next(4,next)&&next==9);
        CHECK(t.Next(9,next)&&next==5);CHECK(t.Next(5,next)&&next==4);
        CHECK(t.Previous(4,next)&&next==5);CHECK(t.Previous(5,next)&&next==9);
        CHECK(t.Previous(9,next)&&next==4);
        CHECK(t.Next(77,next)&&next==4);CHECK(t.Previous(77,next)&&next==5);
        CHECK(t.Find(5)->identity==Friendly&&t.Find(4)->identity==Unknown);
    }

    // TAD list: text rows in cycle order, the selection marked, identity masked.
    {
        const Vec r{1,0,0},u{0,1,0},f{0,0,1};
        Contacts c;
        CHECK(TargetRows(c,Evaluate(On(),Flying()),0,r,u,f).empty());
        const std::vector<Contact> three={Contact{9,Vec{0,0,100},Hostile,1},Contact{4,Vec{100,0,0},Unknown,1},
            Contact{5,Vec{1000,0,0},Friendly,1}};
        CHECK(c.Observe(1,three));
        const auto rows=TargetRows(c,Evaluate(On(),Flying()),9,r,u,f);
        CHECK(rows.size()==3);
        CHECK(rows[0]=="  UNKNOWN  100 M  3 O'CLOCK"&&rows[1]=="> HOSTILE  100 M  12 O'CLOCK"&&
            rows[2]=="  FRIENDLY  1000 M  3 O'CLOCK");
        CHECK(TargetRows(c,Evaluate(On(),Flying()),9,r,u,f,1).size()==1);
        // IFF off: every row says UNKNOWN, even the one that is an enemy.
        Settings noIff=On();noIff.iff=0;
        const auto masked=TargetRows(c,Evaluate(noIff,Flying()),9,r,u,f);
        bool leaked=false;for(const auto& row:masked)if(row.find("HOSTILE")!=std::string::npos||row.find("FRIENDLY")!=std::string::npos)leaked=true;
        CHECK(!leaked&&masked[1].find("UNKNOWN")!=std::string::npos);
        // LAST KNOWN: the designated contact keeps one marked row when the
        // live picture is gone, with its stale range.
        CHECK(c.Observe(2,{}));
        const auto stale=TargetRows(c,Evaluate(On(),Flying()),9,r,u,f);
        CHECK(stale.size()==1&&stale[0]=="> LAST KNOWN  HOSTILE  100 M  12 O'CLOCK");
        CHECK(TargetRows(c,Evaluate(On(),Flying()),0,r,u,f).empty()); // no live rows, no selection: nothing
    }

    // Banner: TRACKING (amber) with affiliation, clock and range; THREAT CLEARED briefly.
    {
        Tracker t;t.Observe(1,{Contact{3,Vec{0,0,347},Hostile},Contact{4,Vec{0,0,900},Hostile}},3);
        const auto p=Evaluate(On(),Flying());
        auto b=Compose(t,ClockStyle(),p,1,2);
        CHECK(b.warning==Tracking&&b.text=="TRACKING  HOSTILE  2 O'CLOCK  350 M  +1"&&b.arrow==0);
        CHECK(Compose(t,ClockStyle(),p,1,0).text=="TRACKING  HOSTILE  350 M  +1"); // no bearing: none invented
        // Arrow style: the same line without the clock text, the hour for the arrow; no bearing, no arrow.
        b=Compose(t,On(),p,1,2);CHECK(b.warning==Tracking&&b.text=="TRACKING  HOSTILE  350 M  +1"&&b.arrow==2);
        CHECK(Compose(t,On(),p,1,0).arrow==0&&Compose(t,On(),p,1,13).arrow==0&&Compose(t,On(),p,1,12).arrow==12);
        Settings noIff=On();noIff.iff=0;
        CHECK(Has(Compose(t,noIff,Evaluate(noIff,Flying()),1,2).text,"UNKNOWN"));// adversarial 9: IFF off hides affiliation
        Settings noBanner=On();noBanner.banner=0;CHECK(Compose(t,noBanner,p,1,2).warning==NoWarning);
        Settings noRwr=On();noRwr.rwr=0;CHECK(Compose(t,noRwr,Evaluate(noRwr,Flying()),1,2).warning==NoWarning);
        CHECK(Compose(t,Settings(),p,1,2).warning==NoWarning);             // adversarial 17: avionics off mid-threat
        Tracker far;far.Observe(1,One(3,0,1234),3);CHECK(Compose(far,ClockStyle(),p,1,12).text=="TRACKING  HOSTILE  12 O'CLOCK  1200 M");
        t.Forget(3);t.Forget(4);
        CHECK(Compose(t,On(),p,1.5,0).warning==Cleared&&Compose(t,On(),p,1.5,0).text=="THREAT CLEARED");
        CHECK(Compose(t,On(),p,1.5,3).arrow==0);                            // cleared: no arrow
        CHECK(Compose(t,On(),p,1+kCLEARED_SHOW+.01,0).warning==NoWarning);
        CHECK(Metres(-1).empty()&&Metres(4).find("0 M")==0);
    }

    // MWS banner: a confirmed missile outranks every craft track; CLOSING
    // appears only when the range is actually falling; the clear shows once.
    {
        Settings mws=On();
        Facts f=Flying();f.missiles=1;f.missilesClosing=1;
        const auto panel=Evaluate(mws,f);
        Missiles m;m.Observe(1,{MissileContact{9,Vec{0,0,720},Vec{0,0,-40},2,"radarmissile",true}});
        auto b=Compose(Tracker(),ClockStyle(),panel,1,0,Selection(),0,&m,3);
        CHECK(b.warning==MissileInbound&&b.text=="MISSILE INBOUND  3 O'CLOCK  720 M  CLOSING"&&b.arrow==0);
        b=Compose(Tracker(),mws,panel,1,0,Selection(),0,&m,3);
        CHECK(b.warning==MissileInbound&&b.text=="MISSILE INBOUND  720 M  CLOSING"&&b.arrow==3);
        CHECK(Compose(Tracker(),On(),panel,1,0,Selection(),0,&m,13).text=="MISSILE INBOUND  720 M  CLOSING");
        // A missile that targets but opens the range is TARGETED, not INBOUND.
        Facts away=Flying();away.missiles=1;
        Missiles n;n.Observe(1,{MissileContact{9,Vec{0,0,720},Vec{0,0,40},2,"radarmissile",true}});
        b=Compose(Tracker(),mws,Evaluate(mws,away),1,0,Selection(),0,&n,0);
        CHECK(b.warning==MissileTargeted&&b.text=="MISSILE TARGETED  720 M");
        // A live craft track loses the line to the confirmed missile.
        Tracker t;t.Observe(1,One(3,0,100),3);
        CHECK(Compose(t,mws,panel,1,0,Selection(),0,&m,0).warning==MissileInbound);
        Settings noMws=On();noMws.mws=0;
        CHECK(Compose(t,noMws,panel,1,0,Selection(),0,&m,0).warning==Tracking);
        // Cleared: a missile that vanishes is held, then cleared once.
        Missiles c;c.Observe(1,{MissileContact{9,Vec{0,0,720},Vec{0,0,-40},2,"radarmissile",true}});
        CHECK(c.Observe(1.5,{})&&c.ClearedAt()<0&&c.Tracks().size()==1);    // still inside the hold
        CHECK(c.Observe(1.9,{})&&c.Tracks().empty()&&c.ClearedAt()==1.9);
        Facts quiet=Flying();quiet.missiles=0;quiet.missilesClosing=0;
        b=Compose(Tracker(),mws,Evaluate(mws,quiet),1.95,0,Selection(),0,&c,0);
        CHECK(b.warning==MissileCleared&&b.text=="MISSILE THREAT CLEARED");
        CHECK(Compose(Tracker(),mws,Evaluate(mws,quiet),1.9+kCLEARED_SHOW+.01,0,Selection(),0,&c,0).warning==NoWarning);
        // Two targeters: the priority line plus "+1".
        Missiles two;two.Observe(1,{MissileContact{9,Vec{0,0,720},Vec{0,0,-40},2,"radarmissile",true},
            MissileContact{4,Vec{0,0,900},Vec{0,0,-1},2,"missile",true}});
        Facts both=Flying();both.missiles=2;both.missilesClosing=2;
        b=Compose(Tracker(),mws,Evaluate(mws,both),1,0,Selection(),0,&two,0);
        CHECK(b.warning==MissileInbound&&Has(b.text,"+1"));
        // No missile pointer (M1 callers) still composes the craft picture.
        CHECK(Compose(t,mws,panel,1,0).warning==Tracking);
    }

    // TAD readout: a local selection with its bracket, never a position claim.
    {
        const auto quiet=Evaluate(On(),Flying());
        Selection d;d.handle=7;d.state=Tracked;d.identity=Hostile;d.offset=Vec{0,0,347};
        auto td=Compose(Tracker(),On(),quiet,1,0,d,3);
        CHECK(td.warning==Designation&&td.text=="TAD  [HOSTILE]  3 O'CLOCK  350 M"&&td.arrow==0);
        CHECK(Compose(Tracker(),ClockStyle(),quiet,1,0,d,0).text=="TAD  [HOSTILE]  350 M");
        // IFF off masks the affiliation in the TAD line, as it does in TRACKING.
        Settings noIff=On();noIff.iff=0;
        CHECK(Compose(Tracker(),noIff,Evaluate(noIff,Flying()),1,0,d,3).text=="TAD  [UNKNOWN]  3 O'CLOCK  350 M");
        // LAST KNOWN keeps the last range and says so.
        d.state=LastKnown;
        CHECK(Compose(Tracker(),On(),quiet,1,0,d,0).text=="TAD  LAST KNOWN  [HOSTILE]  350 M");
        // A live threat outranks the designation; THREAT CLEARED shows first.
        Tracker th;th.Observe(1,One(3,0,100),3);
        CHECK(Compose(th,On(),quiet,1,0,d,0).warning==Tracking);
        th.Forget(3);
        const auto cleared=Compose(th,On(),quiet,1.2,0,d,0);
        CHECK(cleared.warning==Cleared&&cleared.text=="THREAT CLEARED");
        CHECK(Compose(th,On(),quiet,1+kCLEARED_SHOW+.01,0,d,0).warning==Designation);
        // Loss: a brief grey line, then nothing; banner off is silent.
        Selection gone;gone.lostAt=2;
        CHECK(Compose(Tracker(),On(),quiet,2.5,0,gone,0).warning==DesignationLost);
        CHECK(Compose(Tracker(),On(),quiet,2.5,0,gone,0).text=="TAD  DESIGNATION LOST");
        CHECK(Compose(Tracker(),On(),quiet,2+kCLEARED_SHOW+.01,0,gone,0).warning==NoWarning);
        Settings noRwr=On();noRwr.rwr=0;
        CHECK(Compose(Tracker(),noRwr,Evaluate(noRwr,Flying()),1,0,d,0).warning==Designation);
        Settings noBanner=On();noBanner.banner=0;
        CHECK(Compose(Tracker(),noBanner,quiet,1,0,d,0).warning==NoWarning);
        CHECK(Compose(Tracker(),Settings(),quiet,1,0,d,0).warning==NoWarning);
        CHECK(std::string(ContactStateName(Observed))=="OBSERVED"&&std::string(ContactStateName(Tracked))=="TRACKED");
        CHECK(std::string(ContactStateName(LastKnown))=="LAST KNOWN"&&std::string(ContactStateName(Lost))=="LOST");
    }

    // Tone: once per new track, at most one per cooldown, no spam.
    {
        AudioGate g;CHECK(g.Allow(5,kTONE_COOLDOWN));CHECK(!g.Allow(6,kTONE_COOLDOWN));CHECK(g.Allow(7.01,kTONE_COOLDOWN));
        CHECK(g.Allow(1,kTONE_COOLDOWN));                                   // clock back (load): allowed again
        CHECK(!g.Allow(std::numeric_limits<double>::quiet_NaN(),kTONE_COOLDOWN));
        const auto wav=TrackTone();
        CHECK(wav.size()>44&&wav.compare(0,4,"RIFF")==0&&wav.compare(8,8,"WAVEfmt ")==0&&wav.compare(36,4,"data")==0);
        CHECK(U16(wav,20)==1&&U16(wav,22)==1&&U32(wav,24)==kTONE_RATE&&U16(wav,34)==16);// PCM16 mono
        CHECK(U32(wav,40)==wav.size()-44&&U32(wav,4)==wav.size()-8);
        const double seconds=(wav.size()-44)/2.0/kTONE_RATE;CHECK(seconds>.2&&seconds<.4);
        int peak=0;short first=0,last=0;std::memcpy(&first,wav.data()+44,2);std::memcpy(&last,wav.data()+wav.size()-2,2);
        for(size_t i=44;i+1<wav.size();i+=2){short v=0;std::memcpy(&v,wav.data()+i,2);peak=(std::max)(peak,std::abs(static_cast<int>(v)));}
        CHECK(peak>8000&&peak<=9000&&std::abs(first)<100&&std::abs(last)<300);
        // The missile tone: a different, faster three-pulse pattern in the
        // same format, and a name that lives beside the track tone.
        const auto missile=MissileTone();
        CHECK(missile.size()>44&&U32(missile,40)==missile.size()-44&&U32(missile,4)==missile.size()-8);
        CHECK(U16(missile,20)==1&&U16(missile,22)==1&&U32(missile,24)==kTONE_RATE&&U16(missile,34)==16);
        const double missileSeconds=(missile.size()-44)/2.0/kTONE_RATE;
        CHECK(missileSeconds>.2&&missileSeconds<.4);
        int pulses=0,missilePeak=0;bool silent=true;
        for(size_t i=44;i+1<missile.size();i+=2) {
            short v=0;std::memcpy(&v,missile.data()+i,2);
            missilePeak=(std::max)(missilePeak,std::abs(static_cast<int>(v)));
            if(v!=0){if(silent)++pulses;silent=false;}else silent=true;
        }
        CHECK(pulses==3&&missilePeak>8000&&missilePeak<=9000&&missile!=wav);
        CHECK(MissileToneName("vrv_avionics_track3.wav")=="vrv_avionics_missile3.wav"&&
            MissileToneName("alert.wav")=="alert.wav.missile.wav"&&
            MissileToneName("tone").find("missile")!=std::string::npos);
    }

    // HUD files: every control INERT, hidden at start, under its own roots.
    {
        const auto files=PresentationFiles(On(),"VrvAvionicsApd3","VrvAvionicsWarn3","VrvAvionicsTad3","vrv_avionics3.cfg","vrv_avionics_track3.wav");
        CHECK(files.size()==3+12&&files.count("vrv_avionics3.cfg")&&
            files.count("vrv_avionics_track3.wav")&&files.count("vrv_avionics_missile3.wav"));
        CHECK(files.at("vrv_avionics_missile3.wav")==MissileTone());
        for(int hour=1;hour<=12;++hour) {
            const auto name=ArrowFile("vrv_avionics3.cfg",hour);
            CHECK(name=="vrv_avionics3_a"+std::to_string(hour)&&files.count(name+".dds")&&files.at(name+".dds")==ArrowTexture(hour,1));
        }
        const auto& cfg=files.at("vrv_avionics3.cfg");
        CHECK(Has(cfg,"CreateString(\"vrv.avx.warn\",\"\")")&&Has(cfg,"UseVar(\"vrv.avx.warn\")"));
        for(int i=0;i<SubsystemCount;++i)for(int c=0;c<StatusCount;++c) {
            CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+CellName("VrvAvionicsApd3",i,c)+"\")"));
            CHECK(Has(cfg,"CreateControl(\"S"+std::to_string(i)+"C"+std::to_string(c)+"\""));
        }
        CHECK(Has(cfg,"Text(\"TVL\")")&&Has(cfg,"Text(\"CMS\")"));
        for(int w=Tracking;w<=MissileCleared;++w)CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+WarnName("VrvAvionicsWarn3",w)+"\")"));
        CHECK(Has(cfg,"DefineColorGroup(\"VrvAvxW3\"){Foreground(0,120,210,255,255)"));
        CHECK(Has(cfg,"DefineColorGroup(\"VrvAvxW4\"){Foreground(0,170,170,170,255)"));
        CHECK(Has(cfg,"DefineColorGroup(\"VrvAvxW5\"){Foreground(0,255,60,50,255)"));
        CHECK(Has(cfg,"DefineColorGroup(\"VrvAvxW6\"){Foreground(0,230,120,40,255)"));
        CHECK(Has(cfg,"DefineColorGroup(\"VrvAvxW7\"){Foreground(0,70,225,120,255)"));
        CHECK(Has(cfg,"CreateControl(\"W3\",\"STATIC\"){Position(18,1)")&&Has(cfg,"CreateControl(\"W4\",\"STATIC\"){Position(18,1)"));
        CHECK(Has(cfg,"CreateControl(\"W5\",\"STATIC\"){Position(18,1)")&&Has(cfg,"CreateControl(\"W6\",\"STATIC\"){Position(18,1)")&&
            Has(cfg,"CreateControl(\"W7\",\"STATIC\"){Position(18,1)"));
        for(int hour=1;hour<=12;++hour) {
            CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+ArrowName("VrvAvionicsWarn3",hour)+"\")"));
            CHECK(Has(cfg,"CreateControl(\"A"+std::to_string(hour)+"\",\"STATIC\"){Position(0,0);Size(16,16);Style(\"INERT\");ColorGroup(\"WHITE\");Image(\""+ArrowFile("vrv_avionics3.cfg",hour)+".tga\");}"));
        }
        CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+ArrowBoxName("VrvAvionicsWarn3")+"\")"));
        CHECK(Has(cfg,"CreateControl(\"VrvAvionicsWarn3\",\"STATIC\"){Geometry(\"LEFT\",\"TOP\");Position(0,0);Size(318,16)"));
        CHECK(Has(cfg,"CreateControl(\"W1\",\"STATIC\"){Position(18,1)")&&Has(cfg,"CreateControl(\"Bg\",\"STATIC\"){Position(18,0)"));
        CHECK(Has(cfg,"Cmd(\"iface.deactivate |VrvAvionicsApd3\")")&&Has(cfg,"Cmd(\"iface.deactivate |VrvAvionicsWarn3\")"));
        // The TAD list has inert, independently selectable row backgrounds.
        CHECK(Has(cfg,"Cmd(\"iface.deactivate |VrvAvionicsTad3\")"));
        CHECK(Has(cfg,"CreateControl(\"VrvAvionicsTad3\",\"STATIC\"){Geometry(\"LEFT\",\"TOP\");Position(0,0);Size("+
            std::to_string(kTAD_COMPACT_W)+","+std::to_string(kTAD_H)+")"));
        for(int row=0;row<kTAD_MAX_ROWS;++row) {
            CHECK(Has(cfg,"CreateString(\""+std::string(kTAD_VAR[row])+"\",\"\")"));
            CHECK(Has(cfg,"UseVar(\""+std::string(kTAD_VAR[row])+"\")"));
            CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+TadBgName("VrvAvionicsTad3",row)+"\")"));
            for(int c=0;c<kTAD_COLOR_COUNT;++c) {
                CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+TadRowColorName("VrvAvionicsTad3",row,c)+"\")"));
                CHECK(Has(cfg,"CreateControl(\"R"+std::to_string(row)+"C"+std::to_string(c)+"\",\"STATIC\"){Position(14,"+std::to_string(row*kTAD_ROW_H)+")"));
            }
            for(int hour=1;hour<=12;++hour)
                CHECK(Has(cfg,"Cmd(\"iface.deactivate |"+TadArrowName("VrvAvionicsTad3",row,hour)+"\")"));
        }
        CHECK(Has(cfg,"CreateControl(\"R0C0\",\"STATIC\"){Position(14,0);Size("+std::to_string(kTAD_COMPACT_W-4-kTAD_ARROW_SPACE)+","+std::to_string(kTAD_ROW_H-1)+
            ");Font(\"TINY\");Text(\"%s\");UseVar(\"vrv.avx.tad0\");JustifyText(\"LEFT\");Style(\"TRANSPARENT\",\"INERT\")"));
        CHECK(!Has(cfg,"vrv.avx.tad0Name")&&Has(cfg,"ColorGroup(\"VrvAvxT1\")"));
        size_t controls=0,inert=0;
        for(size_t at=cfg.find("CreateControl(");at!=std::string::npos;at=cfg.find("CreateControl(",at+1)) {
            ++controls;const size_t end=cfg.find("\r\n",at);if(cfg.substr(at,end-at).find("INERT")!=std::string::npos)++inert;
        }
        CHECK(controls==2+SubsystemCount*(StatusCount+1)+2+12+7+1+kTAD_MAX_ROWS*(1+kTAD_COLOR_COUNT+12)&&inert==controls);
        Settings clear=On();clear.opacity=0;
        const auto bare=PresentationFiles(clear,"A","B","T","c.cfg","t.wav").at("c.cfg");
        CHECK(!Has(bare,"CreateControl(\"Bg")&&!Has(bare,"CreateControl(\"RBg")&&!Has(bare,"CreateControl(\"ABg")&&!Has(bare,ArrowBoxName("B")));
        CHECK(Has(bare,"CreateControl(\"R5C0\",\"STATIC\")"));
        // Full style has a higher width limit for long bearings.
        Settings full=On();full.tadStyle=TadFull;
        CHECK(TadWidth(On())==kTAD_COMPACT_W&&TadWidth(full)==kTAD_FULL_W&&TadWidth(full)<300);
        CHECK(!SameLook(On(),full));
        // Arrow textures at the HUD scale, pixel for pixel; a bad scale makes no files.
        const auto big=PresentationFiles(On(),"A","B","T","c.cfg","t.wav",2);
        CHECK(big.at("c_a3.dds")==ArrowTexture(3,2)&&U32(big.at("c_a3.dds"),12)==32&&U32(big.at("c_a3.dds"),16)==32);
        CHECK(PresentationFiles(On(),"A","B","T","c.cfg","t.wav",9).empty()&&ArrowTexture(0,1).empty()&&ArrowTexture(13,1).empty());
        CHECK(PresentationFiles(On(),"","B","T","c.cfg","t.wav").empty()&&PresentationFiles(On(),"A","B","","c.cfg","t.wav").empty()&&
            PresentationFiles(On(),"A","B","T","c.cfg","").empty());
        for(const auto& line:{cfg})for(size_t i=0,start=0;i<=line.size();++i)if(i==line.size()||line[i]=='\n'){CHECK(i-start<1000);start=i+1;}
    }

    // Arrow: points to its hour (12 up, 3 right), the head on the pointing side; amber with a dark rim.
    {
        constexpr int side=64;
        const auto alpha=[&](const std::vector<unsigned char>& px,float u,float v){
            const int x=static_cast<int>((u+.5f)*side),y=static_cast<int>((v+.5f)*side);
            return static_cast<int>(px[(static_cast<size_t>(y)*side+x)*4+3]);};
        for(int hour=1;hour<=12;++hour) {
            const auto px=ArrowPixels(hour,side);CHECK(px.size()==side*side*4u);
            const double turn=hour*30*3.141592653589793/180;
            const float dx=static_cast<float>(std::sin(turn)),dy=static_cast<float>(-std::cos(turn));  // screen direction, y down
            const float sx=-dy,sy=dx;                                                         // sideways
            CHECK(alpha(px,dx*.1f+sx*.2f,dy*.1f+sy*.2f)==255);    // head side: wide
            CHECK(alpha(px,-dx*.1f+sx*.2f,-dy*.1f+sy*.2f)==0);    // tail side: only the shaft
            CHECK(alpha(px,dx*.3f,dy*.3f)>0&&alpha(px,-dx*.3f,-dy*.3f)>0&&alpha(px,0,0)==255);
            CHECK(alpha(px,.49f,.49f)==0&&alpha(px,-.49f,-.49f)==0&&alpha(px,.49f,-.49f)==0&&alpha(px,-.49f,.49f)==0);
            int amber=0,dark=0;
            for(size_t i=0;i<px.size();i+=4)if(px[i+3]==255){if(px[i]==kTRACK_RGB[0]&&px[i+1]==kTRACK_RGB[1]&&px[i+2]==kTRACK_RGB[2])++amber;else if(px[i]<40&&px[i+1]<40)++dark;}
            CHECK(amber>side*side/10&&dark>side);
            if(hour!=12)CHECK(ArrowPixels(hour,side)!=ArrowPixels(12,side));
        }
        CHECK(ArrowPixels(3,3).empty()&&ArrowPixels(0,64).empty());
    }

    // Places: inside the viewport for every HUD scale and screen; shifts clamp.
    {
        for(float scale:{.5f,1.f,1.5f,2.f,3.f})for(const auto& view:{std::array<int,2>{640,480},{1280,720},{1920,1080},{3840,2160}}) {
            for(int shift:{-800,0,800}) {
                Settings s=On();s.apdX=s.apdY=s.warnY=shift;
                const auto a=ApdPlacement(s,scale,0,0,view[0],view[1]),w=WarnPlacement(s,scale,0,0,view[0],view[1]);
                const auto t=TadPlacement(s,scale,0,0,view[0],view[1],2,88);
                if(a.w){CHECK(a.x>=0&&a.y>=0&&a.x+a.w<=view[0]&&a.y+a.h<=view[1]);}
                if(w.w){CHECK(w.x>=0&&w.y>=0&&w.x+w.w<=view[0]&&w.y+w.h<=view[1]);}
                if(t.w){CHECK(t.x>=0&&t.y>=0&&t.x+t.w<=view[0]&&t.y+t.h<=view[1]);}
                if(view[0]>=1280&&scale<=2){CHECK(a.w&&w.w);if(shift==0)CHECK(t.w);}
            }
        }
        const auto a=ApdPlacement(On(),1,0,0,1920,1080);
        CHECK(a.w==kAPD_W&&a.h==kAPD_H&&a.x==1920-kAPD_MARGIN-kAPD_W&&a.y==1080-kAPD_LIFT-kAPD_H);
        const auto w=WarnPlacement(On(),2,100,50,2020,1130);
        CHECK(w.w==2*kWARN_SPAN&&w.x==100+(1920-2*kWARN_W)/2-2*kWARN_TEXT_X&&w.y==50+778);
        const auto t=TadPlacement(On(),1,0,0,1920,1080,2,88);
        CHECK(t.w==88&&t.h==2*kTAD_ROW_H&&t.x+t.w==a.x+a.w&&t.y+t.h==a.y-kTAD_GAP);
        CHECK(!TadPlacement(On(),1,0,0,1920,1080,0,88).w);
        Settings shifted=On();shifted.apdY=-800;
        CHECK(!TadPlacement(shifted,1,0,0,640,480,1,88).w);
        CHECK(!ApdPlacement(On(),9,0,0,1920,1080).w&&!WarnPlacement(On(),1,0,0,0,0).w&&!TadPlacement(On(),1,0,0,0,0,2,88).w&&
            !ApdPlacement(On(),1,0,0,100,10).w);
    }

    // 3D bracket projection, scaling, centering, aim arrows and 2D vector drawing.
    {
        // Close large target vs far small target -> bracket scales proportionally and centers accurately.
        const Point closePts[4]={{900,490},{1020,490},{900,590},{1020,590}};
        const Point farPts[4]={{952,534},{968,534},{952,546},{968,546}};
        const ScreenBox bClose=ComputeBracketRect(closePts,4,100,16,400,0,0,1920,1080);
        const ScreenBox bFar=ComputeBracketRect(farPts,4,100,16,400,0,0,1920,1080);
        CHECK(bClose.valid&&bFar.valid);
        CHECK((bClose.r-bClose.l)>(bFar.r-bFar.l)*4&&(bClose.b-bClose.t)>(bFar.b-bFar.t)*4);
        CHECK(std::abs((bClose.l+bClose.r)/2-960)<=1&&std::abs((bClose.t+bClose.b)/2-540)<=1);
        const ScreenBox bBig=ComputeBracketRect(closePts,4,150,16,400,0,0,1920,1080);
        CHECK(bBig.valid&&(bBig.r-bBig.l)>(bClose.r-bClose.l));
        const Point offScreen[2]={{-200,500},{-150,520}};
        CHECK(!ComputeBracketRect(offScreen,2,100,16,400,0,0,1920,1080).valid);
        const Point edgePts[2]={{-10,80},{30,120}};
        const ScreenBox edge=ComputeBracketRect(edgePts,2,100,16,400,0,0,1920,1080);
        CHECK(edge.valid&&edge.l<0&&edge.l+edge.r==20&&edge.t+edge.b==200);
        // Off-screen directional edge chevron: threat to the right puts arrow on right edge pointing +X.
        float ex=0,ey=0,dx=0,dy=0;
        CHECK(OffScreenEdge({100,0,0},{1,0,0},{0,1,0},{0,0,1},0,0,1920,1080,ex,ey,dx,dy));
        CHECK(ex>1700.0f&&std::fabs(ey-540.0f)<2.0f&&dx>0.99f&&std::fabs(dy)<0.05f);
        // Directly behind points downward to bottom edge.
        CHECK(OffScreenEdge({0,0,-100},{1,0,0},{0,1,0},{0,0,1},0,0,1920,1080,ex,ey,dx,dy));
        CHECK(ey>900.0f&&dy>0.99f);
        // Exercise all four bracket styles and the independent hull and shield bars.
        for(int st=0;st<BracketStyleCount;++st) {
            int rectCount=0;
            bool seenFg=false,shadowAfterFg=false;
            const unsigned fgCol=Argb(255,80,50,230),shCol=Argb(0,0,0,180);
            auto rec=[&](int l,int t,int r,int b,unsigned argb) {
                CHECK(l>=0&&t>=0&&r<=1920&&b<=1080&&r>l&&b>t&&(argb&0xff000000u)!=0);
                if(argb==fgCol)seenFg=true;
                else if(argb==shCol&&seenFg)shadowAfterFg=true;
                ++rectCount;
            };
            DrawBracket2D(rec,bClose.l,bClose.t,bClose.r,bClose.b,st,2,fgCol,shCol,
                false,0.65f,-1.0f,false,0,0,1920,1080);
            CHECK(rectCount>=8&&seenFg&&!shadowAfterFg);
            // Also verify designated pips + HP/shield bar rendering.
            int withDecor=0;
            bool hullAbove=false,shieldBelow=false;
            auto rec2=[&](int l,int t,int r,int b,unsigned argb) {
                CHECK(l>=0&&t>=0&&r<=1920&&b<=1080&&r>l&&b>t&&(argb&0xff000000u)!=0);
                if(argb==Argb(175,70,255,230))shieldBelow=t>bClose.b;
                else if(argb!=shCol&&argb!=fgCol)hullAbove=b<bClose.t;
                ++withDecor;
            };
            DrawBracket2D(rec2,bClose.l,bClose.t,bClose.r,bClose.b,st,2,fgCol,shCol,
                true,0.65f,0.4f,true,0,0,1920,1080);
            CHECK(withDecor>rectCount&&hullAbove&&shieldBelow);
            bool anyBelowZeroShield=false;
            auto recZero=[&](int,int t,int,int,unsigned) {
                if(t>bClose.b)anyBelowZeroShield=true;
            };
            DrawBracket2D(recZero,bClose.l,bClose.t,bClose.r,bClose.b,st,2,fgCol,shCol,
                false,0.65f,0.0f,true,0,0,1920,1080);
            CHECK(!anyBelowZeroShield);
        }
        int extraRects=0;
        auto recExtra=[&](int l,int t,int r,int b,unsigned){CHECK(r>l&&b>t&&l>=0&&t>=0&&r<=1920&&b<=1080);++extraRects;};
        const unsigned aimColor=Argb(255,220,90,230),shadow=Argb(0,0,0,180);
        DrawAimHeading2D(recExtra,{960,540},{960,540},2,aimColor,shadow,0,0,1920,1080);
        CHECK(extraRects==0);
        DrawAimHeading2D(recExtra,{960,540},{1040,540},2,aimColor,shadow,0,0,1920,1080);
        CHECK(extraRects>=20);
        DrawOffScreenArrow2D(recExtra,1780,540,1,0,14,2,Argb(255,80,50,230),Argb(0,0,0,180),0,0,1920,1080);
        CHECK(extraRects>=20);
        // Compact TAD row formatting fits cleanly inside 158-unit width and assigns affiliation colors.
        Contacts rc;
        rc.Observe(1,{{10,{0,0,30},Friendly,1},{20,{100,0,0},Hostile,2}});
        const auto rich=TargetRowsRich(rc,Evaluate(On(),Flying()),20,{1,0,0},{0,1,0},{0,0,1},RadarDem,4,true);
        CHECK(rich.size()==2&&rich[0].text=="  FRIENDLY 30M 12h"&&rich[0].color==1&&
            rich[1].text=="> HOSTILE 100M 3h"&&rich[1].color==3);
        const auto arrowRows=TargetRowsRich(rc,Evaluate(On(),Flying()),20,{1,0,0},{0,1,0},{0,0,1},RadarDem,4,true,false);
        CHECK(arrowRows.size()==2&&arrowRows[0].text=="  FRIENDLY 30M"&&arrowRows[0].bearing==12&&
            arrowRows[1].text=="> HOSTILE 100M"&&arrowRows[1].bearing==3);
        Contacts named;
        named.Observe(1,{{10,{10,0,10},Friendly,1,"Scavenger"},{20,{100,0,0},Hostile,2,"Warrior"}});
        CHECK(rich[0].handle==10&&rich[1].handle==20);
        CHECK(FitContactLabel(*named.Find(10),"",false,true,RadarDem,160)=="Scavenger 10M");
        CHECK(FitContactLabel(*named.Find(20),"Warrior",true,true,RadarTsm,160)=="TSM > Warrior 100M");
        const auto narrow=FitContactLabel(*named.Find(20),"Long Name for a Warrior",true,true,RadarDem,90);
        CHECK(vrv::uitext::Width(narrow)<=90&&Has(narrow," 100M")&&!Has(narrow,"HOSTILE"));
        CHECK(TargetRowColor(*named.Find(10),true,false)==1&&TargetRowColor(*named.Find(20),true,false)==2);
    }

    // T-1018: RLD modes (DEM/TSM/THR), threat-priority contact ordering, 3D reticle brackets, and ExperimentalPrefs round-trip.
    {
        CHECK(std::string(RadarModeName(RadarDem))=="DEM"&&std::string(RadarModeName(RadarTsm))=="TSM"&&
            std::string(RadarModeName(RadarThreat))=="THR");
        CHECK(RadarModeGridDensity(RadarDem)==0&&RadarModeGridDensity(RadarTsm)==50&&RadarModeGridDensity(RadarThreat)==25);
        Contacts c;
        c.Observe(1.0,{{10,{10,0,0},Friendly,1},{20,{100,0,0},Hostile,2}});
        const Panel p=Evaluate(On(),{true,true,2,0,false,0,0,false,0,-1,{}});
        const auto demRows=TargetRowsForMode(c,p,0,{1,0,0},{0,1,0},{0,0,1},RadarDem);
        const auto thrRows=TargetRowsForMode(c,p,0,{1,0,0},{0,1,0},{0,0,1},RadarThreat);
        CHECK(demRows.size()==2&&demRows[0].find("FRIENDLY")!=std::string::npos);
        CHECK(thrRows.size()==2&&thrRows[0].find("HOSTILE")!=std::string::npos);
        for(int kind=0;kind<BracketKindCount;++kind) {
            const auto px=BracketPixels(kind,28);
            CHECK(px.size()==28u*28u*4u);
            // Hollow centre so the target craft remains visible inside the bracket.
            CHECK(px[(14u*28u+14u)*4u+3]==0);
            // Corner pixel lit with the bracket's colour.
            CHECK(px[0]==kBRACKET_RGB[kind][0]&&px[1]==kBRACKET_RGB[kind][1]&&px[2]==kBRACKET_RGB[kind][2]&&px[3]>200);
            CHECK(!BracketTexture(kind,1.f).empty());
        }
        const auto withBox=PresentationFiles(On(),"VrvAvionicsApd4","VrvAvionicsWarn4","VrvAvionicsTad4","vrv_avionics4.cfg","vrv_avionics_track4.wav",1.f,"VrvAvionicsBox4");
        CHECK(withBox.size()==3+12+BracketKindCount);
        const auto& bcfg=withBox.at("vrv_avionics4.cfg");
        CHECK(Has(bcfg,"CreateControl(\"VrvAvionicsBox4\",\"STATIC\")")&&Has(bcfg,"Cmd(\"iface.deactivate |VrvAvionicsBox4\")"));
        for(int kind=0;kind<BracketKindCount;++kind) {
            CHECK(withBox.count(BracketFile("vrv_avionics4.cfg",kind)+".dds"));
            CHECK(Has(bcfg,"Cmd(\"iface.deactivate |"+BracketName("VrvAvionicsBox4",kind)+"\")"));
        }
        vrv::experimental::Settings exp;
        CHECK(exp.ragdoll==0&&exp.radar==0);
        exp.ragdoll=1;exp.radar=1;
        vrv::experimental::Settings parsed;
        CHECK(vrv::experimental::Parse(vrv::experimental::Text(exp),parsed)&&parsed==exp);
        CHECK(!vrv::experimental::Parse("bogus\n",parsed));
        const std::string menu=vrv::experimental::MenuCommands(exp);
        CHECK(Has(menu,"Cmd(\"vrv.exp.ragdoll 1\");")&&Has(menu,"Cmd(\"vrv.exp.radar 1\");"));
    }

    std::printf("PASS: avionics core %d checks\n",checks);
    return 0;
}
