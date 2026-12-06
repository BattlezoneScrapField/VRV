// Execute the production mission callback with controlled SDK boundaries.
#include "HopAim.h"
#include <cstdio>
#include <cstdlib>

using Handle = int;
struct Vector {
    float x, y, z;
    Vector(float a=0, float b=0, float c=0):x(a),y(b),z(c) {}
};
struct Matrix { Vector posit, front, up, right; };
static vrv::hopaim::Saved s_HopAim;
static int fixtureworld=0, fixtureplayer=1, fixtureteam=1, fixtureselected=2, fixturewrites=0;
static bool fixtureperson=false, fixturenetwork=false;
static Vector fixturecamera(0,3.5f,0), fixturedirection(0,0,1), fixtureapplied;
int GetCurWorld() { return fixtureworld; }
Handle GetPlayerHandle() { return fixtureplayer; }
int GetLocalPlayerTeamNumber() { return fixtureteam; }
bool IsNetworkOn() { return fixturenetwork; }
bool IsPerson(Handle) { return fixtureperson; }
bool IsCraftButNotPerson(Handle) { return !fixtureperson && fixtureplayer==1; }
Handle GetTarget(Handle) { return fixtureselected; }
bool IsAround(Handle) { return true; }
bool IsAlive2(Handle) { return true; }
void GetCameraPosition(Vector& p, Vector& d) { p=fixturecamera; d=fixturedirection; }
void GetPosition(Handle h, Matrix& m) {
    m={}; m.posit=h==fixtureselected?Vector(100,0,0):Vector(2,0,0);
}
void SetPosition(Handle, const Matrix&) { ++fixturewrites; }
void SetCameraPosition(const Vector&, const Vector& d) { fixtureapplied=d; ++fixturewrites; }
namespace vrv { namespace worldindex { inline void InvalidateSpatial(int) {} } }
#include "hopaim_host.inc"

static int checks=0;
#define CHECK(x) do { ++checks; if(!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::exit(1); } } while(0)
static void Reset() {
    vrv::hopaim::Clear(s_HopAim);
    fixtureworld=0; fixtureplayer=1; fixtureteam=1; fixtureselected=2; fixturewrites=0;
    fixtureperson=false; fixturenetwork=false; fixtureapplied={};
    fixturecamera=Vector(0,3.5f,0); fixturedirection=Vector(0,0,1);
}
int main() {
    Reset(); UpdateHopAim(); CHECK(s_HopAim.armed);
    fixtureperson=true; UpdateHopAim();
    // A fixtureselected object to the right must never pull a forward reticle away.
    CHECK(std::abs(fixtureapplied.x)<1e-5f && std::abs(fixtureapplied.y)<1e-5f && fixtureapplied.z>0.999f);
    CHECK(!s_HopAim.armed && fixturewrites==2);
    UpdateHopAim(); CHECK(fixturewrites==2); // Never reapply while walking.
    Reset(); UpdateHopAim(); fixturenetwork=true; fixtureperson=true; UpdateHopAim();
    CHECK(fixturewrites==0 && !s_HopAim.armed); // Local fixturecamera must not mutate lockstep state.
    Reset(); fixturenetwork=true; UpdateHopAim(); CHECK(!s_HopAim.armed);
    Reset(); fixtureworld=1; UpdateHopAim(); CHECK(!s_HopAim.armed && fixturewrites==0);
    fixtureworld=2; UpdateHopAim(); CHECK(!s_HopAim.armed && fixturewrites==0);
    Reset(); UpdateHopAim(); fixtureteam=2; fixtureperson=true; UpdateHopAim(); CHECK(fixturewrites==0);
    Reset(); fixtureplayer=0; UpdateHopAim(); CHECK(!s_HopAim.armed);
    Reset(); fixturedirection=Vector(NAN,0,1); UpdateHopAim(); CHECK(!s_HopAim.armed);
    for(int yaw=0;yaw<8;++yaw) for(int pitch=-2;pitch<=2;++pitch) {
        Reset(); const float y=yaw*0.78539816f, p=pitch*0.35f;
        fixturedirection=Vector(std::sin(y)*std::cos(p),std::sin(p),std::cos(y)*std::cos(p));
        UpdateHopAim(); fixtureperson=true; UpdateHopAim();
        CHECK(std::abs(fixtureapplied.x-fixturedirection.x)<1e-5f);
        CHECK(std::abs(fixtureapplied.y-fixturedirection.y)<1e-5f);
        CHECK(std::abs(fixtureapplied.z-fixturedirection.z)<1e-5f);
    }
    std::printf("PASS: %d production hop-out aim host checks\n",checks);
}
