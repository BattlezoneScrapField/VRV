#include "RuntimeFx.h"
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cstring>
#include <sstream>
static int assertionCount=0;
static void Check(bool value,const char* why) {++assertionCount;if(!value){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static bool network=true;
static std::map<std::string,std::string> resources;
static std::vector<std::string> loaded;
struct CachedODFInfo {bool exists=true;char buildItems[16][64]={};};
static CachedODFInfo base;
static bool IsNetworkOn() {return network;}
static bool DoesFileExist(const char* name) {return resources.count(name)!=0;}
static void PreloadODF(const char* name) {loaded.push_back(name);}
static void PreloadAudioMessage(const char*) {}
static const char* GetVarItemStr(const char* name) {return std::strstr(name,"svar8")?"checks.odf":"ivrecy";}
static bool OpenODF(const char* name) {return DoesFileExist(name);}
static void CloseODF(const char*) {}
static int GetODFString(const char*,const char*,const char* key,size_t size,char* item) {
    strcpy_s(item,size,!std::strcmp(key,"Check1")?"ivscout":"");return item[0]?1:0;
}
static const CachedODFInfo* GetCachedODFInfo(const char*) {return &base;}
[[maybe_unused]] static std::string ReadResource(const std::string& name) {return resources.at(name);}
static void VrvLog(const char*,...) {}
#include "preload.inc"
static bool Loaded(const char* name) {return std::find(loaded.begin(),loaded.end(),name)!=loaded.end();}
static void Reset() {
    resources={{"checks.odf",""},{"vrv_wreck_ivscout.odf",""},{"vrv_wreck_fvscout_vsr.odf",""},
        {"vrv_wreck_ivfactory_only_variant.odf",""},{"vrv_preload_jet_isdf.odf",""}};
    loaded.clear();network=true;
}
int main() {
    Reset();
    resources["vrv_runtime_preload.list"]="VRV_PRELOAD1\nvrv_preload_jet_isdf.odf\nvrv_wreck_fvscout_vsr.odf\nvrv_wreck_ivfactory_only_variant.odf\nvrv_wreck_ivscout.odf\n";
    PreloadAssets();
    Check(Loaded("vrv_wreck_fvscout_vsr") && Loaded("vrv_wreck_ivfactory_only_variant"),"every projected wreck preloads even when absent from checks and build lists");
    Check(loaded.size()==4,"each declared wreck and carrier preloads once");
    // A new projection replaces the inventory; no DLL-global list survives.
    resources["vrv_runtime_preload.list"]="VRV_PRELOAD1\r\nvrv_wreck_ivscout.odf\r\n";loaded.clear();PreloadAssets();
    Check(loaded.size()==1 && Loaded("vrv_wreck_ivscout"),"repeated mission reads only its mounted inventory");
    for(const auto& bad:{"WRONG\nvrv_wreck_ivscout.odf\n","VRV_PRELOAD1\n../vrv_wreck_ivscout.odf\n",
        "VRV_PRELOAD1\nordinary.odf\n","VRV_PRELOAD1\nvrv_wreck_missing.odf\n",
        "VRV_PRELOAD1\nvrv_wreck_ivscout.odf\nvrv_wreck_missing.odf\n"}) {
        loaded.clear();resources["vrv_runtime_preload.list"]=bad;
        bool rejected=false;try {PreloadAssets();} catch(const std::exception&) {rejected=true;}
        Check(rejected && loaded.empty(),"invalid or missing entries refuse before any declared object is cached");
    }
    Reset();PreloadAssets();
    Check(Loaded("vrv_wreck_ivscout") && Loaded("vrv_preload_jet_isdf"),"old bundles retain check-list and effect-carrier fallback");
    network=false;loaded.clear();PreloadAssets();Check(loaded.empty(),"offline game avoids the network preload inventory");
    for(bool online:{false,true}) {
        Reset();network=online;
        for(const char* name:{"vrv_nativejet_carrier.odf","vrv_aplmsl.odf","vrv_free_servicepod.odf",
                             "vrv_glmsl.odf","vrv_lmsl.odf"})resources[name]="";
        PreloadAssets();
        Check(!Loaded("vrv_glmsl") && !Loaded("vrv_lmsl"),"weapon and ordnance leaves are never preloaded as game objects");
        Check(Loaded("vrv_nativejet_carrier") && Loaded("vrv_aplmsl"),"valid game-object carriers still warm the jet and laser weapon chain");
        Check(Loaded("vrv_free_servicepod"),"the generated service pod is warm before its first simulation-time build");
    }
    Reset();
    const auto manifest=vrv::runtime::ProjectPreloadList(resources);
    Check(manifest=="VRV_PRELOAD1\nvrv_preload_jet_isdf.odf\nvrv_wreck_fvscout_vsr.odf\nvrv_wreck_ivfactory_only_variant.odf\nvrv_wreck_ivscout.odf\n",
        "runtime projection emits every owned wreck and carrier, sorted, without ordinary assets");
    Check(vrv::runtime::ProjectPreloadList({})=="VRV_PRELOAD1\n","empty projection has a valid empty inventory");
    resources["vrv_wreck_../outside.odf"]="";
    bool refused=false;try {vrv::runtime::ProjectPreloadList(resources);} catch(const std::exception&) {refused=true;}
    Check(refused,"projection never emits an unsafe resource name");
    std::printf("PASS: %d complete native Workshop preload checks.\n",assertionCount);
}
