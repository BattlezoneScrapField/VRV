#include <Windows.h>
#include "BitmapFont.h"
#include "FontBundle.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <filesystem>
using namespace vrv::bitmapfont;
static int checks=0;
static void Check(bool yes,const char* reason){++checks;if(!yes){std::fprintf(stderr,"FAIL bitmap font: %s\n",reason);std::exit(1);}}
static Face Fixture(){
    Face font;font.height=5;font.ascent=4;font.descent=1;
    Glyph a;a.code='A';a.advance=4;a.x=1;a.y=1;a.w=2;a.h=3;a.pixels={255,0,255,255,255,0};
    Glyph q;q.code='?';q.advance=2;q.w=1;q.h=1;q.pixels={128};
    font.glyphs={a,q};font.left['A']=-1;font.kern['A'*256+'A']=-1;return font;
}
static std::string Read(const char* path){std::ifstream in(path,std::ios::binary);Check(static_cast<bool>(in),"open explicit native font input");return {std::istreambuf_iterator<char>(in),{}};}
static std::string Pack(const std::string& font,const std::string& metrics){
    COMPRESSOR_HANDLE codec=nullptr;Check(CreateCompressor(COMPRESS_ALGORITHM_XPRESS_HUFF,nullptr,&codec)!=FALSE,"create native fixture compressor");
    const auto raw=font+metrics;SIZE_T needed=0;
    Check(!Compress(codec,raw.data(),raw.size(),nullptr,0,&needed)&&GetLastError()==ERROR_INSUFFICIENT_BUFFER,"measure native compressed buffer");
    std::string packed(needed,'\0');Check(Compress(codec,raw.data(),raw.size(),&packed[0],packed.size(),&needed)!=FALSE,"compress real glyph payload");CloseCompressor(codec);packed.resize(needed);
    std::array<unsigned char,32> digest={};Check(Hash(raw,digest),"hash exact uncompressed font pair");
    std::string result="VFZ1";for(unsigned value:{static_cast<unsigned>(font.size()),static_cast<unsigned>(metrics.size()),static_cast<unsigned>(packed.size())})result.append(reinterpret_cast<const char*>(&value),4);
    result.append(reinterpret_cast<const char*>(digest.data()),digest.size());return result+packed;
}
int main(int argc,char** argv){
    const Face original=Fixture();std::string bytes,metrics;
    Check(Serialize(original,bytes,metrics),"serialize signed-bearing fixture");
    Face parsed;Check(Parse(bytes,metrics,parsed),"parse native glyph tables and pixel payload");
    std::string round,roundMetrics;Check(Serialize(parsed,round,roundMetrics)&&round==bytes&&roundMetrics==metrics,"BMF and all signed BM2 bytes round-trip exactly");
    Check(Width(parsed,"AA")==5&&Width(parsed,"A\x01")==5,"measurement includes signed bearings, pair kerning and unknown-glyph fallback");
    Mask mask;Check(Raster(parsed,"A",5,5,mask),"raster native glyph placement");
    Check(mask.pixels[5]==255&&mask.pixels[6]==0&&mask.pixels[10]==255&&mask.pixels[11]==255,"preview positions use the actual negative bearing and glyph rectangle");
    const Face preserved=parsed;
    for(size_t size=0;size<bytes.size();++size)Check(!Parse(bytes.substr(0,size),metrics,parsed),"every truncated native font is refused");
    Check(Serialize(parsed,round,roundMetrics)&&round==bytes,"failed parsing preserves the previous face");
    Check(!Parse(bytes,metrics.substr(1),parsed)&&!Parse(bytes+'x',metrics,parsed),"partial metrics and trailing payload are refused");
    auto bad=bytes;bad[8+6]=bad[8];Check(!Parse(bad,metrics,parsed),"duplicate glyph IDs are refused");
    bad=bytes;bad[12]=0;Check(!Parse(bad,metrics,parsed),"reversed glyph rectangle is refused");
    Face changed;Edit edit;edit.height=5;edit.mono=false;
    Check(Transform(preserved,edit,changed)&&Serialize(changed,round,roundMetrics)&&round==bytes&&roundMetrics==metrics,"neutral native-size transformation preserves every source byte and metric");
    edit.spacing=2;Check(Transform(preserved,edit,changed)&&Width(changed,"AA")==9,"spacing changes advance without dropping signed kerning");
    edit.spacing=0;edit.shiftX=-2;Check(Transform(preserved,edit,changed)&&Width(changed,"AA")==5&&changed.left['A']==-3,"negative X offset changes bearing while preserving advances");
    edit={};edit.height=5;edit.stroke=1;
    Face dot;dot.height=5;dot.ascent=4;dot.descent=1;Glyph g;g.code='A';g.advance=2;g.w=g.h=1;g.pixels={255};dot.glyphs={g};
    Check(Transform(dot,edit,changed)&&changed.glyphs[0].pixels.size()==9&&std::all_of(changed.glyphs[0].pixels.begin(),changed.glyphs[0].pixels.end(),[](unsigned char p){return p==255;}),"one-pixel square outline produces the expected nine opaque pixels");
    edit.stroke=0;edit.shadow=true;edit.shadowX=2;edit.shadowY=-1;edit.shadowLevel=100;
    Check(Transform(dot,edit,changed)&&changed.glyphs[0].w==3&&changed.glyphs[0].h==2&&std::count(changed.glyphs[0].pixels.begin(),changed.glyphs[0].pixels.end(),255)==2,"signed shadow creates a separate correctly padded copy");
    edit={};edit.height=5;edit.contrast=0;
    Check(Transform(preserved,edit,changed)&&changed.glyphs[0].pixels[1]==0,"contrast cannot make transparent glyph padding opaque");
    edit.height=193;Check(!Transform(preserved,edit,changed),"oversized raster request is refused");
    edit.height=5;edit.shiftX=(std::numeric_limits<int>::min)();Check(!Transform(preserved,edit,changed),"extreme signed offsets refuse without abs overflow");
    auto huge=preserved;huge.glyphs[0].x=(std::numeric_limits<int>::max)();Check(!Valid(huge),"oversized glyph coordinates refuse before integer addition");
    Check(!Raster(preserved,"A",4097,1,mask)&&!Raster(preserved,std::string(4097,'A'),10,10,mask),"preview dimensions and input length stay bounded");
    Check(Serialize(original,round,roundMetrics)&&round==bytes&&roundMetrics==metrics,"editing never changes original font data");
    Bundle bundle;const auto packed=Pack(bytes,metrics);
    Check(Unpack(packed,bundle)&&bundle.font==bytes&&bundle.metrics==metrics,"native compressed bundle preserves exact BMF/BM2 bytes");
    auto broken=packed;broken[16]^=1;Check(!Unpack(broken,bundle),"a valid compressed stream with a wrong SHA-256 is refused");
    broken=packed;broken[4]=0;broken[5]=0;broken[6]=0;broken[7]=0x7f;Check(!Unpack(broken,bundle),"declared decompression allocation is bounded before codec call");
    Check(!Unpack(packed.substr(0,packed.size()-1),bundle)&&!Unpack(packed+'x',bundle),"truncated and extended bundles are refused");
    if(argc==3&&std::string(argv[1])=="--library"){
        int members=0;
        for(const auto& file:std::filesystem::directory_iterator(argv[2]))if(file.path().extension()==".vfz"){
            const auto path=file.path().string();Check(Unpack(Read(path.c_str()),bundle),"every supplied library font decompresses, authenticates and parses in production C++");++members;
        }
        Check(members>0,"native font library is not empty");
        std::printf("PASS: %d complete native compressed font pairs\n",members);
    }else if(argc==3){
        const auto native=Read(argv[1]),nativeMetrics=Read(argv[2]);Face face;
        Check(Parse(native,nativeMetrics,face),"explicit real font and BM2 parse");
        Check(Serialize(face,round,roundMetrics)&&round==native&&roundMetrics==nativeMetrics,"explicit real native font round-trips losslessly");
        Edit mono;mono.height=(std::min)(192,face.height);Face sharp;
        Check(Transform(face,mono,sharp),"real native font transforms within bounded metrics");
        for(const auto& glyph:sharp.glyphs)Check(std::all_of(glyph.pixels.begin(),glyph.pixels.end(),[](unsigned char p){return p==0||p==255;}),"sharp mode emits no grey or subpixel edges");
    }else Check(argc==1,"supply both native font and native metrics or neither");
    std::printf("PASS: %d bitmap font parsing/metrics/editing/raster checks\n",checks);
}
