#define NOMINMAX
#include <Windows.h>
#include "KillfeedHost.h"
#include "KillfeedUi.h"
#include "CrosshairSize.h"
#include "KillfeedSprites.h"
#include "SettingsLayoutChecks.h"
#include "GamePrefsHost.h"
#include "WorkshopBootstrap.h"
#include "PresentationDiskCache.h"
#include "MeshFixture.h"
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
struct Unit {std::string odf="ivtank",name="AI Tank",cls="CLASS_WINGMAN";bool human=false,person=false,building=false;std::array<std::string,5> weapons{};int team=2;bool noCraft=false;};
static Unit units[16];static bool mockNetwork=false,validViewport=true,mountFails=false;static int world=0,checks=0,mounts=0,sets=0;
static std::map<std::string,std::map<std::string,std::string>> nativeOdfs;
static int definitionReads=0;
static bool stockWarmup=false;
static std::map<std::string,std::string> iconDependencies;
static double mockTime=10;static fs::path testProfile;static std::string catalog,mounted;static std::map<std::string,int> integers;static std::map<std::string,std::string> strings;static std::set<std::string> active;
static int selectedPack=1,selectedTint=0,sheetReads=0,cachedExecutions=0;static bool missingSheet=false,reticleStyleReady=true;static std::map<std::string,std::string> mountedFiles,everMounted;
static std::map<std::string,std::pair<int,int>> positions;
static float mockHudScale=1;
namespace vrv {namespace crosshair {
std::string ReticleStyle(){return reticleStyleReady?std::to_string(selectedPack)+":"+std::to_string(selectedTint):std::string();}
bool ReticleSheetSourceSignature(const std::string&name,std::string&outSig){if(missingSheet||!reticleStyleReady)return false;outSig="stub:"+name+":"+std::to_string(selectedPack)+":"+std::to_string(selectedTint);return true;}
bool ReticleSheet(const std::string&,Picture&out){++sheetReads;if(missingSheet)return false;out.w=out.h=selectedPack==1?512:256;out.rgba.assign(static_cast<size_t>(out.w)*out.h*4,static_cast<uint8_t>(selectedPack+selectedTint));return true;}
}}
int GetCurWorld(){return world;}double GetTime(){return mockTime;}bool IsNetworkOn(){return mockNetwork;}
int GetLocalPlayerTeamNumber(){return 1;}int GetPlayerHandle(int){return 1;}
int GetTeamNum(int h){return h>0&&h<16?units[h].team:0;}bool IsPlayer(int h){return h>0&&h<16&&units[h].human;}bool IsPerson(int h){return h>0&&h<16&&units[h].person;}
bool IsBuilding(int h){return h>0&&h<16&&units[h].building;}bool IsCraftButNotPerson(int h){return h>0&&h<16&&!units[h].person&&!units[h].building&&!units[h].noCraft;}
const char*GetPlayerName(int h){return h>0&&h<16?units[h].name.c_str():nullptr;}
bool GetObjInfo(int h,ObjectInfoType type,char*out){if(h<=0||h>=16){out[0]=0;return false;}std::string value;if(type>=Get_Weapon0ODF&&type<Get_Weapon0ODF+5)value=units[h].weapons[type-Get_Weapon0ODF];else value=type==Get_GOClass?units[h].cls:units[h].odf;strcpy_s(out,64,value.c_str());return !value.empty();}
static std::string nativeSourceName;
bool Vrv185GetEntityOdf(int h,char*out,size_t capacity){if(h==3&&!nativeSourceName.empty()){strcpy_s(out,capacity,nativeSourceName.c_str());return true;}return GetObjInfo(h,Get_ODF,out);}
bool GetODFStringInherited(const char*odf,const char*,const char*key,char*out,size_t size,const char* = "GameObjectClass"){
    ++definitionReads;
    std::string value;if(nativeOdfs.count(odf)&&nativeOdfs[odf].count(key))value=nativeOdfs[odf][key];
    else if(!strcmp(odf,"gmini")){if(!strcmp(key,"ordName"))value="bolt";else if(!strcmp(key,"wpnCategory"))value="GUN";else if(!strcmp(key,"wpnName"))value="Minigun";else if(!strcmp(key,"wpnReticle"))value="gminigun";}
    else if(!strcmp(odf,"gatstab_c")||!strcmp(odf,"gplstab_c")){if(!strcmp(key,"ordName"))value="stab";else if(!strcmp(key,"wpnCategory"))value="CANN";else if(!strcmp(key,"wpnName"))value=odf;else if(!strcmp(key,"wpnReticle"))value=!strcmp(odf,"gatstab_c")?"gatstab":"gplstab";}
    else if(!strcmp(key,"unitName"))value="AI Tank";else if(!strcmp(key,"baseName"))value=odf;
    else if(!strcmp(key,"unitIcon")&&!strcmp(odf,"fvtank_vsr"))value="icon_fvtank.tga";
    strcpy_s(out,size,value.c_str());return !value.empty();}
bool DoesFileExist(const char*name){const std::string n=name;return iconDependencies.count(n)||(stockWarmup&&(n=="ibrecy.odf"||n=="ibpgen.odf"))||n=="sprite.stb"||n=="vrv_killfeed_icons.txt"||n=="vrv_killfeed.cfg"||n=="icon_ivscout.dds"||n=="icon_ivtank.dds"||n=="icon_fvtank.dds"||n=="hp_gun.dds"||n=="hp_special.dds"||n=="icon_ivbomb.dds"||n=="icon_ibgtow.dds"||n=="icon_fbspir.dds"||n=="icon_evturr.dds"||n=="icon_cvpack.dds"||n=="cbrecy00.msh"||n=="ibpgen00.msh"||n=="broken.msh";}
static int meshReads=0;
bool LoadFile(const char*name,void*out,size_t&size){if(!strcmp(name,"cbrecy00.msh")||!strcmp(name,"ibpgen00.msh")||!strcmp(name,"broken.msh")){const auto mesh=!strcmp(name,"broken.msh")?std::string(200,'x'):meshfixture::Sample();size=mesh.size();if(!out){++meshReads;return false;}memcpy(out,mesh.data(),size);return true;}
    if(const auto dependency=iconDependencies.find(name);dependency!=iconDependencies.end()){
        size=dependency->second.size();if(!out)return false;memcpy(out,dependency->second.data(),size);return true;}
    const auto bytes=!strcmp(name,"sprite.stb")?TestSprites()+TestSprite("gmitsmin","ir_cann",0,64,32,32)+TestSprite("gproxmin","ir_cann",32,64,32,32)+TestSprite("gion","sr_cann",0,64,32,32):catalog;size=bytes.size();if(!out)return false;memcpy(out,bytes.data(),size);return true;}
std::string Clean(const char*n){return n&&n[0]=='|'?n+1:n?n:"";}
static int activations=0,deactivations=0,rootActivations=0,leafActivations=0;
static bool IsLeaf(const std::string&n){return n.rfind("VrvKillfeed.R",0)==0&&std::count(n.begin(),n.end(),'.')==1;}
void IFace_Activate(const char*n){++activations;const auto c=Clean(n);if(c=="VrvKillfeed")++rootActivations;if(IsLeaf(c))++leafActivations;active.insert(c);}void IFace_Deactivate(const char*n){++deactivations;active.erase(Clean(n));}
// A row child (VrvKillfeed.RxPy.Name) is on screen.
static bool RowsShown(){for(const auto&n:active)if(n.rfind("VrvKillfeed.R",0)==0&&std::count(n.begin(),n.end(),'.')>=2)return true;return false;}
static bool ActivePrefix(const std::string&prefix){for(const auto&n:active)if(n.rfind(prefix,0)==0)return true;return false;}
bool IFace_IsActive(const char*n){return active.count(Clean(n))!=0;}
void IFace_Exec(const char*){}bool UseKillfeedFiles(const std::string&){++cachedExecutions;active.clear();return true;}int IFace_GetInteger(const char*n){return integers[n];}void IFace_SetInteger(const char*n,int v){integers[n]=v;}
void IFace_SetString(const char*n,const char*v){++sets;strings[n]=v;}
bool Vrv185GetHudViewport(int&l,int&t,int&r,int&b){l=100;t=40;r=1380;b=760;return validViewport;}
bool Vrv185IFaceSetPosition(const char*name,int x,int y){if(x<-32768||y<-32768||x>32768||y>32768)return false;positions[Clean(name)]={x,y};return true;}
float RuntimeHudScale(){return mockHudScale;}
bool RuntimeTargetViewRect(int&l,int&t,int&r,int&b){l=1040;t=50;r=1380;b=180;return true;}
bool MountKillfeedFiles(const std::map<std::string,std::string>&files,const std::string&cfg,int){++mounts;mounted=files.at(cfg);mountedFiles=files;for(const auto&file:files)everMounted[file.first]=file.second;active.clear();return !mountFails;}
namespace vrv {namespace profile {std::wstring Folder(){return testProfile.wstring();}} namespace gameprefs {bool Show(int){return true;}}}
void VrvLog(const char*,...){}
enum TEAMCOLOR_TYPE {TEAMCOLOR_TYPE_DEFAULT,TEAMCOLOR_TYPE_GAMEPREFS,TEAMCOLOR_TYPE_SERVER,TEAMCOLOR_TYPE_CURRENT};
enum {TeamOneRed=32,TeamOneGreen=96,TeamOneBlue=255,TeamSixRed=255,TeamSixGreen=32,TeamSixBlue=32};
static int teamColourReads=0,teamTwoGreen=255;
void GetFFATeamColor(TEAMCOLOR_TYPE,int team,int&r,int&g,int&b){++teamColourReads;r=g=b=0;
    if(team==1){r=TeamOneRed;g=TeamOneGreen;b=TeamOneBlue;}else if(team==6){r=TeamSixRed;g=TeamSixGreen;b=TeamSixBlue;}else if(team==2){r=32;g=teamTwoGreen;b=32;}}
#define VRV_PUBLIC_185 1
#include "killfeed_host_impl.inc"
using namespace vrv::killfeed;
namespace combat=vrv::combat;
static void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Killfeed host: %s\n",why);std::exit(1);}}
static combat::Kill Event(uint64_t life){combat::Kill k;k.lifetime=life;k.time=mockTime;k.confirmed=k.hostile=true;k.target=vrv::hitmarker::kCOMBAT;k.killer={1,true,true,true,1};k.victim={2,false,false,false,6};return k;}
// The controls of one Killfeed editor row: - and +, then the six big steps.
std::vector<std::string> KfRowControls(int i){std::vector<std::string> out={"VrvKillfeedSettings.Minus"+std::to_string(i),"VrvKillfeedSettings.Plus"+std::to_string(i)};
    for(int k=0;k<vrv::gameprefs::kEDITOR_STEPS;++k)out.push_back("VrvKillfeedSettings.Step"+std::to_string(vrv::gameprefs::EditorStepCode(i,k)));return out;}
