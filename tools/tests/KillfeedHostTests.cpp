#define NOMINMAX
#include <Windows.h>
#include "KillfeedHost.h"
#include "KillfeedUi.h"
#include "CrosshairSize.h"
#include "KillfeedSprites.h"
#include "SettingsLayoutChecks.h"
#include "GamePrefsHost.h"
#include "WorkshopBootstrap.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <process.h>
namespace fs=std::filesystem;
using Handle=int;
enum ObjectInfoType {Get_CFG,Get_GOClass,Get_ODF,Get_Weapon0ODF=10};
struct Unit {std::string odf="ivtank",name="AI Tank",cls="CLASS_WINGMAN";bool human=false,person=false,building=false;std::array<std::string,5> weapons{};};
static Unit units[16];static bool mockNetwork=false,validViewport=true,mountFails=false;static int world=0,checks=0,mounts=0,sets=0;
static double mockTime=10;static fs::path testProfile;static std::string catalog,mounted;static std::map<std::string,int> integers;static std::map<std::string,std::string> strings;static std::set<std::string> active;
static int selectedPack=1,selectedTint=0,sheetReads=0,cachedExecutions=0;static bool missingSheet=false;static std::map<std::string,std::string> mountedFiles;
namespace vrv {namespace crosshair {
std::string ReticleStyle(){return std::to_string(selectedPack)+":"+std::to_string(selectedTint);}
bool ReticleSheet(const std::string&,Picture&out){++sheetReads;if(missingSheet)return false;out.w=out.h=selectedPack==1?512:256;out.rgba.assign(static_cast<size_t>(out.w)*out.h*4,static_cast<uint8_t>(selectedPack+selectedTint));return true;}
}}
int GetCurWorld(){return world;}double GetTime(){return mockTime;}bool IsNetworkOn(){return mockNetwork;}
int GetLocalPlayerTeamNumber(){return 1;}int GetPlayerHandle(int){return 1;}
bool IsPlayer(int h){return h>0&&h<16&&units[h].human;}bool IsPerson(int h){return h>0&&h<16&&units[h].person;}
bool IsBuilding(int h){return h>0&&h<16&&units[h].building;}bool IsCraftButNotPerson(int h){return h>0&&h<16&&!units[h].person&&!units[h].building;}
const char*GetPlayerName(int h){return h>0&&h<16?units[h].name.c_str():nullptr;}
bool GetObjInfo(int h,ObjectInfoType type,char*out){if(h<=0||h>=16){out[0]=0;return false;}std::string value;if(type>=Get_Weapon0ODF&&type<Get_Weapon0ODF+5)value=units[h].weapons[type-Get_Weapon0ODF];else value=type==Get_GOClass?units[h].cls:units[h].odf;strcpy_s(out,64,value.c_str());return !value.empty();}
bool GetODFStringInherited(const char*odf,const char*,const char*key,char*out,size_t size,const char* = "GameObjectClass"){
    std::string value;if(!strcmp(odf,"gmini")){if(!strcmp(key,"ordName"))value="bolt";else if(!strcmp(key,"wpnCategory"))value="GUN";else if(!strcmp(key,"wpnName"))value="Minigun";else if(!strcmp(key,"wpnReticle"))value="gminigun";}
    else if(!strcmp(odf,"gatstab_c")||!strcmp(odf,"gplstab_c")){if(!strcmp(key,"ordName"))value="stab";else if(!strcmp(key,"wpnCategory"))value="CANN";else if(!strcmp(key,"wpnName"))value=odf;else if(!strcmp(key,"wpnReticle"))value=!strcmp(odf,"gatstab_c")?"gatstab":"gplstab";}
    else if(!strcmp(key,"unitName"))value="AI Tank";else if(!strcmp(key,"baseName"))value=odf;
    else if(!strcmp(key,"unitIcon")&&!strcmp(odf,"fvtank_vsr"))value="icon_fvtank.tga";
    strcpy_s(out,size,value.c_str());return !value.empty();}
