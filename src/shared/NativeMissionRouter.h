#pragma once
#include "DllBase.h"
#include <memory>

namespace vrv {
// Original BZN files retain Strategy02.dll. Keep their Strategy save records
// unchanged; only new native IA saves receive this disjoint typed envelope.
template<class Instant,class Strategy> class NativeMissionRouter : public DLLBase {
    static constexpr int InstantSaveMagic=-1448236593;
    static constexpr int InstantSaveVersion=1;
    std::unique_ptr<DLLBase> mission;
    bool instant=false,initialized=false;
    int world=-1;
    void Select(bool chooseInstant) {
        if(mission && instant==chooseInstant) return;
        std::unique_ptr<DLLBase> next;
        if(chooseInstant) next=std::make_unique<Instant>();
        else next=std::make_unique<Strategy>();
        mission=std::move(next);instant=chooseInstant;
        if(world>=0) mission->SetWorld(world);
        if(initialized) mission->InitialSetup();
    }
public:
    explicit NativeMissionRouter(bool newInstant) {
        // Load can change the delegate after InitialSetup registered callbacks.
        // Register the superset and forward each call to the selected mission.
        WantPreDamage=WantPostBulletInit=WantPostPickupPowerup=WantChatMessageSent=true;
        Select(newInstant);
    }
    void InitialSetup() override {initialized=true;mission->InitialSetup();}
    bool Save(bool missionSave) override {
        if(!missionSave && instant) {
            int magic=InstantSaveMagic,version=InstantSaveVersion;
            if(!Write(&magic,1) || !Write(&version,1)) return false;
        }
        return mission->Save(missionSave);
    }
    bool Load(bool missionSave) override {
        if(missionSave) return mission->Load(true);
        int prefix=0;
        if(!Read(&prefix,1)) return false;
        if(prefix==InstantSaveMagic) {
            int version=0;
            if(!Read(&version,1) || version!=InstantSaveVersion || IsNetworkOn()) return false;
            Select(true);
            return mission->Load(false);
        }
        // Legacy Strategy begins with StartKit's 0..32 entry count. Reuse that
        // record, rather than guessing from stale UI or rereading the stream.
        if(prefix<0 || prefix>32) return false;
        Select(false);
        return static_cast<Strategy*>(mission.get())->LoadWithStartKitCount(prefix);
    }
    bool PostLoad(bool save) override {return mission->PostLoad(save);}
    void AddObject(Handle h) override {mission->AddObject(h);}
    void DeleteObject(Handle h) override {mission->DeleteObject(h);}
    void Execute() override {mission->Execute();}
    void PostRun() override {mission->PostRun();}
    bool AddPlayer(DPID id,int team,bool create) override {return mission->AddPlayer(id,team,create);}
    void DeletePlayer(DPID id) override {mission->DeletePlayer(id);}
    EjectKillRetCodes PlayerEjected(Handle h) override {return mission->PlayerEjected(h);}
    EjectKillRetCodes ObjectKilled(int h,int killer) override {return mission->ObjectKilled(h,killer);}
    EjectKillRetCodes ObjectSniped(int h,int killer) override {return mission->ObjectSniped(h,killer);}
    const char* GetNextRandomVehicleODF(int team) override {return mission->GetNextRandomVehicleODF(team);}
    void SetWorld(int next) override {world=next;mission->SetWorld(next);}
    void ProcessCommand(unsigned long crc) override {mission->ProcessCommand(crc);}
    bool NativeCommandKey(int key) override {return mission->NativeCommandKey(key);}
    void SetRandomSeed(unsigned long seed) override {mission->SetRandomSeed(seed);}
    PreSnipeReturnCodes PreSnipe(int w,Handle shooter,Handle victim,int team,const char* odf) override {
        return mission->PreSnipe(w,shooter,victim,team,odf);
    }
    void PreOrdnanceHit(Handle shooter,Handle victim,int team,const char* odf) override {
        mission->PreOrdnanceHit(shooter,victim,team,odf);
    }
    PreGetInReturnCodes PreGetIn(int w,Handle pilot,Handle craft) override {return mission->PreGetIn(w,pilot,craft);}
    PrePickupPowerupReturnCodes PrePickupPowerup(int w,Handle h,Handle powerup) override {return mission->PrePickupPowerup(w,h,powerup);}
    void PostTargetChangedCallback(Handle h,Handle previous,Handle target) override {mission->PostTargetChangedCallback(h,previous,target);}
    void PreDamage(int w,Handle h,const char* context,DAMAGE& damage) override {mission->PreDamage(w,h,context,damage);}
    void PostBulletInit(Handle h,const Matrix& m,const Vector& v,int team,float life,const char* odf) override {
        mission->PostBulletInit(h,m,v,team,life,odf);
    }
    void PostPickupPowerup(int w,Handle h,Handle powerup) override {mission->PostPickupPowerup(w,h,powerup);}
    void ChatMessageSent(int team,long tick,const char* text) override {mission->ChatMessageSent(team,tick,text);}
};
}
