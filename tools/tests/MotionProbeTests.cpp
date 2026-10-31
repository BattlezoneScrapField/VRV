#include <ScriptUtils.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
static int checks=0,reads=0,fixtureWorld=0,writes=0;
static bool marker=false,badEncoding=false;
static std::string capturedLog;
static void Check(bool ok,const char* what) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
bool DoesFileExist(const char* name) {return marker && std::string(name)=="vrv_motion_trace.enable.txt";}
Handle GetHandle(int sequence) {++reads;return sequence==7?((fixtureWorld+1)<<20)|(badEncoding?8:7):0;}
bool IsAround(Handle h) {++reads;return h==((fixtureWorld+1)<<20|7);}
bool IsAlive2(Handle h) {return IsAround(h);}
void GetPosition(Handle,Vector& p) {++reads;p=Vector(10,0,0);}
Vector GetVelocity(Handle) {++reads;return Vector(10,0,0);}
Vector GetCurrentCommandWhere(Handle) {++reads;return Vector(fixtureWorld==0?100.0f:130.0f,0,0);}
int GetCurrentCommand(Handle) {++reads;return 2;}
Handle GetCurrentWho(Handle) {++reads;return 0;}
int GetCurWorld() {return fixtureWorld;}
bool IFace_IsActive(const char*) {return true;}
int IFace_GetInteger(const char*) {return 0;}
void VrvLog(const char* format,...) {
    char text[70000];va_list args;va_start(args,format);std::vsnprintf(text,sizeof(text),format,args);va_end(args);
    capturedLog+=text;++writes;
}
#include "MotionProbe.h"
int main() {
    using namespace vrv::motion;
    InitializeProbe();SampleWorld(0,50);PulseProbe();FlushProbe(true);
    Check(!trace.Enabled() && reads==0 && writes==0,"missing marker leaves the actual SDK adapter inert");
    marker=true;InitializeProbe();
    Check(trace.Enabled() && capturedLog.find("MotionTrace start v=1")!=std::string::npos,"marker enables the production observer with a capture header");
    Check(!metadata && capturedLog.find("metadata=0")!=std::string::npos,"unsupported engine metadata is explicitly labelled, without unsafe global reads");
    capturedLog.clear();writes=0;trace.Track((144<<20)|7,1,99,1,51);
    fixtureWorld=1;SampleWorld(1,50);fixtureWorld=0;SampleWorld(0,50);FlushProbe(true);
    Check(writes==1,"all queued diagnostic lines use one logger append per drain");
    Check(capturedLog.find("nativeTurn=50 seq=7 world=1")!=std::string::npos && capturedLog.find("goalError=30.000")!=std::string::npos,
        "actual per-world SDK adapter matches stable identity and preserves different Group destinations");
    Check(capturedLog.find("display=-1 resim=-1")!=std::string::npos,
        "world delta records unsupported displayed-world metadata as explicit unknown (-1) rather than float-as-world");
    Check(capturedLog.find("cohort=99 mode=1")!=std::string::npos,"capture includes the tracked formation cohort");
    capturedLog.clear();badEncoding=true;SampleWorld(0,51);FlushProbe(true);
    Check(capturedLog.find("samples=0,0,0")!=std::string::npos,"unsupported handle encoding cannot silently name another unit");
    capturedLog.clear();trace.Reset(false);const int before=reads;SampleWorld(1,52);PulseProbe();FlushProbe(true);
    Check(capturedLog.empty() && reads==before,"end of capture disables both SDK reads and output");
    std::printf("PASS: %d executed native movement observer adapter checks.\n",checks);
}
