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
constexpr int kEDITOR_ROWS=14;
constexpr int kEDITOR_SECTIONS=7;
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
    if(E().section>=4) {
        rows.push_back({"Sounds master",S().settings.sounds?"On":"Off","audio.master"});
        const auto&v=S().settings.soundSettings.voice[E().section-4];
        for(const auto&f:sound::Fields){const int value=sound::Value(v,f.key);rows.push_back({f.label,f.high==1?(value?"On":"Off"):std::to_string(value),"audio."+std::string(f.key)});}
        rows.push_back({"Reset this sound's variations","Defaults","audio.reset"});
        rows.push_back({"Reset ALL sound variations","Defaults","audio.resetall"});
        return rows;
    }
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
    rows.push_back({"Reset this page to defaults","Defaults","resetpage"});
    rows.push_back({"Reset selected profile to defaults","Defaults","reset"});
    return rows;
}
const char *EditorHelp(const std::string &key) {
    if(key=="audio.master")return "Enable Hitmark sounds. This is the same master switch as on the Hitmarks page.";
    if(key=="audio.reset")return "Reset pitch, full length and cutoff for this sound only; Normal, Heavy and Kill are independent.";
    if(key=="audio.resetall")return "Reset all three sounds' variations. Visual styles and the sounds master switch stay as set.";
    if(key.rfind("audio.pitch",0)==0)return "Random pitch within this percentage range. Full-clip duration is preserved independently; Off uses original pitch.";
    if(key.rfind("audio.stretch",0)==0)return "Random full-clip length as a percentage of the source. Time stretching preserves the independently chosen pitch.";
    if(key.rfind("audio.cutoff",0)==0)return "Stop at a random time in milliseconds, with a short fade at the cut. Caps playback; never extends a shorter sound. Off plays its full length.";
    if(key=="profile")return "Choose the shared style, a weapon category or an individual weapon. Selecting does not edit it.";
    if(key=="custom")return "Inherit follows the shared or category style. Custom keeps an independent style for this profile.";
    if(key=="copy")return "Copy the shared style into the selected profile and enable its custom override.";
    if(key=="resetpage")return "Restore only this style page in the selected profile. Other pages and profiles keep their values.";
    if(key=="reset")return "Restore every style page in the selected profile. Other profiles keep their values.";
    if(key=="size")return "Scale the mark's arms. Gap and stroke thickness are controlled separately.";
    if(key=="gap")return "Space between the reticle and the mark in screen pixels.";
    if(key=="stroke")return "Thickness of the mark's arms.";
    if(key=="length.normal")return "Arm length of an ordinary hit, before overall size scaling.";
    if(key=="length.heavy")return "Arm length for a single attack dealing more than 40% of the victim's hull.";
    if(key=="length.kill")return "Arm length for a confirmed kill.";
    if(key=="angle")return "Angle of the mark's arms in degrees.";
    if(key=="opacity")return "Opacity of the entire mark before fade-in and fade-out.";
    if(key=="colour.normal")return "Colour of an ordinary confirmed hit.";
    if(key=="colour.heavy")return "Colour of a hit dealing more than 40% of the victim's hull in one attack.";
    if(key=="colour.kill")return "Colour of a confirmed kill.";
    if(key=="animate")return "Enable motion. Off keeps a static flash while retaining the chosen animation settings.";
    if(key=="animation")return "Choose how the arms move: expand, pulse, contract, twist or flutter their tips.";
    if(key=="amplitude")return "Maximum motion distance of the animated arms or tips.";
    if(key=="speed")return "Speed of the selected motion relative to its standard rate.";
    if(key=="duration")return "Length of the flash relative to the normal, heavy or kill class's standard duration.";
    if(key=="retrigger")return "Move the tips again on repeated hits instead of retaining the current motion phase.";
    if(key=="fade.in")return "Percentage of the flash spent fading in.";
    if(key=="fade.out")return "Percentage of the flash spent fading out.";
    if(key=="easing")return "Motion curve: constant speed, ease out, smooth step or spring.";
    if(key=="cycles")return "Number of oscillations within one animation cycle.";
    if(key=="tip.start")return "Position along each arm where the moving tip starts; higher values leave more of the arm fixed.";
    return "";
}
void EditorRefresh() {
    if(!E().made)return;
    const bool audioPage=E().section>=4;
    if(IFace_IsActive("VrvHitEditor.ResetProfile")==audioPage){if(audioPage)IFace_Deactivate("VrvHitEditor.ResetProfile");else IFace_Activate("VrvHitEditor.ResetProfile");}
    const auto rows=EditorRows();
    for(int i=0;i<kEDITOR_ROWS;++i) {
        const std::string n=std::to_string(i);
        for(const char *side:{"Minus","Plus"}){
            const std::string control="VrvHitEditor."+std::string(side)+n;
            const bool visible=i<(int)rows.size();
            if(IFace_IsActive(control.c_str())!=visible){if(visible)IFace_Activate(control.c_str());else IFace_Deactivate(control.c_str());}
        }
        const std::string label=i<static_cast<int>(rows.size())?(E().row==i?"> ":"  ")+rows[i].label:"";
        const std::string value=i<static_cast<int>(rows.size())?rows[i].value:"";
        IFace_SetString(("vrv.hitedit.label"+n).c_str(),uitext::Fit(label,235).c_str());
        IFace_SetString(("vrv.hitedit.value"+n).c_str(),uitext::Fit(value,230).c_str());
    }
    std::string help,defaults=audioPage?"Reset page restores this sound's variations only. All three effects default to Off.":"Reset page: this profile's current page. Reset profile: all its style pages. Other profiles stay.";
    if(E().row>=0 && E().row<(int)rows.size()) {
        const auto &key=rows[E().row].key;help=EditorHelp(key);
        if(key=="profile")help=ProfileName()+". "+help;
        if(key=="custom")defaults=E().profile?"Default mode: Inherit. A style reset creates a Custom default style for this profile.":"Shared base style. Category and weapon profiles may inherit or override it.";
        for(const auto &f:StyleFields)if(key==f.key) {
            const int value=StyleValue(Style(),key);std::string shown=std::to_string(value);
            if(key.rfind("colour.",0)==0)shown=kCOLOUR_NAMES[value];else if(key=="animation")shown=AnimationNames[value];
            else if(key=="easing")shown=EasingNames[value];else if(f.high==1)shown=value?"On":"Off";
            defaults="Default: "+shown+". Resets affect the selected profile only; other profiles stay.";
        }
        if(key.rfind("audio.",0)==0)for(const auto&f:sound::Fields)if(key=="audio."+std::string(f.key)){
            const int value=sound::Value(sound::Variation(),f.key);
            defaults="Default: "+(f.high==1?std::string(value?"On":"Off"):std::to_string(value))+". Applies to this sound only; visual and weapon profiles stay.";
        }
    }
    const auto lines=gameprefs::HelpLines(help);
    for(int n=0;n<2;++n)IFace_SetString(("vrv.hitedit.help"+std::to_string(n)).c_str(),n<(int)lines.size()?vrv::iface::Fit(lines[n]).c_str():"");
    IFace_SetString("vrv.hitedit.defaults",vrv::iface::Fit(defaults).c_str());
    IFace_SetString("vrv.hitedit.status",vrv::iface::Fit(audioPage&&!S().soundError.empty()?S().soundError:E().status).c_str());
}
bool SaveEditor() {
    const auto folder=vrv::profile::Folder();if(folder.empty())return false;
    const fs::path path=fs::path(folder)/L"VRV-hitmarkers.txt",temp=fs::path(folder)/L"VRV-hitmarkers.txt.tmp";
    const auto text=SaveStyles(S().settings,S().settings.profiles);
    {std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.write(text.data(),text.size());if(!out)return false;}
    if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return false;
    const auto audioPath=fs::path(folder)/L"VRV-hitmark-sounds.txt",audioTemp=fs::path(folder)/L"VRV-hitmark-sounds.txt.tmp";
    const auto sounds=sound::Save(S().settings.soundSettings);
    {std::ofstream out(audioTemp,std::ios::binary|std::ios::trunc);out.write(sounds.data(),sounds.size());if(!out)return false;}
    if(!MoveFileExW(audioTemp.c_str(),audioPath.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return false;
    gameprefs::SaveHitmarkers(S().settings);return true;
}
void EditorPreview() {
    RECT viewport={};
    if(!GetClientRect(GetActiveWindow(),&viewport))return;
    S().previewPinned=true;
    S().previewX=(viewport.right-viewport.left)*0.5f+260*S().scale;
    S().previewY=(viewport.bottom-viewport.top)*0.5f-48*S().scale;
    if(!PrepareStyle(SelectedStyle()))return;
    S().previewing=true;
    // Raise this isolated sample above the editor's background.
    Hide();
    Trigger(S().timeline,static_cast<Kind>(E().previewKind),GetTime());Show();
    if(E().section>=4)Play(static_cast<Kind>(E().previewKind));
    E().nextPreview=GetTime()+0.08;
}
void EditorEdit(int row,int direction) {
    const auto rows=EditorRows();if(row<0 || row>=static_cast<int>(rows.size()))return;
    E().row=row;const auto key=rows[row].key;
    if(E().section>=4) {
        Settings next=S().settings;auto&v=next.soundSettings.voice[E().section-4];
        if(key=="audio.master")next.sounds=!next.sounds;
        else if(key=="audio.reset")v=sound::Variation();
        else if(key=="audio.resetall")next.soundSettings=sound::Settings();
        else for(const auto&f:sound::Fields)if(key=="audio."+std::string(f.key)){
            const int current=sound::Value(v,f.key);sound::Set(v,f.key,f.high==1?!current:std::clamp(current+direction*f.step,f.low,f.high));break;
        }
        SetSettings(next);E().previewKind=E().section-4;
        E().status=SaveEditor()?"Sound settings saved; effects are independent. Preview uses current settings.":"Could not save; current sound edits are temporary.";
        EditorPreview();EditorRefresh();return;
    }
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
        else if(key=="resetpage")ResetStyleSection(style,E().section);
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
    if(E().section>=4&&(code==2||code==3)){if(code==2){const auto rows=EditorRows();for(size_t i=0;i<rows.size();++i)if(rows[i].key=="audio.reset"){EditorEdit(static_cast<int>(i),1);break;}}return;}
    if(code==2 || code==3){const auto rows=EditorRows();const std::string key=code==2?"resetpage":"reset";for(size_t i=0;i<rows.size();++i)if(rows[i].key==key){EditorEdit(static_cast<int>(i),1);break;}if(E().status.find("Could not save")==std::string::npos)E().status=code==2?"Current page reset to defaults; other style pages kept.":"Selected profile reset to defaults; other profiles kept.";EditorRefresh();return;}
    if(code>=10&&code<10+kEDITOR_SECTIONS){E().section=code-10;E().row=0;if(E().section>=4)E().previewKind=E().section-4;EditorRefresh();return;}
    if(code>=20&&code<23){E().previewKind=code-20;E().loop=false;EditorPreview();return;}
    if(code==23){E().loop=!E().loop;if(E().loop)EditorPreview();else ResetEvidence();E().status=E().loop?"Preview series running; press again to stop.":"Preview stopped.";EditorRefresh();return;}
    if(code>=100&&code<100+kEDITOR_ROWS*2)EditorEdit((code-100)/2,code%2?1:-1);
}
} // namespace
std::string EditorPanelConfig() {
    using namespace gameprefs;
    std::string out="ConfigureVarSys(){CreateInteger(\"vrv.hitedit.press\",0);CreateString(\"vrv.hitedit.status\",\"\");CreateString(\"vrv.hitedit.preview\",\"Preview series\");";
    for(int i=0;i<kEDITOR_ROWS;++i){const auto n=std::to_string(i);out+="CreateString(\"vrv.hitedit.label"+n+"\",\"\");CreateString(\"vrv.hitedit.value"+n+"\",\"\");";}
    out+=gameprefs::HelpVars("vrv.hitedit");out+="}\n"+gameprefs::PanelWindow("VrvHitEditor","Hitmarker studio - styles and sounds");
    for(int i=0;i<kEDITOR_ROWS;++i){const int y=gameprefs::kEDITOR_TOP+i*gameprefs::kEDITOR_PITCH;const auto n=std::to_string(i);
        out+=StaticCfg("Label"+n,0,y,235,13,"%s",("vrv.hitedit.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,240,y,230,13,"%s",("vrv.hitedit.value"+n).c_str(),"LEFT");
        out+=ButtonCfg("Minus"+n,474,y,28,"-",EditorCommand(100+i*2));out+=ButtonCfg("Plus"+n,506,y,28,"+",EditorCommand(101+i*2));}
    out+=StaticCfg("Sample",555,10,250,13,"Preview (scaled to fit)",nullptr,"CENTER");
    const char*names[]={"Geometry","Colours","Animation","Fade / motion","Sound Normal","Sound Heavy","Sound Kill"};
    for(int i=0;i<kEDITOR_SECTIONS;++i)out+=ButtonCfg("Section"+std::to_string(i),i*94,hudtune::kTAB_Y,92,names[i],EditorCommand(10+i));
    const char*kinds[]={"Normal","Heavy","Kill"};
    for(int i=0;i<3;++i)out+=ButtonCfg("Preview"+std::to_string(i),340+i*75,280,72,kinds[i],EditorCommand(20+i));
    out+=ButtonCfg("Series",570,280,244,"Preview series",EditorCommand(23));
    out+=ButtonCfg("ResetPage",0,hudtune::kSLOT_Y,190,"Reset page to defaults",EditorCommand(2));
    out+=ButtonCfg("ResetProfile",194,hudtune::kSLOT_Y,230,"Reset profile to defaults",EditorCommand(3));
    out+=HelpCfg("vrv.hitedit");
    out+=StaticCfg("Status",0,hudtune::kSTATUS_Y,hudtune::kPANEL_W,13,"%s","vrv.hitedit.status","LEFT");
    out+=StaticCfg("Keys",0,hudtune::kNOTE_Y,hudtune::kPANEL_W,13,"Click a label for help. Arrows select/edit; PgUp/PgDn sections; Backspace returns; Ctrl+. closes.",nullptr,"LEFT");
    out+=ButtonCfg("Back",hudtune::kCLOSE_X,hudtune::kCLOSE_Y,hudtune::kCLOSE_W,"Back",EditorCommand(1));
    out+=StaticCfg("Hint",430,hudtune::kSLOT_Y,385,13,"Defaults: selected style or sound.",nullptr,"LEFT");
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
    E().open=true;IFace_SetInteger("vrv.hitedit.press",0);IFace_Activate(EditorWindow);EditorRefresh();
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
        else if(i<7){E().section=(E().section+kEDITOR_SECTIONS+(i==5?-1:1))%kEDITOR_SECTIONS;E().row=0;if(E().section>=4)E().previewKind=E().section-4;}
        else if(i==7){EditorPress(1);return;}else {EditorHide();return;}
        EditorRefresh();
    }E().keys[i]=down[i];}
}
void EditorClick(int x,int y,int width,int height) {
    const float scale=RuntimeHudScale();if(width<=0 || height<=0 || !(scale>0))return;
    float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,false,xx,yy);
    auto buttons=gameprefs::EditorButtons(kEDITOR_ROWS,0,474,506);
    for(int i=0;i<kEDITOR_SECTIONS;++i)buttons.push_back({i*94,hudtune::kTAB_Y,92,gameprefs::kBUTTON_H,10+i});
    for(int i=0;i<3;++i)buttons.push_back({340+i*75,280,72,gameprefs::kBUTTON_H,20+i});
    buttons.push_back({570,280,244,gameprefs::kBUTTON_H,23});
    const int code=gameprefs::EditorHit(buttons,xx,yy);
    if(code){EditorPress(code);return;}
    const int row=gameprefs::EditorRowAt(yy,static_cast<int>(EditorRows().size()));
    if(xx>=0 && xx<474 && row>=0){E().row=row;EditorRefresh();}
}