int main(int argc,char**argv){if(argc<2||argc>3)return 2;{std::ifstream in(argv[1]);catalog=std::string(std::istreambuf_iterator<char>(in),{});}
    testProfile=fs::temp_directory_path()/("VRV-killfeed-host-"+std::to_string(_getpid()));fs::create_directories(testProfile);
    {
        const auto mesh=meshfixture::Sample();
        const auto dds=[](uint8_t red) {
            vrv::crosshair::Picture texture;
            texture.w=texture.h=1;texture.rgba={red,60,90,255};
            return vrv::meshicon::Dds(texture);
        };
        iconDependencies["body.material"]="[texture]\ndiffuse = fixture.dds\n";
        iconDependencies["fixture.dds"]=dds(255);
        std::string cold,warm,changed,replaced;
        bool hit=false;
        Check(MakeCachedMeshIcon(testProfile,"cache-test",mesh,cold,hit)&&!hit,"cold cache generates the mesh icon");
        Check(MakeCachedMeshIcon(testProfile,"cache-test",mesh,warm,hit)&&hit&&warm==cold,"warm cache returns the original DDS bytes");
        iconDependencies["fixture.dds"]=dds(10);
        Check(MakeCachedMeshIcon(testProfile,"cache-test",mesh,changed,hit)&&!hit&&changed!=cold,
            "a changed DDS invalidates an icon even when its mesh and material are unchanged");
        iconDependencies["body.material"]="[texture]\ndiffuse = substitute.dds\n";
        iconDependencies["substitute.dds"]=dds(255);
        Check(MakeCachedMeshIcon(testProfile,"cache-test",mesh,replaced,hit)&&!hit&&replaced==cold,
            "a material redirect invalidates the icon and uses the new diffuse texture");
        Check(std::distance(fs::directory_iterator(testProfile/L"meshcache-v2"),fs::directory_iterator())==1,
            "asset revisions replace one cache slot");
        iconDependencies.clear();
    }
    units[1].odf="ivscout";units[1].human=true;units[1].name="Owner";units[1].weapons[0]="gmini";units[3].odf="bolt";
    Begin();Check(S().started&&!S().settings.On(Enabled)&&!combat::Listening(),"default OFF registers no cosmetic subscribers");
    {   // T-639: one configuration per frame, made while the feed is empty. Rows
        // that appear, fade and expire with new name widths and new teams run no
        // further configuration and never re-show a parent (the engine then
        // re-activates every child of it).
        S().settings.Set(Enabled,1);S().settings.Set(AutoFit,1);S().settings.Set(FadeIn,.1);S().settings.Set(FadeOut,.4);S().settings.Set(Lifetime,5);S().dirty=true;
        mockTime=5;Update();
        Check(mounts==1&&S().queue.rows.empty()&&S().ready,"T-639: the Killfeed configuration is made before the first row, while the feed is empty");
        const char*const names[]={"Bo","AI Tank","Service Truck","A","Very Long Commander Name","Scout"};const int teams[]={1,2,6,1,2,6};
        const int roots=rootActivations,leaves=leafActivations;int busiest=0;
        for(int tick=0;tick<200;++tick){
            if(tick%20==0&&tick/20<6){const int i=tick/20;Entry row;row.event=Event(9000+static_cast<uint64_t>(i));row.event.killer.team=teams[i];row.event.victim.team=teams[(i+1)%6];
                row.killer.name=names[i];row.victim.name=names[5-i];S().queue.Push(row,S().settings);}
            mockTime+=.1;const int calls=activations+deactivations;Update();busiest=(std::max)(busiest,activations+deactivations-calls);}
        Check(mounts==1&&cachedExecutions==0,("T-639: rows appearing and expiring with new name widths and teams run no further configuration ("+std::to_string(mounts)+" mounts)").c_str());
        Check(rootActivations==roots&&leafActivations==leaves,"T-639: row changes never re-show the root or a row leaf");
        Check(busiest<=96,("T-639: one Killfeed tick toggles only the controls of the rows that changed ("+std::to_string(busiest)+")").c_str());
        Check(!RowsShown(),"T-639: expired rows leave nothing on screen");
        // The block made one texture generation (vrv_kfr1_*); later names count on.
        Release();Begin();mounts=0;cachedExecutions=0;active.clear();mockTime=10;
    }
    CheckSettingsLayout(PanelConfig(),PanelButtons(),Check);
    Open();
    for(int section=0;section<PageCount;++section){S().section=section;const auto rows=PanelRows();
        for(int i=0;i<14;++i)for(const auto &control:KfRowControls(i))active.insert(control);
        for(size_t row=0;row<rows.size();++row){const auto before=Save(S().settings);const auto queued=S().preview.rows.size();
            Click(40,30+static_cast<int>(row)*18,820,420);
            Check(S().row==static_cast<int>(row),"label click selects the actual Killfeed row");
            Check(!strings["vrv.kf.help0"].empty()&&!strings["vrv.kf.defaults"].empty(),"every Killfeed row explains its meaning and reset scope");
            Check(Save(S().settings)==before&&S().preview.rows.size()==queued,"reading help changes no settings or previews");}
        for(int i=0;i<14;++i){const auto controls=KfRowControls(i);for(size_t b=0;b<controls.size();++b)
            Check((active.count(controls[b])!=0)==(i<(int)rows.size()&&(b<2||NumberField(rows[i].field))),"only populated Killfeed rows expose edit buttons; only number rows the big steps");}}
    // T-649, T-609: every number takes -100 -50 -10 -5 +5 +10 +50 +100 steps; switches and choices do not.
    {const auto cfg=PanelConfig();for(const char *text:{"\"-100\"","\"-50\"","\"-10\"","\"-5\"","\"+5\"","\"+10\"","\"+50\"","\"+100\""}){size_t n=0;
         for(auto at=cfg.find(std::string("Text(")+text);at!=std::string::npos;at=cfg.find(std::string("Text(")+text,at+1))++n;Check(n==14,"every Killfeed row has the big step buttons");}
     Check(NumberField(Rows)&&NumberField(Width)&&NumberField(Opacity)&&NumberField(FadeIn)&&NumberField(NameLength),"Killfeed numbers take big steps");
     Check(!NumberField(Enabled)&&!NumberField(Preset)&&!NumberField(Position)&&!NumberField(EnemyColour)&&!NumberField(OwnColour)&&!NumberField(Font),"switches and named choices do not");
     Check(Value(FadeIn)=="0.1","Fade in seconds shows its number, not On/Off");
     const auto find=[](Field f){for(int s=0;s<PageCount;++s){S().section=s;const auto r=PanelRows();for(int i=0;i<(int)r.size();++i)if(r[i].field==f)return i;}return -1;};
     int row=find(Width);Action(row,1,50);Check(S().settings[Width]==470,"+50 adds fifty to the row width");
     Action(row,1,100);Check(S().settings[Width]==570,"+100 adds a hundred (T-609)");Action(row,-1,-100);Check(S().settings[Width]==470,"-100 takes it off");
     Action(row,-1,-10);Action(row,-1,-5);Check(S().settings[Width]==455,"-10 and -5 take their amounts off");
     for(int n=0;n<30;++n)Action(row,1,50);Check(S().settings[Width]==1200,"big steps stop at the upper limit");
     row=find(FadeIn);Action(row,1);Check(std::abs(S().settings[FadeIn]-0.15)<1e-9,"plain + on Fade in adds its 0.05 step instead of switching it to 1");
     Action(row,1,5);Check(S().settings[FadeIn]==1,"a big step on a short range stops at its limit");
     row=find(Rows);Action(row,-1,-50);Check(S().settings[Rows]==1,"Maximum rows stops at one");
     row=find(EnemyColour);const double colour=S().settings[EnemyColour];Action(row,1,10);Check(S().settings[EnemyColour]==colour,"a big step leaves a colour choice alone");
     ResetDefaults(true);}
    Hide();S().section=0;
    units[5].odf="fvtank_vsr.odf:6";
    Check(Capture(5).known&&Capture(5).craft=="fvtank_vsr"&&Capture(5).craftIcon==S().icons.Find("craft.fvtank")&&Capture(5).craftIcon!=0,"native factory/restored team suffix retains actual craft and inherited icon");
    units[1].odf="ivscout.odf:1";units[1].weapons[0]="gmini.odf:1";
    Check(AtShot(1,"bolt").craftIcon==S().icons.Find("craft.ivscout")&&AtShot(1,"bolt").reticle=="gminigun","native decorated craft and weapon names retain the matching shot reticle");
    {
        AtShot(1,"bolt");AtShot(5,"bolt");const int warmed=definitionReads;
        for(int shot=0;shot<1000;++shot){Check(AtShot(5,"bolt").craft=="fvtank_vsr","AI shot metadata remains correct without reopening its definition");const auto live=AtShot(1,"bolt");Check(live.craft=="ivscout" && live.reticle=="gminigun","a warmed burst retains its owner and weapon attribution");}
        Check(definitionReads==warmed,"a thousand warmed shots perform no inherited ODF reads");
        char missing[64]={};Check(!DefinitionText("missing_field_unit","GameObjectClass","noSuchField",missing,sizeof(missing)),"missing metadata lookup is recorded");
        const int misses=definitionReads;DefinitionText("missing_field_unit","GameObjectClass","noSuchField",missing,sizeof(missing));
        Check(definitionReads==misses && !missing[0],"negative metadata lookups are cached too");
        const bool wasHuman=units[1].human;const std::string oldName=units[1].name;units[1].human=true;units[1].name="Renamed live commander";
        Check(AtShot(1,"bolt").name=="Renamed live commander","cached definitions never freeze a live player name");
        units[1].human=wasHuman;units[1].name=oldName;
    }
    units[2].odf="ivtank.odf:6";
    units[5].odf="fvtank_vsr";
    Check(Capture(5).craftIcon==S().icons.Find("craft.fvtank")&&Capture(5).craftIcon!=0,"VSR variant uses inherited native unitIcon without guessing its ODF suffix");
    Check(Value(Position)=="Upper right (below target view)","position setting explains its actual native placement");
    S().settings.Set(Position,1);Check(Value(Position)=="Upper left","explicit saved left position remains supported");S().settings.Set(Position,0);
    S().settings.Set(Enabled,1);SyncHooks();Check(combat::Listening(),"Master registers shared subscriber");
    combat::Shot(1,"bolt.odf:1",3);units[1].odf="ivtank";mockTime=11;combat::Ordnance(1,2,"bolt.odf:1");combat::Damage(1,2,3,10);
    auto kill=Event(1);combat::Publish(kill,2,1);Check(S().queue.rows.size()==1,"production confirmed event reaches queue");
    Check(S().queue.rows[0].killer.craft=="ivscout"&&S().queue.rows[0].killer.weapon=="Minigun","production shot adapter retains original vehicle/weapon");
    combat::Shot(1,"unmapped_source",3);combat::Ordnance(1,6,"bolt");units[3].odf="unmapped_source";combat::Damage(1,6,3,10);
    const auto retainedMethod=S().attribution.Kill(6,1,mockTime);units[3].odf="bolt";
    Check(retainedMethod.reticle=="gminigun"&&retainedMethod.weapon=="Minigun","production source with only craft metadata preserves the actual recorded killing weapon sprite");
    combat::Publish(kill,2,1);Check(S().queue.rows.size()==1,"production subscriber deduplicates engine callbacks");
    mockTime=11.2;Update();Check(mounts==1&&mounted.find("icon_ivscout.tga")!=std::string::npos,"HUD mounts indexed native-icon tree");
    Check(teamColourReads>0&&mounted.find("KfN0P0\"){Foreground(0,32,96,255,")!=std::string::npos&&
        mounted.find("KfN5P1\"){Foreground(0,255,32,32,")!=std::string::npos,
        "row names use the current team colours of killer and victim, not the fixed amber palette");
    Check(strings["vrv.kf.killer0"]=="Owner"&&strings["vrv.kf.victim0"]=="AI Tank","actual event metadata reaches IFace variables");
    Check(S().queue.rows[0].killer.reticle=="gminigun"&&active.count("VrvKillfeed.R0P3.Ret2"),"shot-time weapon reticle reaches the real render branch");
    Check(active.count("VrvKillfeed.R0P3.K"+std::to_string(S().icons.Find("craft.ivscout")))&&active.count("VrvKillfeed.R0P3.V"+std::to_string(S().icons.Find("craft.ivtank"))),"native decorated killer and victim select real image controls alongside the weapon reticle");
    Check(!active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("category.gun"))),"reticle replaces the category icon instead of stacking over it");
    Check(mounted.find("Image(\"vrv_kfr2_ir_cann.dds\",128,128,256,256)")!=std::string::npos,"logical native sprite coordinates scale to actual selected-sheet texels");
    const int writes=sets,reads=sheetReads;for(int i=0;i<50;++i)Update();Check(sets==writes&&mounts==1&&sheetReads==reads,"steady display has no repeated UI writes or texture decoding");
    selectedPack=2;Update();Check(mounts==2&&S().queue.rows.size()==1&&active.count("VrvKillfeed.R0P3.Ret2"),"changing selected Crosshairs rebuilds existing rows without losing event history");
    Check(mounted.find("Image(\"vrv_kfr3_ir_cann.dds\",64,64,128,128)")!=std::string::npos&&mountedFiles.at("vrv_kfr3_ir_cann.dds")[148]==2,"new selection supplies both new pixels and matching crop dimensions");
    selectedTint=1;Update();Check(mounts==3&&mountedFiles.at("vrv_kfr4_ir_cann.dds")[148]==3&&S().queue.rows.size()==1,"reticle tint change refreshes the same event with selected coloured pixels");
    S().settings.Set(WeaponReticle,0);S().dirty=true;Update();Check(active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("category.gun"))),"turning off reticles restores the normal weapon icon");
    S().settings.Set(WeaponReticle,1);S().dirty=true;missingSheet=true;Update();
    Check(active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("category.gun")))&&!active.count("VrvKillfeed.R0P3.W0")&&mounted.find("vrv_kf_unknown")==std::string::npos,
        "missing selected sheet preserves identified weapon art instead of a dash or generic crosshair");
    const auto knownWeapon=S().queue.rows[0].killer;S().queue.rows[0].killer.weaponIcon=0;S().dirty=true;Update();
    Check(active.count("VrvKillfeed.R0P3.Cause")&&!active.count("VrvKillfeed.R0P3.W0")&&!strings["vrv.kf.cause0"].empty(),
        "known killing weapon without available art retains its name while reticle mode is enabled");
    S().queue.rows[0].killer=Snapshot{};S().dirty=true;Update();
    Check(active.count("VrvKillfeed.R0P3.Death")&&!active.count("VrvKillfeed.R0P3.W0")&&!active.count("VrvKillfeed.R0P3.Cause"),"absent weapon evidence uses the supplied death skull instead of a dash");
    Check(everMounted.count(DeathTexture(S().layout))&&everMounted.at(DeathTexture(S().layout)).substr(0,4)=="DDS ","the actual native mount contains the transparent supplied death texture");
    vrv::crosshair::Picture mountedDeath;const auto expectedDeath=DeathRaster(S().layout);
    Check(vrv::crosshair::DecodeDds(everMounted.at(DeathTexture(S().layout)),mountedDeath)&&mountedDeath.w==expectedDeath.w&&mountedDeath.h==expectedDeath.h&&mountedDeath.rgba==expectedDeath.rgba,
        "the mounted DDS preserves every skull pixel and its transparent alpha through serialization");
    S().queue.rows[0].killer=knownWeapon;missingSheet=false;
    units[1].weapons[0]="gatstab_c";Check(AtShot(1,"stab").reticle=="gatstab","inherited weapon reticle identifies AT-Stab without ODF-name guessing");
    units[1].weapons[1]="gplstab_c";Check(AtShot(1,"stab").reticle.empty(),"shared ordnance ambiguity never selects one weapon's reticle");units[1].weapons[0]="gmini";units[1].weapons[1].clear();
    validViewport=false;Update();Check(!RowsShown(),"unknown viewport hides HUD");validViewport=true;
    integers["options.entered"]=1;Update();Check(!RowsShown(),"Esc menu hides HUD");integers["options.entered"]=0;
    units[4].cls="CLASS_SCRAP";combat::Publish(Event(2),4,1);Check(S().queue.rows.size()==1,"scrap collection callback is not a combat kill");
    world=1;combat::Publish(Event(3),2,1);Check(S().queue.rows.size()==1,"prediction replay cannot render");world=0;
    Reset();mockNetwork=true;combat::Publish(Event(4),2,1);Check(S().queue.rows.empty(),"mockNetwork AI confirmations fail closed");
    units[2].odf="ivtank";units[2].weapons[0]="gmini";units[3].odf="bolt";
    combat::Shot(2,"bolt",3);combat::Ordnance(2,1,"bolt");
    kill=Event(5);kill.victim={1,true,true,true,1};kill.killer={2,true,false,false,6};kill.humanDeath=true;combat::Publish(kill,1,2);
    Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.craftIcon==S().icons.Find("craft.ivtank")&&
          S().queue.rows[0].killer.weapon=="Minigun"&&S().queue.rows[0].killer.reticle=="gminigun",
          "own network death shows the shared killer craft and weapon attribution");mockNetwork=false;
    mockTime=12;Reset();S().section=6;auto rows=PanelRows();int preview=-1;for(size_t i=0;i<rows.size();++i)if(rows[i].action=="preview")preview=static_cast<int>(i);
    combat::Publish(Event(900),2,1);Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.craftIcon==S().icons.Find("craft.ivtank")&&S().queue.rows[0].killer.craftIcon!=0,"missing weapon evidence retains the confirmed killer craft instead of a question mark");
    Reset();
    units[3].odf="bolt.odf:6";combat::Shot(1,"bolt",3);combat::Damage(1,2,3,10);combat::Publish(Event(901),2,1);
    Check(S().queue.rows.size()==1&&S().queue.rows[0].killer.reticle=="gminigun","decorated native damage source resolves its actual recorded weapon without an ordnance callback");
    units[3].odf="bolt";Reset();
    S().settings.Set(Enabled,0);SyncHooks();Action(preview,1);Check(S().preview.rows.size()==2&&S().queue.rows.empty()&&!combat::Listening(),"preview isolated from real events and Master");
    mockTime=12.2;Update();Check(strings["vrv.kf.killer0"].find("PREVIEW")!=std::string::npos&&strings["vrv.kf.killer1"].find("PREVIEW")!=std::string::npos,("preview unmistakably labelled ("+strings["vrv.kf.killer0"]+" / "+strings["vrv.kf.killer1"]+")").c_str());
    {int skulls=0,dashes=0;for(const auto&name:active){if(name.size()>6&&name.compare(name.size()-6,6,".Death")==0)++skulls;if(name.size()>3&&name.compare(name.size()-3,3,".W0")==0)++dashes;}
        Check(skulls==1&&dashes==0,"T-631: the preview shows its unknown-weapon kill with the death skull (no dash), its known-weapon kill without one");}
    Open();Check(Shown(),"settings entry opens existing generated subpanel");Keyboard({});vrv::hudtune::Keys keys={};keys.toggle=true;Keyboard(keys);Check(!Shown(),"Ctrl+. closes subpanel without taking gameplay input");
    S().section=0;Action(0,1);Check(S().settings.On(Enabled)&&combat::Listening(),"settings Master enables independently");
    Settings saved;Check(Load(Read(S().folder/L"settings.txt"),saved)&&saved.On(Enabled),"production settings saved atomically");
    S().dirty=true;mountFails=true;mockTime=13;auto e=Event(10);combat::Publish(e,2,1);Update();const int failedAttempts=mounts;Update();Update();Check(mounts==failedAttempts,"failed runtime mount does not retry every frame");mountFails=false;
    S().settings.Set(Enabled,1);S().settings.Set(Rows,9);S().settings.Set(Slide,10);S().section=5;ResetDefaults(false);
    Check(S().settings[Slide]==0&&S().settings[Rows]==9&&S().settings.On(Enabled),"page reset keeps independent Killfeed appearance/scope settings");
    Click(240,vrv::hudtune::kSLOT_Y+5,820,420);Check(!S().settings.On(Enabled)&&S().settings[Rows]==5&&!combat::Listening(),"visible global reset restores safe defaults and unregisters listener");
    Settings resetSaved;Check(Load(Read(S().folder/L"settings.txt"),resetSaved)&&!resetSaved.On(Enabled),"global reset persists across restart");
    S().settings.Set(Enabled,1);SaveNow();Entry loading;loading.event=Event(20);S().queue.Push(loading,S().settings);Begin();
    Check(S().settings.On(Enabled)&&S().queue.rows.empty()&&combat::Listening(),"actual load/reinitialize restores settings and clears ephemeral rows");
    const int loadedReads=sheetReads,loadedMounts=mounts;
    reticleStyleReady=false;mockTime=19.8;Update();
    Check(mounts==loadedMounts&&sheetReads==loadedReads,"empty killfeed does not mount before the reticle style is ready");
    reticleStyleReady=true;stockWarmup=true;mockTime=19.85;Update();
    Check(mounts==loadedMounts+1&&S().met.empty(),
        "the empty feed mounts without preloading stock kinds absent from the mission");
    stockWarmup=false;mockTime=19.95;Update();
    Check(mounts==loadedMounts+1&&!S().sheetRasters.empty()&&sheetReads==loadedReads&&S().queue.rows.empty(),
        "the ready reticle style mounts once before the first combat row (reusing warm reticlecache-v1 with 0 decodes)");
    const int warmReads=sheetReads;mockTime=20;Entry fitEntry;fitEntry.event=Event(1001);fitEntry.killer.name="Owner";fitEntry.victim.name="AI Tank";fitEntry.killer.reticle="gminigun";
    S().queue.Push(fitEntry,S().settings);mockTime=20.2;Update();const int firstFitMount=mounts,firstFitReads=sheetReads;
    const int fitCached=cachedExecutions;S().queue.rows[0].killer.name="Longer Owner Name";Update();
    Check(mounts==firstFitMount&&cachedExecutions==fitCached&&sheetReads==firstFitReads&&RowsShown(),"auto-fit width changes move the row inside the same configuration");
    S().queue.rows[0].killer.name="Owner";const int cachedBefore=cachedExecutions;Update();
    Check(mounts==firstFitMount&&cachedExecutions==cachedBefore,"returning to an earlier width needs no configuration either");
    Check(sheetReads==firstFitReads,"the mounted rows reuse the prepared sheets instead of decoding them again");
    const int paletteMounts=mounts;S().queue.rows[0].event.killer.team=2;S().queue.rows[0].event.victim.team=2;S().signature.clear();Update();
    Check(mounts==paletteMounts&&sheetReads==warmReads&&active.count("VrvKillfeed.R0P3.KName1"),"a new team on screen uses its own colour group in the same configuration");
    Check(mounted.find("KfN1P0\"){Foreground(0,32,255,32,")!=std::string::npos,"the configuration already carries that team's colour");
    teamTwoGreen=96;S().signature.clear();Update();mockTime=20.3;teamTwoGreen=128;Update();mockTime=20.4;Update();
    Check(mounts==paletteMounts,"a team colour that is still changing does not rebuild the configuration on every step");
    mockTime=20.7;Update();
    Check(mounts==paletteMounts+1&&sheetReads==warmReads&&mountedFiles.size()==1&&mounted.find("KfN1P0\"){Foreground(0,32,128,32,")!=std::string::npos,"a live team-colour change re-emits only the CFG with the new colour");
    teamTwoGreen=255;
    for(int k=1;k<=32;k+=4)for(int v=1;v<=32;v+=4){S().queue.rows[0].killer.name=std::string(k,'K');S().queue.rows[0].victim.name=std::string(v,'V');Update();}
    Check(S().hudCache.size()<=64&&!S().buildFailed&&sheetReads==firstFitReads,"all name buckets remain bounded without reexporting images");
    Check(NativeOdfId("BOLT.ODF:6")=="bolt"&&NativeOdfId("../bolt.odf").empty()&&NativeOdfId(std::string(64,'a').c_str()).empty(),"ordnance normalization is bounded and preserves strict safe IDs");
    auto &ownEvent=S().queue.rows[0].event;
    ownEvent.killer.local=false;S().signature.clear();Update();Check(!active.count("VrvKillfeed.R0P3.OwnLeft"),"production renderer hides own outline on other actors");
    ownEvent.killer.local=true;S().signature.clear();Update();Check(active.count("VrvKillfeed.R0P3.OwnLeft"),"production renderer highlights a confirmed local kill");
    S().settings.Set(OwnHighlight,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.OwnLeft"),"turning off own outline keeps the row but hides the border");
    Check(mountedFiles.size()==1&&sheetReads==warmReads,"an outline-only setting reuses the already mounted icon and reticle DDS files");
    S().settings.Set(OwnHighlight,1);S().settings.Set(OwnOpacity,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.OwnLeft"),"own outline opacity zero is respected by the actual renderer");
    S().settings.Set(OwnOpacity,100);S().dirty=true;Update();Check(active.count("VrvKillfeed.R0P3.OwnLeft"),"own outline can be restored without another kill");
    ownEvent.suicide=true;S().signature.clear();Update();Check(!active.count("VrvKillfeed.R0P3.OwnLeft"),"production renderer excludes self kills from own-frag highlight");
    // T-579: the CS2-style red border marks my kills only, survives every fade
    // phase, scales with supported HUD scales and never takes the mouse.
    {   const auto border=[&](){for(int p=0;p<4;++p)if(active.count("VrvKillfeed.R0P"+std::to_string(p)+".OwnLeft"))return true;return false;};
        Reset();mockTime=100;S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,.2);S().settings.Set(FadeOut,.4);S().settings.Set(Lifetime,2);S().dirty=true;Update();
        auto mine=Event(4800);mine.killer.local=true;mine.killer.id=1;mine.killer.human=true;mine.confirmed=true;mine.suicide=false;
        combat::Publish(mine,2,1);
        bool everyPhase=true;for(double age:{.02,.15,.3,.5,1.2,1.9}){mockTime=100+age;Update();everyPhase=everyPhase&&border();}
        Check(everyPhase,"T-579: the red own-kill border is present in every fade phase");
        mockTime=102.2;Update();Check(!border(),"T-579: the border leaves with the row");
        const auto ownSize=[&](int&w,int&h){w=h=0;const auto at=mounted.find("CreateControl(\"OwnLeft\",\"STATIC\")");if(at==std::string::npos)return false;const auto size=mounted.find("Size(",at);if(size==std::string::npos)return false;const char*text=mounted.c_str()+size+5;char*end=nullptr;w=static_cast<int>(std::strtol(text,&end,10));if(*end!=',')return false;h=static_cast<int>(std::strtol(end+1,&end,10));return true;};
        mockHudScale=.5f;S().dirty=true;Update();int w1=0,h1=0;const float cs1=S().layout.cfgScale;Check(ownSize(w1,h1)&&w1>=1&&cs1==.5f,"T-579: own border geometry exists in native units at 50% HUD scale");
        mockHudScale=2;S().dirty=true;Update();int w2=0,h2=0;Check(ownSize(w2,h2)&&S().layout.cfgScale==2&&S().layout.rowHeight>S().layout.icon&&w2==w1&&h2==h1,"T-579: the native border units stay constant while the 200% runtime scale grows the row");
        const auto ownBody=mounted.substr(mounted.find("CreateControl(\"OwnLeft\",\"STATIC\")"),160);Check(ownBody.find("Style(\"INERT\")")!=std::string::npos,"T-579: the border control is inert to the mouse");
        Check(mounted.find("DefineColorGroup(\"KfOwn3\"){Foreground(0,255,85,75,255)")!=std::string::npos,"T-579: the default border fill is the CS2 red");
        bool everyPhaseAlpha=true;const int phaseAlpha[4]={63,127,191,255};
        for(int p=0;p<4;++p)everyPhaseAlpha=everyPhaseAlpha&&mounted.find("DefineColorGroup(\"KfOwn"+std::to_string(p)+"\"){Foreground(0,255,85,75,"+std::to_string(phaseAlpha[p])+")")!=std::string::npos;
        Check(everyPhaseAlpha,"T-579: the four fade phases carry a rising red border alpha");
        const auto edgeSize=[&](const std::string&control,int&w,int&h){w=h=0;const auto at=mounted.find("CreateControl(\""+control+"\",\"STATIC\")");if(at==std::string::npos)return false;const auto size=mounted.find("Size(",at);if(size==std::string::npos)return false;const char*text=mounted.c_str()+size+5;char*end=nullptr;w=static_cast<int>(std::strtol(text,&end,10));if(*end!=',')return false;h=static_cast<int>(std::strtol(end+1,&end,10));return true;};
        // A feed mixing an own kill and another actor's kill outlines only the
        // personal row, and the border spans that row's own fitted width.
        mockHudScale=1;Reset();mockTime=300;S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,0);S().dirty=true;Update();
        Entry otherRow;otherRow.event=Event(4900);otherRow.event.killer={3,false,false,false,1};otherRow.killer.name="Very Long Commander Name";otherRow.victim.name="Very Long Victim Name";
        Entry ownRow;ownRow.event=Event(4901);ownRow.event.killer={1,true,true,true,1};ownRow.killer.name="Owner";ownRow.victim.name="Tank";
        S().queue.Push(otherRow,S().settings);S().queue.Push(ownRow,S().settings);Update();
        Check(active.count("VrvKillfeed.R0P3.OwnLeft")&&!active.count("VrvKillfeed.R1P3.OwnLeft")&&ActivePrefix("VrvKillfeed.R1P3.KName"),"T-579: a mixed feed outlines the personal-kill row only");
        std::string topName;for(const auto&name:active)if(name.rfind("VrvKillfeed.R0P3.OwnTop",0)==0){topName=name;break;}
        int topW=0,topH=0,leftW=0,leftH=0,rightW=0,rightH=0;
        Check(!topName.empty()&&edgeSize(topName.substr(std::string("VrvKillfeed.R0P3.").size()),topW,topH)&&topW>0&&topH>=1,"T-579: the fitted top border has a generated native size");
        Check(edgeSize("OwnLeft",leftW,leftH)&&edgeSize("OwnRight",rightW,rightH),"T-579: the side borders are generated native controls");
        Check(positions.count(topName)&&positions.count("VrvKillfeed.R0P3.OwnLeft")&&positions[topName].first==positions["VrvKillfeed.R0P3.OwnLeft"].first,"T-579: the top border starts at the fitted row's left edge");
        Check(positions.count("VrvKillfeed.R0P3.OwnRight")&&positions["VrvKillfeed.R0P3.OwnRight"].first-positions[topName].first==topW-leftW,"T-579: the border closes on the fitted row's own width, not the widest row's");
        S().settings.Set(OwnThickness,3);S().dirty=true;Update();
        Check(edgeSize("OwnLeft",leftW,leftH)&&leftW==3,"T-579: the thickness setting changes the generated border units");
        S().settings.Set(OwnThickness,1);
        mockHudScale=1;Reset();mockTime=200;auto alone=Event(4801);alone.killer={};combat::Publish(alone,2,0);Update();Check(!border(),"T-579: an environment death has no personal-kill border");}
    Reset();S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,0);S().dirty=true;mockTime=200;
    nativeOdfs["gmitsmin"]={{"objectClass","mitsmin1"},{"wpnCategory","SPEC"},{"wpnName","MITS Mine"},{"wpnReticle","gmitsmin"}};
    nativeOdfs["mitsmin1"]={{"payloadName","mitsmin2"}};
    units[1].odf="ivscout";units[1].weapons[0]="gmitsmin";units[6].odf="mitsmin2.odf:1";units[6].cls="CLASS_MINE_MAGNET";
    combat::Damage(1,2,6,10);combat::Publish(Event(2001),2,1);Update();
    Check(S().queue.rows[0].killer.weapon=="MITS Mine"&&S().queue.rows[0].killer.reticle=="gmitsmin"&&active.count("VrvKillfeed.R0P3.Ret4"),"native second-stage MITS source without bullet callback reaches the actual weapon-sprite renderer");
    units[1].weapons[0]="gmini";units[6].odf="proxmine";units[6].cls="CLASS_MINE_PROXIMITY";
    nativeOdfs["gproxmin"]={{"objectClass","proxmine"},{"wpnCategory","SPEC"},{"wpnName","Prox Mine"},{"wpnReticle","gproxmin"}};
    mockTime+=.1;combat::Damage(1,2,6,10);combat::Publish(Event(2002),2,1);Update();
    Check(S().queue.rows[0].killer.weapon=="Prox Mine"&&active.count("VrvKillfeed.R0P3.Ret5"),"native prox damage keeps its mine picture after the owner changes equipment");
    units[6].odf="unknown_mine";mockTime+=.1;combat::Damage(1,2,6,10);combat::Publish(Event(2003),2,1);
    Check(S().queue.rows[0].killer.reticle.empty(),"unknown custom mine class never fabricates a prox or MITS sprite");
    units[7].odf="ivbomb";units[7].cls="CLASS_BOMBER";mockTime+=.1;
    auto indirect=Event(2004);indirect.killer={7,false,false,true,1,true};indirect.credit=indirect.killer;indirect.credit.id=1;indirect.credit.human=indirect.credit.local=true;indirect.method=combat::BomberSource;
    combat::Damage(7,2,0,10);combat::Publish(indirect,2,7);Update();
    Check(S().queue.rows[0].killer.name=="Owner"&&S().queue.rows[0].killer.methodIcon==S().icons.Find("weapon.bomber")&&active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("weapon.bomber")))&&active.count("VrvKillfeed.R0P3.OwnLeft"),"owner-attributed bomber kill renders bomber method art and common-series owner highlight");
    for(const char*odf:{"ibgtow","fbspir"}){units[7].odf=odf;units[7].cls="CLASS_TURRET";units[7].building=true;mockTime+=.1;
        indirect=Event(2005+(odf[0]=='f'));indirect.killer={7,false,false,true,1,true};indirect.credit={1,true,true,true,1};indirect.method=combat::TowerSource;
        combat::Damage(7,2,0,10);combat::Publish(indirect,2,7);Update();
        Check(S().queue.rows[0].killer.craftIcon==S().icons.Find("craft."+std::string(odf))&&active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("weapon."+std::string(odf))))&&S().queue.rows[0].killer.name=="Owner","both native factions' towers retain their method art under the common human owner");}
    S().settings.Set(WeaponIcon,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.W"+std::to_string(S().icons.Find("weapon.fbspir"))),"weapon-icon switch also hides identified indirect methods");
    Reset();S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,0);S().dirty=true;mockTime=300;
    units[7].odf="fvsent_vsr";units[7].cls="CLASS_MORPHTANK";units[7].building=false;units[7].weapons[0]="giongn_c.odf:6";
    nativeOdfs["giongn_c"]={{"ordName","ionize_c"},{"wpnName","Ion Gun"},{"wpnCategory","GUN"},{"wpnReticle","gion"}};
    units[3].odf="unmapped_damage_source";
    combat::Ordnance(7,2,"ionize_c.odf:6");combat::Damage(0,2,0,0);combat::Damage(7,2,3,10);combat::Damage(0,2,0,0);
    const auto sentryEvent=[](uint64_t life){auto event=Event(life);event.killer={7,false,false,false,6};return event;};
    combat::Publish(sentryEvent(3001),2,7);Update();
    Check(S().queue.rows[0].killer.weapon=="Ion Gun"&&S().queue.rows[0].killer.reticle=="gion"&&active.count("VrvKillfeed.R0P3.Ret6"),"Sentry killing impact identifies its Ion Gun sprite without requiring a prior bullet callback");
    Reset();mockTime+=1;combat::Publish(sentryEvent(3002),2,7);
    Check(S().queue.rows[0].killer.reticle.empty(),"a confirmed killer and equipped Ion Gun alone cannot identify the killing weapon");
    combat::Ordnance(7,2,"unknown_ordnance");combat::Damage(7,2,3,10);combat::Publish(sentryEvent(3003),2,7);
    Check(S().queue.rows[0].killer.reticle.empty(),"unknown impact does not select the Sentry's familiar weapon sprite");
    Reset();nativeOdfs["gotherion"]={{"ordName","ionize_c"},{"wpnName","Other Ion"},{"wpnCategory","GUN"},{"wpnReticle","gatstab"}};
    combat::Shot(7,"ionize_c",3);units[7].weapons[0]="gotherion";combat::Shot(7,"ionize_c",3);units[7].weapons[0]="giongn_c";
    combat::Ordnance(7,2,"ionize_c");combat::Damage(7,2,3,10);combat::Publish(sentryEvent(3004),2,7);
    Check(S().queue.rows[0].killer.reticle.empty(),"conflicting recorded launches stay ambiguous even when only one weapon is equipped at impact");
    Reset();S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,0);S().settings.Set(WeaponReticle,0);S().settings.Set(WeaponIcon,0);S().dirty=true;mockTime=400;
    nativeOdfs["vrv_gbmbmort"]={{"ordName","vrv_bmbmort"},{"wpnName","Bomber-Mortar"},{"wpnCategory","MORT"},{"wpnReticle","gmortar"}};
    nativeOdfs["vrv_bmbmort"]={{"xplGround","xbmbxpl"},{"xplVehicle","xbmbxpl"},{"xplBuilding","xbmbxpl"}};
    units[1].weapons[0]="vrv_gbmbmort";units[3].odf="";nativeSourceName="xbmbxpl";
    combat::Shot(1,"vrv_bmbmort",5);units[1].weapons[0]="gmini";
    mockTime+=.5;combat::Damage(1,2,3,7600);mockTime+=.033;
    auto blast=Event(3500);combat::Publish(blast,2,1);
    Check(S().queue.rows[0].killer.weapon=="Bomber-Mortar"&&S().queue.rows[0].killer.reticle=="gmortar","splash-only victim retains the actual launch reticle through generic explosion source and next-tick death");
    nativeSourceName="unrelated_explosion";combat::Damage(1,2,3,10);combat::Publish(Event(3501),2,1);
    Check(S().queue.rows[0].killer.reticle.empty(),"an unrelated explosion never borrows the recorded mortar shot");
    nativeSourceName="";Reset();
    units[2].odf="ibscav.odf:6";units[2].cls="CLASS_EXTRACTOR";units[2].building=true;
    nativeOdfs["ibscav"]={{"provideCount","5"},{"provideName2","VIRTUAL_CLASS_EXTRACTOR"},{"unitName","Extractor"}};
    nativeOdfs["ibscup_vsr"]={{"provideCount","5"},{"provideName3","VIRTUAL_CLASS_EXTRACTOR_Upgraded"},{"baseName","ibscav"},{"unitName","Extractor"}};
    combat::Publish(Event(4001),2,1);Update();
    const int normalExtractor=S().icons.Find("craft.extractor"),upgradedExtractor=S().icons.Find("craft.extractor_upgraded");
    Check(normalExtractor&&upgradedExtractor&&normalExtractor!=upgradedExtractor&&S().queue.rows[0].victim.craftIcon==normalExtractor&&active.count("VrvKillfeed.R0P3.V"+std::to_string(normalExtractor)),"destroyed normal Extractor renders its yellow square with weapon sprites disabled");
    Check(mounted.find("Image(\"vrv_kf_extractor.tga\")")!=std::string::npos&&mountedFiles.count("vrv_kf_extractor.dds")&&mountedFiles.count("vrv_kf_extractor_u.dds"),"actual native icon controls and both owned DDS sprites are mounted independently of weapon reticles");
    const auto yellow=mountedFiles.at("vrv_kf_extractor.dds"),red=mountedFiles.at("vrv_kf_extractor_u.dds");
    const auto rgba=[](const std::string&dds,int x,int y,int c){return static_cast<unsigned char>(dds[148+(y*32+x)*4+c]);};
    Check(yellow.size()==148+32*32*4&&red.size()==yellow.size()&&rgba(yellow,2,16,0)==255&&rgba(yellow,2,16,1)==215&&rgba(red,2,16,0)==255&&rgba(red,2,16,1)==48,"runtime DDS sprites carry distinct yellow and red outline pixels");
    Check(rgba(yellow,16,16,3)==0&&rgba(red,16,16,3)==0&&rgba(yellow,0,0,3)==0&&rgba(red,0,0,3)==0,"both square sprites have a transparent centre and outer margin");
    for(const auto&point:{std::pair<int,int>{2,16},{29,16},{16,2},{16,29}})
        Check(rgba(yellow,point.first,point.second,3)==255&&rgba(red,point.first,point.second,3)==255,"all four sides of each outline are visible");
    units[2].odf="ibscup_vsr.odf:6";mockTime+=.1;combat::Publish(Event(4002),2,1);Update();
    Check(S().queue.rows[0].victim.craftIcon==upgradedExtractor&&active.count("VrvKillfeed.R0P3.V"+std::to_string(upgradedExtractor))&&!active.count("VrvKillfeed.R0P3.V"+std::to_string(normalExtractor)),"inherited native upgrade marker overrides the shared normal baseName and selects the red square");
    units[2].odf="ibscav";Check(S().queue.rows[0].victim.craftIcon==upgradedExtractor&&S().queue.rows[1].victim.craftIcon==normalExtractor,"each destruction row retains its captured upgrade type after the native handle changes");
    S().settings.Set(VictimIcon,0);S().dirty=true;Update();Check(!active.count("VrvKillfeed.R0P3.V"+std::to_string(upgradedExtractor)),"victim icon switch also hides the Extractor glyph");
    Reset();S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(FadeIn,0);S().dirty=true;mockTime=1000;
    units[1].human=true;units[1].person=false;units[1].name="Owner";units[1].odf="ivscout";units[1].weapons[0]="gmini";
    auto bailed=Event(5001);bailed.time=mockTime;bailed.victim=bailed.killer;bailed.bailed=bailed.suicide=true;
    combat::Publish(bailed,1,1);Update();
    Check(strings["vrv.kf.cause0"]=="Owner Bailed"&&active.count("VrvKillfeed.R0P3.Outcome0")&&active.count("VrvKillfeed.R0P3.OutcomeDeath")&&!active.count("VrvKillfeed.R0P3.W0"),
        "actual bailout renders one actor and the full Bailed label immediately instead of an unknown weapon");
    const int outcomeBucket=OutcomeBackgroundBucket(S().settings,S().layout,strings["vrv.kf.cause0"]);
    Check(!ActivePrefix("VrvKillfeed.R0P3.Bg")&&active.count("VrvKillfeed.R0P3.OutcomeBg"+std::to_string(outcomeBucket))&&OutcomeBackgroundWidth(S().layout,outcomeBucket)<S().layout.width,
        "bailout selects only its content-sized background and hides the wide normal row background");
    auto hull=bailed;hull.bailed=false;combat::Publish(hull,1,1);
    Check(S().queue.rows.size()==1,"later hull and repeated bail callbacks cannot duplicate the same native lifetime");
    S().settings.Set(WeaponIcon,0);S().settings.Set(UnknownWeapon,0);S().dirty=true;Update();
    Check(strings["vrv.kf.cause0"]=="Owner Bailed"&&active.count("VrvKillfeed.R0P3.Outcome0"),"bail label is an outcome, independent of weapon and unknown-icon switches");
    auto died=bailed;died.lifetime=5002;died.bailed=false;died.humanDeath=true;died.target=vrv::hitmarker::kPILOT;units[1].person=true;
    mockTime+=1;died.time=mockTime;combat::Publish(died,1,1);Update();
    Check(strings["vrv.kf.cause0"]=="Owner Died"&&active.count("VrvKillfeed.R0P3.Outcome0")&&active.count("VrvKillfeed.R0P3.OutcomeDeath")&&!active.count("VrvKillfeed.R0P3.OwnLeft"),"confirmed pilot suicide renders Died and the death skull without a positive own-kill highlight");
    died.lifetime=5003;died.killer={};died.suicide=false;mockTime+=1;died.time=mockTime;combat::Publish(died,1,0);Update();
    Check(strings["vrv.kf.cause0"]=="Owner Died"&&!active.count("VrvKillfeed.R0P3.W0"),"unattributed confirmed pilot death also uses Died rather than a fictional weapon");
    Reset();units[1].person=false;S().settings.Set(WeaponIcon,1);S().settings.Set(UnknownWeapon,1);S().dirty=true;mockTime+=1;
    combat::Shot(1,"bolt",3);combat::Ordnance(1,2,"bolt");auto normal=Event(5004);normal.time=mockTime;combat::Publish(normal,2,1);Update();
    Check(active.count("VrvKillfeed.R0P3.Ret2")&&!active.count("VrvKillfeed.R0P3.Outcome0")&&!active.count("VrvKillfeed.R0P3.Death")&&!active.count("VrvKillfeed.R0P3.OutcomeDeath"),"ordinary known-weapon kills retain their real reticle and hide both death skulls and unary labels");
    Check(ActivePrefix("VrvKillfeed.R0P3.Bg"),"ordinary kills restore their normal row background after unary outcomes");
    died.lifetime=5005;mockTime+=.2;died.time=mockTime;units[1].person=true;combat::Publish(died,1,0);Update();
    const int mixedBucket=OutcomeBackgroundBucket(S().settings,S().layout,strings["vrv.kf.cause0"]);
    Check(active.count("VrvKillfeed.R0P3.OutcomeBg"+std::to_string(mixedBucket))&&!ActivePrefix("VrvKillfeed.R0P3.Bg")&&ActivePrefix("VrvKillfeed.R1P3.Bg"),
        "mixed ordinary and unary rows retain independently sized backgrounds");
    Reset();S().settings.Set(Width,1200);S().settings.Set(IconSize,64);S().dirty=true;
    Entry sized;sized.event=Event(7001);sized.killer.name=std::string(32,'W');sized.victim.name=std::string(32,'W');
    S().queue.Push(sized,S().settings);Update();const int largeIcon=S().layout.icon;
    S().queue.rows[0].killer.name="a";S().queue.rows[0].victim.name="b";const int sizedMounts=mounts;Update();
    Check(S().layout.icon==largeIcon&&mounts==sizedMounts,"T-639: short names keep the frame's icon size and configuration");
    S().settings.Set(IconSize,32);S().dirty=true;Update();
    vrv::crosshair::Picture resizedDeath;
    Check(S().layout.icon<largeIcon&&mountedFiles.count(DeathTexture(S().layout))&&vrv::crosshair::DecodeDds(mountedFiles.at(DeathTexture(S().layout)),resizedDeath)&&resizedDeath.w==DeathRaster(S().layout).w,
        "an icon-size change rebuilds the pixel raster instead of rescaling a stale cached texture");
    Release();Check(!combat::Listening()&&!S().started,"release unregisters its subscribers");
    // Test root is allocated here, never an operator path.
    // T-647: kinds no registry row names.
    {   Begin();S().settings.Set(Enabled,1);SyncHooks();mockNetwork=false;world=0;meshReads=0;mockTime=40;Update();
        units[6]=Unit{};units[6].odf="evturr";Check(Capture(6).craftIcon&&S().icons.entries[Capture(6).craftIcon].texture=="icon_evturr","a pack's icon_<baseName> shows for a kind whose ODF names no unitIcon");
        nativeOdfs["ev_variant"]["baseName"]="evturr";units[6].odf="ev_variant";Check(Capture(6).craftIcon==S().icons.Find("craft.evturr"),"a variant shares its base's icon");
        nativeOdfs["cvpack_x"]["baseName"]="nothing";nativeOdfs["cvpack_x"]["unitIcon"]="ICON_CVPACK.tga";units[6].odf="cvpack_x";Check(S().icons.entries[Capture(6).craftIcon].texture=="icon_cvpack","a named unitIcon outside the registry shows when its file exists");
        Check(!S().dirty,"found at a shot, it waits for a kill to rebuild");
        nativeOdfs["cbrecy"]["geometryName"]="cbrecy00.xsi";nativeOdfs["ebbad"]["geometryName"]="broken.xsi";nativeOdfs["ebnone"]["geometryName"]="absent.xsi";
        units[7]=Unit{};units[7].odf="cbrecy";units[7].building=true;units[7].name="Cerberi Recycler";units[1]=Unit{};units[1].odf="ivtank";
        Check(Capture(7).craftIcon==S().icons.Find("craft.building")&&meshReads==0,"a shot shows the generic building and reads no mesh");
        const int before=mounts;mockTime=40.2;combat::Publish(Event(4701),7,1);
        const int drawn=S().icons.Find("craft.cbrecy");
        Check(drawn&&S().icons.entries[drawn].texture=="vrv_kfm_cbrecy00"&&S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==drawn&&meshReads==1,"the first kill of a building with no icon draws its mesh");
        Check(S().dirty,"and rebuilds the configuration");mockTime=40.3;Update();
        Check(mounts==before+1,("a rebuild mounts once ("+std::to_string(mounts-before)+")").c_str());Check(mountedFiles.count("vrv_kfm_cbrecy00.dds")!=0,"its picture goes to the game");Check(mounted.find("vrv_kfm_cbrecy00.tga")!=std::string::npos,"with the configuration that shows it");
        Check(mountedFiles.at("vrv_kfm_cbrecy00.dds").substr(0,4)=="DDS "&&S().drawn.empty(),"as a DDS, once");
        Check(active.count("VrvKillfeed.R0P3.V"+std::to_string(drawn))!=0,"and it is what the row shows");
        mockTime=40.4;combat::Publish(Event(4702),7,1);const int steady=mounts;mockTime=40.5;Update();
        Check(S().queue.rows.size()==2&&S().queue.rows[1].victim.craftIcon==drawn&&meshReads==1&&mounts==steady&&!S().dirty,"the next kill shows it, with no second drawing and no rebuild");
        for(const char*kind:{"ebbad","ebnone"}){units[8]=Unit{};units[8].odf=kind;units[8].building=true;Reset();mockTime+=.2;combat::Publish(Event(4703),8,1);
            Check(S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==S().icons.Find("craft.building"),"a mesh that cannot be read leaves the generic building");
            const int tried=meshReads;Reset();mockTime+=.2;combat::Publish(Event(4704),8,1);Check(meshReads==tried,"and is not read again");}
        // Kinds of one mesh or one icon file share a picture and its controls: the Power of the owner's run had "?" with the list full.
        {   Reset();mockTime+=.2;const int drawings=meshReads;const size_t size=S().icons.entries.size();nativeOdfs["cbrecy_vsr"]["geometryName"]="cbrecy00.xsi";nativeOdfs["cbrecy_vsr"]["baseName"]="cbrecy_vsr";
            units[13]=Unit{};units[13].odf="cbrecy_vsr";units[13].building=true;combat::Publish(Event(4710),13,1);
            Check(S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==S().icons.Find("craft.cbrecy")&&meshReads==drawings&&S().icons.entries.size()==size,"a variant on one mesh shares its picture, with no drawing");
            units[13].odf="ev_other";nativeOdfs["ev_other"]["baseName"]="ev_other";nativeOdfs["ev_other"]["unitIcon"]="icon_evturr.tga";units[13].building=false;
            Check(Capture(13).craftIcon==S().icons.Find("craft.evturr")&&S().icons.entries.size()==size,"so does one naming the same icon file");
            units[13].odf="vrv_wreck_ivtank";nativeOdfs["vrv_wreck_ivtank"]["geometryName"]="cbrecy00.xsi";OnObject(13,true);Check(!S().met.count("vrv_wreck_ivtank"),"VRV's wrecks take no icon");
            units[13].odf="sign01";units[13].cls="CLASS_SIGN";units[13].noCraft=true;OnObject(13,true);Check(!S().kinds.count("sign01"),"nor does what is no craft or building");}
        // The Environment has a picture of its own, of hard pixels (T-662).
        {   Reset();mockTime+=.2;auto alone=Event(4709);alone.killer={};combat::Publish(alone,2,0);const int mountain=S().icons.Find("craft.environment");
            Check(mountain&&S().queue.rows.size()==1&&S().queue.rows[0].killer.name=="Environment"&&S().queue.rows[0].killer.craftIcon==mountain,"a death with no killer shows the Environment's own picture");
            Check(mounted.find("vrv_kf_environment.tga")!=std::string::npos,"which the configuration has");
            mockTime+=.1;Update();Check(active.count("VrvKillfeed.R0P3.K"+std::to_string(mountain))!=0&&!active.count("VrvKillfeed.R0P3.K0"),"and the row shows it, no question mark");
            vrv::crosshair::Picture art;Check(vrv::crosshair::DecodeDds(everMounted.at("vrv_kf_environment.dds"),art)&&art.w==32&&art.h==32&&art.srgb,"32 x 32, its colours as they are");
            std::set<std::array<uint8_t,4>> colours;for(size_t i=0;i+3<art.rgba.size();i+=4){const std::array<uint8_t,4> c={art.rgba[i],art.rgba[i+1],art.rgba[i+2],art.rgba[i+3]};if(c[3]==0||c[3]==255)colours.insert(c);else colours.insert({0,0,0,1});}
            Check(colours.size()==5&&!colours.count({0,0,0,1}),"four colours and clear, no blended pixel");
            bool square=true;for(int y=0;y<32;y+=2)for(int x=0;x<32;x+=2)for(int j=0;j<2;++j)for(int i=0;i<2;++i)if(std::memcmp(&art.rgba[(y*32+x)*4],&art.rgba[((y+j)*32+x+i)*4],4))square=false;
            Check(square,"each picture square two texels wide");}
        // A building or armed craft whose flags are gone at the death callback (T-647).
        {   Reset();mockTime+=.2;units[12]=Unit{};units[12].odf="ivtank";units[12].cls="CLASS_PLANT";units[12].person=false;units[12].building=false;
            auto dead=Event(4706);dead.target=vrv::hitmarker::kOTHER;combat::Publish(dead,12,1);Check(S().queue.rows.size()==1&&S().queue.rows[0].result==BuildingLost,"a building dying with its flags gone is a row of its own");
            Reset();mockTime+=.2;units[12].cls="CLASS_WINGMAN";dead=Event(4707);dead.target=vrv::hitmarker::kOTHER;combat::Publish(dead,12,1);Check(S().queue.rows.size()==1&&S().queue.rows[0].result==CombatLost,"and so is a combat craft");
            Reset();mockTime+=.2;units[12].cls="CLASS_SIGN";dead=Event(4708);dead.target=vrv::hitmarker::kOTHER;combat::Publish(dead,12,1);Check(S().queue.rows.empty(),"what is neither follows its own switch, off by default");}
        // T-578: the owner's "? ?" row had a player craft and a Harvester with no
        // icon file; both keep a picture, and no row ever renders a question mark.
        {   Reset();mockTime+=.2;units[1]=Unit{};units[1].odf="vacuum_craft";units[1].human=true;units[1].name="vacuum34_1";units[1].weapons[0]="gmini";
            nativeOdfs.erase("hharv");nativeOdfs["hharv"]={{"unitName","Harvester"},{"baseName","hharv"}};
            units[6]=Unit{};units[6].odf="hharv";units[6].person=false;units[6].building=false;units[6].human=false;units[6].name="Harvester";
            combat::Publish(Event(4712),6,1);const int generic=S().icons.Find("craft.generic");
            Check(generic&&S().queue.rows.size()==1&&S().queue.rows[0].killer.craftIcon==generic&&S().queue.rows[0].victim.craftIcon==generic,"T-578: an unregistered player craft and a Harvester keep the generic craft picture");
            mockTime+=.1;Update();
            Check(active.count("VrvKillfeed.R0P3.K"+std::to_string(generic))&&active.count("VrvKillfeed.R0P3.V"+std::to_string(generic))&&!active.count("VrvKillfeed.R0P3.K0")&&!active.count("VrvKillfeed.R0P3.V0"),"T-578: the row shows craft pictures, never the question-mark placeholder");
            Check(everMounted.count("vrv_kf_craft.dds")!=0,"T-578: the generic craft picture is an owned DDS, not a font character");}
        // With the list full a building still is no question mark.
        {   Reset();mockTime+=.2;for(int i=0;i<300;++i)S().icons.Add("craft.fill"+std::to_string(i),"icon_ivtank");Check(S().icons.entries.size()==kMAX_ICONS,"the list is full");
            nativeOdfs["ebfull"]["geometryName"]="other00.xsi";units[14]=Unit{};units[14].odf="ebfull";units[14].cls="CLASS_PLANT";units[14].building=false;units[14].noCraft=true;combat::Publish(Event(4711),14,1);
            Check(S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==S().icons.Find("craft.building"),"the generic building, flags gone or not");}
        nativeOdfs["mission_craft"]={{"unitName","Before the mission change"}};char missionName[64]={};
        DefinitionText("mission_craft","GameObjectClass","unitName",missionName,sizeof(missionName));
        nativeOdfs["mission_craft"]["unitName"]="After the mission change";
        DefinitionText("mission_craft","GameObjectClass","unitName",missionName,sizeof(missionName));
        Check(!strcmp(missionName,"Before the mission change"),"a definition read during the mission is served from the cache");
        const size_t found=S().icons.entries.size();ReadIcons();Check(S().icons.entries.size()<found&&!S().icons.Find("craft.cbrecy")&&S().kinds.empty(),"reloading the icons forgets what the mission found");
        DefinitionText("mission_craft","GameObjectClass","unitName",missionName,sizeof(missionName));
        Check(!strcmp(missionName,"After the mission change"),"reloading the icons drops the previous mission's cached ODF text");
        // As a kind appears: ready before its first kill, and made part of the configuration while the feed is empty.
        Reset();mockTime+=2;Update();const int quiet=mounts;meshReads=0;
        units[9]=Unit{};units[9].odf="cbrecy";units[9].building=true;
        OnObject(9,true);OnObject(9,true);
        units[10]=Unit{};units[10].odf="evturr";OnObject(10,true);
        Check(meshReads==0&&!S().icons.Find("craft.cbrecy")&&!S().icons.Find("craft.evturr"),
            "new objects and repeated callbacks do not load or rasterize icons during simulation");
        units[11]=Unit{};units[11].odf="ebnone";units[11].team=0;OnObject(11,true);Check(!S().met.count("ebnone"),"a neutral object is not");
        mockNetwork=true;units[11].team=2;OnObject(11,true);Check(!S().met.count("ebnone"),"nor anything in a network game, whose feed has only the local death");mockNetwork=false;units[11].team=0;
        const double appeared=mockTime;Update();const int met=S().icons.Find("craft.cbrecy");
        Check(met&&meshReads==1&&!S().icons.Find("craft.evturr"),"one encountered kind gets its icon on the first idle UI tick");
        Update();Check(S().icons.Find("craft.evturr")&&meshReads==1,"the next kind is resolved on the next tick without revisiting the first");
        Check(mounts==quiet,"the configuration waits until the kinds stop coming");
        mockTime=appeared+1.2;Update();Check(mounts==quiet+1&&mountedFiles.count("vrv_kfm_cbrecy00.dds")&&mounted.find("vrv_kfm_cbrecy00.tga")!=std::string::npos&&mounted.find("icon_evturr.tga")!=std::string::npos,"the empty feed then takes them all in, once");
        const int taken=mounts;mockTime+=.1;combat::Publish(Event(4705),9,1);mockTime+=.1;Update();Check(mounts==taken&&S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==met&&active.count("VrvKillfeed.R0P3.V"+std::to_string(met))!=0,"so its first kill builds nothing");
        // T-1078: the frame guard's contract names a generated Killfeed icon:
        // a kill on a frame the game has already lost queues the kind and keeps
        // the generic glyph instead of reading and rasterizing the mesh, and
        // the picture arrives on the first idle tick after the frames recover.
        {   Reset();mockTime+=.4;meshReads=0;const int iconsBefore=static_cast<int>(S().icons.entries.size());const int mountedBefore=mounts;
            nativeOdfs["ibpgen"]["geometryName"]="ibpgen00.xsi";
            units[15]=Unit{};units[15].odf="ibpgen";units[15].building=true;units[15].name="Cerberi Generator";
            vrv::perf::UpdateGuardFromMs(900);
            combat::Publish(Event(4720),15,1);
            Check(S().queue.rows.size()==1&&S().queue.rows[0].victim.craftIcon==S().icons.Find("craft.building"),
                "T-1078: a new kind's kill on a lost frame keeps its generic building");
            Check(meshReads==0&&static_cast<int>(S().icons.entries.size())==iconsBefore&&mounts==mountedBefore,
                "T-1078: ... reads no mesh and mounts nothing while the frames are lost");
            Reset();vrv::perf::UpdateGuardFromMs(0);
            mockTime+=1.5;Update();
            Check(meshReads==1&&S().icons.Find("craft.ibpgen")&&S().icons.entries[S().icons.Find("craft.ibpgen")].texture=="vrv_kfm_ibpgen00",
                "T-1078: the queued kind's picture is drawn on the first idle tick after recovery");
            // Any other encountered kind (the killer's, which already has its icon file)
            // resolves on its own idle tick; the rebuild waits for the settle.
            for(int i=0;i<8&&!S().pendingKinds.empty();++i){mockTime+=.2;Update();}
            mockTime+=1.5;Update();
            Check(mountedFiles.count("vrv_kfm_ibpgen00.dds")!=0,"T-1078: and the rebuilt feed carries it");
            Check(!vrv::perf::Slow(),"T-1078: the guard is released for the rest of the fixture");
        }
    }
    // Each row keeps the ordinal of its own kill, even after another kill,
    // the combo timeout, or the killer's later death.
    Reset();mockNetwork=false;S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(Rows,4);SyncHooks();
    units[1]=Unit{};units[1].name="Owner";units[1].human=true;units[1].team=1;
    units[2]=Unit{};units[2].team=6;
    mockTime=100;combat::Publish(Event(9001),2,1);
    mockTime=101;combat::Publish(Event(9002),2,1);
    mockTime=102;combat::Publish(Event(9003),2,1);
    mockTime=102.2;Update();
    Check(strings["vrv.kf.killer0"]=="3x Owner"&&strings["vrv.kf.killer1"]=="2x Owner"&&strings["vrv.kf.killer2"]=="Owner",
        ("kill rows retain their own ordinals: "+strings["vrv.kf.killer0"]+" / "+strings["vrv.kf.killer1"]+" / "+strings["vrv.kf.killer2"]).c_str());
    S().combo.Died(1);mockTime=102.3;Update();
    Check(strings["vrv.kf.killer0"]=="3x Owner"&&strings["vrv.kf.killer1"]=="2x Owner","later death does not rewrite old kill ordinals");
    {   // Mirrored long/short names used to combine two different rows' maxima
        // into a wide empty background on every entry (owner screenshot).
        const Viewport vp{100,40,1380,760},reserved{1040,50,1380,180};
        for(float scale:{1.f,2.f})for(int side:{0,1}){
            Reset();S().settings=Settings();S().settings.Set(Enabled,1);S().settings.Set(Rows,3);
            S().settings.Set(AutoFit,1);S().settings.Set(Background,1);S().settings.Set(Indicator,0);
            S().settings.Set(Width,1000);S().settings.Set(Scale,150);S().settings.Set(IconSize,16);
            S().settings.Set(RowGap,0);S().settings.Set(RowHeight,28);S().settings.Set(Position,side);
            S().settings.Set(ReducedMotion,1);S().settings.Set(FadeIn,0);S().settings.Set(FadeOut,0);
            mockHudScale=scale;S().dirty=true;mockTime=200;Update();
            const int readyMounts=mounts,readyExecutions=cachedExecutions;
            Entry left;left.event=Event(10001);left.killer.name="Guardian";left.victim.name="Armory Scion Empty Scout";
            Entry right=left;right.event=Event(10002);std::swap(right.killer.name,right.victim.name);
            Entry shortRow=left;shortRow.event=Event(10003);shortRow.killer.name="Tank";shortRow.victim.name="Pilot";
            S().queue.Push(left,S().settings);S().queue.Push(right,S().settings);S().queue.Push(shortRow,S().settings);
            positions.clear();mockTime=200.2;Update();
            Check(mounts==readyMounts&&cachedExecutions==readyExecutions,"per-row auto-fit moves existing controls without rebuilding native configuration");
            const auto combined=Place(S().settings,vp,scale,reserved,24,24);
            int previousWidth=0;
            for(size_t r=0;r<3;++r){
                const auto& entry=S().queue.rows[r];const auto row=EntryLayout(S().settings,entry,vp,scale,reserved);
                const auto fit=FitIn(S().geometry,row);const auto leaf="VrvKillfeed."+Leaf(static_cast<int>(r),3);
                const auto bg=leaf+".Bg"+std::to_string(fit.bucket);
                Check(active.count(bg)!=0,"each entry selects its own content-sized background instead of combining names from other rows");
                Check(positions.count(leaf)!=0,"reduced-motion rows still receive their independent fitted position");
                const int x=positions.at("VrvKillfeed").first+positions.at(leaf).first+positions.at(bg).first;
                Check(x==row.x,"fitted background retains the chosen left or right screen anchor at either HUD scale");
                const int width=CfgPixels(S().geometry.widths[static_cast<size_t>(fit.bucket)],scale);
                Check(width<combined.width,"another entry's long name creates no phantom background width");
                if(r==1)Check(width>previousWidth,"the short Tank/Pilot row stays narrower than the mirrored long-name rows");
                previousWidth=width;
            }
        }
        mockHudScale=1;
    }
    auto retryLayout=S().layout;
    retryLayout.icon=160;
    retryLayout.rowHeight=164;
    const auto retryTexture=DeathTexture(retryLayout);
    Check(!S().deathTextures.count(retryTexture),"the failure fixture requests a new death texture size");
    S().dirty=true;mountFails=true;
    Check(!BuildHud(retryLayout,{})&&mountedFiles.count(retryTexture),"the failed mount attempted the new death texture");
    S().dirty=true;mountFails=false;
    Check(BuildHud(retryLayout,{})&&mountedFiles.count(retryTexture),"the next successful mount resends the unavailable death texture");
    // P1-07: Re-invoking BuildHud on an already-live identical layout reuses persistent
    // native controls directly with 0 mounts and 0 UseKillfeedFiles/IFace_ExecScaled calls!
    {
        const int beforeMounts = mounts, beforeCached = cachedExecutions;
        S().dirty = true;
        Check(BuildHud(retryLayout, {}), "P1-07: BuildHud succeeds on live identical layout");
        Check(mounts == beforeMounts && cachedExecutions == beforeCached,
              "P1-07: already-live layout reuses persistent controls with 0 mounts and 0 cached CFG executions");
    }
    // P1-05: Network mode keeps the full row controls for the local player's
    // observable death/bailout (attribution comes from shared world-0 events),
    // while Eligibility still hides remote AI/player deaths.
    {
        Release();
        mockNetwork = true;
        Begin();
        S().settings = Settings();
        S().settings.Set(Enabled, 1);
        S().settings.Set(FadeIn, 0);
        SyncHooks();
        mockTime = 2000;
        Update();
        Check(S().ready && !S().builtNetworkOnly, "P1-05: network mode mounts the full HUD for observable rows");
        Check(!S().sheetRasters.empty(), "P1-05: network mode prepares the configured reticle sheets for the full HUD");
        Check(mounted.find("CreateControl(\"OwnLeft\"") != std::string::npos &&
              mounted.find("CreateControl(\"Ret0\"") != std::string::npos &&
              mounted.find("CreateControl(\"W") != std::string::npos &&
              mounted.find("CreateControl(\"K0\"") != std::string::npos &&
              mounted.find("CreateControl(\"K1\"") != std::string::npos,
              "P1-05: network HUD keeps Own/Ret/W/K controls for local death rows");
        // Hostile human kills local player in network mode: attributed weapon,
        // killer craft and victim render in the full HUD.
        units[1] = Unit{}; units[1].odf = "ivscout"; units[1].human = true; units[1].person = true; units[1].name = "Owner"; units[1].team = 1;
        units[2] = Unit{}; units[2].odf = "ivtank"; units[2].human = true; units[2].name = "EnemyPlayer"; units[2].weapons[0] = "gmini"; units[2].team = 6;
        units[3].odf = "bolt";
        combat::Shot(2, "bolt", 3); combat::Ordnance(2, 1, "bolt");
        auto netDeath = Event(11001);
        netDeath.time = mockTime;
        netDeath.victim = {1, true, true, true, 1};
        netDeath.killer = {2, true, false, false, 6};
        netDeath.humanDeath = true;
        combat::Publish(netDeath, 1, 2);
        mockTime += 0.1;
        Update();
        Check(ActivePrefix("VrvKillfeed.R0P3.KName") && ActivePrefix("VrvKillfeed.R0P3.Ret") &&
              S().queue.rows.size() == 1 && S().queue.rows[0].killer.reticle == "gminigun" &&
              active.count("VrvKillfeed.R0P3.V" + std::to_string(CanonicalIconControl(S().icons, 2, static_cast<size_t>(S().queue.rows[0].victim.craftIcon)))),
              "P1-05: network hostile death renders killer, reticle, and victim icon cleanly");
        S().section = 6;
        auto pRows = PanelRows();
        int previewIdx = -1, clearIdx = -1;
        for (size_t i = 0; i < pRows.size(); ++i) {
            if (pRows[i].action == "preview") previewIdx = static_cast<int>(i);
            if (pRows[i].action == "clear") clearIdx = static_cast<int>(i);
        }
        Action(previewIdx, 1);
        mockTime += 0.1;
        Update();
        Check(!S().builtNetworkOnly && active.count("VrvKillfeed.R0P3.OwnLeft") && active.count("VrvKillfeed.R0P3.Ret0"),
              "P1-05: Preview in network mode mounts full HUD with OwnLeft and Reticle");
        Action(clearIdx, 1);
        mockTime += 0.1;
        Update();
        Check(!S().builtNetworkOnly, "P1-05: clearing Preview in network mode keeps the full HUD");
        mockNetwork = false;
        Release();
    }
    // P0-05 (Audit IV): Warm reticlecache-v1 hit must skip ReticleSheet() WIC decode & tint
    // completely (0 sheetReads on warm mission start), while changing pack or tint invalidates.
    {
        selectedPack = 1;
        selectedTint = 2;
        missingSheet = false;
        reticleStyleReady = true;
        mockNetwork = false;
        Begin();
        S().settings = Settings();
        S().settings.Set(Enabled, 1);
        S().settings.Set(WeaponIcon, 1);
        S().settings.Set(WeaponReticle, 1);
        SyncHooks();
        const int readsColdStart = sheetReads;
        mockTime = 3000;
        Update();
        const int readsAfterCold = sheetReads;
        Check(readsAfterCold > readsColdStart && S().ready,
              "P0-05: cold mission start decodes reticle sheets and populates reticlecache-v1");
        Release();

        // Warm second mission start with identical pack & tint must reuse cached DDS directly
        // without calling crosshair::ReticleSheet() (zero WIC decode / zero CPU pixel tint).
        Begin();
        S().settings = Settings();
        S().settings.Set(Enabled, 1);
        S().settings.Set(WeaponIcon, 1);
        S().settings.Set(WeaponReticle, 1);
        SyncHooks();
        const int readsWarmStart = sheetReads;
        mockTime = 3010;
        Update();
        Check(sheetReads == readsWarmStart && S().ready && !S().sheetRasters.empty(),
              "P0-05: warm mission start hits reticlecache-v1 with ZERO ReticleSheet decodes");

        // Changing tint must invalidate and re-decode.
        selectedTint = 3;
        mockTime = 3020;
        Update();
        Check(sheetReads > readsWarmStart,
              "P0-05: changing reticle tint invalidates reticlecache-v1 and re-decodes");
        Release();
    }
    const auto resolvedProfile=fs::absolute(testProfile).lexically_normal();
    Check(fs::equivalent(resolvedProfile.parent_path(),fs::temp_directory_path())&&!fs::is_symlink(resolvedProfile)&&resolvedProfile.filename().wstring().find(L"VRV-killfeed-host-")==0,"cleanup remains in allocated test root");fs::remove_all(resolvedProfile);
    std::printf("PASS: %d production Killfeed host checks\n",checks);
}
