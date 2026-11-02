#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <filesystem>
#include "HudTuner.h"
static int checks=0;
static void Check(bool ok,const char *why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
int main(int argc,char **argv){
    Check(argc==2,"native font directory supplied");
    for(int step=0;step<=8;++step){
        const float scale=1.f+step*.5f;
        std::ifstream in(std::filesystem::path(argv[1])/("ds_"+std::to_string(6+step*4)+".bmf"),std::ios::binary);
        const std::string bytes(std::istreambuf_iterator<char>(in),{});
        Check(bytes.size()>1160 && bytes.substr(0,4)=="FONT" && static_cast<unsigned char>(bytes[4])==192,"known native TINY font admitted");
        int advance[256]={};for(int i=0;i<192;++i){const auto *r=reinterpret_cast<const unsigned char*>(bytes.data()+8+i*6);advance[r[0]]=r[1];}
        for(float amount:vrv::hudtune::kSTEPS){
            char text[32];snprintf(text,sizeof(text),"%+g",amount);int width=0;
            for(const unsigned char *c=reinterpret_cast<const unsigned char*>(text);*c;++c)width+=advance[*c];
            const float room=(vrv::hudtune::kSTEP_W-2*vrv::hudtune::kBORDER)*scale;
            if(width>room)std::fprintf(stderr,"%s at scale %.1f: native %d pixels, available %.1f\n",text,scale,width,room);
            Check(width<=room,"every complete numeric step fits its actual native button text area");
        }
    }
    std::printf("PASS: %d native button font checks\n",checks);
}
