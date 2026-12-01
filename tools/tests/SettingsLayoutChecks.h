#pragma once
#include <algorithm>
#include <regex>
#include <set>
#include <filesystem>
#include <fstream>
#include "GamePrefs.h"

template<class Check> void CheckTinyText(const std::string &text,int width,int height,Check check)
{
    auto root=std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path()/"reference/BZCC-2.0.185/bz2r_res/interface/Fonts/DS";
    if(!std::filesystem::exists(root)){
        char *game=nullptr;size_t length=0;
        if(!_dupenv_s(&game,&length,"BZCC_DIR") && game)root=std::filesystem::path(game)/"bz2r_res/interface/Fonts/DS";
        std::free(game);
    }
    for(int step=0;step<=8;++step) {
        const int size=6+step*4;const float scale=1.f+step*.5f;
        std::ifstream in(root/("ds_"+std::to_string(size)+".bmf"),std::ios::binary);
        const std::string bytes(std::istreambuf_iterator<char>(in),{});
        check(bytes.size()>1160 && bytes.substr(0,4)=="FONT" && static_cast<unsigned char>(bytes[4])==192,"native TINY metrics are read from the archived BMF");
        int advance[256]={},inkHeight[256]={};
        for(int i=0;i<192;++i) {
            const auto *r=reinterpret_cast<const unsigned char*>(bytes.data()+8+i*6);
            advance[r[0]]=r[1];inkHeight[r[0]]=r[5]-r[3];
        }
        int pixels=0,tallest=0;
        for(unsigned char c:text){pixels+=advance[c];tallest=(std::max)(tallest,inkHeight[c]);}
        if(pixels>width*scale)std::fprintf(stderr,"text overflow at %.1f: %s (%d > %.1f)\n",scale,text.c_str(),pixels,width*scale);
        check(pixels<=width*scale && tallest<=height*scale,"actual native glyph extents fit the visible text field at every HUD scale");
        check(pixels<=vrv::uitext::Width(text)*scale,"runtime text fitting conservatively covers the actual native advances");
    }
}

// Read the emitted native control rectangles, including the outward border.
// These checks deliberately do not reconstruct a panel from its click map.
template<class Check> void CheckSettingsLayout(const std::string &cfg,
    const std::vector<vrv::hudtune::Box> &expected,Check check)
{
    using vrv::hudtune::Box;
    const std::regex control("CreateControl\\(\"([A-Za-z0-9]+)\", \"(BUTTON|STATIC)\"\\) \\{ Position\\((-?\\d+), (-?\\d+)\\); Size\\((\\d+), (\\d+)\\);(?: BorderSize\\((\\d+)\\);)?");
    const std::regex event("OnEvent\\(\"([A-Za-z0-9]+)\"\\) \\{ Cmd\\(\"[^\"]+ (\\d+)\"\\); \\}");
    std::map<std::string,int> codes;
    for(auto it=std::sregex_iterator(cfg.begin(),cfg.end(),event);it!=std::sregex_iterator();++it)codes[(*it)[1]]=std::stoi((*it)[2]);
    std::vector<std::pair<std::string,Box>> drawn;
    std::set<std::string> actual,wanted;
    for(const auto &b:expected)wanted.insert(std::to_string(b.code)+":"+std::to_string(b.x)+":"+std::to_string(b.y)+":"+std::to_string(b.w)+":"+std::to_string(b.h));
    for(auto it=std::sregex_iterator(cfg.begin(),cfg.end(),control);it!=std::sregex_iterator();++it) {
        const auto &m=*it;const int border=m[7].matched?std::stoi(m[7]):0;
        const Box b={std::stoi(m[3])-border,std::stoi(m[4])-border,std::stoi(m[5])+2*border,std::stoi(m[6])+2*border,m[2]=="BUTTON"?1:0};
        check(b.x>=0 && b.y>=0 && b.x+b.w<=820 && b.y+b.h<=420,"emitted control stays within the common panel");
        const size_t start=static_cast<size_t>(m.position()),end=cfg.find('}',start);
        const std::string body=cfg.substr(start,end-start);std::smatch text;
        if(body.find("UseVar(")==std::string::npos && std::regex_search(body,text,std::regex("Text\\(\"([^\"]*)\"\\)")))
            CheckTinyText(text[1],b.w-2*border,b.h-2*border,check);
        if(b.code) {
            check(codes.count(m[1])==1,"every emitted button has a native command");
            actual.insert(std::to_string(codes[m[1]])+":"+std::to_string(b.x)+":"+std::to_string(b.y)+":"+std::to_string(b.w)+":"+std::to_string(b.h));
            check(vrv::gameprefs::EditorHit(expected,b.x+b.w*.5f,b.y+b.h*.5f)==codes[m[1]],"emitted button centre reaches its command");
        }
        drawn.push_back({m[1],b});
    }
    check(drawn.size()>40,"the validator read the emitted controls");
    check(actual==wanted,"emitted controls and actual dispatch map agree completely");
    for(size_t i=0;i<drawn.size();++i)for(size_t j=i+1;j<drawn.size();++j) {
        const auto &a=drawn[i].second,&b=drawn[j].second;
        const bool apart=a.x+a.w<=b.x || b.x+b.w<=a.x || a.y+a.h<=b.y || b.y+b.h<=a.y;
        if(!apart)std::fprintf(stderr,"overlap: %s / %s\n",drawn[i].first.c_str(),drawn[j].first.c_str());
        check(apart,"emitted controls never overlap");
    }
    // Native scale clamp admits these representative render bounds. The
    // common panel, border and title fit each, including its maximum scale.
    const int views[][2]={{854,480},{1024,768},{1280,720},{1920,1080},{2560,1440},{3840,2160},{5120,2880}};
    for(const auto &vp:views)for(int step=0;step<=8;++step) {
        const float scale=1.f+step*.5f;
        if(854*scale>vp[0] || 480*scale>vp[1])continue;
        check(840*scale<=vp[0] && 460*scale<=vp[1],"panel plus native border/title fits every admitted scale");
        for(const auto &b:expected) {
            const int px=static_cast<int>((vp[0]-820*scale)*.5f+(b.x+b.w*.5f)*scale);
            const int py=static_cast<int>((vp[1]-420*scale)*.5f+(b.y+b.h*.5f)*scale);
            float x=0,y=0;vrv::hudtune::ToPanel(px,py,vp[0],vp[1],scale,false,x,y);
            check(vrv::gameprefs::EditorHit(expected,x,y)==b.code,"physical pixel clicks agree with emitted controls at every admitted scale");
        }
    }
    // The Esc menu draws the same window on its 854 x 480 canvas whatever the
    // HUD scale: the panel (820 x 420) inside a 15-unit frame and an 18-unit
    // title, centred there. A click on a drawn button must find it.
    for(const auto &vp:views) {
        const double m=(std::min)(vp[0]/854.0,vp[1]/480.0);
        const double left=(vp[0]-854*m)*.5+((854-(820+2*15))*.5+15)*m;
        const double top=(vp[1]-480*m)*.5+((480-(420+2*15+18))*.5+15+18)*m;
        for(const auto &b:expected) {
            const int px=static_cast<int>(left+(b.x+b.w*.5f)*m);
            const int py=static_cast<int>(top+(b.y+b.h*.5f)*m);
            float x=0,y=0;vrv::hudtune::ToPanel(px,py,vp[0],vp[1],2.0f,true,x,y);
            check(vrv::gameprefs::EditorHit(expected,x,y)==b.code,"an Esc-menu click on a drawn button finds it");
        }
    }
}