bool DoesFileExist(const char*name){const std::string n=name;return n=="sprite.stb"||n=="vrv_killfeed_icons.txt"||n=="vrv_killfeed.cfg"||n=="icon_ivscout.dds"||n=="icon_ivtank.dds"||n=="icon_fvtank.dds"||n=="hp_gun.dds";}
bool LoadFile(const char*name,void*out,size_t&size){const auto bytes=!strcmp(name,"sprite.stb")?TestSprites():catalog;size=bytes.size();if(!out)return false;memcpy(out,bytes.data(),size);return true;}
std::string Clean(const char*n){return n&&n[0]=='|'?n+1:n?n:"";}
void IFace_Activate(const char*n){active.insert(Clean(n));}void IFace_Deactivate(const char*n){active.erase(Clean(n));}
bool IFace_IsActive(const char*n){return active.count(Clean(n))!=0;}
void IFace_Exec(const char*){}bool UseKillfeedFiles(const std::string&){++cachedExecutions;active.clear();return true;}int IFace_GetInteger(const char*n){return integers[n];}void IFace_SetInteger(const char*n,int v){integers[n]=v;}
void IFace_SetString(const char*n,const char*v){++sets;strings[n]=v;}
bool Vrv185GetHudViewport(int&l,int&t,int&r,int&b){l=100;t=40;r=1380;b=760;return validViewport;}
bool Vrv185IFaceSetPosition(const char*,int x,int y){return x>=0&&y>=0;}
float RuntimeHudScale(){return 1;}
bool RuntimeTargetViewRect(int&l,int&t,int&r,int&b){l=1040;t=50;r=1380;b=180;return true;}
bool MountKillfeedFiles(const std::map<std::string,std::string>&files,const std::string&cfg,int){++mounts;mounted=files.at(cfg);mountedFiles=files;active.clear();return !mountFails;}
namespace vrv {namespace profile {std::wstring Folder(){return testProfile.wstring();}} namespace gameprefs {bool Show(int){return true;}}}
void VrvLog(const char*,...){}
#include "killfeed_host_impl.inc"
using namespace vrv::killfeed;
namespace combat=vrv::combat;
static void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Killfeed host: %s\n",why);std::exit(1);}}
static combat::Kill Event(uint64_t life){combat::Kill k;k.lifetime=life;k.time=mockTime;k.confirmed=k.hostile=true;k.target=vrv::hitmarker::kCOMBAT;k.killer={1,true,true,true,1};k.victim={2,false,false,false,6};return k;}
int main(int argc,char**argv){if(argc<2||argc>3)return 2;{std::ifstream in(argv[1]);catalog=std::string(std::istreambuf_iterator<char>(in),{});}
    testProfile=fs::temp_directory_path()/("VRV-killfeed-host-"+std::to_string(_getpid()));fs::create_directories(testProfile);
    units[1].odf="ivscout";units[1].human=true;units[1].name="Owner";units[1].weapons[0]="gmini";units[3].odf="bolt";
    Begin();Check(S().started&&!S().settings.On(Enabled)&&!combat::Listening(),"default OFF registers no cosmetic subscribers");
    CheckSettingsLayout(PanelConfig(),PanelButtons(),Check);
    Open();
    for(int section=0;section<PageCount;++section){S().section=section;const auto rows=PanelRows();
        for(int i=0;i<14;++i)for(const char *side:{"Minus","Plus"})active.insert("VrvKillfeedSettings."+std::string(side)+std::to_string(i));
        for(size_t row=0;row<rows.size();++row){const auto before=Save(S().settings);const auto queued=S().preview.rows.size();
            Click(40,30+static_cast<int>(row)*18,820,420);
            Check(S().row==static_cast<int>(row),"label click selects the actual Killfeed row");
            Check(!strings["vrv.kf.help0"].empty()&&!strings["vrv.kf.defaults"].empty(),"every Killfeed row explains its meaning and reset scope");
            Check(Save(S().settings)==before&&S().preview.rows.size()==queued,"reading help changes no settings or previews");}
        for(int i=0;i<14;++i)for(const char *side:{"Minus","Plus"})
            Check((active.count("VrvKillfeedSettings."+std::string(side)+std::to_string(i))!=0)==(i<(int)rows.size()),"only populated Killfeed rows expose edit buttons");}
    Hide();S().section=0;
    units[5].odf="fvtank_vsr.odf:6";
    Check(Capture(5).known&&Capture(5).craft=="fvtank_vsr"&&Capture(5).craftIcon==S().icons.Find("craft.fvtank")&&Capture(5).craftIcon!=0,"native factory/restored team suffix retains actual craft and inherited icon");
    units[1].odf="ivscout.odf:1";units[1].weapons[0]="gmini.odf:1";
    Check(AtShot(1,"bolt").craftIcon==S().icons.Find("craft.ivscout")&&AtShot(1,"bolt").reticle=="gminigun","native decorated craft and weapon names retain the matching shot reticle");
    units[2].odf="ivtank.odf:6";
    units[5].odf="fvtank_vsr";
    Check(Capture(5).craftIcon==S().icons.Find("craft.fvtank")&&Capture(5).craftIcon!=0,"VSR variant uses inherited native unitIcon without guessing its ODF suffix");
    Check(Value(Position)=="Upper right (below target view)","position setting explains its actual native placement");
    S().settings.Set(Position,1);Check(Value(Position)=="Upper left","explicit saved left position remains supported");S().settings.Set(Position,0);
    S().settings.Set(Enabled,1);SyncHooks();Check(combat::Listening(),"Master registers shared subscriber");
    combat::Shot(1,"bolt.odf:1",3);units[1].odf="ivtank";mockTime=11;combat::Ordnance(1,2,"bolt.odf:1");combat::Damage(1,2,3,10);
    auto kill=Event(1);combat::Publish(kill,2,1);Check(S().queue.rows.size()==1,"production confirmed event reaches queue");
    Check(S().queue.rows[0].killer.craft=="ivscout"&&S().queue.rows[0].killer.weapon=="Minigun","production shot adapter retains original vehicle/weapon");
    combat::Publish(kill,2,1);Check(S().queue.rows.size()==1,"production subscriber deduplicates engine callbacks");
    mockTime=11.2;Update();Check(mounts==1&&mounted.find("icon_ivscout.tga")!=std::string::npos,"HUD mounts indexed native-icon tree");
    Check(strings["vrv.kf.killer0"]=="Owner"&&strings["vrv.kf.victim0"]=="AI Tank","actual event metadata reaches IFace variables");
    Check(S().queue.rows[0].killer.reticle=="gminigun"&&active.count("VrvKillfeed.R0P3.Ret2"),"shot-time weapon reticle reaches the real render branch");
    Check(active.count("VrvKillfeed.R0P3.K"+std::to_string(S().icons.Find("craft.ivscout")))&&active.count("VrvKillfeed.R0P3.V"+std::to_string(S().icons.Find("craft.ivtank"))),"native decorated killer and victim select real image controls alongside the weapon reticle");
    Check(!active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("category.gun"))),"reticle replaces the category icon instead of stacking over it");
    Check(mounted.find("Image(\"vrv_kfr1_ir_cann.dds\",128,128,256,256)")!=std::string::npos,"logical native sprite coordinates scale to actual selected-sheet texels");
    const int writes=sets,reads=sheetReads;for(int i=0;i<50;++i)Update();Check(sets==writes&&mounts==1&&sheetReads==reads,"steady display has no repeated UI writes or texture decoding");
    selectedPack=2;Update();Check(mounts==2&&S().queue.rows.size()==1&&active.count("VrvKillfeed.R0P3.Ret2"),"changing selected Crosshairs rebuilds existing rows without losing event history");
    Check(mounted.find("Image(\"vrv_kfr2_ir_cann.dds\",64,64,128,128)")!=std::string::npos&&mountedFiles.at("vrv_kfr2_ir_cann.dds")[148]==2,"new selection supplies both new pixels and matching crop dimensions");
    selectedTint=1;Update();Check(mounts==3&&mountedFiles.at("vrv_kfr3_ir_cann.dds")[148]==3&&S().queue.rows.size()==1,"reticle tint change refreshes the same event with selected coloured pixels");
    S().settings.Set(WeaponReticle,0);S().dirty=true;Update();Check(active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("category.gun"))),"turning off reticles restores the normal weapon icon");
    S().settings.Set(WeaponReticle,1);S().dirty=true;missingSheet=true;Update();Check(active.count("VrvKillfeed.R0P3.W0")&&strings["vrv.kf.cause0"].empty(),"missing selected sheet uses the neutral reticle without question-mark text");missingSheet=false;
    units[1].weapons[0]="gatstab_c";Check(AtShot(1,"stab").reticle=="gatstab","inherited weapon reticle identifies AT-Stab without ODF-name guessing");
    units[1].weapons[1]="gplstab_c";Check(AtShot(1,"stab").reticle.empty(),"shared ordnance ambiguity never selects one weapon's reticle");units[1].weapons[0]="gmini";units[1].weapons[1].clear();
    validViewport=false;Update();Check(!active.count("VrvKillfeed"),"unknown viewport hides HUD");validViewport=true;
    integers["options.entered"]=1;Update();Check(!active.count("VrvKillfeed"),"Esc menu hides HUD");integers["options.entered"]=0;
    units[4].cls="CLASS_SCRAP";combat::Publish(Event(2),4,1);Check(S().queue.rows.size()==1,"scrap collection callback is not a combat kill");
    world=1;combat::Publish(Event(3),2,1);Check(S().queue.rows.size()==1,"prediction replay cannot render");world=0;
    Reset();mockNetwork=true;combat::Publish(Event(4),2,1);Check(S().queue.rows.empty(),"mockNetwork AI confirmations fail closed");
    kill=Event(5);kill.victim={1,true,true,true,1};kill.killer={2,false,false,false,6};kill.humanDeath=true;combat::Publish(kill,1,2);
    Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.name=="Unknown cause"&&S().queue.rows[0].killer.craftIcon==0,"own mockNetwork death hides private attacker equipment and AI identity");mockNetwork=false;
    mockTime=12;Reset();S().section=6;auto rows=PanelRows();int preview=-1;for(size_t i=0;i<rows.size();++i)if(rows[i].action=="preview")preview=static_cast<int>(i);
    combat::Publish(Event(900),2,1);Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.craftIcon==S().icons.Find("craft.ivtank")&&S().queue.rows[0].killer.craftIcon!=0,"missing weapon evidence retains the confirmed killer craft instead of a question mark");
    Reset();
    units[3].odf="bolt.odf:6";combat::Shot(1,"bolt",3);combat::Damage(1,2,3,10);combat::Publish(Event(901),2,1);
    Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.reticle=="gminigun","decorated native damage source resolves its actual recorded weapon without an ordnance callback");
    units[3].odf="bolt";Reset();
    S().settings.Set(Enabled,0);SyncHooks();Action(preview,1);Check(S().preview.rows.size()==1&&S().queue.rows.empty()&&!combat::Listening(),"preview isolated from real events and Master");
    mockTime=12.2;Update();Check(strings["vrv.kf.killer0"].find("PREVIEW")!=std::string::npos,"preview unmistakably labelled");
    Open();Check(Shown(),"settings entry opens existing generated subpanel");Keyboard({});vrv::hudtune::Keys keys={};keys.toggle=true;Keyboard(keys);Check(!Shown(),"Ctrl+. closes subpanel without taking gameplay input");
    S().section=0;Action(0,1);Check(S().settings.On(Enabled)&&combat::Listening(),"settings Master enables independently");
    Settings saved;Check(Load(Read(S().folder/L"settings.txt"),saved)&&saved.On(Enabled),"production settings saved atomically");
    S().dirty=true;mountFails=true;mockTime=13;auto e=Event(10);combat::Publish(e,2,1);Update();const int failedAttempts=mounts;Update();Update();Check(mounts==failedAttempts,"failed runtime mount does not retry every frame");mountFails=false;
    S().settings.Set(Enabled,1);S().settings.Set(Rows,9);S().settings.Set(Slide,10);S().section=5;ResetDefaults(false);
    Check(S().settings[Slide]==0&&S().settings[Rows]==9&&S().settings.On(Enabled),"page reset keeps independent Killfeed appearance/scope settings");
    Click(240,385,820,420);Check(!S().settings.On(Enabled)&&S().settings[Rows]==5&&!combat::Listening(),"visible global reset restores safe defaults and unregisters listener");
    Settings resetSaved;Check(Load(Read(S().folder/L"settings.txt"),resetSaved)&&!resetSaved.On(Enabled),"global reset persists across restart");
    S().settings.Set(Enabled,1);SaveNow();Entry loading;loading.event=Event(20);S().queue.Push(loading,S().settings);Begin();
    Check(S().settings.On(Enabled)&&S().queue.rows.empty()&&combat::Listening(),"actual load/reinitialize restores settings and clears ephemeral rows");
    mockTime=20;Entry fitEntry;fitEntry.event=Event(1001);fitEntry.killer.name="Owner";fitEntry.victim.name="AI Tank";fitEntry.killer.reticle="gminigun";
    S().queue.Push(fitEntry,S().settings);mockTime=20.2;Update();const int firstFitMount=mounts,firstFitReads=sheetReads;
    S().queue.rows[0].killer.name="Longer Owner Name";Update();
    Check(mounts==firstFitMount+1&&sheetReads==firstFitReads&&mountedFiles.size()==1,"auto-fit changes only CFG and reuses indexed reticle textures");
    S().queue.rows[0].killer.name="Owner";const int cachedBefore=cachedExecutions;Update();
    Check(mounts==firstFitMount+1&&cachedExecutions==cachedBefore+1,"returning to an earlier width reuses its bounded indexed configuration");
    for(int k=1;k<=32;k+=4)for(int v=1;v<=32;v+=4){S().queue.rows[0].killer.name=std::string(k,'K');S().queue.rows[0].victim.name=std::string(v,'V');Update();}
    Check(S().hudCache.size()<=64&&!S().buildFailed&&sheetReads==firstFitReads,"all name buckets remain bounded without reexporting images");
    Check(NativeOdfId("BOLT.ODF:6")=="bolt"&&NativeOdfId("../bolt.odf").empty()&&NativeOdfId(std::string(64,'a').c_str()).empty(),"ordnance normalization is bounded and preserves strict safe IDs");
    auto &ownEvent=S().queue.rows[0].event;
    ownEvent.killer.local=false;S().signature.clear();Update();Check(!active.count("VrvKillfeed.R0P3.OwnBorder"),"production renderer hides own outline on other actors");
    ownEvent.killer.local=true;S().signature.clear();Update();Check(active.count("VrvKillfeed.R0P3.OwnBorder"),"production renderer highlights a confirmed local kill");
    S().settings.Set(OwnHighlight,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.OwnBorder"),"turning off own outline keeps the row but hides the border");
    S().settings.Set(OwnHighlight,1);S().settings.Set(OwnOpacity,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.OwnBorder"),"own outline opacity zero is respected by the actual renderer");
    S().settings.Set(OwnOpacity,100);S().dirty=true;Update();Check(active.count("VrvKillfeed.R0P3.OwnBorder"),"own outline can be restored without another kill");
    ownEvent.suicide=true;S().signature.clear();Update();Check(!active.count("VrvKillfeed.R0P3.OwnBorder"),"production renderer excludes self kills from own-frag highlight");
    Release();Check(!combat::Listening()&&!S().started,"release unregisters its subscribers");
    // Test root is allocated here, never an operator path.
    const auto resolvedProfile=fs::absolute(testProfile).lexically_normal();
    Check(fs::equivalent(resolvedProfile.parent_path(),fs::temp_directory_path())&&!fs::is_symlink(resolvedProfile)&&resolvedProfile.filename().wstring().find(L"VRV-killfeed-host-")==0,"cleanup remains in allocated test root");fs::remove_all(resolvedProfile);
    std::printf("PASS: %d production Killfeed host checks\n",checks);
}
