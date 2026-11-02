#include "DamageDirection.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <filesystem>
#include <fstream>
using namespace vrv::damagedirection;
static int checks=0;
static void Check(bool ok,int line,const char* expression) {++checks;if(!ok){std::fprintf(stderr,"FAIL line %d: %s\n",line,expression);std::exit(1);}}
#define CHECK(x) Check(bool(x),__LINE__,#x)
static bool Near(float a,float b) {return std::fabs(a-b)<1e-5f;}
static Weights Facing(Vec vector) {return Bearing(vector,{1,0,0},{0,1,0},{0,0,1});}
static unsigned U32(const std::string& text,int at) {unsigned value=0;std::memcpy(&value,text.data()+at,4);return value;}
int main(int argc,char** argv) {
    CHECK(Facing({0,0,10})==Weights({1,0,0,0}));CHECK(Facing({0,0,-10})==Weights({0,0,1,0}));
    CHECK(Facing({10,0,0})==Weights({0,1,0,0}));CHECK(Facing({-10,0,0})==Weights({0,0,0,1}));
    CHECK(Facing({0,10,0})==Weights({1,0,0,0}));CHECK(Facing({0,-10,0})==Weights({0,0,1,0}));
    const auto diagonal=Facing({1,0,1});CHECK(Near(diagonal[Top],.70710678f)&&Near(diagonal[Right],.70710678f));
    CHECK(diagonal[Bottom]==0&&diagonal[Left]==0);
    // Rotate the view independently of the craft/world. The same world hit
    // must move from front to left when the player looks right.
    CHECK(Bearing({0,0,10},{0,0,-1},{0,1,0},{1,0,0})==Weights({0,0,0,1}));
    CHECK(Bearing({10,0,0},{0,0,-1},{0,1,0},{1,0,0})==Weights({1,0,0,0}));
    CHECK(Bearing({0,0,10},{-1,0,0},{0,1,0},{0,0,-1})==Weights({0,0,1,0}));
    CHECK(Bearing({0,0,10},{2,0,0},{0,3,0},{0,0,4})==Weights({1,0,0,0}));
    CHECK(Bearing({0,1,0},{1,0,0},{0,0,-1},{0,1,0})==Weights({1,0,0,0}));
    CHECK(Facing({})==Weights{});
    const float nan=std::numeric_limits<float>::quiet_NaN(),inf=std::numeric_limits<float>::infinity();
    for(const Vec bad:{Vec{nan,0,1},Vec{0,inf,0},Vec{inf,inf,inf}}) CHECK(Facing(bad)==Weights{});
    CHECK(Bearing({1,0,0},{},{0,1,0},{0,0,1})==Weights{});
    CHECK(Bearing({1,0,0},{1,0,0},{0,1,0},{1,0,0})==Weights{});
    CHECK(Bearing({1,0,0},{1,0,0},{nan,1,0},{0,0,1})==Weights{});
    for(int angle=0;angle<360;++angle) {
        const float radians=angle*.01745329252f;
        const auto weights=Facing({std::sin(radians),.37f,std::cos(radians)});
        bool any=false;for(float weight:weights) {CHECK(std::isfinite(weight)&&weight>=0&&weight<=1);any=any||weight>0;}
        CHECK(any&&!(weights[Top]>0&&weights[Bottom]>0)&&!(weights[Right]>0&&weights[Left]>0));
    }
    Timeline timeline;
    CHECK(timeline.Frame(Top,1,.5)==-1);CHECK(!timeline.Hit({},1,.5));
    CHECK(timeline.Hit({1,0,0,0},1,.5));CHECK(timeline.Frame(Top,1,.5)==7);
    CHECK(timeline.Frame(Top,1.25,.5)==3);CHECK(timeline.Frame(Top,1.5,.5)==-1);
    CHECK(timeline.Frame(Top,.99,.5)==-1);CHECK(timeline.Frame(-1,1,.5)==-1);
    CHECK(timeline.Frame(4,1,.5)==-1);CHECK(timeline.Frame(Top,1,0)==-1);CHECK(timeline.Frame(Top,nan,.5)==-1);
    CHECK(timeline.Hit({0,1,0,0},1.1,.5));CHECK(Near(timeline.Alpha(Top,1.1,.5),.8f));
    CHECK(timeline.Frame(Right,1.1,.5)==7);CHECK(timeline.Frame(Top,1.5,.5)==-1);
    CHECK(timeline.Frame(Right,1.5,.5)>=0);
    CHECK(timeline.Hit({0,.1f,0,0},1.2,.5));CHECK(Near(timeline.peak[Right],.8f));
    const auto before=timeline.start;const auto peaks=timeline.peak;
    CHECK(!timeline.Hit({0,nan,0,0},1.3,.5));CHECK(timeline.start==before&&timeline.peak==peaks);
    CHECK(!timeline.Hit({0,2,0,0},1.3,.5));CHECK(!timeline.Hit({-1,0,0,0},1.3,.5));
    CHECK(!timeline.Hit({1,0,0,0},-1,.5));CHECK(!timeline.Hit({1,0,0,0},1.3,0));
    CHECK(timeline.Hit({0,0,1,0},.1,.5));CHECK(timeline.Frame(Top,.1,.5)==-1&&timeline.Frame(Right,.1,.5)==-1);
    CHECK(timeline.Frame(Bottom,.1,.5)==7);timeline.Reset();CHECK(timeline.Frame(Bottom,.1,.5)==-1);
    for(const float scale:{.5f,1.0f,1.5f,2.0f,4.0f,8.0f}) for(int edge=0;edge<EdgeCount;++edge) {
        const auto e=static_cast<Edge>(edge);int previous=0;
        for(int frame=0;frame<FadeLevels;++frame) {
            const auto texture=Texture({},e,frame,scale);
            const unsigned w=static_cast<unsigned>(Width(e)*scale+.5f),h=static_cast<unsigned>(Height(e)*scale+.5f);
            CHECK(texture.substr(0,4)=="DDS "&&U32(texture,16)==w&&U32(texture,12)==h);
            CHECK(U32(texture,128)==29&&texture.size()==148+static_cast<size_t>(w)*h*4);
            int sum=0,lit=0;bool redOnly=true;
            for(size_t i=148;i<texture.size();i+=4) {
                const auto alpha=static_cast<unsigned char>(texture[i+3]);sum+=alpha;
                if(alpha) {++lit;redOnly=redOnly&&static_cast<unsigned char>(texture[i])==255&&texture[i+1]==0&&texture[i+2]==0;}
            }
            CHECK(redOnly);CHECK(lit>0&&sum>previous);previous=sum;
            // A trapezoid can cover its outer corner at low raster scales;
            // the omitted surrounding area must still be transparent.
            CHECK(static_cast<size_t>(lit)*4<static_cast<size_t>(w)*h*3);
        }
    }
    CHECK(Texture({},Top,0,nan).empty());CHECK(Texture({},Top,0,.1f).empty());CHECK(Texture({},Top,8,1).empty());
    CHECK(Texture({},static_cast<Edge>(9),0,1).empty());
    Style off;off.opacity=0;const auto transparent=Texture(off,Top,7,1);
    bool allClear=true;for(size_t i=151;i<transparent.size();i+=4) allClear=allClear&&transparent[i]==0;
    CHECK(allClear);
    const auto files=Files({},2,"VrvDamageDirection12","damage12.cfg");CHECK(files.size()==33);
    const auto& cfg=files.at("damage12.cfg");
    for(int edge=0;edge<EdgeCount;++edge) {
        const std::string window="VrvDamageDirection12"+std::string(EdgeId(static_cast<Edge>(edge)));
        CHECK(cfg.find("CreateControl(\""+window+"\", \"STATIC\")")!=cfg.npos);
        CHECK(cfg.find("Cmd(\"iface.deactivate |"+window+"\");")!=cfg.npos);
        for(int frame=0;frame<FadeLevels;++frame) CHECK(cfg.find("Cmd(\"iface.deactivate |"+window+".F"+std::to_string(frame)+"\");")!=cfg.npos);
    }
    CHECK(Files({},0,"Root","file.cfg").empty());
    Settings settings;const auto defaults=settings;
    std::map<std::string,float> values={{"damage.size",175.f},{"damage.gap",24.f},{"damage.shiftx",-40.f},
        {"damage.strength",45.f},{"damage.coverage",40.f},{"damage.duration",20.f},{"damage.softness",200.f}};
    settings=SettingsFromValues(values);
    CHECK(settings.size==175&&settings.gap==24&&settings.shiftX==-40&&settings.maskStrength==45&&
        settings.coverage==40&&settings.maskTime==20&&settings.softness==200);
    CHECK(!SameSettings(settings,defaults)&&SameSettings(defaults,SettingsFromValues({})));
    values["damage.size"]=nan;values["damage.gap"]=inf;values["damage.coverage"]=99999;values["damage.shifty"]=-99999;
    settings=SettingsFromValues(values);CHECK(settings.size==100&&settings.gap==8&&settings.coverage==80&&settings.shiftY==-512);
    for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);
        int previous=0;
        for(int frame=0;frame<FadeLevels;++frame) {
            const auto mask=MaskTexture({},defaults,edge,frame);CHECK(mask.size()==148+128*64*4);
            const int w=static_cast<int>(U32(mask,16)),h=static_cast<int>(U32(mask,12));
            const auto alpha=[&](int x,int y){return static_cast<unsigned char>(mask[151+(y*w+x)*4]);};
            const int outer=edge==Top?alpha(w/2,0):edge==Bottom?alpha(w/2,h-1):edge==Left?alpha(0,h/2):alpha(w-1,h/2);
            const int inner=edge==Top?alpha(w/2,h-1):edge==Bottom?alpha(w/2,0):edge==Left?alpha(w-1,h/2):alpha(0,h/2);
            CHECK(outer>previous&&inner==0);previous=outer;
            CHECK(alpha(w/2,h/2)>0&&alpha(w/2,h/2)<outer);
        }
        for(const float scale:{.5f,1.f,2.f,8.f})for(bool isMask:{true,false}) {
            Settings extreme;extreme.size=300;extreme.width=300;extreme.height=300;extreme.gap=256;
            extreme.shiftX=512;extreme.shiftY=-512;
            const auto rect=Placement(extreme,edge,isMask,scale,50,20,370,260);
            CHECK(rect.x>=50&&rect.y>=20&&rect.w>0&&rect.h>0&&rect.x+rect.w<=370&&rect.y+rect.h<=260);
        }
    }
    CHECK(Placement(defaults,Top,false,2,50,20,1970,1100).x==946);
    CHECK(Placement(defaults,Top,false,2,50,20,1970,1100).y==36);
    CHECK(Placement(defaults,Right,true,2,50,20,1970,1100).w==270);
    CHECK(Placement(defaults,Top,true,2,50,20,1970,1100).h==270);
    CHECK(Placement(defaults,Top,true,nan,0,0,1920,1080).w==0);
    CHECK(Placement(defaults,Top,true,2,0,0,0,1080).w==0);
    CHECK(MaskTexture({},defaults,Top,8).empty());
    Settings weak=defaults;weak.maskStrength=0;const auto clearMask=MaskTexture({},weak,Top,7);
    bool maskClear=true;for(size_t i=151;i<clearMask.size();i+=4)maskClear=maskClear&&clearMask[i]==0;CHECK(maskClear);
    Settings sharp=defaults;sharp.softness=400;
    const auto softMask=MaskTexture({},defaults,Top,7),sharpMask=MaskTexture({},sharp,Top,7);
    CHECK(static_cast<unsigned char>(softMask[151+(32*128+64)*4])>static_cast<unsigned char>(sharpMask[151+(32*128+64)*4]));
    const auto presentation=PresentationFiles({},defaults,2,"VrvDamageDirection3","VrvDamageShade3","damage3.cfg",1920,1080);
    CHECK(presentation.size()==65);
    const auto& config=presentation.at("damage3.cfg");
    for(int i=0;i<EdgeCount;++i)for(const char* root:{"VrvDamageDirection3","VrvDamageShade3"})
        CHECK(config.find(std::string("CreateControl(\"")+root+EdgeId(static_cast<Edge>(i))+"\", \"STATIC\")")!=config.npos);
    CHECK(PresentationFiles({},defaults,0,"Root","Shade","file.cfg",1920,1080).empty());
    if(argc==2) {
        std::filesystem::create_directories(argv[1]);
        for(const auto& file:files) {
            std::ofstream out(std::filesystem::path(argv[1])/file.first,std::ios::binary);
            out.write(file.second.data(),file.second.size());CHECK(bool(out));
        }
    }
    std::printf("PASS: %d incoming damage bearing/timeline/texture checks\n",checks);
}
