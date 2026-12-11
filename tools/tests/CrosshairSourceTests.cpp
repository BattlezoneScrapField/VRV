#include "CrosshairSize.h"
#include "ReticleSourceResolver.h"
#include <filesystem>
#include <map>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace fs=std::filesystem;
using namespace vrv::crosshair;
static int checks=0,sourceReads=0,bodyReads=0;
static size_t advertised=0;
static std::map<std::string,std::string> vfs,profile;
static void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Crosshair source: %s\n",why);std::exit(1);}}
static Picture Image(int value){Picture out;out.w=32;out.h=16;out.rgba.resize(32*16*4);for(size_t i=0;i<out.rgba.size();i+=4){out.rgba[i]=static_cast<uint8_t>(value);out.rgba[i+1]=30;out.rgba[i+2]=70;out.rgba[i+3]=static_cast<uint8_t>((i/4)%256);}return out;}
[[maybe_unused]] static bool DoesFileExist(const char*name){return vfs.count(name)!=0;}
[[maybe_unused]] static bool LoadFile(const char*name,void*out,size_t&size){const auto found=vfs.find(name);if(found==vfs.end())return false;const auto n=advertised?advertised:found->second.size();if(!out){size=n;return false;}++bodyReads;if(size<found->second.size())return false;std::memcpy(out,found->second.data(),found->second.size());size=found->second.size();return true;}
namespace vrv {namespace crosshair {
struct State {bool loaded=true;int pack=0;Tint tint[kTINT_TARGETS];uint8_t themeRgb[3]={0,112,224};};
static State state;
static State& Current(){return state;}
static fs::path Folder(){return fs::path("private-profile");}
[[maybe_unused]] static std::string ReadAll(const fs::path&p){const auto found=profile.find(p.generic_string());return found==profile.end()?std::string():found->second;}
static bool Source(int pack,int,Picture&out){++sourceReads;out=Image(10+pack);return true;}
// Audit IX moved ReticleSheet onto ResolveLiveReticle; this fixture supplies
// the same contract from its own vfs/profile tables. Built-in pack art is
// carried as a marker and decoded by the Png stub below, exactly as the
// production lossless path carries decoded item bytes.
static bool Png(const std::string &bytes, Picture &out){if(bytes.size()!=10||bytes.compare(0,6,"FIXPNG")!=0)return false;int value=0;std::memcpy(&value,bytes.data()+6,4);out=Image(value);return true;}
static bool ResolveLiveReticle(int pack,const std::string &name,ResolvedReticleSource &out)
{
    out=ResolvedReticleSource{};
    pack=Clamp(pack);
    const auto external=[&](std::string &bytes)->bool{
        bytes.clear();
        if(name.empty()||name.size()>8||name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")!=std::string::npos)return false;
        const std::string file=name+".dds";
        const auto found=vfs.find(file);
        if(found==vfs.end())return false;
        if(advertised&&advertised>kMAX_RETICLE_SOURCE_BYTES)return false;
        bytes=found->second;
        if(bytes.size()<128||bytes.size()>kMAX_RETICLE_SOURCE_BYTES)return false;
        const auto own=profile.find((Folder()/file).generic_string());
        if(own!=profile.end()&&own->second==bytes)return false;
        if(!ValidateDds(bytes,2048))return false;
        return true;
    };
    int stockIndex=-1;
    for(int r=0;r<kRETICLE_COUNT;++r)if(name==kRETICLES[r]){stockIndex=r;break;}
    if(stockIndex>=0&&Carries(pack,stockIndex))
    {
        Picture picture;
        if(!Source(pack,stockIndex,picture))return false;
        char marker[10]={'F','I','X','P','N','G'};
        const int value=10+pack;
        std::memcpy(marker+6,&value,4);
        out.kind=ReticleSourceKind::BuiltInPng;
        out.bytes.assign(marker,sizeof(marker));
        out.stockIndex=stockIndex;
        return true;
    }
    std::string bytes;
    if(external(bytes)){out.kind=ReticleSourceKind::ExternalDds;out.bytes=std::move(bytes);out.stockIndex=stockIndex;return true;}
    if(stockIndex<0)return false;
    Picture picture;
    if(!Source(pack,stockIndex,picture))return false;
    out.kind=ReticleSourceKind::StockDds;
    out.bytes=PictureDds(picture);
    out.stockIndex=stockIndex;
    return true;
}
#include "crosshair_source_impl.inc"
}}
int main(){Picture out;vfs["ir_cann.dds"]=PictureDds(Image(210));
    Check(ReticleSheet("ir_cann",out)&&out.w==32&&out.h==16&&out.rgba==Image(210).rgba&&sourceReads==0,"loaded external pack takes precedence over physical stock for Standard");
    state.pack=1;Check(ReticleSheet("ir_cann",out)&&out.rgba==Image(11).rgba&&sourceReads==1,"explicit VAC0.6 uses its selected lossless original");
    state.pack=5;vfs["ir_horn.dds"]=PictureDds(Image(170));
    Check(ReticleSheet("ir_horn",out)&&out.rgba==Image(170).rgba,"partial selected packs retain the native installed sheet for omitted art");
    state.pack=0;vfs["custom.dds"]=PictureDds(Image(190));
    Check(ReticleSheet("custom",out)&&out.rgba==Image(190).rgba,"native sprite tables may reference a safe third-party sheet name");
    Check(!ReticleSheet("../evil",out)&&!ReticleSheet("bad;cmd",out)&&!ReticleSheet(std::string(9,'a'),out),"resource names cannot introduce paths or interface commands");
    state.loaded=false;Check(!ReticleSheet("ir_cann",out),"uninitialized source selection fails closed");state.loaded=true;
    vfs["ir_cann.dds"]="invalid";Check(ReticleSheet("ir_cann",out)&&out.rgba==Image(10).rgba,"corrupt external DDS falls back to a valid stock source");
    vfs["custom.dds"]="invalid";Check(!ReticleSheet("custom",out),"missing custom sheet has no invented stock substitute");
    vfs["ir_cann.dds"]=PictureDds(Image(210));advertised=17*1024*1024;const int before=bodyReads;
    Check(ReticleSheet("ir_cann",out)&&out.rgba==Image(10).rgba&&bodyReads==before,"oversized resource refuses allocation and body read");advertised=0;
    auto huge=PictureDds(Image(210));const uint32_t oversized=2049;std::memcpy(&huge[16],&oversized,4);vfs["ir_cann.dds"]=huge;
    Check(ReticleSheet("ir_cann",out)&&out.rgba==Image(10).rgba,"texture dimensions are bounded before RGBA allocation");
    state.tint[kTINT_RETICLES]=MakeTint(kTINT_HUE,0,100,50);auto tinted=Image(10);Colour(tinted,state.tint[kTINT_RETICLES]);
    vfs["ir_cann.dds"]=PictureDds(tinted);profile[(Folder()/"ir_cann.dds").generic_string()]=vfs["ir_cann.dds"];
    Made made;made.pack=kPACKS[0].name;made.hud=1;made.tint=state.tint[kTINT_RETICLES];profile[(Folder()/kMADE_FILE).generic_string()]=MadeText(made);
    Check(ReticleSheet("ir_cann",out)&&out.rgba==tinted.rgba,"owned generated sheet uses original source and applies tint once");
    profile.clear();vfs["ir_cann.dds"]=PictureDds(Image(210));auto external=Image(210);Colour(external,state.tint[kTINT_RETICLES]);
    Check(ReticleSheet("ir_cann",out)&&out.rgba==external.rgba,"installed art retains transparency under the selected tint");
    state.tint[kTINT_RETICLES]=MakeTintFor(kTINT_RETICLES,kTINT_THEME,0,100,100);state.themeRgb[0]=220;state.themeRgb[1]=40;state.themeRgb[2]=10;
    auto themed=Image(210);Colour(themed,EffectiveTint(state.tint[kTINT_RETICLES],220,40,10));
    Check(ReticleSheet("ir_cann",out)&&out.rgba==themed.rgba,"Theme reticle mode tints installed art with the active HUD theme colour");
    std::printf("PASS: %d production Crosshair source checks\n",checks);
}
