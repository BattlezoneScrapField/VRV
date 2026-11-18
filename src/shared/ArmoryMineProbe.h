#pragma once
#ifdef VRV_TEST_HOOKS
#include <ScriptUtils.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "VrvLog.h"
#include "CombatVisuals.h"
static inline void VrvTestSkinHoles(int,int,bool);
static inline std::vector<Handle>& VrvMovingHoleTargets(){static std::vector<Handle> targets;return targets;}

// Development-only native integration observation. It never advances the
// production timers or changes the definitions being tested.
static inline void VrvTestArmoryMines(int turn,int tps)
{
    if(GetCurWorld()!=0 || tps<=0)return;
    static int first=-1,failures=0;
    static Handle sites[4]={},mines[3]={},seedToRemove=0;
    static char aliases[4][40]={};
    static bool finished=false;
    static Handle bay=0;
    static const bool bonusOnly=[](){char mode[8]="";size_t size=0;getenv_s(&size,mode,sizeof(mode),"VRV_ARMORY_BONUS_ONLY");return mode[0]=='1';}();
    static std::vector<Vector> movingOrigins;
    static double windowMs=0,oldMs=0,newMs=0;
    static unsigned windowFrames=0,oldFrames=0,newFrames=0;
    if(first<0)first=turn;
    if(finished)return;
    const int at=turn-first,team=GetLocalPlayerTeamNumber();
    if(bonusOnly)VrvTestSkinHoles(turn,tps,false);
    const char races[]={'i','f','e','c'};
    const auto signal=[](const char* name){
        char path[300]="";size_t length=0;FILE* file=nullptr;
        if(getenv_s(&length,path,sizeof(path),"VRV_SIGNAL_DIR")==0 && path[0] &&
            strcat_s(path,"\\")==0 && strcat_s(path,name)==0 && fopen_s(&file,path,"w")==0 && file)fclose(file);
    };
    const auto check=[&](bool pass,const char* what,int actual,int expected){
        VrvLog("TEST armorymines: %s %s actual=%d expected=%d at=%d",pass?"PASS":"FAIL",what,actual,expected,at/tps);
        if(!pass)++failures;
    };
    const auto finish=[&](){
        VrvLog("TEST armorymines: RESULT %s failures=%d at=%d",failures?"FAIL":"PASS",failures,at/tps);
        signal(failures?"failed.txt":"passed.txt");signal("done.txt");finished=true;
    };
    const auto spot=[](float x,float z){return Vector(x,TerrainFindFloor(x,z)+0.5f,z);};
    if(at==3*tps){
        const char* preferred[]={"ibarmo_vsr","fbstro_vsr","ebarmo_vsr","cbarmo_vsr"};
        const char* fallback[]={"ibarmo","fbstro","ebarmo","cbarmo"};
        const float xs[]={350,-350,-350,350},zs[]={350,350,-350,-350};
        for(int i=0;i<4;++i){
            const char* odf=DoesODFExist(preferred[i])?preferred[i]:fallback[i];
            check(DoesODFExist(odf),"armory definition mounted",DoesODFExist(odf),1);
            if(!DoesODFExist(odf))continue;
            sites[i]=BuildObject(odf,team,spot(xs[i],zs[i]));
            check(sites[i]!=0,"armory built",sites[i]!=0,1);
            if(!sites[i])continue;
            check(GetRace(sites[i])==races[i],"armory native race",GetRace(sites[i]),races[i]);
            char kind[64]="";GetObjInfo(sites[i],Get_GOClass,kind);
            VrvLog("TEST armorymines: producer race=%c odf=%s class=%s handle=%d",races[i],odf,kind,sites[i]);
            // Accept a race-preserving alias as well as the original alias;
            // the observable oracle is the native craft race and emptiness.
            sprintf_s(aliases[i],"%cvrv_armory_%c",races[i],races[i]);
            if(!DoesODFExist(aliases[i]))sprintf_s(aliases[i],"vrv_armory_%c",races[i]);
            check(DoesODFExist(aliases[i]),"armory alias mounted",DoesODFExist(aliases[i]),1);
            if(!DoesODFExist(aliases[i]))continue;
            const int seeds=i==1?5:i==2?4:0;
            for(int n=0;n<seeds;++n){
                const Handle scout=BuildEmptyCraftNear(sites[i],aliases[i],team,30.f,50.f);
                check(scout!=0,"empty seed built",scout!=0,1);
                if(!scout)continue;
                check(!HasPilot(scout),"empty seed has no pilot",HasPilot(scout),0);
                check(GetRace(scout)==races[i],"empty scout native race",GetRace(scout),races[i]);
                if(i==1 && !seedToRemove)seedToRemove=scout;
            }
        }
        if(sites[0])for(int n=0;n<5;++n){
            const char* recyclerEmpty=DoesODFExist("ivscoutm_vsr")?"ivscoutm_vsr":"ivscout";
            const Handle scout=BuildEmptyCraftNear(sites[0],recyclerEmpty,team,30.f,50.f);
            check(scout!=0,"recycler-type empty control built",scout!=0,1);
        }
        const char* names[]={"proxmine","proxminevsr","mitsmin1"};
        const float mx[]={200,0,-200},mz[]={0,200,0};
        for(int i=0;i<3;++i){
            check(DoesODFExist(names[i]),"mine definition mounted",DoesODFExist(names[i]),1);
            if(!DoesODFExist(names[i]))continue;
            char life[32]="";GetODFStringInherited(names[i],"MineClass","lifeSpan",life,sizeof(life));
            check(atoi(life)==600,"native mine definition seconds",atoi(life),600);
            mines[i]=BuildObject(names[i],team,spot(mx[i],mz[i]));
            check(mines[i]!=0,"native mine built",mines[i]!=0,1);
        }
        if(bonusOnly) {
            const char* bayOdf=DoesODFExist("ibsbay_vsr")?"ibsbay_vsr":"ibsbay";
            for(int i=0;i<8;++i)BuildObject(DoesODFExist("ibpgen_vsr")?"ibpgen_vsr":"ibpgen",team,spot(20.f*i,-50));
            bay=BuildObject(bayOdf,team,spot(80,50));
            check(bay!=0,"native service bay built",bay!=0,1);
            const char* paid=DoesODFExist("apserv_vsr")?"apserv_vsr":"apserv";
            for(int i=0;i<6;++i)BuildObject(paid,team,spot(95.f+i,50));
        }
        signal("started.txt");
        if(failures && bonusOnly)finish();
    }
    if(bonusOnly && at==12*tps) {
        namespace cv=vrv::combatvisuals;
        const auto& targets=VrvMovingHoleTargets();std::vector<cv::Mark> templates(targets.size());
        std::vector<bool> found(targets.size(),false);Vector me;GetPosition(GetPlayerHandle(team),me);
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        cv::state.marks.Nearby({me.x,me.y,me.z},600,[&](int,const cv::Mark& mark){
            if(mark.decal)return true;
            for(size_t i=0;i<targets.size();++i)if(!found[i] && (i==3 || mark.skinTriangle>=0) &&
                mark.parent==(static_cast<unsigned>(targets[i])&0xfffff)) {templates[i]=mark;found[i]=true;}
            return true;
        });
        int rigged=0,rigid=0;
        for(size_t i=0;i<targets.size();++i) {
            Vector p;GetPosition(targets[i],p);movingOrigins.push_back(p);
            check(found[i],"moving target carries a real captured impact",found[i],1);
            if(!found[i])continue;
            for(unsigned n=0;n<512;++n) {
                cv::Mark mark=templates[i];mark.seed=100000+static_cast<unsigned>(i)*512+n;mark.born=GetTime();
                if(cv::state.marks.Push(mark,262144)){if(mark.skinTriangle>=0)++rigged;else ++rigid;}
            }
        }
        check(rigged>=1024 && rigid>=512,"native workload includes rigid and skinned attachments",rigged+rigid,2048);
        cv::testCompareSkinTriangles=true;
    }
    if(bonusOnly && at>=20*tps && at%(6*tps)==(2*tps) && movingOrigins.size()==VrvMovingHoleTargets().size()) {
        for(size_t i=0;i<movingOrigins.size();++i) {
            Vector to=movingOrigins[i];to.x+=(at/(6*tps))%2?20.f:-20.f;to.z+=5;
            Goto(VrvMovingHoleTargets()[i],to,1);
        }
    }
    if(bonusOnly && at==10*tps) {
        namespace cv=vrv::combatvisuals;
        Vector origin;GetPosition(GetPlayerHandle(team),origin);
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        auto& settings=cv::state.settings;settings.holes=settings.scorch=true;settings.holeDraw=4096;
        settings.decalLife=600;settings.decalRange=600;
        cv::Blast blast;const auto profile=cv::GroundProfile(blast);
        auto& look=settings.decal[profile];look.on=true;look.life=look.fade=600;look.range=600;look.alpha=1;
        int placed=0;const double now=GetTime();
        for(int z=0;z<120;++z)for(int x=0;x<120;++x) {
            cv::Mark mark;mark.point={origin.x-300+x*5.f,0,origin.z-300+z*5.f};
            mark.point.y=TerrainFindFloor(mark.point.x,mark.point.z);mark.decal=cv::kSCORCH_MARK;
            mark.profile=profile;mark.grid=true;mark.radius=2;mark.born=now;mark.seed=static_cast<unsigned>(1+z*120+x);
            if(cv::state.marks.Push(mark,262144))++placed;
        }
        check(placed==14400,"native decal workload seeded",placed,14400);
        VrvLog("TEST armorymines: native render A/B uses14400 ground grids plus moving hull attachments, fixed4096 draw budget; toggles camera culling and per-pose triangle reuse in test DLL");
    }
    if(bonusOnly && (at==20*tps || at==30*tps || at==40*tps || at==50*tps || at==60*tps)) {
        namespace cv=vrv::combatvisuals;
        if(at>20*tps) {
            const double ms=cv::drawMs-windowMs;const unsigned frames=cv::drawFrames-windowFrames;
            if(cv::testDrawAllDecals){oldMs+=ms;oldFrames+=frames;}else{newMs+=ms;newFrames+=frames;}
        }
        cv::testDrawAllDecals=cv::testDirectSkinTriangles=at==20*tps || at==40*tps;
        windowMs=cv::drawMs;windowFrames=cv::drawFrames;
        if(at==60*tps) {
            const double before=oldFrames?oldMs/oldFrames:0,after=newFrames?newMs/newFrames:0;
            VrvLog("TEST armorymines: render A/B before %.4f ms/%u callbacks after %.4f ms/%u callbacks (same build/camera/workload; not gameplay FPS)",before,oldFrames,after,newFrames);
            check(oldFrames>=50 && newFrames>=50 && after<before*.8,"native culling and skin reuse remove at least20percent callback CPU",after<before*.8,1);
            check(cv::testSkinChecks>=100 && cv::testSkinMismatch==0,"moving bone-cache corners equal direct native-pose results",cv::testSkinMismatch,0);
            bool movedSkin=false,movedRigid=false;
            for(size_t i=0;i<movingOrigins.size();++i) {
                Vector p;GetPosition(VrvMovingHoleTargets()[i],p);
                const float dx=p.x-movingOrigins[i].x,dz=p.z-movingOrigins[i].z;
                if(dx*dx+dz*dz>1){if(i==3)movedRigid=true;else if(i==1 || i==2)movedSkin=true;}
            }
            check(movedSkin && movedRigid,"rigid and skinned objects actually moved in the render workload",movedSkin && movedRigid,1);
        }
    }
    if(bonusOnly && (at==15*tps || at==75*tps)) {
        size_t count=0;GetAllGameObjectHandles(count,nullptr);std::vector<Handle> all(count);
        if(count)GetAllGameObjectHandles(count,all.data());int free=0;
        for(Handle h:all)if(h && IsAround(h) && GetTeamNum(h)==team) {
            char cfg[64]="";GetObjInfo(h,Get_CFG,cfg);CleanODFName(cfg);
            if(!strcmp(cfg,"vrv_free_servicepod"))++free;
        }
        check(bay && IsPowered(bay),"native service bay powered",bay?IsPowered(bay):0,1);
        VrvLog("TEST armorymines: native bay power budget %d, powered %d",GetPower(team),bay?IsPowered(bay):0);
        check(free==(at==15*tps?1:2),"bay bonus then60s cooldown ignores recycler pods",free,at==15*tps?1:2);
        if(at==75*tps)finish();
    }
    if(at==330*tps && seedToRemove && IsAround(seedToRemove)){
        RemoveObject(seedToRemove);VrvLog("TEST armorymines: remove one Scion stock craft to release capacity");
    }
    if(at==15*tps || at==299*tps || at==310*tps || at==590*tps || at==610*tps){
        size_t count=0;GetAllGameObjectHandles(count,nullptr);std::vector<Handle> all(count);
        if(count && !GetAllGameObjectHandles(count,all.data())){check(false,"object enumeration",0,1);finish();return;}
        for(int i=0;i<4;++i){
            int stock=0;Vector origin;GetPosition(sites[i],origin);
            for(Handle object:all){
                if(!object || !IsAround(object) || HasPilot(object) || GetTeamNum(object)!=team)continue;
                char cfg[64]="";GetObjInfo(object,Get_CFG,cfg);
                if(!strstr(cfg,"vrv_armory_"))continue;
                Vector p;GetPosition(object,p);
                const float dx=p.x-origin.x,dz=p.z-origin.z;
                if(dx*dx+dz*dz>80.f*80.f)continue;
                ++stock;check(GetRace(object)==races[i],"spawned empty native race",GetRace(object),races[i]);
            }
            const int expected=at<300*tps?(i==1 || i==2?5:1):
                at<600*tps?(i==1?(at<330*tps?5:4):i==2?5:2):(i==1 || i==2?5:3);
            char label[64];sprintf_s(label,"stock race=%c",races[i]);check(stock==expected,label,stock,expected);
        }
        for(int i=0;i<3;++i)check(IsAround(mines[i])==(at<600*tps),"mine persists until600s",IsAround(mines[i]),at<600*tps);
        // T-910: the Armory's free empty scout is created at the building's front
        // bay, so the nearest stock craft stands about16 m ahead of the front
        // axis on the building's own facing. An open-ring spawn would sit 25 m+
        // away with no relation to the front vector.
        if(at==310*tps || at==610*tps)for(int i=0;i<4;++i) {
            if(i==1 || i==2)continue; // at the cap: no delivery this period
            Matrix frame;GetPosition(sites[i],frame);float nearest=1e9f,front=0,lateral=0;
            for(Handle object:all){
                if(!object || !IsAround(object) || HasPilot(object) || GetTeamNum(object)!=team)continue;
                char cfg[64]="";GetObjInfo(object,Get_CFG,cfg);
                if(!strstr(cfg,"vrv_armory_"))continue;
                Vector p;GetPosition(object,p);
                const float dx=p.x-frame.posit.x,dz=p.z-frame.posit.z;
                const float d=dx*dx+dz*dz;
                if(d<nearest){nearest=d;front=dx*frame.front.x+dz*frame.front.z;lateral=dx*frame.right.x+dz*frame.right.z;}
            }
            const int nearestMetres=static_cast<int>(std::sqrt(nearest));
            VrvLog("TEST armorymines: T-910 armory%d nearest stock %dm from the building, %dm ahead, %dm beside",
                i,nearestMetres,static_cast<int>(front),static_cast<int>(lateral));
            check(front>=9.f && front<=23.f && std::fabs(lateral)<9.f,
                "T-910 empty scout stands at the Armory's front bay, ahead of the building",static_cast<int>(front),16);
        }
        if(at==610*tps)finish();
    }
}
#endif
