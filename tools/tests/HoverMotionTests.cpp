#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <initializer_list>
#define private public
#include "HoverAces.h"
#undef private
static Vector position,velocity,lastEndpoint,trueEndpoint;
static Matrix orientation;
static Vector omega;
static VehicleControls controls;
static int attitudeChanges;
static bool player,enemy=true;
static int changes,interpolations,checks;
static void Check(bool ok,const char* label) {++checks;if(!ok){fprintf(stderr,"FAIL: %s\n",label);exit(1);}}
static bool IsAround(Handle h) {return h==1;}
static bool IsAlive2(Handle h) {return h==1;}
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
    // Alt hover: the player's craft climbs at most Lift to Height and holds
    // there while Alt is held, keeps its horizontal motion and attitude, and
    // comes down braked when let go, until native suspension has it.
    for(int tps:{10,20}) {
        position=Vector(0,2.5f,0);velocity=Vector(3,0,4);attitudeChanges=0;bool air=false;
        float fastest=0;
        for(int turn=0;turn<20*tps;++turn) {
            HoverAces::PlayerLift(1,true,15,6,tps,air);
            if(velocity.y>fastest) fastest=velocity.y;
            position.y+=velocity.y/(float)tps;
        }
        Check(air && fabsf(position.y-15.0f)<0.5f,"held Alt climbs to the height and holds it");
        Check(fastest<=6.01f,"held Alt never climbs faster than the lift");
        Check(velocity.x==3&&velocity.z==4,"Alt hover keeps the player's horizontal motion");
        Check(attitudeChanges==0,"Alt hover leaves the attitude to the player");
        float slowest=0;
        for(int turn=0;turn<20*tps && air;++turn) {
            HoverAces::PlayerLift(1,false,15,6,tps,air);
            if(velocity.y<slowest) slowest=velocity.y;
            position.y+=velocity.y/(float)tps;
        }
        Check(!air && position.y<=6.0f && position.y>2.0f,"let go, the craft comes down to native suspension");
        Check(slowest>=-6.0f*0.67f-0.01f,"the descent is no faster than an ace's sink");
        const int before=changes;
        HoverAces::PlayerLift(1,false,15,6,tps,air);
        Check(changes==before,"on the ground without Alt the craft keeps native physics");
    }
    printf("PASS: %d executed network ace motion/interpolation checks\n",checks);
}
