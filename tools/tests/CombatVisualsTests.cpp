#include "CombatVisuals.h"
#include "CombatVisualGeometry.h"
#include "CombatDecalCache.h"
#include "CombatCaptureBudget.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <set>
using namespace vrv::combatvisuals;
static int checks=0;
static void Check(bool ok,const char* label){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
static bool Near(float a,float b){return std::fabs(a-b)<.0001f;}
struct Geometry {
    std::vector<Point> points;std::vector<float> alphas;
    std::vector<std::array<float,2>> uvs;std::vector<std::array<float,4>> colors;
    void Quad(Point a,Point b,Point c,Point d,const float* color){for(Point p:{a,b,c,d}){points.push_back(p);alphas.push_back(color[3]);}}
    void QuadUV(Point a,Point b,Point c,Point d,const float* color,const float (*uv)[2]){
        const Point corners[]={a,b,c,d};
        for(int n=0;n<4;++n){points.push_back(corners[n]);alphas.push_back(color[3]);uvs.push_back({uv[n][0],uv[n][1]});colors.push_back({color[0],color[1],color[2],color[3]});}
    }
};
struct BulkSink : Geometry {
    unsigned bulkCalls=0;
    float u=.5f,v=.25f;
    template<class QuadT>
    void AppendCachedQuads(const QuadT& firstQuad,const QuadT* extraQuads,unsigned count,bool textured,const float* color) {
        ++bulkCalls;
        const auto pushOne=[&](const QuadT& q){
            for(int n=0;n<4;++n){
                points.push_back(q.corners[n]);
                alphas.push_back(color[3]);
                uvs.push_back(textured?std::array<float,2>{q.uv[n][0],q.uv[n][1]}:std::array<float,2>{u,v});
                colors.push_back({color[0],color[1],color[2],color[3]});
            }
        };
        if(count==0)return;
        pushOne(firstQuad);
        if(count>1 && extraQuads)for(unsigned i=1;i<count;++i)pushOne(extraQuads[i-1]);
    }
};
int main(){
    {
        // T-1100: the exponent test answers what std::isfinite answers.
        const float inf=std::numeric_limits<float>::infinity(),nan=std::numeric_limits<float>::quiet_NaN();
        for(float v:{0.f,-0.f,1.f,-1e30f,std::numeric_limits<float>::max(),std::numeric_limits<float>::lowest(),
                     std::numeric_limits<float>::denorm_min(),std::numeric_limits<float>::min(),inf,-inf,nan,-nan,
                     std::numeric_limits<float>::signaling_NaN()})
            Check(FiniteValue(v)==std::isfinite(v),"float exponent test equals std::isfinite");
        const double dinf=std::numeric_limits<double>::infinity(),dnan=std::numeric_limits<double>::quiet_NaN();
        for(double v:{0.,-0.,1e300,-1e-300,std::numeric_limits<double>::max(),std::numeric_limits<double>::denorm_min(),dinf,-dinf,dnan,-dnan,
                      std::numeric_limits<double>::signaling_NaN()})
            Check(FiniteValue(v)==std::isfinite(v),"double exponent test equals std::isfinite");
        Check(!Finite(Point{1,nan,2}) && !Finite(Point{inf,0,0}) && Finite(Point{1,2,3}),"a point is finite only when every coordinate is");
    }
    {
        StaticDecalCache cache(2);cache.BeginFrame();
        Mark mark;mark.point={4,2,10};mark.radius=1;mark.seed=17;mark.decal=kSCORCH_MARK;mark.grid=true;
        for(int i=0;i<25;++i)mark.lift[i]=static_cast<signed char>(i%2?127:-127);
        const auto compare=[&](int id,const Mark& m,const float* color){
            Geometry expected,actual;
            Decal(expected,m.point,m.normal,m.radius,color,m.seed,m.decal,m.grid?m.lift:nullptr);
            cache.Emit(id,m,color,actual);
            Check(expected.points.size()==actual.points.size() && expected.uvs.size()==actual.uvs.size() && expected.colors.size()==actual.colors.size(),"cached terrain geometry retains every quad");
            Check(!std::memcmp(expected.points.data(),actual.points.data(),expected.points.size()*sizeof(Point)) &&
                !std::memcmp(expected.uvs.data(),actual.uvs.data(),expected.uvs.size()*sizeof(expected.uvs[0])) &&
                !std::memcmp(expected.colors.data(),actual.colors.data(),expected.colors.size()*sizeof(expected.colors[0])),
                "cached terrain XYZ/UV and live fade colours match direct geometry byte for byte");
        };
        const float first[4]={.2f,.3f,.4f,.8f},faded[4]={.1f,.15f,.2f,.4f};
        compare(1,mark,first);cache.BeginFrame();compare(1,mark,faded);
        Check(cache.builds==1 && cache.hits==1,"a warm terrain mark reuses geometry while its live colour and opacity change");
        mark.point.x+=10;compare(1,mark,first);
        mark.normal={.6f,.8f,0};compare(1,mark,first);
        mark.radius=2;compare(1,mark,first);
        ++mark.seed;compare(1,mark,first);
        mark.decal=kBLOOD_MARK;compare(1,mark,first);
        mark.lift[0]=0;compare(1,mark,first);
        mark.grid=false;compare(1,mark,first);
        Check(cache.builds==8,"slot reuse or any geometry input change rebuilds the cached quad positions and UVs");
        const auto built=cache.builds;mark.parent=7;compare(1,mark,faded);
        Check(cache.builds==built,"attached moving marks bypass static terrain caching");mark.parent=0;
        cache.Clear();Check(cache.Size()==0 && cache.Bytes()==0,"mission reset releases cached terrain storage");
        cache.BeginFrame();compare(1,mark,first);compare(2,mark,first);compare(3,mark,first);
        Check(cache.Size()==2 && cache.builds==2 && cache.bypassed==1,"oversized draw budgets stay within the cache limit");
        cache.BeginFrame();compare(1,mark,faded);compare(2,mark,faded);compare(3,mark,faded);
        Check(cache.builds==2 && cache.hits==2 && cache.bypassed==2,"a budget exceeding cache capacity retains warm entries instead of thrashing every frame");
        cache.BeginFrame();compare(4,mark,first);compare(4,mark,faded);
        Check(cache.Size()==2 && cache.builds==3 && cache.hits==3,"a changed view can evict an older entry and immediately reuse the new one");
        StaticDecalCache bounded;bounded.BeginFrame();Geometry sink;bounded.Emit(0,mark,first,sink);
        Check(bounded.Bytes()<6*1024*1024,"production terrain geometry storage is bounded below six MiB");
    }
    {
        State idle;
        Check(!HasDrawWork(idle),"empty combat visuals skip camera, texture and mesh setup");
        Mark mark;mark.parent=123;mark.parentHandle=0x20007b;
        Check(mark.ParentHandle()==0x20007b,"a hull mark keeps the full captured handle rather than resolving its masked id");
        Mark scorch=mark;scorch.decal=kSCORCH_MARK;
        Check(scorch.ParentHandle()==mark.ParentHandle(),"a pad scorch inherits its captured holder even when plain holes are disabled");
        mark.parentHandle=124;Check(!mark.ParentHandle(),"mismatched masked parent and full handle are refused");
        mark.parent=0;Check(!mark.ParentHandle(),"terrain never resolves an object handle");
        Check(idle.marks.Push(mark,16) && HasDrawWork(idle),"stored holes activate drawing");
        idle.settings.holes=false;Check(!HasDrawWork(idle),"disabled holes skip drawing even with marks retained");
        idle.settings.numbers=true;
        idle.numbers.Observe(7,100,100,10,{},true,1,idle.settings);idle.numbers.Resolve(7,90,1,idle.settings);
        Check(HasDrawWork(idle),"HP numbers still draw with holes disabled");
        idle.settings.numbers=false;Check(!HasDrawWork(idle),"disabled retained numbers do not activate drawing");
    }
    {
        const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
        const float perspective[16]={1,0,0,0,0,2,0,0,0,0,0,1,0,0,.01f,0};
        const DecalClip clip(identity,perspective);
        Check(clip.valid && !clip.Outside({0,0,10},1),"visible decals stay inside the native camera frustum");
        Check(clip.Outside({0,0,-20},1) && clip.Outside({30,0,10},1) && clip.Outside({0,20,10},1),
            "decals fully behind or beyond the camera sides are rejected before their sixteen quads");
        Check(!clip.Outside({11,0,10},2) && !clip.Outside({0,0,-1},3),
            "a decal crossing a side or the eye survives even when its centre is outside");
        float invalid[16];std::copy(identity,identity+16,invalid);invalid[0]=std::numeric_limits<float>::quiet_NaN();
        Check(!DecalClip(invalid,perspective).Outside({1000,0,-10},1) && !DecalClip{}.Outside({1000,0,-10},1),
            "unavailable camera matrices retain the original drawing path");
        Check(!clip.Outside({100,0,-10},std::numeric_limits<float>::infinity()),"invalid bounds fail open");
        for(bool grid:{false,true})for(Point normal:{Point{0,1,0},Point{0,0,1},Point{.6f,.8f,0}})for(float half:{.1f,1.f,32.f}) {
            signed char lift[25];for(int i=0;i<25;++i)lift[i]=static_cast<signed char>(i%2?127:-127);
            Geometry geometry;const Point centre{0,0,0};const float colour[4]={1,1,1,1};
            Decal(geometry,centre,normal,half,colour,17,kSCORCH_MARK,grid?lift:nullptr);
            const float bound=DecalBound(half,grid);
            for(Point p:geometry.points)Check(Dot(p,p)<=bound*bound+.001f,
                "flat and warped rotated decal vertices fit the conservative culling bound at maximum lift");
        }
    }
    {
        const float lo[3]={-3,-1,-4},hi[3]={3,9,4};
        const Point p=AboveBounds({10,20,30},{1,0,0},{0,1,0},{0,0,1},lo,hi);
        Check(Near(p.x,10) && Near(p.y,29.25f) && Near(p.z,30),"tall scavenger number starts above scaled model roof, not inside its origin");
        const Point rolled=AboveBounds({10,20,30},{0,1,0},{-1,0,0},{0,0,1},lo,hi);
        Check(Near(rolled.y,23.25f),"model roof follows actual pitch and roll rather than local Y");
    }
    for(Point normal:{Point{0,1,0},Point{0,-1,0},Point{1,0,0},Point{0,0,1},Point{.6f,.8f,0}}) {
        const float shade[]={.025f,.02f,.018f,.4f};
        Geometry surface;Hole(surface,{10,20,30},normal,.25f,shade,123);
        Check(surface.points.size()==16,"impact mark emits a closed collision-plane fan");
        for(size_t i=0;i<surface.points.size();++i)Check(Finite(surface.points[i]) &&
            std::fabs(Dot(Add(surface.points[i],{-10,-20,-30}),normal))<.0001f && Near(surface.alphas[i],.4f),"terrain, walls and rotated hulls keep the mark on their plane with fade alpha");
    }
    const float white[]={1,1,1,.75f};
    for(char glyph:std::string("0123456789+-")) {
        Geometry text;Glyph(text,glyph,{0,0,10},{1,0,0},{0,1,0},.1f,white);
        Check(!text.points.empty(),"every HP digit and plus/minus has visible geometry");
        for(Point p:text.points)Check(Finite(p) && Near(p.z,10) && p.x>=0 && p.x<=.5001f && p.y<=0 && p.y>=-.7001f,"HP glyphs stay in a fixed readable sprite plane");
    }
    {
        // T-827: a hole takes the colour of the surface it lies on. The blend
        // the engine applies to each pass, as the 185 material flags say.
        Check(MultiplyFlags(0x40650000u|0xc29cu)==(0x40690000u|0xc29cu) && ((MultiplyFlags(0x40650000u)>>16)&15)==9 &&
            ((MultiplyFlags(0x40650000u)>>20)&15)==6,"surface pass blends src dstcolor, dst invsrcalpha and keeps the sprite's other flags");
        const auto blend=[](const float* surface,const HoleShade& s,float* out){
            for(int c=0;c<3;++c){
                float d=surface[c]*(s.multiply[c]+1-s.multiply[3]);
                d=s.plain[c]*s.plain[3]+d*(1-s.plain[3]);out[c]=d;
            }
        };
        const float sand[]={.6f,.45f,.3f},snow[]={.9f,.92f,.95f},hull[]={.4f,.42f,.45f};
        float a[3],b[3],c[3];
        const HoleShade full=Shade(.8f,1);
        Check(Near(full.multiply[3],.8f) && full.plain[3]==0,"full adaptation draws only the surface pass");
        blend(sand,full,a);blend(snow,full,b);blend(hull,full,c);
        Check(Near(a[0]/a[2],sand[0]/sand[2]) && Near(b[0]/b[2],snow[0]/snow[2]) && Near(c[1]/c[2],hull[1]/hull[2]),"the mark keeps the hue of sand, snow and hull under it");
        Check(a[0]<sand[0]*.4f && b[1]<snow[1]*.4f && a[0]>.05f && b[1]>a[1],"it darkens each surface by the same factor, so snow stays lighter than sand");
        const HoleShade old=Shade(.8f,0);
        Check(old.multiply[3]==0 && Near(old.plain[3],.8f),"adapt 0 is the old flat grey mark");
        blend(sand,old,a);blend(snow,old,b);
        Check(Near(a[0],.025f*.8f+sand[0]*.2f) && Near(b[2],.018f*.8f+snow[2]*.2f),"the flat mark is the old grey alpha blend over any surface");
        const HoleShade half=Shade(.8f,.5f);
        Check(Near(half.multiply[3]+half.plain[3],.8f) && Near(half.multiply[3],.4f),"partial adaptation splits the same opacity between the passes");
        const float nan=std::numeric_limits<float>::quiet_NaN();
        const HoleShade bad=Shade(nan,nan),over=Shade(2,7);
        Check(bad.multiply[3]==0 && bad.plain[3]==0 && Near(over.multiply[3],1) && over.plain[3]==0,"invalid opacity draws nothing; values clamp to 0..1");
        Check(FromValues({}).holeAdapt==1 && Near(FromValues({{"holes.adapt",50.f}}).holeAdapt,.5f) && FromValues({{"holes.adapt",nan}}).holeAdapt==1 &&
            FromValues({{"holes.adapt",-5.f}}).holeAdapt==0 && FromValues({{"holes.adapt",900.f}}).holeAdapt==1,"holes.adapt is a 0..100 % setting, default 100");
    }
    // T-826: a textured hole is one quad of one atlas cell, on the surface.
    {
        std::set<int> cells;std::set<int> turns;int mirrored=0;
        for(unsigned seed=1;seed<=4096;++seed){const AtlasPick pick=Pick(seed);cells.insert(pick.cell);turns.insert(static_cast<int>(pick.angle*4/6.2831853f));mirrored+=pick.mirror;
            Check(pick.cell>=0 && pick.cell<kATLAS_CELLS*kATLAS_CELLS && pick.angle>=0 && pick.angle<6.2832f,"the seed picks a cell of the atlas and a turn");}
        Check(cells.size()==64 && turns.size()==4 && mirrored>1500 && mirrored<2600,"marks use every hole of the atlas, turned all ways and mirrored");
        Check(Pick(77).cell==Pick(77).cell && Pick(77).angle==Pick(77).angle,"a mark keeps its look from frame to frame");
        for(Point normal:{Point{0,1,0},Point{0,-1,0},Point{1,0,0},Point{0,0,1},Point{.6f,.8f,0}})for(unsigned seed:{1u,2u,99u,4000u}) {
            const float pass[]={.7f,.7f,.7f,.7f};
            Geometry quad;AtlasHole(quad,{10,20,30},normal,.25f,pass,seed);
            Check(quad.points.size()==4 && quad.uvs.size()==4,"a textured hole is one quad");
            const AtlasPick pick=Pick(seed);const float side=1.f/kATLAS_CELLS,u0=(pick.cell%kATLAS_CELLS)*side,v0=(pick.cell/kATLAS_CELLS)*side;
            std::set<std::pair<int,int>> corners;
            for(size_t i=0;i<4;++i) {
                const Point d=Add(quad.points[i],{-10,-20,-30});
                Check(Finite(quad.points[i]) && std::fabs(Dot(d,normal))<.0001f,"the quad lies on the surface plane");
                Check(Near(std::sqrt(Dot(d,d)),.25f*kATLAS_QUAD*1.41421356f),"its corners are the atlas half side from the hit");
                Check((Near(quad.uvs[i][0],u0) || Near(quad.uvs[i][0],u0+side)) && (Near(quad.uvs[i][1],v0) || Near(quad.uvs[i][1],v0+side)),"its UVs are the corners of one cell");
                corners.insert({static_cast<int>(quad.uvs[i][0]*64+.5f),static_cast<int>(quad.uvs[i][1]*64+.5f)});
                Check(Near(quad.colors[i][3],.7f),"the quad carries the pass colour");
            }
            Check(corners.size()==4,"the four corners map the whole cell");
            const Point e1=Add(quad.points[1],Scale(quad.points[0],-1)),e2=Add(quad.points[2],Scale(quad.points[1],-1));
            Check(Dot(Cross(e1,e2),normal)>0,"its corners run counter-clockwise around the normal, as the flat hole's");
        }
        // T-831: the width a surface must hold is the atlas rim, inside the
        // quad; and a hole right at the eye is not drawn.
        Check(Near(HoldReach(.25f,1),.25f*kATLAS_QUAD*.6f) && Near(HoldReach(.25f,2),2*HoldReach(.25f,1)) && HoldReach(.25f,1)<.25f*kATLAS_QUAD,
            "a hole's rim reach grows with its size and stays inside its quad");
        Check(AtEye(0,.25f) && AtEye(.8f*.8f,.25f) && !AtEye(1.f,.25f) && !AtEye(100,.25f) && AtEye(1.f,.5f),
            "a hole within its quad and half a metre of the eye is cut, farther ones are not");
        // The multiply pass: surface x (1 + a x (rgb - alpha)) with the
        // vertex colour times the texel, as the 185 blend does.
        const HoleShade shade=AtlasShade(.8f,1);
        Check(Near(shade.multiply[0],.8f) && Near(shade.multiply[2],.8f) && Near(shade.multiply[3],.8f) && shade.plain[3]==0,"the atlas multiply pass is white at the hole's opacity");
        const auto factor=[&](float rgb,float alpha){return 1+shade.multiply[0]*rgb-shade.multiply[3]*alpha;};
        Check(Near(factor(0,0),1),"a cell's edge leaves the surface as it is: no square around the hole");
        Check(Near(factor(0,1),.2f),"the core darkens the surface to black by the hole's opacity");
        Check(Near(factor(.5f,0),1.4f),"a lit lip brightens the surface under it");
        const HoleShade split=AtlasShade(.8f,.25f);
        Check(Near(split.multiply[3],.2f) && Near(split.multiply[0],.2f) && Near(split.plain[3],.6f) && Near(split.plain[0],.025f),"partial adaptation keeps the grey plain pass for the rest");
    }
    // T-833: metal holes on craft and the races' buildings, five blends to
    // compare. Which objects wear them:
    Check(MetalObject(true,false,1,"CLASS_WINGMAN","ivtank") && MetalObject(true,false,0,"","fvscout"),"every craft wears metal holes, a neutral one too");
    Check(MetalObject(false,true,2,"CLASS_RECYCLER","ibrecy") && MetalObject(false,true,0,"CLASS_POWERPLANT","ibpgen"),"a team's building and a neutral race building do");
    Check(!MetalObject(false,true,0,"CLASS_I76BUILDING","morock01") && !MetalObject(false,true,0,"class_i76building","mbcrate01"),"a neutral prop (rock, crate) keeps the plain holes");
    Check(MetalObject(false,true,0,"CLASS_I76BUILDING","ibwall") && MetalObject(false,true,0,"CLASS_I76BUILDING","FBSPIR") &&
        MetalObject(false,true,0,"CLASS_I76BUILDING","eblamp") && MetalObject(false,true,0,"CLASS_I76BUILDING","cbtower"),"a race's prop-class building (ISDF, Scion, Hadean, Cerberi) is metal");
    Check(!MetalObject(false,true,0,"CLASS_I76BUILDING","abwall") && !MetalObject(false,true,0,nullptr,nullptr) && !MetalObject(false,true,0,"CLASS_I76BUILDING","i"),
        "no race prefix, no class, a one-letter name: plain");
    Check(!MetalObject(false,false,3,"CLASS_PERSON","ispilo") && !MetalObject(false,false,0,"CLASS_PLANT","mbtree01"),"pilots, plants and the terrain are never metal");
    {
        // The blend factors each mode puts in the material flags.
        const int src[]={9,5,2,10,9},dst[]={6,6,2,2,3},atlasOf[]={1,2,1,1,2};
        for(int mode=0;mode<kMETAL_BLENDS;++mode) {
            const unsigned flags=MetalFlags(0x40650000u|0xc29cu,mode);
            Check(((flags>>16)&15)==static_cast<unsigned>(src[mode]) && ((flags>>20)&15)==static_cast<unsigned>(dst[mode]) && (flags&~kBLEND_FACTORS)==(0x40000000u|0xc29cu),
                "each metal blend sets its source and destination factor and keeps the sprite's other flags");
            Check(MetalAtlas(mode)==atlasOf[mode],"multiply, add and screen draw the multiply encoding; alpha and overlay the plate picture");
        }
        Check(MetalFlags(0,-1)==MetalFlags(0,kMETAL_MULTIPLY) && MetalFlags(0,99)==MetalFlags(0,kMETAL_OVERLAY) && MetalAtlas(-5)==1,"an out-of-range blend clamps");
        Check(MetalFlags(0x40650000u,kMETAL_MULTIPLY)==MultiplyFlags(0x40650000u),"metal multiply is the plain holes' surface blend");
        // On screen, as the 185 blends do it (texel x pass colour = s, surface d).
        const float d=.3f;float c[4];
        MetalColour(kMETAL_ADD,0,c);Check(d+0*c[0]==d && c[3]==1,"add: a hole at the end of its fade adds nothing");
        MetalColour(kMETAL_ADD,1,c);Check(Near(c[0],.5f) && Near(d+1*c[0],.8f),"add: the lit lip at full strength adds half of it");
        MetalColour(kMETAL_SCREEN,.5f,c);Check(Near(c[0],.25f) && Near(1*c[0]*(1-d)+d,.475f),"screen: lightens toward white by the hole's opacity");
        MetalColour(kMETAL_ALPHA,.4f,c);Check(Near(c[3],.4f) && Near(c[0],.6f),"alpha: the grey plate fades with the hole");
        MetalColour(kMETAL_OVERLAY,.3f,c);Check(c[0]==1 && c[3]==1 && Near(2*.5f*c[0]*d,d),"overlay: a 0.5 texel leaves the surface as it is");
        MetalColour(kMETAL_OVERLAY,0,c);Check(c[0]==0 && c[3]==0,"overlay: a faded hole is not drawn");
        MetalColour(kMETAL_MULTIPLY,.7f,c);Check(Near(c[0],.7f) && Near(c[3],.7f),"multiply: white at the hole's opacity, as the plain atlas pass");
        MetalColour(kMETAL_ADD,std::numeric_limits<float>::quiet_NaN(),c);Check(c[0]==0,"an invalid opacity adds nothing");
        // Two by two cells: every picture is used, turned and mirrored.
        std::set<int> cells;int mirrored=0;
        for(unsigned seed=1;seed<=4096;++seed){const AtlasPick pick=Pick(seed,kMETAL_CELLS);cells.insert(pick.cell);mirrored+=pick.mirror;
            Check(pick.cell>=0 && pick.cell<kMETAL_CELLS*kMETAL_CELLS,"the seed picks one of the four metal holes");}
        Check(cells.size()==4 && mirrored>1500 && mirrored<2600,"all four metal holes show, mirrored about half the time");
        Check(Pick(77).cell==Pick(77,kATLAS_CELLS).cell,"the plain holes pick as before");
        const float pass[]={.7f,.7f,.7f,.7f};
        Geometry quad;AtlasHole(quad,{10,20,30},{0,0,1},.25f,pass,99,kMETAL_CELLS);
        const AtlasPick pick=Pick(99,kMETAL_CELLS);const float u0=(pick.cell%2)*.5f,v0=(pick.cell/2)*.5f;
        Check(quad.uvs.size()==4,"a metal hole is one quad");
        for(size_t i=0;i<quad.uvs.size();++i){
            Check((Near(quad.uvs[i][0],u0) || Near(quad.uvs[i][0],u0+.5f)) && (Near(quad.uvs[i][1],v0) || Near(quad.uvs[i][1],v0+.5f)),"its UVs are the corners of one metal cell");
            const Point gap=Add(quad.points[i],{-10,-20,-30});Check(Near(std::sqrt(Dot(gap,gap)),.25f*kATLAS_QUAD*1.41421356f),"the same quad size as a plain hole");
        }
        // Settings: on, multiply by default; live on page 10.
        const float nan=std::numeric_limits<float>::quiet_NaN();
        Check(FromValues({}).metal && FromValues({}).metalBlend==0 && !FromValues({{"holes.metal",0.f}}).metal,"metal holes default on, multiply");
        Check(FromValues({{"holes.metalblend",3.f}}).metalBlend==3 && FromValues({{"holes.metalblend",9.f}}).metalBlend==4 &&
            FromValues({{"holes.metalblend",nan}}).metalBlend==0 && FromValues({{"holes.metalblend",-2.f}}).metalBlend==0,"holes.metalblend is 0..4");
        Mark mark;Check(!mark.metal,"a new mark is plain until its holder says metal");
    }
    // T-832: ground decals from the owner's pictures: scorch as wide as the
    // round is strong, a mortar's crack, a pilot's blood.
    {
        const Blast minigun{11,0,false},cannon{250,0,false},plasma{150,20,false},mortar{400,50,true},charge{6375,50,false};
        Check(ScorchRadius(minigun)>=.25f && ScorchRadius(minigun)<.3f && ScorchRadius(cannon)>1.2f && ScorchRadius(cannon)<1.4f,"a minigun's scorch is the smallest, a cannon's about 1.3 m");
        Check(ScorchRadius(mortar)>3 && ScorchRadius(mortar)<3.3f && Near(ScorchRadius(charge),4),"a mortar's crack about 3.1 m, nothing wider than 4 m");
        Check(ScorchRadius(minigun)<ScorchRadius(cannon) && ScorchRadius(cannon)<ScorchRadius(plasma) && ScorchRadius(plasma)<ScorchRadius(mortar),"the stronger the round and the wider its blast, the wider its mark");
        const float nan=std::numeric_limits<float>::quiet_NaN();
        Check(Near(ScorchRadius(Blast{}),.25f) && Near(ScorchRadius(Blast{nan,nan,false}),.25f) && Near(ScorchRadius(Blast{-5,-1,false}),.25f),"an unknown blast leaves the smallest mark");
        Check(BlastDecal(mortar)==kSTOMP_MARK && BlastDecal(cannon)==kSCORCH_MARK && BlastDecal(Blast{})==kSCORCH_MARK,"a mortar leaves its crack, any other round a scorch");
        Check(IsPersonClass("CLASS_PERSON") && !IsPersonClass("CLASS_WINGMAN") && !IsPersonClass(nullptr),"blood only where a person died");
        std::set<int> scorch,blood,hitBlood;
        for(unsigned seed=1;seed<=600;++seed){
            scorch.insert(DecalCell(kSCORCH_MARK,seed));blood.insert(DecalCell(kBLOOD_MARK,seed));
            hitBlood.insert(DecalCell(kHIT_BLOOD_MARK,seed));
            Check(DecalCell(kSTOMP_MARK,seed)==3,"a mortar's crack is GARGSTOMP's cell");
            Check(BloodRadius(seed)>=.8f && BloodRadius(seed)<=1.2f,"blood is 0.8..1.2 m");
        }
        Check(scorch==std::set<int>{0,1,2} && blood==std::set<int>{4,5} && hitBlood==std::set<int>{6,7,8,9,10,11,12,13},
            "scorch varies among SCORCH1..3, death blood between BIGBLOOD1 and 2, hit blood across BLOOD1..8");
        // A small decal is one flat quad on the plane, inside its own cell.
        const float tone[]={0,0,0,.8f};
        for(unsigned char kind:{kSCORCH_MARK,kSTOMP_MARK,kBLOOD_MARK,kHIT_BLOOD_MARK}) for(unsigned seed:{3u,77u,1234u}) {
            Geometry flat;Decal(flat,{10,20,30},{0,1,0},.6f,tone,seed,kind,nullptr);
            Check(flat.points.size()==4,"a small decal is one quad");
            const int cell=DecalCell(kind,seed);const float u0=(cell%kDECAL_COLUMNS)*.25f,v0=(cell/kDECAL_COLUMNS)*.25f;
            for(size_t i=0;i<4;++i){
                Check(Near(flat.points[i].y,20+kDECAL_OFFSET),"it lies just above the surface");
                Check(flat.uvs[i][0]>=u0-1e-5f && flat.uvs[i][0]<=u0+.25f+1e-5f && flat.uvs[i][1]>=v0-1e-5f && flat.uvs[i][1]<=v0+.25f+1e-5f,"its UVs stay in its own cell");
                const Point gap=Add(flat.points[i],{-10,-20-kDECAL_OFFSET,-30});Check(Near(std::sqrt(Dot(gap,gap)),.6f*1.41421356f),"its half side is the mark's radius");
            }
            Check(std::fabs(flat.uvs[0][0]-flat.uvs[1][0])>.2f && std::fabs(flat.uvs[1][1]-flat.uvs[2][1])>.2f,"it shows the whole cell");
        }
        // A wide one follows the ground: 4 x 4 quads, each corner at its lift.
        signed char lift[kDECAL_GRID*kDECAL_GRID]={};
        const auto slope=[](float x,float,float& y){y=20+.1f*(x-10);return true;};
        Check(DecalLifts({10,20,30},{0,1,0},2,5,slope,lift),"the ground under a wide decal is measured");
        Geometry grid;Decal(grid,{10,20,30},{0,1,0},2,tone,5,kSCORCH_MARK,lift);
        Check(grid.points.size()==64,"a wide decal is 4 x 4 quads");
        for(const Point& p:grid.points)Check(std::fabs(p.y-(20+.1f*(p.x-10))-(kDECAL_OFFSET+.006f*2))<kLIFT_STEP,"each corner sits on the sloped ground");
        const auto cliff=[](float x,float,float& y){y=x>10?60.f:20.f;return true;};
        Check(DecalLifts({10,20,30},{0,1,0},2,5,cliff,lift),"a wall under a decal is measured");
        for(signed char l:lift)Check(static_cast<float>(l)*kLIFT_STEP<=.5f*2+.5f+kLIFT_STEP,"a decal does not climb a wall: lift at most half its radius plus 0.5 m");
        const auto none=[](float,float,float&){return false;};
        Check(DecalLifts({10,20,30},{0,1,0},2,5,none,lift),"no ground found keeps the plane");
        for(signed char l:lift)Check(l==0,"its lifts are 0");
        Check(Lift(nan)==0 && Lift(100)==127 && Lift(-100)==-127 && Lift(.05f)==3,"lifts are 2 cm steps, clamped");
        // Colours: straight linear RGB + alpha; blood keeps a dark crimson tone by default.
        float c[4];DecalColour(kSCORCH_MARK,1,c);Check(c[0]==0 && c[1]==0 && c[2]==0 && Near(c[3],.9f),"a scorch darkens to black, 90 %");
        DecalColour(kSTOMP_MARK,.5f,c);Check(Near(c[3],.5f),"a mortar's crack at full strength");
        DecalColour(kBLOOD_MARK,1,c);Check(c[0]>c[1]*10 && c[0]>c[2]*10 && Near(c[3],.9f) && Near(c[0],std::pow(80.f/255.f,2.2f)),"blood is linear dark red");
        DecalColour(kBLOOD_MARK,nan,c);Check(c[3]==0,"a broken fade draws nothing");
        Check(FromValues({}).scorch && FromValues({}).blood && Near(FromValues({}).scorchSize,1),"scorch and blood on by default, 100 %");
        Check(!FromValues({{"holes.scorch",0.f}}).scorch && !FromValues({{"holes.blood",0.f}}).blood && Near(FromValues({{"holes.scorchsize",250.f}}).scorchSize,2.5f) &&
            Near(FromValues({{"holes.scorchsize",9000.f}}).scorchSize,4) && Near(FromValues({{"holes.scorchsize",1.f}}).scorchSize,.25f) && Near(FromValues({{"holes.scorchsize",nan}}).scorchSize,1),
            "holes.scorch, holes.blood switch; holes.scorchsize 25..400 %");
        Mark mark;Check(!mark.decal && !mark.grid,"a new mark is a hole");
        // T-946: Counter-Strike 1.6 style hit-blood splatter behind mobile units,
        // stacking toggle, team colorization, and brightness control.
        Check(IsBloodDecal(kBLOOD_MARK) && IsBloodDecal(kHIT_BLOOD_MARK) && !IsBloodDecal(kSCORCH_MARK) && !IsBloodDecal(kSTOMP_MARK) && !IsBloodDecal(0),
            "both death blood and hit splatter count as blood decals");
        Check(EligibleForHitBlood(true,false) && !EligibleForHitBlood(false,false) && !EligibleForHitBlood(true,true) && !EligibleForHitBlood(false,true),
            "only mobile living craft/walkers and pilots bleed on hit; static buildings never bleed");
        Check(BloodTargetMatch(true,false,false,0) && BloodTargetMatch(false,true,false,0) && !BloodTargetMatch(false,false,true,0) &&
            !BloodTargetMatch(true,false,false,1) && BloodTargetMatch(false,true,false,1) &&
            BloodTargetMatch(true,false,false,2) && !BloodTargetMatch(false,true,false,2) &&
            BloodTargetMatch(false,false,true,3),
            "blood target filter selects Mobile, Pilots, Craft, or All");
        Check(HitBloodAllowed(0,false,false) && HitBloodAllowed(1,true,false) && !HitBloodAllowed(1,false,false) &&
            HitBloodAllowed(2,false,false) && HitBloodAllowed(3,true,true) && !HitBloodAllowed(3,true,false),
            "hit blood trigger filter distinguishes All, Direct, Hits, and Kills");
        const Point hitPos{100,14,200},targetCenter{100,13,202},shotDir{0,-.2f,1};
        Point drop{};
        Check(ProjectHitBloodPoint(hitPos,targetCenter,shotDir,true,12.f,42u,drop) &&
            drop.z<hitPos.z && std::fabs(drop.x-hitPos.x)<1.5f,
            "default Impact mode paints back toward the attacker side from the struck point rather than punching out behind");
        // Angled craft surface normal with incoming diagonal shot: attacker angle + surface normal vs Reflect vs Back vs Thru.
        const Point hullCenter{100,13,200},hullHit{100,14,198},diagShot{.707f,0.f,.707f},frontNormal{0.f,0.f,-1.f};
        Settings dirImpact,dirBack,dirReflect,dirThru;
        dirImpact.bloodDir=0;dirBack.bloodDir=1;dirReflect.bloodDir=2;dirThru.bloodDir=3;
        dirImpact.bloodSpread=dirBack.bloodSpread=dirReflect.bloodSpread=dirThru.bloodSpread=0.f;
        Point dropImpact{},dropBack{},dropReflect{},dropThru{};
        Check(ProjectHitBloodPoint(hullHit,hullCenter,diagShot,true,12.f,42u,dropImpact,.6f,dirImpact,frontNormal,true) &&
            dropImpact.z<hullHit.z && dropImpact.x<hullHit.x &&
            ProjectHitBloodPoint(hullHit,hullCenter,diagShot,true,12.f,42u,dropBack,.6f,dirBack,frontNormal,true) &&
            dropBack.z<hullHit.z && dropBack.x<dropImpact.x &&
            ProjectHitBloodPoint(hullHit,hullCenter,diagShot,true,12.f,42u,dropReflect,.6f,dirReflect,frontNormal,true) &&
            dropReflect.z<hullHit.z && dropReflect.x>hullHit.x &&
            ProjectHitBloodPoint(hullHit,hullCenter,diagShot,true,12.f,42u,dropThru,.6f,dirThru,frontNormal,true) &&
            dropThru.z>hullCenter.z+.5f,
            "Spray dir respects attacker angle and surface normal (Impact, Back, Reflect) while Thru retains behind-target splatter");
        Point airDrop{},hoverDrop{};
        Settings hoverCfg;hoverCfg.bloodHeight=9.f;hoverCfg.bloodReach=15.f;
        Check(!ProjectHitBloodPoint({100,22,200},{100,21,202},shotDir,true,12.f,42u,airDrop) &&
            ProjectHitBloodPoint({100,20,200},{100,19,202},shotDir,true,12.f,42u,hoverDrop,.6f,hoverCfg) &&
            !ProjectHitBloodPoint({100,14,202},{100,13,202},{0,-1,0},false,12.f,42u,airDrop),
            "airborne targets above Max height m spawn no blood underneath, while raising Max height/reach paints hovering targets");
        Check(HitBloodRadius(42u,minigun,true)<HitBloodRadius(42u,cannon,false) && HitBloodRadius(42u,cannon,false)<=2.2f,
            "pilot hit blood is smaller than craft cannon splatter");
        Settings dmgCfg=FromValues({{"holes.bloodref",200.f},{"holes.bloodminalpha",8.f},{"holes.bloodminsize",35.f}});
        Check(HitBloodOpacityFactor(5.f,dmgCfg)>.08f && HitBloodOpacityFactor(5.f,dmgCfg)<HitBloodOpacityFactor(100.f,dmgCfg) &&
            HitBloodOpacityFactor(100.f,dmgCfg)<HitBloodOpacityFactor(200.f,dmgCfg) && Near(HitBloodOpacityFactor(400.f,dmgCfg),1.f) &&
            Near(HitBloodOpacityFactor(-1.f,dmgCfg),1.f) &&
            HitBloodRadius(42u,5.f,dmgCfg,false)<HitBloodRadius(42u,100.f,dmgCfg,false) &&
            HitBloodRadius(42u,100.f,dmgCfg,false)<HitBloodRadius(42u,200.f,dmgCfg,false) &&
            Near(HitBloodRadius(42u,200.f,dmgCfg,false),HitBloodRadius(42u,400.f,dmgCfg,false)),
            "hit-blood opacity and radius scale monotonically with actual single-hit HP loss and stay faintly visible on small hits");
        Marks noStack,stacked;
        for(int i=0;i<5;++i){
            Mark b;b.decal=kHIT_BLOOD_MARK;b.point={50.f+i*.15f,10.f,50.f};b.normal={0,1,0};b.radius=.5f+i*.2f;b.hitDamage=10.f+i*50.f;b.seed=100u+i;
            noStack.PushBlood(b,64,false);
            stacked.PushBlood(b,64,true);
        }
        Mark coalesced{};
        noStack.Nearby({50.f,10.f,50.f},5.f,[&](int,const Mark& m){coalesced=m;return false;});
        Check(noStack.Count()==1 && stacked.Count()==5 && Near(coalesced.hitDamage,210.f) && Near(coalesced.radius,1.3f),
            "CS 1.6 non-stacking mode coalesces overlapping hit-blood decals while keeping the strongest HP hit damage and radius");
        Mark pilotPool;pilotPool.decal=kBLOOD_MARK;pilotPool.point={50.f,10.f,50.f};pilotPool.normal={0,1,0};pilotPool.radius=1.0f;pilotPool.seed=7u;
        noStack.Push(pilotPool,64);
        pilotPool.seed=8u;
        noStack.PushBlood(pilotPool,64,false);
        Check(noStack.Count()==3,"pilot death blood pools (kBLOOD_MARK) always stack separately and never coalesce with hit splatter or each other");
        float redTeam[4],blueTeam[4],brightTeam[4],whiteCustom[4],blackCustom[4];
        float humanRace[4],scionRace[4],hadeanRace[4],cerberiRace[4];
        const unsigned char customBlue[3]={35,120,255};
        const unsigned char customRed[3]={235,45,45};
        const float whiteRgb[3]={1,1,1},blackRgb[3]={0,0,0};
        DecalColour(kHIT_BLOOD_MARK,1.f,redTeam,1,2,customRed,1.f);
        DecalColour(kHIT_BLOOD_MARK,1.f,blueTeam,1,1,customBlue,1.f);
        DecalColour(kHIT_BLOOD_MARK,1.f,brightTeam,1,1,customBlue,1.8f);
        DecalColour(kHIT_BLOOD_MARK,1.f,whiteCustom,0,0,nullptr,1.f,whiteRgb);
        DecalColour(kHIT_BLOOD_MARK,1.f,blackCustom,0,0,nullptr,1.f,blackRgb);
        DecalColour(kBLOOD_MARK,1.f,humanRace,2,0,nullptr,1.f,nullptr,'i');
        DecalColour(kBLOOD_MARK,1.f,scionRace,2,0,nullptr,1.f,nullptr,'f');
        DecalColour(kBLOOD_MARK,1.f,hadeanRace,2,0,nullptr,1.f,nullptr,'e');
        DecalColour(kBLOOD_MARK,1.f,cerberiRace,2,0,nullptr,1.f,nullptr,'c');
        Check(redTeam[0]>redTeam[2]*2.f && blueTeam[2]>blueTeam[0]*2.f && brightTeam[2]>blueTeam[2],
            "team blood colorizes by victim team color (red vs blue) and scales with blood brightness");
        Check(Near(whiteCustom[0],1.f) && Near(whiteCustom[1],1.f) && Near(whiteCustom[2],1.f) && Near(whiteCustom[3],.9f) &&
            blackCustom[0]==0 && blackCustom[1]==0 && blackCustom[2]==0 && Near(blackCustom[3],.9f),
            "custom blood RGB reaches pure white and pure black");
        Check(humanRace[0]>humanRace[1]*10.f && humanRace[0]>humanRace[2]*10.f &&
            scionRace[0]>.75f && std::fabs(scionRace[0]-scionRace[1])<.05f && std::fabs(scionRace[1]-scionRace[2])<.05f &&
            hadeanRace[0]>hadeanRace[1]*2.f && hadeanRace[1]>hadeanRace[2]*4.f &&
            cerberiRace[2]>cerberiRace[0] && cerberiRace[0]>cerberiRace[1]*10.f && cerberiRace[2]>cerberiRace[1]*20.f,
            "default race blood gives humans red, Scions white, Hadeans brown, and Cerberi purple");
        const auto defBlood=FromValues({});
        Check(defBlood.blood && defBlood.bloodDrops && !defBlood.bloodStack && defBlood.bloodColorMode==2 && Near(defBlood.bloodAlpha,.8f) && Near(defBlood.bloodBrightness,1.f) &&
            Near(defBlood.bloodSize,1.f) && Near(defBlood.bloodLife,600.f) && Near(defBlood.bloodFade,600.f) && Near(defBlood.bloodRange,600.f) && Near(defBlood.bloodAngle,45.f) && Near(defBlood.bloodHeight,6.f) &&
            Near(defBlood.bloodReach,10.f) && Near(defBlood.bloodSpread,1.f) && Near(defBlood.bloodExit,1.f) &&
            defBlood.bloodOn==0 && defBlood.bloodTarget==0 && defBlood.bloodWhen==0 && defBlood.bloodDir==0 &&
            Near(defBlood.bloodCooldown,5.f) && Near(defBlood.bloodRefHp,200.f) && Near(defBlood.bloodMinAlpha,.08f) && Near(defBlood.bloodMinSize,.35f) &&
            Near(defBlood.bloodColor[0],80.f/255.f) && Near(defBlood.bloodColor[1],10.f/255.f) && Near(defBlood.bloodColor[2],8.f/255.f) &&
            defBlood.pilotColorMode==2 && Near(defBlood.pilotAlpha,.8f) && Near(defBlood.pilotBrightness,1.f) && Near(defBlood.pilotSize,1.f) &&
            Near(defBlood.pilotLife,600.f) && Near(defBlood.pilotFade,600.f) && Near(defBlood.pilotRange,600.f) &&
            Near(defBlood.pilotColor[0],80.f/255.f) && Near(defBlood.pilotColor[1],10.f/255.f) && Near(defBlood.pilotColor[2],8.f/255.f),
            "Blood, Spray and Pilots defaults: 5s cooldown, 200 ref HP, 8%/35% floors, Impact spray, 80%/600s/600m, Race colour");
        const auto customBlood=FromValues({{"holes.blooddrops",0.f},{"holes.bloodstack",1.f},{"holes.bloodteam",0.f},{"holes.bloodalpha",45.f},{"holes.bloodbright",175.f},{"holes.bloodsize",250.f},{"holes.bloodlife",1200.f},{"holes.bloodfade",150.f},{"holes.bloodrange",1500.f},{"holes.bloodangle",30.f},{"holes.bloodheight",18.f},{"holes.bloodreach",28.f},{"holes.bloodspread",220.f},{"holes.bloodexit",150.f},{"holes.bloodon",2.f},{"holes.bloodtarget",3.f},{"holes.bloodwhen",1.f},{"holes.blooddir",2.f},{"holes.bloodcd",12.f},{"holes.bloodref",500.f},{"holes.bloodminalpha",20.f},{"holes.bloodminsize",60.f},{"holes.bloodr",255.f},{"holes.bloodg",240.f},{"holes.bloodb",0.f},{"holes.pilotteam",1.f},{"holes.pilotalpha",95.f},{"holes.pilotbright",140.f},{"holes.pilotsize",200.f},{"holes.pilotlife",900.f},{"holes.pilotfade",300.f},{"holes.pilotrange",1200.f},{"holes.pilotr",10.f},{"holes.pilotg",20.f},{"holes.pilotb",250.f}});
        const auto clampedBlood=FromValues({{"holes.bloodteam",9.f},{"holes.bloodalpha",150.f},{"holes.bloodbright",500.f},{"holes.bloodlife",nan},{"holes.bloodfade",-10.f},{"holes.bloodrange",9999.f},{"holes.bloodangle",200.f},{"holes.bloodheight",99.f},{"holes.bloodreach",-2.f},{"holes.blooddir",9.f},{"holes.bloodcd",999.f},{"holes.bloodref",nan},{"holes.bloodminalpha",-5.f},{"holes.bloodminsize",2.f},{"holes.bloodr",999.f},{"holes.bloodg",-5.f},{"holes.bloodb",nan},{"holes.pilotteam",-1.f},{"holes.pilotalpha",-20.f},{"holes.pilotsize",9999.f},{"holes.pilotlife",nan}});
        Check(!customBlood.bloodDrops && customBlood.bloodStack && customBlood.bloodColorMode==0 && Near(customBlood.bloodAlpha,.45f) && Near(customBlood.bloodBrightness,1.75f) &&
            Near(customBlood.bloodSize,2.5f) && Near(customBlood.bloodLife,1200.f) && Near(customBlood.bloodFade,150.f) && Near(customBlood.bloodRange,1500.f) && Near(customBlood.bloodAngle,30.f) && Near(customBlood.bloodHeight,18.f) &&
            Near(customBlood.bloodReach,28.f) && Near(customBlood.bloodSpread,2.2f) && Near(customBlood.bloodExit,1.5f) &&
            customBlood.bloodOn==2 && customBlood.bloodTarget==3 && customBlood.bloodWhen==1 && customBlood.bloodDir==2 &&
            Near(customBlood.bloodCooldown,12.f) && Near(customBlood.bloodRefHp,500.f) && Near(customBlood.bloodMinAlpha,.20f) && Near(customBlood.bloodMinSize,.60f) &&
            Near(customBlood.bloodColor[0],1.f) && Near(customBlood.bloodColor[1],240.f/255.f) && customBlood.bloodColor[2]==0 &&
            customBlood.pilotColorMode==1 && Near(customBlood.pilotAlpha,.95f) && Near(customBlood.pilotBrightness,1.4f) && Near(customBlood.pilotSize,2.f) &&
            Near(customBlood.pilotLife,900.f) && Near(customBlood.pilotFade,300.f) && Near(customBlood.pilotRange,1200.f) &&
            Near(customBlood.pilotColor[0],10.f/255.f) && Near(customBlood.pilotColor[1],20.f/255.f) && Near(customBlood.pilotColor[2],250.f/255.f) &&
            clampedBlood.bloodColorMode==2 && Near(clampedBlood.bloodAlpha,1.f) && FromValues({{"holes.bloodteam",1.f}}).bloodColorMode==1 &&
            Near(clampedBlood.bloodBrightness,2.f) && Near(clampedBlood.bloodLife,600.f) && Near(clampedBlood.bloodFade,0.f) && Near(clampedBlood.bloodRange,2000.f) &&
            Near(customBlood.decalLife,1200.f) && Near(customBlood.decalRange,1500.f) &&
            Near(clampedBlood.bloodAngle,90.f) && Near(clampedBlood.bloodHeight,30.f) &&
            clampedBlood.bloodDir==3 && FromValues({{"holes.blooddir",nan}}).bloodDir==0 && Near(clampedBlood.bloodCooldown,120.f) && Near(clampedBlood.bloodRefHp,200.f) &&
            Near(clampedBlood.bloodMinAlpha,0.f) && Near(clampedBlood.bloodMinSize,.10f) &&
            Near(clampedBlood.bloodReach,1.f) && Near(FromValues({{"holes.bloodbright",1.f}}).bloodBrightness,.1f) &&
            Near(clampedBlood.bloodColor[0],1.f) && clampedBlood.bloodColor[1]==0 && Near(clampedBlood.bloodColor[2],8.f/255.f) &&
            clampedBlood.pilotColorMode==0 && FromValues({{"holes.pilotteam",nan}}).pilotColorMode==2 &&
            Near(clampedBlood.pilotAlpha,0.f) && Near(clampedBlood.pilotSize,4.f) && Near(clampedBlood.pilotLife,600.f),
            "independent Blood, Spray and Pilots controls and NaN/out-of-range clamping");
        Check(RaceFromOdfFields("ispilo1","","")=='i' && RaceFromOdfFields("pspilo","","ispilo")=='i' &&
            RaceFromOdfFields("pspilo","","")=='i' && RaceFromOdfFields("psuser","","")=='i' && RaceFromOdfFields("player","","")=='i' &&
            RaceFromOdfFields("fspilo","","")=='f' && RaceFromOdfFields("fsuser_m","","fspilo")=='f' &&
            RaceFromOdfFields("custom","e","")=='e' && RaceFromOdfFields("custom","","cspilo")=='c' &&
            RaceFromOdfFields("pplant","","")==0,
            "human pilots (including pspilo/psuser/player aliases) always resolve to ISDF red instead of Scion white or neutral");
    }
    // T-842: every decal has its own settings for each weapon category; what
    // the player never set follows the shared Bulletholes lines.
    {
        namespace d=vrv::decals;namespace h=vrv::hitmarker;
        const auto base=FromValues({});
        const Blast gun{0,0,false,h::Gun},gunMortar{0,0,true,h::Gun},rocket{0,0,false,h::Rocket},mortar{0,0,true,h::Mortar},none{};
        Check(!ProfileOf(base,GroundProfile(gun)).on && !ProfileOf(base,GroundProfile(gunMortar)).on,"a gun's scorch and crack are off by default");
        Check(ProfileOf(base,GroundProfile(rocket)).on && ProfileOf(base,GroundProfile(mortar)).on && ProfileOf(base,HoleProfile(gun,false)).on &&
            ProfileOf(base,HoleProfile(gun,true)).on && ProfileOf(base,BloodProfile()).on,"every other decal is on by default");
        Check(GroundProfile(mortar)==d::Index(h::Mortar,d::Crack) && GroundProfile(rocket)==d::Index(h::Rocket,d::Scorch) &&
            HoleProfile(rocket,true)==d::Index(h::Rocket,d::Metal) && HoleProfile(none,false)==d::Index(h::UnknownWeapon,d::Hole),
            "a blast picks its category's profile; a blast with no weapon is Other");
        Check(d::Index(h::Gun,d::Blood)==BloodProfile() && d::Index(h::Rocket,d::Blood)==BloodProfile(),"blood has one profile");
        Check(PlainOf(HoleProfile(rocket,true))==HoleProfile(rocket,false) && PlainOf(GroundProfile(rocket))==GroundProfile(rocket),
            "a metal mark drawn plain takes its category's plain profile");
        Check(Near(ProfileOf(base,HoleProfile(gun,false)).size,1) && Near(ProfileOf(base,HoleProfile(gun,false)).alpha,.8f) &&
            ProfileOf(base,HoleProfile(gun,false)).life==600 && ProfileOf(base,HoleProfile(gun,false)).blend==-1,"defaults are the shared lines' defaults");
        const auto shared=FromValues({{"holes.size",200.f},{"holes.scorchsize",50.f},{"holes.alpha",40.f},{"holes.life",30.f},{"holes.range",900.f}});
        Check(Near(ProfileOf(shared,HoleProfile(rocket,true)).size,2) && Near(ProfileOf(shared,GroundProfile(rocket)).size,.5f) &&
            Near(ProfileOf(shared,GroundProfile(rocket)).alpha,.4f) && ProfileOf(shared,BloodProfile()).life==30 && Near(ProfileOf(shared,BloodProfile()).size,1),
            "unset profiles follow the shared lines; blood keeps its own 100 %");
        const auto own=FromValues({{"decal.gun.scorch.on",1.f},{"decal.rock.hole.size",300.f},{"decal.rock.metal.blend",3.f},{"decal.mort.crack.alpha",10.f},
            {"decal.cann.hole.life",3600.f},{"decal.shie.hole.range",2000.f},{"decal.other.blood.tint",0.f},{"decal.gun.hole.size",9000.f},{"decal.gun.hole.alpha",std::numeric_limits<float>::quiet_NaN()}});
        Check(ProfileOf(own,GroundProfile(gun)).on && Near(ProfileOf(own,HoleProfile(rocket,false)).size,3) && Near(ProfileOf(own,HoleProfile(gun,false)).size,1) &&
            Near(ProfileOf(own,HoleProfile(rocket,true)).size,1),"a category's own value is its own; a value out of range falls back");
        Check(ProfileOf(own,HoleProfile(rocket,true)).blend==3 && ProfileBlend(ProfileOf(own,HoleProfile(rocket,true)),1)==3 &&
            ProfileBlend(ProfileOf(own,HoleProfile(gun,true)),1)==1,"a profile's blend, or the shared blend at Base");
        Check(Near(ProfileOf(own,GroundProfile(mortar)).alpha,.1f) && Near(ProfileOf(own,HoleProfile(gun,false)).alpha,.8f) && ProfileOf(own,BloodProfile()).tint==0,
            "opacity and tint per profile");
        Check(own.decalLife==3600 && own.decalRange==2000 && base.decalLife==600 && base.decalRange==600,"marks are kept and walked as far as the longest profile");
        Check(ProfileOf(own,255).on==ProfileOf(own,d::Profiles-1).on,"a stored index past the table is clamped");
    }
    // T-828: a neutral prop never has the player's sight bit, yet it is drawn
    // and must carry holes; a team's craft only when the player sees it.
    Check(CarriesHoles(0,false) && CarriesHoles(0,true),"a neutral rock, crate or plant carries holes without the sight bit");
    Check(CarriesHoles(2,true) && !CarriesHoles(2,false) && !CarriesHoles(1,false),"a team's object carries holes only while the player sees it");
    // T-830: holes go once a hurt hull is whole again, whatever repaired it.
    {
        HoleHolder full;Hold(full,7,1000,1000);
        Check(!Healed(full,1000,1000),"a full hull hit before its damage lands keeps the hole");
        Check(!Healed(full,640,1000) && full.hurt && Healed(full,1000,1000),"the hull drops, then a repair to the maximum clears the holes");
        HoleHolder hurt;Hold(hurt,7,500,1000);
        Check(hurt.hurt && Healed(hurt,1000,1000),"a hull already hurt when hit is cleared at its first whole check");
        Check(!Healed(hurt,999,1000),"one point short of the maximum keeps the holes");
        HoleHolder rock;Hold(rock,9,0,0);
        Check(!Healed(rock,0,0) && !rock.hurt,"an object without a hull keeps its holes until they expire");
        Hold(hurt,8,1000,1000);
        Check(!hurt.hurt && !Healed(hurt,1000,1000),"a new object behind a reused id starts unhurt");
        Hold(full,7,900,1000);Hold(full,7,1000,1000);
        Check(full.hurt,"a later full-hull hole keeps the hurt state of the same object");
        // T-843: holes of the folded shape go when it unfolds, and back.
        HoleHolder turret;Hold(turret,11,1000,1000,false);
        Check(!Refolded(turret,false) && Refolded(turret,true),"a folded turret's holes go once it deploys");
        Hold(turret,9,800,1000,false);Hold(turret,11,1000,1000,true);
        Check(turret.open && !turret.hurt && !Refolded(turret,true) && Refolded(turret,false),
            "a hit on the deployed turret starts a new holder; folding again drops its holes");
        Hold(turret,11,800,1000,true);Hold(turret,11,1000,1000,true);
        Check(turret.hurt,"the deployed turret keeps its hurt state between its holes");
        // T-852: a skin's holes follow its bones: morph or deploy keeps them.
        HoleHolder scion;Hold(scion,12,700,1000,false,true);
        Check(scion.skin && !Refolded(scion,true) && !Refolded(scion,false),"a skin's holes stay through a morph either way");
        Hold(scion,12,1000,1000,true,true);
        Check(scion.open && scion.hurt && Healed(scion,1000,1000),"a hole on the morphed skin keeps the hurt state, a repair still clears");
        Hold(scion,12,1000,1000,false,false);
        Check(!scion.skin && !scion.hurt && Refolded(scion,true),"the same id without a skin (no bone pose) is a pose holder again");
    }
    const auto defaults=FromValues({});
    Check(!defaults.numbers && defaults.holes && defaults.chips,"numbers default off; requested marks and chips on");
    Check(defaults.holeLife==600 && defaults.holeFade==600 && defaults.holeLimit==262144 && defaults.holeDraw==4096,"ten-minute fade, huge storage, bounded drawing");
    Check(defaults.chipLife==4 && defaults.chipLimit==8192 && defaults.chipSize==1.5f,"bouncing chips remain visible longer with a larger per-class budget");
    Check(FromValues({{"chips.life",140.f}}).chipLife==6,"fragments live 6 s at most: 14 s halved the fight's lowest FPS (T-839)");
    const float nan=std::numeric_limits<float>::quiet_NaN();
    const auto bad=FromValues({{"holes.life",nan},{"holes.limit",1e20f},{"holes.draw",-1.f},{"numbers.limit",1e20f},{"numbers.r",nan}});
    Check(bad.holeLife==600 && bad.holeLimit==1048576 && bad.holeDraw==64 && bad.numberLimit==256 && bad.damageColor[0]==1,"malformed settings have finite bounds");
    Check(Near(Fade(0,600,600),1) && Near(Fade(300,600,600),.5f) && Fade(600,600,600)==0,"real elapsed time drives the full ten-minute fade");
    Check(Fade(-1,600,600)==0 && Fade(nan,600,600)==0 && Fade(599,600,0)==1 && Near(Fade(590,600,20),.5f),"fade handles reset, invalid clocks, hold and tail fade");
    {
        Marks sparse;Mark hit;hit.point={.1f,0,.1f};hit.born=0;hit.seed=17;
        for(int n=0;n<5000;++n){hit.born=.1*n;hit.seed=17+n;Check(sparse.PushSparse(hit,262144),"dense repeated hit keeps a visible scar");}
        Check(sparse.Count()==1 && sparse.Allocated()==1,"five thousand repeats occupy one stable visible scar");
        sparse.Nearby({},20,[&](int,const Mark& m){Check(m.seed==17 && m.point.x==.1f && std::fabs(m.born-499.9)<1e-8,"repeat refreshes lifetime while keeping the original geometry/seed");return true;});
        hit.normal={0,-1,0};hit.born=500;sparse.PushSparse(hit,262144);
        Check(sparse.Count()==2,"opposite surfaces never collapse together");
        sparse.Expire(1050,600);Check(sparse.Count()==2,"refreshed scars survive the old marks' expiry");
        sparse.Expire(1101,600);Check(!sparse.Count(),"all refreshed sparse scars eventually expire and clear their density keys");
        hit.normal={0,1,0};hit.parent=123;hit.parentHandle=0x20007b;hit.born=1200;
        sparse.PushSparse(hit,16);Check(sparse.DropParent(123)==1,"deleting a hull clears its sparse index too");
        Check(sparse.PushSparse(hit,16) && sparse.Count()==1,"a new lifetime on the same handle has no stale density slot");
        sparse.Clear();hit.parent=hit.parentHandle=0;
        for(int n=0;n<20000;++n){hit.point.x=2.f*n;hit.born=1201+n;sparse.PushSparse(hit,262144);}
        Check(sparse.Count()==16384,"battle-scar storage remains bounded independently of a million-mark setting");
        Check(!sparse.PushSparse(hit,0),"invalid sparse capacity is refused even for an existing cell");
        CaptureBudget gate;int accepted=0;
        for(int n=0;n<10000;++n)accepted+=gate.Accept({.1f,0,.1f},0,.1);
        Check(accepted==2 && gate.repeated==9998,"dense bursts stop before repeated tracing and skinning");
        Check(gate.Accept({.1f,0,.1f},0,.25) && gate.Accept({.1f,0,.1f},1,.25),"the next window and another weapon profile retain new battle samples");
        gate.Clear();accepted=0;
        for(int n=0;n<1000;++n)accepted+=gate.Accept({3.f*n,0,0},0,1);
        Check(accepted==128 && gate.limited==872,"large distinct bursts have a fixed cosmetic capture budget");
        Check(gate.Accept({5000,0,0},0,1.25),"burst work resumes in the next quarter-second");
        Check(!gate.Accept({nan,0,0},0,1.25) && !gate.Accept({},0,nan),"malformed positions and times cannot enter the rate-limit index");
        Check(VisibilityFade(10000,100,1,600)==0 && VisibilityFade(10000,300,1,600)==1,"one-pixel marks are absent and three-pixel marks have full opacity");
        float previous=0;
        for(int n=0;n<=100;++n){const float a=VisibilityFade(10000,100+2.f*n,1,600);Check(a>=previous && a<=1,"screen-size fade is continuous and monotone");previous=a;}
        Check(VisibilityFade(600.f*600,10000,1,600)==0 && VisibilityFade(450.f*450,10000,1,600)==1,"the configured range fades across its final quarter");
    }
    Marks marks;
    for(int n=0;n<300000;++n){Mark m;m.point={static_cast<float>(n%1000),0,static_cast<float>(n/1000)};m.born=n*.001;m.seed=static_cast<unsigned>(n);Check(marks.Push(m,262144),"dense battle impact accepted");}
    Check(marks.Count()==262144 && marks.Allocated()==262144,"hundreds of thousands of holes reuse slots, not simulation entities");
    int visited=0;unsigned oldest=300000,newest=0;std::set<int> ids;
    marks.Nearby({500,0,150},2000,[&](int id,const Mark& m){++visited;oldest=(std::min)(oldest,m.seed);newest=(std::max)(newest,m.seed);Check(ids.insert(id).second,"spatial traversal has no duplicate live slots");return true;});
    Check(visited==262144 && oldest==37856 && newest==299999,"oldest marks evicted without losing newer marks");
    int near=0;marks.Nearby({0,0,0},10,[&](int,const Mark&){++near;return true;});Check(near==0,"distant cells do not visit marks");
    int limited=0;marks.Nearby({500,0,150},2000,[&](int,const Mark&){return ++limited<64;});Check(limited==64,"per-frame drawing budget stops traversal");
    // T-787: the budget used to cut the walk in map order (x = 0 first, 500 m
    // away); the marks drawn must be the ones around the camera.
    float farthest=0;int budget=0;
    marks.Nearby({500,0,150},2000,[&](int,const Mark& m){farthest=(std::max)(farthest,std::hypot(m.point.x-500,m.point.z-150));return ++budget<4096;});
    Check(budget==4096 && farthest<100,"the drawing budget keeps the marks nearest the camera");
    float lastCell=-1;bool ordered=true;
    marks.Nearby({500,0,150},300,[&](int,const Mark& m){
        const float x=std::floor(m.point.x/32)*32,z=std::floor(m.point.z/32)*32;
        const float dx=(std::max)({x-500.f,0.f,500.f-(x+32)}),dz=(std::max)({z-150.f,0.f,150.f-(z+32)}),d=dx*dx+dz*dz;
        ordered=ordered && d>=lastCell;lastCell=d;return true;});
    Check(ordered,"cells are walked nearest first");
    int ranged=0;marks.Nearby({500,0,150},40,[&](int,const Mark&){++ranged;return true;});
    int expected=0;for(int x=0;x<1000;++x)for(int z=37;z<300;++z)expected+=std::hypot(x-500.f,z-150.f)<=40.0001f;
    Check(ranged==expected,"the column lookup visits every mark within range");
    marks.Expire(900,600);Check(marks.Count()==0,"ten-minute expiry releases every old mark");
    Mark attached;attached.parent=123;attached.point={10000,0,10000};attached.born=900;
    Check(marks.Push(attached,16),"hull-local mark accepted");
    int moved=0;marks.Nearby({0,0,0},10,[&](int,const Mark& m){moved+=m.parent==123;return true;});Check(moved==1,"moving hulls remain candidates after leaving the birth cell");
    Mark ground;ground.point={10000,0,10000};ground.born=900;Check(marks.Push(ground,16),"ground mark beside the hull accepted");
    Mark other=attached;other.parent=77;Check(marks.Push(other,16),"second hull's mark accepted");
    unsigned first=0;marks.Nearby({10000,0,10000},10,[&](int,const Mark& m){first=m.parent;return false;});
    Check(first==123 || first==77,"hull marks are visited before ground marks");
    Check(marks.DropParent(123)==1 && marks.Count()==2 && marks.Attached()==1,"a deleted hull takes only its own marks");
    Check(marks.DropParent(0)==0 && marks.DropParent(55)==0 && marks.Count()==2,"no parent, or an unknown one, drops nothing");
    Check(marks.DropParent(77)==1 && !marks.HasAttachments() && marks.Count()==1,"the last hull's marks go");
    int left=0;marks.Nearby({10000,0,10000},10,[&](int,const Mark& m){left+=!m.parent;return true;});Check(left==1,"ground marks stay after hulls go");
    marks.Clear();
    Mark invalid;invalid.point.x=nan;Check(!marks.Push(invalid,16),"nonfinite impact refused");invalid.point={1e30f,0,0};Check(!marks.Push(invalid,16),"spatial integer overflow refused");
    invalid.point={};invalid.normal={};Check(!marks.Push(invalid,16),"unknown collision normal cannot make a floating mark");
    marks.Clear();Check(!marks.Count() && !marks.Allocated(),"mission reset frees stale geometry");
    Settings settings;Numbers numbers;
    numbers.Observe(1,100,100,50,{1,2,3},true,1,settings);Check(numbers.PendingCount()==0,"disabled numbers collect no pending damage");
    settings.numbers=true;
    numbers.Observe(1,100,100,500,{1,2,3},true,1,settings);numbers.Resolve(1,83,1.1,settings);
    Check(numbers.Visible().size()==1 && numbers.Visible().back().amount==17 && !numbers.Visible().back().healing,"actual armour-adjusted HP loss replaces requested damage");
    numbers.Observe(1,83,100,20,{2,2,3},true,1.2,settings);numbers.Resolve(1,83,1.3,settings);
    Check(numbers.Visible().size()==1,"fully absorbed shield hit invents no HP loss");
    numbers.Observe(1,83,100,-50,{2,2,3},true,1.4,settings);numbers.Resolve(1,150,1.5,settings);
    Check(numbers.Visible().back().healing && numbers.Visible().back().amount==17,"overhealing shows only actual restored HP up to maximum");
    numbers.Observe(1,100,100,1000,{4,5,6},true,1.6,settings);numbers.Resolve(1,0,1.7,settings);
    Check(numbers.Visible().back().amount==100,"confirmed kill caps overkill at remaining hull HP");
    const size_t before=numbers.Visible().size();
    numbers.Observe(1,100,100,30,{1,0,0},true,2,settings);
    numbers.Observe(1,90,100,40,{2,0,0},false,2.1,settings);
    numbers.Turn(2.2,settings,[](int,long& health){health=50;return true;});
    Check(numbers.Visible().size()==before+1 && numbers.Visible().back().amount==10,"foreign attack closes attribution before its own damage interval");
    numbers.Observe(1,50,100,10,{1,0,0},true,2.3,settings);numbers.Forget(1);
    numbers.Turn(2.4,settings,[](int,long& health){health=0;return false;});
    Check(numbers.Visible().size()==before+1,"deletion without a kill never fabricates a damage amount");
    numbers.Clear();settings.numberLimit=8;
    for(int i=0;i<100;++i){numbers.Observe(1,100,100,1,{static_cast<float>(i),0,0},true,5,settings);numbers.Resolve(1,99,5,settings);}
    Check(numbers.Visible().size()==8 && numbers.Visible().front().point.x==92,"simultaneous sprite limit retires oldest first");
    const Number independent=numbers.Visible().back();
    for(int mode=0;mode<4;++mode){settings.motion=mode;const auto a=Animated(independent,5,settings),b=Animated(independent,5.75,settings);Check(Finite(a) && Finite(b) && b.y>a.y && independent.point.x==99,"all animation presets move from fixed birth coordinates");}
    numbers.Turn(5,settings,[](int,long&){return false;});Check(numbers.Visible().size()==8,"paused native clock keeps sprite age constant");
    numbers.Turn(6.5,settings,[](int,long&){return false;});Check(numbers.Visible().empty(),"sprite lifetime is independent of render frame rate");
    numbers.Observe(1,100,100,10,{1,0,0},true,10,settings);numbers.Resolve(1,90,10,settings);
    numbers.Turn(0,settings,[](int,long&){return false;});Check(numbers.Visible().empty(),"rewound save/load clock removes future sprites");
    std::map<std::string,float> values;Palette(values,2);Check(values["numbers.r"]==110 && values["numbers.hr"]==90,"colour presets edit damage and healing separately");
    const auto own=values;Palette(values,4);Check(values==own,"custom palette preserves manually edited RGB");
    {
        Settings stack;stack.numbers=true;stack.stack=true;Numbers total;
        total.Observe(7,100,100,10,{1,2,3},true,1,stack);total.Resolve(7,90,1,stack);
        total.Observe(7,90,100,20,{4,5,6},true,2,stack);total.Resolve(7,70,2,stack);
        Check(total.Visible().size()==1 && total.Visible()[0].amount==30 && total.Visible()[0].born==2 && total.Visible()[0].point.x==4,"stack same victim actual damage, refresh lifetime and latest birth position");
        total.Observe(8,100,100,5,{},true,2,stack);total.Resolve(8,95,2,stack);
        total.Observe(7,70,100,-10,{},true,2,stack);total.Resolve(7,80,2,stack);
        Check(total.Visible().size()==3 && total.Visible()[1].amount==5 && total.Visible()[2].healing,"different victims and healing never share a damage total");
        total.Turn(3.4,stack,[](int,long&){return false;});Check(total.Visible().size()==3,"refreshed total stays visible until its last hit ages out");
        total.Observe(7,80,100,5,{},true,4,stack);total.Resolve(7,75,4,stack);
        Check(total.Visible().back().amount==5,"expired totals never absorb a later burst before Turn prunes them");
        total.Forget(7);total.Observe(7,100,100,5,{},true,4.1,stack);total.Resolve(7,95,4.1,stack);
        Check(total.Visible().back().amount==5,"reused victim handle never inherits a removed unit's total");
        stack.stack=false;const auto count=total.Visible().size();
        total.Observe(7,95,100,5,{},true,4.2,stack);total.Resolve(7,90,4.2,stack);
        Check(total.Visible().size()==count+1,"stack off keeps individual hit numbers");
        Check(FromValues({{"numbers.stack",1.f}}).stack && !FromValues({}).stack,"stack switch maps from saved settings and defaults off");
    }
    {
        // A medic's repair is a steady +2 hull per turn with no PreDamage event.
        Settings on;on.numbers=true;Numbers mend;const auto none=[](int,long&){return false;};
        size_t shown=0;long amount=0;
        for(int i=0;i<=21;++i) {
            const double now=10+i*.05;mend.Turn(now,on,none);mend.Mending(7,40000+2*i,60000,{1,2,3},now,on);
            if(i==20)shown=mend.Visible().size();
        }
        if(!mend.Visible().empty())amount=mend.Visible().back().amount;
        Check(shown==0 && mend.Visible().size()==1 && mend.Visible().back().healing && amount==42,"medic repair summed into one +42 after a second, none before");
        for(int i=22;i<=26;++i){const double now=10+i*.05;mend.Turn(now,on,none);mend.Mending(7,40000+2*i,60000,{1,2,3},now,on);}
        mend.Turn(11.45,on,none);Check(mend.Visible().size()==1,"a short pause keeps the repair open");
        mend.Turn(12.0,on,none);
        Check(mend.Visible().size()==2 && mend.Visible().back().amount==10 && !mend.MendingCount(),"stopped repair shows its remainder and closes");
        mend.Clear();
        mend.Mending(7,500,1000,{},20,on);mend.Mending(7,450,1000,{},20.05,on);mend.Mending(7,450,1000,{},21.1,on);
        Check(mend.Visible().empty(),"damage beside a medic is never shown as healing");
        mend.Mending(7,450,1000,{},21.15,on);mend.Observe(7,450,1000,-100,{},true,21.15,on);mend.Resolve(7,550,21.2,on);
        mend.Mending(7,550,1000,{},21.2,on);mend.Mending(7,550,1000,{},22.5,on);
        Check(mend.Visible().size()==1 && mend.Visible().back().amount==100,"a gain a negative PreDamage explains is not counted twice");
        mend.Clear();mend.Mending(7,990,1000,{},30,on);mend.Mending(7,1200,1000,{},31.5,on);mend.Mending(7,1200,1000,{},32.6,on);
        Check(mend.Visible().size()==1 && mend.Visible().back().amount==10,"repair is capped at the maximum hull");
        Settings off=on;off.healing=false;mend.Clear();mend.Mending(7,1,10,{},1,off);
        Check(!mend.MendingCount(),"healing numbers off tracks no hull");
        mend.Mending(7,1,10,{},1,on);mend.Forget(7);Check(!mend.MendingCount(),"a deleted unit's repair is forgotten");
    }
    SetValues({{"numbers.on",1.f}});{std::lock_guard<std::mutex> lock(stateMutex);state.numbers.Observe(1,100,100,10,{},true,0,state.settings);}
    SetValues({});Check(state.numbers.PendingCount()==0 && state.numbers.Visible().empty(),"turning numbers off discards pending evidence and visible sprites");
    {
        Check(FriendlyFireOffForSession(true,0) && !FriendlyFireOffForSession(true,1) && !FriendlyFireOffForSession(false,0),
            "network ivar32 == 0 marks multiplayer Friendly Fire OFF without blocking single player");
        Check(SameOrAlliedTeams(1,1,false) && SameOrAlliedTeams(1,2,true) && !SameOrAlliedTeams(1,2,false) && !SameOrAlliedTeams(0,1,true),
            "same-team and allied units count as friendly while enemies and team 0 stay non-allied");
        AlliedBloodTracker tracker;
        Mark m;m.decal=kHIT_BLOOD_MARK;m.point={10,0,10};m.normal={0,1,0};m.radius=1.f;m.born=10.0;
        std::vector<Mark> emitted;
        const auto emit=[&](const Mark& x){emitted.push_back(x);};
        // Enemy hit measures actual HP removed and emits even when session Friendly Fire is OFF.
        tracker.NoteDamage(20,10,45.f,100,false,10.0);
        Check(tracker.TryAcceptOrQueue(m,20,10,55,true,10.0,false,true)==AlliedBloodTracker::EmitNow && Near(m.hitDamage,45.f),
            "enemy hits still emit blood drops with exact single-hit HP loss when Friendly Fire is OFF");
        // Enemy deferred splash resolves with NoteDamage HP loss (0-damage enemy hit emits nothing).
        tracker.Clear();emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,20,10,100,true,10.0,false,true)==AlliedBloodTracker::Defer,
            "enemy hit before damage outcome defers cleanly to capture real HP loss");
        tracker.NoteDamage(20,10,18.f,100,false,10.0);
        tracker.Resolve(10.0,true,[](int,long& hp,bool& alive){hp=82;alive=true;return true;},emit);
        Check(emitted.size()==1 && Near(emitted[0].hitDamage,18.f),
            "deferred enemy hit carries measured single-hit HP loss after resolve");
        emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,20,10,82,true,11.0,false,true)==AlliedBloodTracker::Defer,"second enemy splash");
        tracker.NoteDamage(20,10,0.f,82,false,11.0);
        tracker.Resolve(11.0,true,[](int,long& hp,bool& alive){hp=82;alive=true;return true;},emit);
        Check(emitted.empty(),"zero-damage enemy hit emits no blood");
        // Per-victim cooldown (default 5s) blocks rapid follow-up shots while independent targets still bleed.
        tracker.Clear();emitted.clear();
        tracker.NoteDamage(20,10,12.f,100,false,20.0);
        Check(tracker.TryAcceptOrQueue(m,20,10,88,true,20.0,false,false,0.f,5.f)==AlliedBloodTracker::EmitNow,
            "first hit off cooldown emits immediately");
        tracker.NoteDamage(20,10,12.f,88,false,24.9);
        Check(tracker.OnCooldown(20,24.9,5.f) &&
            tracker.TryAcceptOrQueue(m,20,10,76,true,24.9,false,false,0.f,5.f)==AlliedBloodTracker::Suppress,
            "rapid repeat hit within 5s cooldown is suppressed for that victim");
        tracker.NoteDamage(21,10,12.f,100,false,21.0);
        Check(tracker.TryAcceptOrQueue(m,21,10,88,true,21.0,false,false,0.f,5.f)==AlliedBloodTracker::EmitNow,
            "other victims bleed independently while victim 20 is cooling down");
        tracker.NoteDamage(20,10,80.f,76,false,25.0);
        Check(!tracker.OnCooldown(20,25.0,5.f) &&
            tracker.TryAcceptOrQueue(m,20,10,0,false,25.0,false,false,0.f,5.f)==AlliedBloodTracker::EmitNow && Near(m.hitDamage,80.f),
            "hit after 5s cooldown expires emits again with new damage scale");
        // Cooldown applies even when multiple hits were queued before Turn resolved them.
        tracker.Clear();emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,25,10,100,true,30.0,false,false,0.f,5.f)==AlliedBloodTracker::Defer &&
            tracker.TryAcceptOrQueue(m,25,11,100,true,30.02,false,false,0.f,5.f)==AlliedBloodTracker::Defer,
            "queued simultaneous hits await turn resolution");
        tracker.NoteDamage(25,10,10.f,100,false,30.0);
        tracker.NoteDamage(25,11,10.f,90,false,30.02);
        tracker.Resolve(30.02,true,[](int,long& hp,bool& alive){hp=80;alive=true;return true;},emit,5.f);
        Check(emitted.size()==1,"5s cooldown emits only one blood splatter for burst hits queued on the same victim");
        tracker.Clear();emitted.clear();
        // Allied hit when Friendly Fire is OFF is suppressed immediately.
        Check(tracker.TryAcceptOrQueue(m,20,10,100,true,10.0,true,true)==AlliedBloodTracker::Suppress,
            "allied hits when Friendly Fire is OFF never emit blood drops");
        // Sequence 1 (Damage before Impact): zero post-policy allied damage (e.g. ivar50=0 / shield) suppresses immediately.
        tracker.NoteDamage(20,10,0.f,100,true,10.0);
        Check(tracker.BlockedNow(20,10,10.0) &&
            tracker.TryAcceptOrQueue(m,20,10,100,true,10.0,true,false)==AlliedBloodTracker::Suppress,
            "allied zero-damage policy hit blocks blood drops immediately");
        // Even if an enemy damages the same ally in the same tick, the ally's 0-damage hit stays suppressed.
        tracker.Clear();
        tracker.NoteDamage(20,99,40.f,100,false,10.0); // enemy 99 hits victim 20
        Check(tracker.TryAcceptOrQueue(m,20,10,60,true,10.0,true,false)==AlliedBloodTracker::Defer,
            "allied impact without confirmed allied damage defers rather than inheriting enemy damage");
        tracker.Resolve(10.0,true,[](int,long& hp,bool& alive){hp=60;alive=true;return true;},emit);
        Check(emitted.empty(),"enemy damage in the same tick never authorizes blood for a harmless allied hit");
        // Sequence 1: allied hit with positive damage AND hull HP loss emits immediately.
        tracker.Clear();
        tracker.NoteDamage(20,10,25.f,100,true,10.0);
        Check(tracker.TryAcceptOrQueue(m,20,10,75,true,10.0,true,false)==AlliedBloodTracker::EmitNow,
            "damaging allied hit with actual HP loss emits blood immediately");
        // Sequence 1 multi-hit in the same tick preserves pre-tick hpBefore.
        tracker.NoteDamage(20,10,10.f,75,true,10.0);
        Check(tracker.TryAcceptOrQueue(m,20,10,65,true,10.0,true,false)==AlliedBloodTracker::EmitNow,
            "second allied hit in the same tick still confirms HP drop");
        // Positive DamageEvent where hull remained untouched (godmode/invulnerable) defers and discards on Turn.
        tracker.Clear();emitted.clear();
        tracker.NoteDamage(20,10,25.f,100,true,10.0);
        Check(tracker.TryAcceptOrQueue(m,20,10,100,true,10.0,true,false)==AlliedBloodTracker::Defer,
            "allied hit with unchanged HP waits for turn verification");
        tracker.Resolve(10.0,true,[](int,long& hp,bool& alive){hp=100;alive=true;return true;},emit);
        Check(emitted.empty(),"invulnerable allied hit with unchanged HP emits no blood drops");
        // Sequence 2 (Impact before DamageEvent splash): confirms when allied damage reduces HP, drops when 0 damage.
        tracker.Clear();emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,20,10,100,true,11.0,true,false)==AlliedBloodTracker::Defer,"deferred allied splash awaits damage");
        tracker.NoteDamage(20,10,15.f,100,true,11.0);
        tracker.Resolve(11.0,true,[](int,long& hp,bool& alive){hp=85;alive=true;return true;},emit);
        Check(emitted.size()==1,"deferred allied splash emits once hull damage lands");
        emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,20,10,85,true,12.0,true,false)==AlliedBloodTracker::Defer,"second deferred splash");
        tracker.NoteDamage(20,10,0.f,85,true,12.0);
        tracker.Resolve(12.0,true,[](int,long& hp,bool& alive){hp=85;alive=true;return true;},emit);
        Check(emitted.empty(),"deferred allied splash with 0 damage produces no blood");
        // Lethal allied kill resolved through ResolveVictim emits blood; harmless deletion emits nothing.
        emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,30,10,50,true,13.0,true,false)==AlliedBloodTracker::Defer,"lethal allied splash defers");
        tracker.NoteDamage(30,10,80.f,50,true,13.0);
        tracker.ResolveVictim(30,0,false,false,13.0,emit);
        Check(emitted.size()==1,"lethal allied damage still emits hit blood upon victim death");
        emitted.clear();
        Check(tracker.TryAcceptOrQueue(m,31,10,50,true,14.0,true,false)==AlliedBloodTracker::Defer,"harmless allied hit before remove");
        tracker.ResolveVictim(31,50,false,true,14.0,emit);
        Check(emitted.empty(),"removing an undamaged ally after a harmless allied hit invents no blood");
    }
    // P1-A05 & P1-A06: Bulk cached-geometry emission parity and settings-revision invariant table parity
    {
        StaticDecalCache bulkCache(8);bulkCache.BeginFrame();
        Mark gm;gm.point={12,4,24};gm.normal={0,1,0};gm.radius=2.0f;gm.seed=91u;gm.decal=kSCORCH_MARK;gm.grid=true;
        for(int i=0;i<25;++i)gm.lift[i]=static_cast<signed char>((i%5)-2);
        const float col[4]={.1f,.2f,.3f,.75f};
        Geometry refGeom;BulkSink bulkGeom;
        Decal(refGeom,gm.point,gm.normal,gm.radius,col,gm.seed,gm.decal,gm.lift);
        bulkCache.Emit(7,gm,col,bulkGeom);
        Check(bulkGeom.bulkCalls==1 && refGeom.points.size()==bulkGeom.points.size() && refGeom.points.size()==64 &&
            !std::memcmp(refGeom.points.data(),bulkGeom.points.data(),64*sizeof(Point)) &&
            !std::memcmp(refGeom.uvs.data(),bulkGeom.uvs.data(),64*sizeof(refGeom.uvs[0])) &&
            !std::memcmp(refGeom.colors.data(),bulkGeom.colors.data(),64*sizeof(refGeom.colors[0])),
            "P1-A05 bulk cached-geometry emission matches direct Decal byte for byte");

        // P1-A06: ResolvedDrawSettings exact parity across profiles, fades, ranges, and all blood color modes
        const Settings s1=FromValues({{"holes.metalblend",2.f},{"holes.bloodteam",2.f},{"holes.bloodbright",135.f},
            {"holes.bloodr",210.f},{"holes.bloodg",40.f},{"holes.bloodb",30.f},{"holes.pilotteam",1.f},
            {"holes.pilotbright",85.f},{"holes.bloodref",250.f},{"holes.bloodminalpha",12.f}});
        ResolvedDrawSettings resolved;
        resolved.Sync(s1,1,true,true);
        for(int p=0;p<vrv::decals::Profiles;++p) {
            const auto& raw=ProfileOf(s1,static_cast<unsigned char>(p));
            const auto& pre=resolved.profiles[p];
            Check(raw.on==pre.on && pre.metalMode==MetalMode(ProfileBlend(raw,s1.metalBlend)),"P1-A06 profile on/blend parity");
            for(double age:{-1.0,0.0,10.0,300.0,599.5,600.0,700.0}) {
                Check(Fade(age,raw.life,raw.fade)==FadeFast(age,pre.life,pre.clampedFade,pre.holdEnd),"P1-A06 FadeFast bit-identical");
            }
            for(float distSq:{0.f,100.f,200000.f,300000.f,359999.f,360000.f}) {
                Check(VisibilityFade(distSq,1500.f,800.f,raw.range)==
                      VisibilityFadeFast(distSq,1500.f,800.f,pre.range,pre.rangeSq,pre.fastCut,pre.fastCutSq,pre.quarterRange),
                      "P1-A06 VisibilityFadeFast bit-identical");
            }
        }
        for(float dmg:{-1.f,0.f,25.f,125.f,250.f,900.f}) {
            Check(Near(HitBloodOpacityFactor(dmg,s1),resolved.HitBloodOpacity(dmg)),"P1-A06 HitBloodOpacity parity");
        }
        const unsigned char races[]={'i','f','e','c','I','F',0,'z'};
        const unsigned char customTeam[3]={40,180,250};
        const unsigned char zeroTeam[3]={0,0,0};
        for(int mode=0;mode<=2;++mode) {
            Settings sm=s1;sm.bloodColorMode=mode;sm.pilotColorMode=mode;
            resolved.Sync(sm,static_cast<std::uint64_t>(10+mode),true,true);
            for(unsigned char race:races) {
                for(int team:{0,1,7,15}) {
                    for(const unsigned char* rgb:{customTeam,zeroTeam}) {
                        float refC[4],optC[4];
                        DecalColour(kHIT_BLOOD_MARK,.65f,refC,sm.bloodColorMode,team,rgb,sm.bloodBrightness,sm.bloodColor,race);
                        ResolvedDrawSettings::ResolveBloodColour(resolved.hitBlood,.65f,static_cast<unsigned char>(team),rgb,race,optC);
                        Check(Near(refC[0],optC[0]) && Near(refC[1],optC[1]) && Near(refC[2],optC[2]) && Near(refC[3],optC[3]),
                              "P1-A06 ResolveBloodColour matches DecalColour across all modes/races/teams");
                    }
                }
            }
        }
    }
    std::printf("PASS: %d combat visual storage, measured-HP and independent-motion checks\n",checks);
}
