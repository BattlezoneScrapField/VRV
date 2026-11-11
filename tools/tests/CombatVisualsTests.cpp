#include "CombatVisuals.h"
#include "CombatVisualGeometry.h"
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
    void Quad(Point a,Point b,Point c,Point d,const float* color){for(Point p:{a,b,c,d}){points.push_back(p);alphas.push_back(color[3]);}}
};
int main(){
    for(Point normal:{Point{0,1,0},Point{0,-1,0},Point{1,0,0},Point{0,0,1},Point{.6f,.8f,0}}) {
        Geometry surface;Hole(surface,{10,20,30},normal,.25f,.4f,123);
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
    const auto defaults=FromValues({});
    Check(!defaults.numbers && defaults.holes && defaults.chips,"numbers default off; requested marks and chips on");
    Check(defaults.holeLife==600 && defaults.holeFade==600 && defaults.holeLimit==262144 && defaults.holeDraw==4096,"ten-minute fade, huge storage, bounded drawing");
    Check(defaults.chipLife==4 && defaults.chipLimit==8192 && defaults.chipSize==1.5f,"bouncing chips remain visible longer with a larger per-class budget");
    const float nan=std::numeric_limits<float>::quiet_NaN();
    const auto bad=FromValues({{"holes.life",nan},{"holes.limit",1e20f},{"holes.draw",-1.f},{"numbers.limit",1e20f},{"numbers.r",nan}});
    Check(bad.holeLife==600 && bad.holeLimit==1048576 && bad.holeDraw==64 && bad.numberLimit==256 && bad.damageColor[0]==1,"malformed settings have finite bounds");
    Check(Near(Fade(0,600,600),1) && Near(Fade(300,600,600),.5f) && Fade(600,600,600)==0,"real elapsed time drives the full ten-minute fade");
    Check(Fade(-1,600,600)==0 && Fade(nan,600,600)==0 && Fade(599,600,0)==1 && Near(Fade(590,600,20),.5f),"fade handles reset, invalid clocks, hold and tail fade");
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
    std::printf("PASS: %d combat visual storage, measured-HP and independent-motion checks\n",checks);
}
