#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <initializer_list>
#define private public
#include "HoverAces.h"
#undef private
#include "HostPolicy.h"
#include "JetBoost.h"
#include "ShieldCore.h"
#include "NativeHover.h"
#include "RetreatBoost.h"
enum { CMD_NONE = 0, CMD_GET_REPAIR = 12, CMD_GET_RELOAD = 13 };
static int fixtureCmd=0;
static int GetCurrentCommand(Handle) {return fixtureCmd;}
static bool nativeHoverAvailable=false;
static float nativeAltitude=2.5f;
static int fixtureWorld=0;
static float predictedAltitude[3]={};
static Handle GetHandle(int sequence) {return (fixtureWorld<<20)|sequence;}
namespace vrv { namespace physics {
static float* HoverAltitude(int h) {return nativeHoverAvailable?(h==1?&nativeAltitude:&predictedAltitude[h>>20]):nullptr;}
} }
static Vector position,velocity,lastEndpoint,trueEndpoint;
static Matrix orientation;
static Vector omega;
static VehicleControls controls;
static int attitudeChanges;
static bool player,enemy=true;
static int changes,interpolations,checks;
static void Check(bool ok,const char* label) {++checks;if(!ok){fprintf(stderr,"FAIL: %s\n",label);exit(1);}}
static bool IsAround(Handle h) {return (h&0xfffff)==1 && (h>>20)<=2;}
static bool IsAlive2(Handle h) {return IsAround(h);}
static int GetTeamNum(Handle) {return 6;}
static bool IsPlayer(Handle) {return player;}
static bool IsDeployed(Handle) {return false;}
static Handle GetNearestEnemy(Handle,bool,bool,float) {return enemy?2:0;}
static void GetPosition(Handle,Vector& out) {out=position;}
static void GetPosition(Handle,Matrix& out) {out=orientation;out.posit=position;}
static Vector GetOmega(Handle) {return omega;}
static void SetOmega(Handle,const Vector& value) {omega=value;++attitudeChanges;}
static VehicleControls GetControls(Handle) {return controls;}
static float TerrainFindFloor(float,float) {return 0;}
static Vector GetVelocity(Handle) {return velocity;}
static void SetVelocity(Handle,const Vector& value) {velocity=value;++changes;}
static bool IsNetworkOn() {return true;}
static void SetInterpolablePosition(Handle,const Vector* last,const Vector* current) {
    ++interpolations;lastEndpoint=*last;trueEndpoint=*current;
    Check(current->x==position.x && current->y==position.y && current->z==position.z,"interpolation never teleports true position");
}
static void VrvLog(const char*,...) {}
HoverAces::HoverAces() {memset(this,0,sizeof(*this));}
HoverAces::~HoverAces() {}
#include "hover_motion.inc"
static void Setup(HoverAces& controller) {
    controller.m_NumCraft=1;controller.m_Handle[0]=1;controller.m_Roll[0]=0;
    controller.m_Settings[0]={1,100,12,2,11,4,220,6};
    position=Vector(0,2.5f,0);velocity=Vector(3,0,4);enemy=true;player=false;changes=interpolations=0;
    orientation=Matrix();omega=Vector(0,0.4f,0);controls={};attitudeChanges=0;
}
// The old controller has no prediction entry: its visual worlds keep the
// snapshot altitude. The same oracle exercises that real absence as a no-op.
template<class T> static auto Predict(T& controller,int world,int turn,int) -> decltype(controller.PredictNative(world,turn),void()) {
    controller.PredictNative(world,turn);
}
template<class T> static void Predict(T&,int,int,long) {}
template<class T> static auto Snapshot(T& controller,int world,int) -> decltype(controller.CopyNativePrediction(1,world),void()) {
    controller.CopyNativePrediction(1,world);
}
template<class T> static void Snapshot(T&,int,long) {}
int main() {
    int groups[MAX_TEAMS];for(int& g:groups)g=HoverAces::NO_GROUP;groups[6]=HoverAces::ENEMY;
    for(int tps:{10,20,30}) {
        HoverAces controller;Setup(controller);
        controls.strafe=10;controls.pitch=10;omega=Vector(15,0.4f,15);
        ApplyHoverAttitude(1,30,30,tps);
        Check(sqrtf(omega.x*omega.x+omega.z*omega.z)<=0.3501f,"combined Aces pitch and bank rate stays below0.35 radians per second");
        controls={};omega=Vector(0,0.4f,0);controls.strafe=1;
        ApplyHoverAttitude(1,30,30,tps);
        Check(omega.x<0&&omega.z<0,"ascending strafing ace pitches up and banks toward its strafe");
        Check(omega.y==0.4f&&controls.strafe==1,"banking preserves native yaw and never writes AI controls");
        controls.strafe=-1;omega=Vector(0,0.4f,0);ApplyHoverAttitude(1,-20,30,tps);
        Check(omega.x>0&&omega.z>0,"descent and opposite strafe produce the opposite natural attitude");
        controls={};controls.steer=1;omega=Vector(0,0.4f,0);ApplyHoverAttitude(1,0,30,tps);
        Check(omega.z<0,"ace banks into an AI turn without replacing steering");
        controls.steer=0;controls.braccel=1;omega=Vector(0,0.4f,0);ApplyHoverAttitude(1,0,30,tps);
        Check(omega.x>0,"forward thrust produces nose-down pitch");
        controls={};controls.strafe=1;
        float pitch=0,bank=0;
        for(int turn=0;turn<3*tps;++turn) {
            orientation.front=Vector(0,sinf(pitch),cosf(pitch));
            orientation.right=Vector(cosf(bank),sinf(bank)*cosf(pitch),-sinf(bank)*sinf(pitch));
            orientation.up=Vector(-sinf(bank),cosf(pitch)*cosf(bank),-sinf(pitch)*cosf(bank));
            ApplyHoverAttitude(1,30,30,tps);
            pitch-=omega.x/tps;bank+=omega.z/tps;
            Check(std::isfinite(pitch)&&std::isfinite(bank)&&fabsf(pitch)<0.25f&&fabsf(bank)<0.30f,"airborne attitude remains gently bounded");
        }
        Check(pitch>0.04f&&bank< -0.10f,"airborne ace keeps a modest visible pitch and bank");
        Setup(controller);
        controller.m_Settings[0].Bob=6;controller.m_Settings[0].Lift=12;
        for(int turn=1;turn<5*tps;++turn) {
            controller.Execute(turn,tps,groups);
            Check(std::isfinite(velocity.y)&&velocity.y<=12.01f&&velocity.y>=-8.05f,"maximum bob/lift now keeps vertical speeds within moderate limits");
            velocity.y-=12.5f/tps;position.y+=velocity.y/tps;
            if(position.y<2.5f){position.y=2.5f;velocity.y=0;}
        }
        Setup(controller);
        float highest=0;
        for(int turn=1;turn<=30*tps;++turn) {
            const auto before=position;
            const int rendered=interpolations;
            controller.Execute(turn,tps,groups);
            Check(position.x==before.x&&position.y==before.y&&position.z==before.z,"controller changes velocity, not position");
            Check(velocity.x==3&&velocity.z==4,"ace lift preserves horizontal AI motion");
            Check(std::isfinite(velocity.y)&&fabsf(velocity.y)<20,"rise and controlled descent remain bounded");
            if(interpolations>rendered) Check(trueEndpoint.y==position.y,"render endpoint remains current physics position");
            velocity.y-=12.5f/tps;
            position.y+=velocity.y/tps;
            position.x+=velocity.x/tps;position.z+=velocity.z/tps;
            if(position.y<2.5f){position.y=2.5f;velocity.y=0;}
            if(position.y>highest)highest=position.y;
        }
        Check(highest>7,"aces rise into a real hover");
        Check(attitudeChanges>0,"only actual airborne hover invokes attitude control");
        Check(interpolations>tps,"network hover supplies distinct render endpoints throughout movement");
        enemy=false;position.y=20;velocity.y=0;controller.m_Engaged[0]=false;
        controller.Execute(30*tps+1,tps,groups);
        Check(velocity.y<0,"loss of engagement begins controlled descent instead of abandoning lift");
        player=true;const int before=changes, beforeAttitude=attitudeChanges;controller.Execute(30*tps+2,tps,groups);
        Check(changes==before,"player-controlled vehicles keep native physics");
        Check(attitudeChanges==beforeAttitude,"player-controlled vehicles never receive scripted pitch or bank");
        HoverAces landing;Setup(landing);position.y=5.5f;velocity.y=-4;
        landing.Execute(11*tps,tps,groups);
        Check(landing.m_Landed[0],"landing hands control to native suspension before contact");
        Check(attitudeChanges==0,"native landing also owns the craft attitude");
        HoverAces braking;Setup(braking);position.y=7.0f;velocity.y=-12.0f;
        braking.Execute(11*tps,tps,groups);
        Check(velocity.y>=-2.25f && velocity.y<0,"landing approach brakes the actual downward speed before suspension handoff");
        position.y=8.0f;velocity.y=3.0f;const int brakeCalls=changes;
        braking.Execute(11*tps+1,tps,groups);
        Check(braking.m_Landed[0] && changes==brakeCalls,"upward native suspension recovery immediately retains landing ownership");
        const int handedOff=changes;
        for(int turn=11*tps+1;turn<15*tps;++turn) {
            position.y=(turn%2)?8.0f:5.0f;velocity.y=(turn%2)?4.0f:-4.0f;
            landing.Execute(turn,tps,groups);
            Check(changes==handedOff,"native bounce cannot restart scripted downward assist during the rest phase");
        }
        landing.Execute(15*tps,tps,groups);
        Check(!landing.m_Landed[0] && changes>handedOff,"next active hover cycle explicitly takes lift control back");
    }
    for(int tps:{10,20,30,60}) {
        HoverAces controller;Setup(controller);nativeHoverAvailable=true;nativeAltitude=2.5f;
        for(int turn=1;turn<=5*tps;++turn) {
            const float previous=nativeAltitude;
            controller.Execute(turn,tps,groups);
            Check(changes==0 && attitudeChanges==0 && interpolations==0,
                "MPI native suspension never writes velocity, attitude or interpolation endpoints");
            Check(std::isfinite(nativeAltitude) && nativeAltitude>=2.5f && nativeAltitude<=14.01f,
                "native hover altitude remains inside the requested envelope");
            Check(fabsf(nativeAltitude-previous)<=6.01f/tps,
                "native suspension target approaches its height at the configured lift rate");
        }
        Check(nativeAltitude>8 && controller.m_NativeOwned[0],"native ace takes real per-object suspension ownership");
        Check(controller.m_NativeBase[0]==2.5f,"native ace remembers the original suspension height");
        player=true;controller.Execute(5*tps+1,tps,groups);
        Check(nativeAltitude==2.5f && !controller.m_NativeOwned[0],"pilot takeover restores native craft suspension");
        player=false;controller.Execute(5*tps+2,tps,groups);
        controller.m_Settings[0].On=0;controller.Execute(5*tps+3,tps,groups);
        Check(nativeAltitude==2.5f && !controller.m_NativeOwned[0],"disabling aces restores suspension even between sweeps");
        controller.m_Settings[0].On=1;controller.Execute(5*tps+4,tps,groups);
        groups[6]=HoverAces::NO_GROUP;controller.Execute(5*tps+5,tps,groups);
        Check(nativeAltitude==2.5f && !controller.m_NativeOwned[0],"changing team eligibility releases native suspension");
        groups[6]=HoverAces::ENEMY;
        for(int turn=6*tps;turn<15*tps;++turn) controller.Execute(turn,tps,groups);
        Check(nativeAltitude==2.5f && !controller.m_NativeOwned[0],"native rest phase returns completely to stock suspension");
        Check(changes==0 && attitudeChanges==0 && interpolations==0,"native entire flight/rest cycle preserves engine physics ownership");
        nativeHoverAvailable=false;
    }
    // Clone native altitude snapshots, catch up both visual worlds and cross
    // lift/rest transitions. Source registry/jobs and all velocity/HUD writes
    // stay outside the prediction adapter.
    for(int tps:{10,20,30,60}) for(int second:{2,10,14,16}) {
        HoverAces controller;Setup(controller);fixtureWorld=0;
        nativeHoverAvailable=true;nativeAltitude=2.5f;
        const int snapshotTurn=second*tps;
        for(int turn=1;turn<=snapshotTurn;++turn) controller.Execute(turn,tps,groups);
        Predict(controller,0,snapshotTurn,0);
        Snapshot(controller,1,0);Snapshot(controller,2,0);
        const float snapshot=nativeAltitude;
        HoverAces expectedController=controller;
        float expected[121]={};
        for(int step=1;step<=2*tps;++step) {
            expectedController.Execute(snapshotTurn+step,tps,groups);
            expected[step]=nativeAltitude;
        }
        nativeAltitude=snapshot;
        // Source decisions made after cloning belong to a later snapshot.
        controller.m_Engaged[0]=false;controller.m_Settings[0].Height=30;
        const float sourceBase=controller.m_NativeBase[0];
        const bool sourceOwned=controller.m_NativeOwned[0];
        for(int world:{1,2}) {
            fixtureWorld=world;predictedAltitude[world]=snapshot;
            for(int step=1;step<=2*tps;++step) {
                Predict(controller,world,snapshotTurn+step,0);
                Check(fabsf(predictedAltitude[world]-expected[step])<0.0001f,
                    "predicted ace advances its own altitude through the same lift/rest/bob turns as authority");
                Check(nativeAltitude==snapshot && controller.m_NativeBase[0]==sourceBase && controller.m_NativeOwned[0]==sourceOwned,
                    "prediction never modifies authoritative altitude or ace ownership");
            }
        }
        Check(changes==0 && attitudeChanges==0 && interpolations==0,
            "prediction advances native suspension without scripted velocity, attitude or interpolation writes");
        fixtureWorld=0;nativeHoverAvailable=false;
    }
    {
        namespace policy=vrv::hostpolicy;
        constexpr int tps=20;
        HoverAces controller;
        Setup(controller);
        nativeHoverAvailable=true;
        nativeAltitude=2.5f;
        for(int turn=1;turn<=2*tps;++turn) controller.Execute(turn,tps,groups);
        Predict(controller,0,2*tps,0);
        Snapshot(controller,1,0);
        const float snapshot=nativeAltitude;
        const float base=controller.m_NativeBase[0];
        Check(snapshot>base,"host policy control starts with a lifted native ace");

        policy::Mask disabled=policy::DefaultMask;
        policy::Set(disabled,policy::HoverAces,false);
        policy::SyncSession(true,policy::Encode(disabled).c_str());
        fixtureWorld=1;
        predictedAltitude[1]=snapshot;
        Predict(controller,1,2*tps+1,0);
        Check(predictedAltitude[1]==base&&nativeAltitude==snapshot,
            "host policy Off restores predicted suspension without touching authority");
        policy::ResetSession();
        fixtureWorld=0;
        nativeHoverAvailable=false;
    }
    // Jet (JetBoost.h): a burn adds the thrust each turn for the burn time,
    // then gravity alone; with the defaults (30 m/s2 for 0.8 s against 12.5)
    // the craft goes up about 13 m and comes back by itself, at either turn
    // rate. One burn per press. The cooldown is the burn's share of a whole
    // one: it grows while the burn lasts and runs once it ends.
    for(int tps:{10,20}) {
        JetBoost::State s; JetBoost::Reset(s);
        const int B=(8*tps+5)/10, C=3*tps;
        float y=2.0f, vy=0.0f, apex=y, pushed=0.0f; int burnTurns=0;
        Check(JetBoost::Readiness(s)==1.0f,"a new craft's jet is ready");
        for(int turn=0;turn<10*tps;++turn) {
            const float push=JetBoost::Turn(s,true,y,30,8,30,4,tps);
            if(push>0) { ++burnTurns; pushed+=push; }
            if(turn==0) Check(JetBoost::Readiness(s)<0.01f && s.coolLeft==(C+B-1)/B,"lighting the burn empties the readiness; its cooldown starts at one turn's share");
            if(turn==B-1) Check(s.coolTotal==C && s.coolLeft==C,"a whole burn earns the whole cooldown");
            if(turn==B-1+C/2) Check(fabsf(JetBoost::Readiness(s)-0.5f)<0.05f,"half the cooldown after the burn is half ready");
            vy+=push-12.5f/(float)tps; y+=vy/(float)tps;
            if(y<2.0f) { y=2.0f; vy=0.0f; }
            if(y>apex) apex=y;
        }
        Check(burnTurns==B && fabsf(pushed-24.0f)<0.01f,"a burn adds the thrust for the burn time only");
        Check(apex-2.0f>10.0f && apex-2.0f<15.0f,"the defaults push the craft about 13 m up");
        Check(y==2.0f,"gravity brings it back by itself");
        Check(JetBoost::Readiness(s)==1.0f && s.coolLeft==0,"the 3 s cooldown has run out after 10 s");
        Check(JetBoost::Turn(s,true,2.0f,30,8,30,4,tps)==0.0f,"holding the key on landing lights no second burn");
        JetBoost::Turn(s,false,20.0f,30,8,30,4,tps);
        Check(JetBoost::Turn(s,true,20.0f,30,8,30,4,tps)==0.0f && s.armed,"a press above the start height pushes nothing");
        Check(JetBoost::Turn(s,true,3.5f,30,8,30,4,tps)>0.0f,"below it the press burns");
        Check(JetBoost::Turn(s,false,4.0f,30,8,30,4,tps)==0.0f && s.burnLeft==0 && s.coolTotal==(C+B-1)/B,
            "letting go ends the burn at once, with a one-turn share of the cooldown");
        // A tap waits its share: the next press burns only after it has run.
        int turns=1;
        while(JetBoost::Turn(s,true,2.0f,30,8,30,4,tps)==0.0f && turns<10*tps) { JetBoost::Turn(s,false,2.0f,30,8,30,4,tps); turns+=2; }
        Check(turns>=(C+B-1)/B-1 && turns<=(C+B-1)/B+2,"after a tap the next burn waits only the tap's share");
        // The owner's numbers: 1 s of burn and 30 s of cooldown; a quarter
        // second of the key waits 7.5 s, the whole second 30 s.
        JetBoost::State quarter, whole; JetBoost::Reset(quarter); JetBoost::Reset(whole);
        for(int turn=0;turn<tps/4;++turn) JetBoost::Turn(quarter,true,2.0f,30,10,300,0,tps);
        JetBoost::Turn(quarter,false,2.0f,30,10,300,0,tps);
        for(int turn=0;turn<2*tps;++turn) JetBoost::Turn(whole,true,2.0f,30,10,300,0,tps);
        const int share=(30*tps*(tps/4)+tps-1)/tps; // 7.5 s at 20 turns a second (0.25 s held), 6 s at 10 (0.2 s)
        Check(quarter.coolTotal==share && whole.coolTotal==30*tps && (tps!=20 || share==150),"a quarter of the burn: a quarter of the cooldown (7.5 of 30 s)");
        Check((quarter.coolLeft+tps-1)/tps==(share-1+tps-1)/tps && whole.coolLeft==29*tps,"the HUD's seconds show the share, and run after the burn");
        JetBoost::State none; JetBoost::Reset(none);
        JetBoost::Turn(none,true,2.0f,30,8,0,4,tps); JetBoost::Turn(none,false,2.0f,30,8,0,4,tps);
        Check(JetBoost::Turn(none,true,2.0f,30,8,0,4,tps)>0.0f && JetBoost::Readiness(none)==1.0f,"no cooldown: every press burns");
        // Network rules (PlayerJets): the defaults, latched, so a press the
        // game reports for one turn only burns the whole burn time; letting
        // go arms the next press, which still waits for the cooldown.
        const JetBoost::Rules net=JetBoost::NetworkRules();
        Check(net.on && net.latch && net.thrust==60 && net.burn==6 && net.ground==0 && net.cool==100 && !JetBoost::DefaultRules().latch,
            "network jets: the defaults for everybody, latched");
        JetBoost::State tap; JetBoost::Reset(tap);
        float tapped=JetBoost::Turn(tap,true,2.0f,net,tps); int tapTurns=1;
        for(int turn=1;turn<tps;++turn) { const float p=JetBoost::Turn(tap,false,2.0f+turn,net,tps); if(p>0) { tapped+=p; ++tapTurns; } }
        Check(tapTurns==(6*tps+5)/10 && fabsf(tapped-36.0f)<0.01f,"a one-turn press burns the whole latched burn");
        Check(tap.armed && tap.coolTotal==10*tps && JetBoost::Turn(tap,true,2.0f,net,tps)==0.0f,
            "a latched burn earns the whole cooldown, and the next press waits for it");
        JetBoost::State byRules, byValues; JetBoost::Reset(byRules); JetBoost::Reset(byValues);
        bool same=true;
        for(int turn=0;turn<3*tps;++turn) {
            const bool held=(turn%7)<4; const float h=(turn%5)*1.5f;
            same=same && JetBoost::Turn(byRules,held,h,JetBoost::DefaultRules(),tps)==JetBoost::Turn(byValues,held,h,60,6,100,0,tps);
        }
        Check(same,"the default rules run as the local page's defaults");
        // Anywhere (the owner): the default rules light a burn high in the air too.
        JetBoost::State air; JetBoost::Reset(air);
        Check(JetBoost::Turn(air,true,80.0f,JetBoost::DefaultRules(),tps)>0.0f,"a press 80 m up burns: the jet works anywhere");
    }
    // T-683: a turn's glints have a limit, so every craft breaking at once cannot
    // reach the engine's 4096 objects; the ones within it show in full.
    {
        int left=Shield::kGLINTS_PER_TURN;
        Check(Shield::TakeGlints(left,14)==14 && Shield::TakeGlints(left,5)==5,"glints within the turn's room all show");
        int made=19;
        for(int craft=0;craft<500;++craft) made+=Shield::TakeGlints(left,14);
        Check(made==Shield::kGLINTS_PER_TURN && left==0,"500 shields breaking in one turn stay inside the turn's room");
        Check(Shield::TakeGlints(left,14)==0 && left==0,"no room, no glints");
        Check(Shield::kGLINTS_PER_TURN*7<4096/16,"7 turns of life keeps the alive glints far under the engine limit");
    }
    // Shields (ShieldCore.h): 10 % of the hull, taken before the hull; every
    // hit starts the 60 s recharge again; whole again after it runs out.
    for(int tps:{10,20}) {
        const Shield::Rules r=Shield::DefaultRules();
        Check(r.on && r.percent==10 && r.recharge==60,"shields: 10 % of the hull, 60 s to recharge");
        Shield::State s; Shield::Start(s,2000,r);
        Check(s.capacity==200.0f && s.points==200.0f && Shield::Share(s)==1.0f,"a 2000-point hull carries a 200-point shield, whole");
        float absorbed=0; bool broke=false;
        float hull=Shield::Hit(s,150.0f,r,tps,absorbed,broke);
        Check(hull==0.0f && absorbed==150.0f && !broke && s.points==50.0f && s.rechargeLeft==60*tps,"a hit smaller than the shield all goes to the shield");
        hull=Shield::Hit(s,80.0f,r,tps,absorbed,broke);
        Check(hull==30.0f && absorbed==50.0f && broke && s.points==0.0f,"the hit that breaks it passes the rest to the hull");
        for(int t=0;t<30*tps;++t) Shield::Turn(s);
        hull=Shield::Hit(s,40.0f,r,tps,absorbed,broke);
        Check(hull==40.0f && absorbed==0.0f && s.rechargeLeft==60*tps,"a hit while it is down goes to the hull and starts the 60 s again");
        bool back=false; int turns=0;
        while(!back && turns<200*tps) { back=Shield::Turn(s); ++turns; }
        Check(back && turns==60*tps && s.points==200.0f,"60 s without a hit: whole again, and it says so");
        Shield::Hit(s,10.0f,r,tps,absorbed,broke);
        int partial=0; bool told=false;
        while(s.points<200.0f && partial<200*tps) { told=Shield::Turn(s) || told; ++partial; }
        Check(partial==60*tps && !told,"a dented shield fills up quietly after 60 s without a hit");
        Check(Shield::Recharged(s,60*tps)==1.0f,"nothing to recharge: done");
        Shield::State none; Shield::Start(none,0,r);
        Check(Shield::Hit(none,25.0f,r,tps,absorbed,broke)==25.0f && !Shield::Turn(none),"no hull, no shield");
    }
    // Retreating Hover Aces drop to normal hover altitude instead of lifting into
    // high-altitude combat hover so low-skimming veteran retreat boost can run.
    {
        HoverAces controller; Setup(controller);
        nativeHoverAvailable = true; nativeAltitude = 12.0f;
        controller.m_NativeBase[0] = 2.5f; controller.m_NativeOwned[0] = true;
        controller.m_Engaged[0] = true;
        fixtureCmd = CMD_GET_REPAIR;
        controller.Execute(1, 10, groups);
        Check(nativeAltitude < 12.0f, "native CMD_GET_REPAIR suppresses Hover Ace lifting so craft drops for retreat boost");
        fixtureCmd = CMD_NONE;
        nativeAltitude = 12.0f;
        vrv::retreatboost::SetOrdersTrips({vrv::retreatboost::TripGoal{1u, 0.0f, 0.0f, true}});
        controller.Execute(2, 10, groups);
        Check(nativeAltitude < 12.0f, "managed retreat trip suppresses Hover Ace lifting");
        vrv::retreatboost::ClearManagedTrips();
        nativeHoverAvailable = false;
    }
    printf("PASS: %d executed network ace motion/interpolation checks\n",checks);
}
