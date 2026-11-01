// Included by HitmarkerHost.cpp: one owner for settings, files and previews.
namespace {
struct HitEditor {
    bool made=false,open=false,keys[9]={},loop=false;
    int profile=0,section=0,row=0,previewKind=0;
    double nextPreview=0;
    std::vector<std::string> weapons;
    std::string status="Changes save immediately. Inherit keeps the shared style.";
};
HitEditor &E(){static HitEditor e;return e;}
const char*const EditorWindow="|VrvHitEditor";
int ProfileCount(){return 1+WeaponCount+static_cast<int>(E().weapons.size());}
WeaponStyle *SelectedProfile(Settings&s) {
    if(E().profile==0)return nullptr;
    if(E().profile<=WeaponCount)return &s.profiles.categories[E().profile-1];
    return &s.profiles.weapons[E().weapons[E().profile-WeaponCount-1]];
}
Style SelectedStyle() {
    Settings&s=S().settings;
    if(!E().profile)return s;
    if(E().profile<=WeaponCount)return ForWeapon(s,static_cast<WeaponKind>(E().profile-1));
    const auto id=E().weapons[E().profile-WeaponCount-1];
    const auto found=S().catalog.find(id);
    return ForWeapon(s,found==S().catalog.end()?UnknownWeapon:found->second.category,id);
}
std::string ProfileName() {
    if(!E().profile)return "Shared / default";
    if(E().profile<=WeaponCount)return std::string("Category: ")+WeaponNames[E().profile-1];
    return "Weapon: "+E().weapons[E().profile-WeaponCount-1];
}
struct EditorRow {std::string label,value,key;};
std::vector<EditorRow> EditorRows() {
    std::vector<EditorRow> rows;
    rows.push_back({"Selected profile",ProfileName(),"profile"});
    auto*p=SelectedProfile(S().settings);
    rows.push_back({"Profile mode",p?(p->custom?"Custom":"Inherit"):"Shared style","custom"});
    const Style style=SelectedStyle();
    for(const auto&f:StyleFields)if(f.section==E().section) {
        const int v=StyleValue(style,f.key);std::string value=std::to_string(v);
        if(std::string(f.key).rfind("colour.",0)==0)value=kCOLOUR_NAMES[v];
        else if(!strcmp(f.key,"animation"))value=AnimationNames[v];
        else if(!strcmp(f.key,"easing"))value=EasingNames[v];
        else if(f.high==1)value=v?"On":"Off";
        rows.push_back({f.label,value,f.key});
    }
    rows.push_back({"Copy shared style into this profile","Copy","copy"});
    rows.push_back({"Reset selected style","Defaults","reset"});
    return rows;
}
void EditorRefresh() {
    if(!E().made)return;
    const auto rows=EditorRows();
    for(int i=0;i<12;++i) {
        const std::string n=std::to_string(i);
        const std::string label=i<static_cast<int>(rows.size())?(E().row==i?"> ":"  ")+rows[i].label:"";
        const std::string value=i<static_cast<int>(rows.size())?rows[i].value:"";
        IFace_SetString(("vrv.hitedit.label"+n).c_str(),vrv::iface::Fit(label).c_str());
        IFace_SetString(("vrv.hitedit.value"+n).c_str(),vrv::iface::Fit(value).c_str());
    }
    IFace_SetString("vrv.hitedit.status",vrv::iface::Fit(E().status).c_str());
}
bool SaveEditor() {
    const auto folder=vrv::profile::Folder();if(folder.empty())return false;
    const fs::path path=fs::path(folder)/L"VRV-hitmarkers.txt",temp=fs::path(folder)/L"VRV-hitmarkers.txt.tmp";
    const auto text=SaveStyles(S().settings,S().settings.profiles);
    {std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.write(text.data(),text.size());if(!out)return false;}
    if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return false;
    gameprefs::SaveHitmarkers(S().settings);return true;
}
void EditorPreview() {
    if(!PrepareStyle(SelectedStyle()))return;
    S().previewing=true;
    RECT viewport={};
    if(GetClientRect(GetActiveWindow(),&viewport)) {
        S().previewPinned=true;
        S().previewX=(viewport.right-viewport.left)*0.5f+260*S().scale;
        S().previewY=(viewport.bottom-viewport.top)*0.5f-48*S().scale;
    }
    // Raise this isolated sample above the editor's background.
    Hide();
    Trigger(S().timeline,static_cast<Kind>(E().previewKind),GetTime());Show();
    E().nextPreview=GetTime()+0.08;
}
void EditorEdit(int row,int direction) {
    const auto rows=EditorRows();if(row<0 || row>=static_cast<int>(rows.size()))return;
    E().row=row;const auto key=rows[row].key;
    if(key=="profile"){E().profile=(E().profile+ProfileCount()+direction)%ProfileCount();E().status=ProfileName();EditorRefresh();return;}
    Settings next=S().settings;auto *p=SelectedProfile(next);
    Style style=SelectedStyle();
    if(key=="custom") {
        if(!p){E().status="Shared style always applies unless a category or weapon overrides it.";EditorRefresh();return;}
        if(!p->custom)p->style=style;p->custom=!p->custom;
    }else if(key=="copy") {
        if(p){p->style=next;p->custom=true;}else {EditorRefresh();return;}
    }else {
        if(key=="reset")style=Style();
        else for(const auto&f:StyleFields)if(key==f.key) {
            const int current=StyleValue(style,key);
            int value=std::clamp(current+direction*f.step,f.low,f.high);
            if(f.high==1)value=!current;
            else if(key=="animation" || key=="easing" || key.rfind("colour.",0)==0)value=(current+f.high+1+direction)%(f.high+1);
            SetStyleValue(style,key,value);break;
        }
        if(p){p->style=style;p->custom=true;}else static_cast<Style&>(next)=style;
    }
    SetSettings(next);
    E().status=SaveEditor()?ProfileName()+": saved":"Could not save; current edits are temporary.";
    EditorPreview();EditorRefresh();
}
std::string EditorCommand(int code){return "Cmd(\"vrv.hitedit.press "+std::to_string(code)+"\");";}
void EditorPress(int code) {
    if(code==1){EditorHide();gameprefs::Show(5);return;}
    if(code>=10&&code<14){E().section=code-10;E().row=0;EditorRefresh();return;}
    if(code>=20&&code<23){E().previewKind=code-20;E().loop=false;EditorPreview();return;}
    if(code==23){E().loop=!E().loop;if(E().loop)EditorPreview();else ResetEvidence();E().status=E().loop?"Preview series running; press again to stop.":"Preview stopped.";EditorRefresh();return;}
    if(code>=100&&code<124)EditorEdit((code-100)/2,code%2?1:-1);
}
} // namespace
std::string EditorPanelConfig() {
    using namespace gameprefs;
    std::string out="ConfigureVarSys(){CreateInteger(\"vrv.hitedit.press\",0);CreateString(\"vrv.hitedit.status\",\"\");CreateString(\"vrv.hitedit.preview\",\"Preview series\");";
    for(int i=0;i<12;++i){const auto n=std::to_string(i);out+="CreateString(\"vrv.hitedit.label"+n+"\",\"\");CreateString(\"vrv.hitedit.value"+n+"\",\"\");";}
    out+="}\nCreateControl(\"VrvHitEditor\",\"WINDOW\"){Geometry(\"HCENTRE\",\"VCENTRE\");Position(0,0);Size(760,312);BorderSize(10);BevelSize(5);Style(\"OUTLINE\");Title(\"Hitmarker studio - categories and individual weapons\");TitleFont(\"MEDIUM\");\n";
    for(int i=0;i<12;++i){const int y=10+i*17;const auto n=std::to_string(i);
        out+=StaticCfg("Label"+n,0,y,235,13,"%s",("vrv.hitedit.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,240,y,230,13,"%s",("vrv.hitedit.value"+n).c_str(),"LEFT");
        out+=ButtonCfg("Minus"+n,474,y,28,"-",EditorCommand(100+i*2));out+=ButtonCfg("Plus"+n,506,y,28,"+",EditorCommand(101+i*2));}
    out+=StaticCfg("Sample",555,10,195,13,"Live preview",nullptr,"CENTER");
    const char*names[]={"Geometry","Colours","Animation","Fade / motion"};
    for(int i=0;i<4;++i)out+=ButtonCfg("Section"+std::to_string(i),i*84,220,82,names[i],EditorCommand(10+i));
    const char*kinds[]={"Normal","Heavy","Kill"};
    for(int i=0;i<3;++i)out+=ButtonCfg("Preview"+std::to_string(i),340+i*75,220,72,kinds[i],EditorCommand(20+i));
    out+=ButtonCfg("Series",570,220,184,"Preview series",EditorCommand(23));
    out+=StaticCfg("Status",0,245,750,13,"%s","vrv.hitedit.status","LEFT");
    out+=StaticCfg("Keys",0,265,750,13,"Up/Down select; Left/Right edit; PgUp/PgDn sections; Backspace returns; Ctrl+. closes.",nullptr,"LEFT");
    out+=ButtonCfg("Back",665,290,89,"Back",EditorCommand(1));
    out+=StaticCfg("Hint",0,290,650,13,"Weapon profiles include equipped weapons and weapons saved earlier.",nullptr,"LEFT");
    return out+"}\n";
}
void EditorOpen() {
    if(!S().started)return;
    if(!E().made){if(!DoesFileExist("vrv_hiteditor.cfg"))return;IFace_Exec("vrv_hiteditor.cfg");E().made=true;IFace_Deactivate(EditorWindow);}
    CatalogWeapons(GetPlayerHandle(GetLocalPlayerTeamNumber()));
    std::map<std::string,bool> ids;
    for(const auto&p:S().settings.profiles.weapons)ids[p.first]=true;
    for(const auto&p:S().catalog)ids[p.first]=true;
    E().weapons.clear();for(const auto&p:ids)E().weapons.push_back(p.first);
    E().profile=std::clamp(E().profile,0,ProfileCount()-1);E().row=0;E().loop=false;
    for(bool&k:E().keys)k=true;
    gameprefs::Hide();IFace_Deactivate("|VrvHudTuner");
    E().open=true;IFace_SetInteger("vrv.hitedit.press",0);EditorRefresh();IFace_Activate(EditorWindow);
}
void ResetEditor(){E()=HitEditor();}
bool EditorShown(){return E().made && E().open && IFace_IsActive(EditorWindow+1);}
void EditorHide(){if(E().made)IFace_Deactivate(EditorWindow);E().open=E().loop=false;ResetEvidence();}
void EditorUpdate() {
    if(!EditorShown())return;
    if(IFace_GetInteger("options.entered")!=0){EditorHide();return;}
    const int code=IFace_GetInteger("vrv.hitedit.press");if(code){IFace_SetInteger("vrv.hitedit.press",0);EditorPress(code);}
    if(E().loop && GetTime()>=E().nextPreview)EditorPreview();
}
void EditorKeyboard(const hudtune::Keys&k) {
    const bool down[]={k.up,k.down,k.left,k.right,k.enter,k.pageUp,k.pageDown,k.back,k.toggle};
    for(int i=0;i<9;++i){if(down[i]&&!E().keys[i]) {
        if(i<2){const int count=static_cast<int>(EditorRows().size());E().row=(E().row+count+(i?1:-1))%count;}
        else if(i<5)EditorEdit(E().row,i==2?-1:1);
        else if(i<7){E().section=(E().section+4+(i==5?-1:1))%4;E().row=0;}
        else if(i==7){EditorPress(1);return;}else {EditorHide();return;}
        EditorRefresh();
    }E().keys[i]=down[i];}
}
void EditorClick(int x,int y,int width,int height) {
    const float scale=RuntimeHudScale();if(width<=0 || height<=0 || !(scale>0))return;
    float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,xx,yy);
    if(yy>=10&&yy<214&&xx>=474&&xx<534)EditorPress(100+(static_cast<int>(yy)-10)/17*2+(xx>=506?1:0));
    if(yy>=220&&yy<230){if(xx>=0&&xx<336)EditorPress(10+static_cast<int>(xx)/84);else if(xx>=340&&xx<565)EditorPress(20+static_cast<int>(xx-340)/75);else if(xx>=570&&xx<754)EditorPress(23);}
    if(yy>=290&&yy<300&&xx>=665&&xx<754)EditorPress(1);
}
