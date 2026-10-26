#include <vector>
#include <string>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
static bool network=true,host;
static int enabled=0,world=0;
static std::vector<std::string> records;
static int IFace_GetInteger(const char*) { return enabled; }
static bool IsNetworkOn() { return network; }
static long GetLockstepTurn() { return 120; }
static int GetCurWorld() { return world; }
static int GetLocalPlayerTeamNumber() { return 2; }
static bool ImServer() { return host; }
static unsigned long CalcCRC(const char*) { return 0x12345678; }
void VrvLog(const char *format,...) {
    char text[512]; va_list args; va_start(args,format); vsnprintf(text,sizeof(text),format,args); va_end(args); records.push_back(text);
}
#include "MpiProbe.h"
static int checks;
static void Check(bool value,const char *why) { ++checks; if(!value) { fprintf(stderr,"FAIL: %s\n",why); exit(1); } }
int main() {
    MpiProbe probe;
    Check(!probe.Observe(1,100,"!VRV-PROBE/1:1") && records.empty(),"probe is disabled by default");
    enabled=1; network=false;
    Check(!probe.Observe(1,100,"!VRV-PROBE/1:1") && records.empty(),"offline games are untouched");
    network=true;
    for(const char *text : { (const char*)nullptr,"normal chat","!VRV-PROBE/2:1","!VRV-PROBE/2:-1:2","!VRV-PROBE/2:2147483648:2","!VRV-PROBE/1:","!VRV-PROBE/1:0", "!VRV-PROBE/1:-1","!VRV-PROBE/1:2147483648","!VRV-PROBE/1:9999999999999999999999","!VRV-PROBE/1:1\nforged" })
        Check(!probe.Observe(1,100,text) && records.empty(),"foreign, malformed and oversized messages produce no record");
    Check(!probe.Observe(0,100,"!VRV-PROBE/1:1") && !probe.Observe(16,100,"!VRV-PROBE/1:1"),"invalid sender team is rejected");
    Check(probe.Observe(1,100,"!VRV-PROBE/1:1"),"explicit probe message is observed");
    Check(records.back().find("sender=1 sent=100 receive=120 world=0 local=2 host=0 seq=1")!=std::string::npos,"record distinguishes sender timestamp, receive turn, world and local role");
    world=2; host=true;
    Check(probe.Observe(1,100,"!VRV-PROBE/1:1") && records.back().find("world=2 local=2 host=1")!=std::string::npos,"duplicate arrivals and visual worlds remain visible as evidence");
    for(int i=2;i<512;++i) Check(probe.Observe(1,100,"!VRV-PROBE/1:2"),"each event within the bounded observation limit is recorded");
    Check(records.size()==512 && !probe.Observe(1,100,"!VRV-PROBE/1:3"),"per-mission observation cap bounds local logging");
    MpiProbe next;
    Check(next.Observe(1,100,"!VRV-PROBE/1:2147483647"),"new mission observer has an independent budget and handles maximum sequence");
    Check(next.Observe(1,-1,"!VRV-PROBE/2:99:7") && records.back().find("sent=99 receive=120")!=std::string::npos,"public185 envelope carries the real remote send turn");
    Check(!next.Observe(1,100,"!VRV-PROBE/2:99:7"),"conflicting native and encoded timestamps are rejected");
    printf("PASS: %d executed MPI observer checks.\n",checks);
}
