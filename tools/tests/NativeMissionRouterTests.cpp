#include "NativeMissionRouter.h"
#include "../../src/shared/FrameAttribution.h"
#include "../../src/shared/FrameGuard.h"
#include "dll_base_impl.inc"
#include "../../src/shared/CombatEvents.h"
#include <iostream>
#include <stdexcept>
static int checks=0,kind=0,seenWorld=-1,seenInitial=0,seenCommand=0,seenChat=0,seenPostRun=0;
static int preparedHostPolicy=0,hostPolicyAtLoad=0;
static int cosmeticWorld=0;
static int GetCurWorld(){return cosmeticWorld;}
static void Check(bool ok,const char* text) {++checks;if(!ok) throw std::runtime_error(text);}
static void Reset() {routeRecords.clear();routeCursor=0;writeLimit=10000;network=false;kind=0;seenWorld=-1;seenInitial=0;seenCommand=0;seenChat=0;seenPostRun=0;}
struct FakeInstant: DLLBase {
    bool Load(bool missionSave) override {
        kind=2;
        hostPolicyAtLoad=preparedHostPolicy;
        if(missionSave) return true;
        int payload=0;
        return Read(&payload,1)&&payload==222;
    }
    bool Save(bool missionSave) override {if(missionSave)return true;int payload=222;return Write(&payload,1);}
    void SetWorld(int w) override {seenWorld=w;}
    void InitialSetup() override {++seenInitial;}
    void ProcessCommand(unsigned long) override {seenCommand=2;}
    bool NativeCommandKey(int key) override {seenCommand=200+key;return true;}
    void ChatMessageSent(int,long,const char*) override {seenChat=2;}
    void PreDamage(int,Handle,const char*,DAMAGE& damage) override {damage.value=2;}
    void PostRun() override {seenPostRun=2;}
};
struct FakeStrategy: DLLBase {
    bool LoadWithStartKitCount(int count) {
        kind=1;
        hostPolicyAtLoad=preparedHostPolicy;
        int payload=0;
        return Read(&payload,1)&&payload==1000+count;
    }
    bool Load(bool missionSave) override {
        kind=1;
        hostPolicyAtLoad=preparedHostPolicy;
        if(missionSave) return true;
        int count=0;
        return Read(&count,1)&&LoadWithStartKitCount(count);
    }
    bool Save(bool missionSave) override {if(missionSave)return true;int count=2,payload=1002;return Write(&count,1)&&Write(&payload,1);}
    void SetWorld(int w) override {seenWorld=w;}
    void InitialSetup() override {++seenInitial;}
    void ProcessCommand(unsigned long) override {seenCommand=1;}
    bool NativeCommandKey(int key) override {seenCommand=100+key;return true;}
    void ChatMessageSent(int,long,const char*) override {seenChat=1;}
    void PreDamage(int,Handle,const char*,DAMAGE& damage) override {damage.value=1;}
    void PostRun() override {seenPostRun=1;}
};
using Router=vrv::NativeMissionRouter<FakeInstant,FakeStrategy>;
// The engine sends AI ObjectKilled only after WantBotKillMessages. Exercise
// the production DLL entry points, including a Load without InitialSetup.
static bool botKillMessages=false;
static int preparedOrderStreams=0;
static int preparedLaserRockets=0;
static int preparedCrosshairSharp=0;
static int preparedMarkers=0;
static bool pilotAdapterReady=true;
static int preparedPilotSteering=0;
static Handle wreckDead=0,waveDead=0;
DLLBase *Mission=nullptr;
DLLBase *BuildMission() {return new Router(true);}
static void WantBotKillMessages() {botKillMessages=true;}
static void InitClassicWrecks() {}
// Independent native text hook is executed by EngineMessagesTests.
static void FilterAmmoText() {}
static void PrepareNativeJetAttachment() {}
static void PrepareClassicWreckCrash() {}
static void PrepareChunkBounce() {}
static void PrepareNativeCommands() {}
static void PrepareNativeCommandMarker() {++preparedMarkers;}
static void PrepareNativeOrderStream() {++preparedOrderStreams;}
static void PrepareNativeWorldMotion() {}
static void PrepareNativeGroupCapacity() {}
static void PrepareNativeBuildQueue() {}
static void PrepareDyndataGuard() {}
static void PrepareHostPolicy() {++preparedHostPolicy;}
static void PreparePilotFallingPhysics() {}
static bool PreparePilotSteering() {++preparedPilotSteering;return pilotAdapterReady;}
static void PrepareLaserRocket() {++preparedLaserRockets;}
static void PrepareCrosshairSharp() {++preparedCrosshairSharp;}
static void PrepareRuntimeBoost() {}
static void PrepareRenderStores() {} // T-1089 render-store patch: own RenderStoresTests
static void PrepareMeshBuildGuard() {} // T-1101 mesh build guard: own EngineMeshBuildGuardTests
static void PrepareMapRoutes() {}
static void PrepareTurretTarget() {}
static void PrepareRigApproach() {}
// The native observer itself runs in ObjectTraceTests; this fixture isolates
// mission selection and the exported Load subscription path.
namespace vrv { namespace objects { inline void Initialize() {} } }
// T-953: the exported kill path observes deaths for the ragdoll; this fixture
// isolates mission routing from the ragdoll host.
namespace vrv { namespace ragdoll {
inline bool Enabled() { return false; }
inline void ObserveDeath(Handle, Handle) {}
inline void NoteBoarding(Handle) {}
} }
// ChecksumTraceTests executes the opt-in observer; keep routing isolated
// from its process-memory hooks while extracting the actual exported Load.
namespace vrv { namespace checksum { inline void Initialize(bool=false) {} } }
namespace vrv { namespace satrts { inline bool InstallHooks() { return true; } inline void RemoveHooks() {} inline void NotifyUnitRemoved(unsigned long) {} inline void InvalidateRouteCache() {} inline void InvalidateRouteRegion(float, float, float, bool=false) {} } }
namespace vrv { namespace worldindex { inline void Arm(bool) {} inline void SetActiveWorld(int) {} inline void BeginTurn(int) {} inline void OnObjectAdded(int) {} inline void OnObjectDeleted(int) {} inline void InvalidateAll() {} } }
// T-645: the Satellite minimap hooks follow the Satellite RTS hooks.
namespace vrv { namespace satmap { inline void Install() {} inline void Remove() {} } }
namespace vrv { namespace defaults { inline bool Apply() { return false; } } }
// DoubleStatsTests executes the multiplier and authoritative-world guard.
namespace vrv { namespace doublestats { inline void Reset() {} } }
static void VrvLog(const char*, ...) {}
static void VrvLogSetAsync(bool) {}
static void LogModuleProvenance() {}
// The mission start timing only writes VRV.log; Load must still bracket the
// whole load with it.
typedef unsigned long long ULONGLONG;
static struct {
    int open=0;
    void Begin() {++open;}
    ULONGLONG Enter(const char*) {return 1;}
    void Leave(const char*,ULONGLONG) {--open;}
} missionStart;
static void SpawnClassicWreck(Handle dead,Handle=0) {wreckDead=dead;}
static void NoteExplosionWave(Handle dead) {waveDead=dead;}
template<class T> void SetPreSnipeCallback(T) {}
template<class T> void SetPreOrdnanceHitCallback(T) {}
template<class T> void SetPreGetInCallback(T) {}
template<class T> void SetPrePickupPowerupCallback(T) {}
template<class T> void SetPostTargetChangedCallback(T) {}
static void (*registeredDamage)(int,Handle,const char*,DAMAGE&)=nullptr;
static void (*registeredBullet)(Handle,const Matrix&,const Vector&,int,float,const char*)=nullptr;
static void (*registeredPickup)(int,Handle,Handle)=nullptr;
static void (*registeredChat)(int,long,const char*)=nullptr;
template<class T> void SetPreDamageCallback(T callback) {registeredDamage=callback;}
template<class T> void SetPostBulletInitCallback(T callback) {registeredBullet=callback;}
template<class T> void SetPostPickupPowerupCallback(T callback) {registeredPickup=callback;}
template<class T> void SetChatMessageSentCallback(T callback) {registeredChat=callback;}
#include "dll_exports.inc"
namespace StartKit {
static int s_Count=0;
static constexpr int kMaxEntries=32,kEntryBytes=64;
static char s_Odf[kMaxEntries][kEntryBytes];
#include "start_kit_load.inc"
}
int main() {
    try {
        pilotAdapterReady=false;
        Check(!::Load(true) && Mission==nullptr && missionStart.open==0,"new game rejects a missing pilot steering adapter before simulation");
        Check(!::Load(false) && routeCursor==0,"save/join rejects a missing pilot adapter before reading state");
        pilotAdapterReady=true;
        for(bool instant:{false,true}) {
            Reset();Mission=new Router(instant);botKillMessages=false;wreckDead=0;
            const int priorStreams=preparedOrderStreams;
            const int priorLaserRockets=preparedLaserRockets;
            const int priorCrosshairSharp=preparedCrosshairSharp;
            const int priorMarkers=preparedMarkers;
            const int priorPilotSteering=preparedPilotSteering;
            const int priorHostPolicy=preparedHostPolicy;
            Check(::Load(true)&&botKillMessages,"new mission did not subscribe to AI death callbacks");
            Check(preparedHostPolicy==priorHostPolicy+1&&hostPolicyAtLoad==preparedHostPolicy,
                "new mission Load must prepare host policy once before its delegate");
            Check(preparedMarkers==priorMarkers+1,"Load without InitialSetup did not prepare the local command marker");
            Check(preparedOrderStreams==priorStreams+1,"Load without InitialSetup did not prepare native MPI command history");
            Check(preparedLaserRockets==priorLaserRockets+1,"Load without InitialSetup did not prepare the laser rocket adapter");
            Check(preparedCrosshairSharp==priorCrosshairSharp+1,"Load without InitialSetup did not prepare the crosshair sharp sampler");
            Check(preparedPilotSteering==priorPilotSteering+1,"Load without InitialSetup did not require the pilot steering adapter");
            Check(registeredDamage&&registeredBullet&&registeredPickup&&registeredChat,"new map did not subscribe to extended callbacks");
            static int shotSnapshots=0;const int previousShots=shotSnapshots;
            vrv::combat::Hooks().shot=[](int,const char*,float){++shotSnapshots;};
            const Matrix shotMatrix={};const Vector shotVelocity={};
            registeredBullet(1,shotMatrix,shotVelocity,1,2,"ord");Check(shotSnapshots==previousShots+1,"actual subscribed shot bridge reaches cosmetic snapshot observer");
            cosmeticWorld=1;registeredBullet(1,shotMatrix,shotVelocity,1,2,"ord");cosmeticWorld=0;
            Check(shotSnapshots==previousShots+1,"prediction-world shot bridge does no cosmetic work");vrv::combat::Hooks()=vrv::combat::Observers();
            if(botKillMessages) ::ObjectKilled(123,7);
            Check(wreckDead==123,"AI death did not reach the wreck callback");
            Check(waveDead==123,"AI death did not reach the explosion wave");
            Check(Mission->Save(false),"death callback reload fixture did not save");
            delete Mission;Mission=nullptr;botKillMessages=false;wreckDead=0;routeCursor=0;
            registeredDamage=nullptr;registeredBullet=nullptr;registeredPickup=nullptr;registeredChat=nullptr;
            Check(::Load(false)&&botKillMessages&&kind==(instant?2:1),"restored mission lost AI death callbacks");
            Check(preparedHostPolicy==priorHostPolicy+2&&hostPolicyAtLoad==preparedHostPolicy,
                "restored mission Load must prepare host policy once before its delegate");
            Check(missionStart.open==0,"Load left its start timing open");
            Check(registeredDamage&&registeredBullet&&registeredPickup&&registeredChat,"saved or network Load without InitialSetup lost extended callbacks");
            DAMAGE damage;registeredDamage(0,1,"test",damage);registeredChat(2,10,"message");
            Check(damage.value==kind&&seenChat==kind,"restored native callback does not reach the selected saved delegate");
            if(botKillMessages) ::ObjectKilled(456,7);
            Check(wreckDead==456,"restored AI death did not reach the wreck callback");
            Check(waveDead==456,"restored AI death did not reach the explosion wave");
            delete Mission;Mission=nullptr;
        }
        for(bool instant:{false,true}) {
            Reset();Router original(instant);
            Check(original.Save(false),"save failed");
            const auto records=routeRecords;
            Check(records.size()==(instant?3u:2u),"route envelope changed Strategy record layout");
            for(bool staleSelection:{false,true}) {
                routeRecords=records;routeCursor=0;
                Router restored(staleSelection);restored.SetWorld(2);restored.InitialSetup();
                Check(restored.Load(false)&&kind==(instant?2:1),"save route followed stale shell selection");
                Check(routeCursor==records.size(),"save route shifted the typed record stream");
                Check(seenWorld==2,"saved delegate lost world binding");
                restored.ProcessCommand(77);restored.ChatMessageSent(3,10,"text");DAMAGE damage;restored.PreDamage(0,1,"",damage);
                Check(seenCommand==(instant?2:1)&&seenChat==seenCommand&&damage.value==seenCommand,"callbacks reached wrong saved delegate");
                Check(restored.NativeCommandKey(0)&&seenCommand==(instant?200:100),"producer toggle reaches the selected native mission delegate");
                Check(restored.NativeCommandKey(7)&&seenCommand==(instant?207:107),"native tactical keyboard input reaches the selected native mission delegate");
                restored.PostRun();Check(seenPostRun==(instant?2:1),"PostRun did not reach the selected mission release hook");
            }
            routeRecords=records;routeCursor=0;network=true;Router networkLoad(false);
            Check(networkLoad.Load(false)!=instant,"network accepted an IA state or rejected legacy Strategy");
        }
        for(int count:{0,1,2,32}) {
            Reset();int payload=1000+count;Write(&count,1);Write(&payload,1);Router legacy(true);
            Check(legacy.Load(false)&&kind==1&&routeCursor==2,"legacy Strategy count was discarded or reread");
        }
        for(int invalid:{-1,-1448236592,33,1000000}) {
            Reset();Write(&invalid,1);Router corrupt(true);
            Check(!corrupt.Load(false),"unknown route header accepted");
        }
        Reset();Router empty(false);Check(!empty.Load(false),"empty stream accepted");
        Reset();Router native(true);Check(native.Save(false),"native control save failed");const auto saved=routeRecords;
        for(size_t length=0;length<saved.size();++length) {
            routeRecords.assign(saved.begin(),saved.begin()+length);routeCursor=0;Router truncated(false);
            Check(!truncated.Load(false),"truncated IA envelope or payload accepted");
        }
        routeRecords=saved;int badVersion=2;std::memcpy(routeRecords[1].bytes.data(),&badVersion,sizeof(int));routeCursor=0;
        Router unknownVersion(false);Check(!unknownVersion.Load(false),"unknown version accepted");
        for(size_t fail=0;fail<3;++fail) {
            Reset();writeLimit=fail;Router noSpace(true);Check(!noSpace.Save(false),"failed envelope/payload write accepted");
        }
        for(bool instant:{false,true}) {
            Reset();Router fresh(instant);
            Check(fresh.Load(true)&&kind==(instant?2:1)&&routeCursor==0,"new BZN consumed saved-state records");
            Check(fresh.Save(true)&&routeRecords.empty(),"map save gained a runtime envelope");
        }
        // Execute the actual StartKit reader with a prefetched typed count and
        // with its original direct stream entry; both consume identical bytes.
        for(int count:{0,2,32}) {
            for(bool prefetched:{false,true}) {
                Reset();Write(&count,1);
                for(int i=0;i<count;++i) routeRecords.push_back({false,std::vector<char>(64,static_cast<char>('a'+i%26))});
                int first=0;if(prefetched) Check(Read(&first,1),"count prefetch failed");
                StartKit::Load(false,prefetched?&first:nullptr);
                Check(StartKit::s_Count==count&&routeCursor==routeRecords.size(),"actual StartKit stream alignment changed");
                for(int i=0;i<count;++i) Check(StartKit::s_Odf[i][63]=='a'+i%26,"actual StartKit entry bytes changed");
            }
        }
        std::cout<<"PASS: "<<checks<<" native saved-route and legacy stream checks\n";return 0;
    } catch(const std::exception& error) {std::cerr<<error.what()<<'\n';return 1;}
}
