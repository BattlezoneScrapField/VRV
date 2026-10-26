#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "EngineGroupCapacity.h"

static int checks = 0;
static void Check(bool pass, const char* message) {
    ++checks;
    if(!pass) { std::fprintf(stderr,"FAIL: %s\n",message); std::exit(1); }
}

int main() {
    int active[MAX_TEAMS*10] = {}, pending[MAX_TEAMS*10] = {};
    bool compatible[10]={};for(int g=1;g<=9;++g) compatible[g]=true;
    for(int g = 1; g <= 5; ++g) active[10+g] = 1;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==1,
          "five used teamplay slots build into the first group with room");
    Check(vrv::groups::ChooseHumanGroup(5,1,true,true,10,active,pending,compatible)==5,
          "a native same-type group retains priority over earlier unrelated vacancies");
    pending[11] = 9;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==2,
          "a reserved tenth seat makes the next group receive the build");
    for(int g = 2; g <= 5; ++g) active[10+g] = 10;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==-1,
          "ten occupied seats in every visible group still refuse construction");
    Check(vrv::groups::ChooseHumanGroup(0,1,true,true,10,active,pending,compatible)==-1,
          "a newly empty base group cannot receive an eleventh squad unit");
    active[15] = 0;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==-1,
          "an empty group leaves native allocation authoritative");
    active[15] = 1; pending[11] = 0;
    Check(vrv::groups::ChooseHumanGroup(-1,1,false,true,10,active,pending,compatible)==-1,
          "computer teams retain native group allocation");
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,5,active,pending,compatible)==-1,
          "an incompatible native group range fails closed");
    for(int g = 1; g <= 9; ++g) { active[10+g] = 10; pending[10+g] = 0; }
    active[17] = 3;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,false,10,active,pending,compatible)==7,
          "FFA can fill its seventh visible squad without teammate slots");
    for(int g=1;g<=9;++g) {active[10+g]=1;pending[10+g]=0;compatible[g]=g==2;}
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==2,
          "native overflow skips an earlier group from the other category");
    Check(vrv::groups::ChooseHumanGroup(1,1,true,true,10,active,pending,compatible)==2,
          "an incompatible native result cannot introduce a mixed squad");
    pending[12]=9;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==1,
          "a full compatible squad falls back to a mixed visible squad");
    for(int g=1;g<=5;++g) {active[10+g]=10;pending[10+g]=0;}
    active[15]=9;pending[16]=0;active[16]=0;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==5,
          "a turret can use the last seat of another category without using teammate slots");
    pending[15]=1;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==-1,
          "full visible squads never spill into empty teammate slots");
    pending[15]=0;active[15]=8;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==5,
          "the first pending build can reserve a mixed squad seat");
    ++pending[15];
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==5,
          "the second producer can reserve the final mixed squad seat");
    ++pending[15];
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending,compatible)==-1,
          "both producers count pending reservations before admitting another build");
    for(int g=1;g<=5;++g) {active[10+g]=10;pending[10+g]=0;}
    active[13]=9;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending)==3,
          "Bomber can use any visible free seat when all groups are occupied");
    pending[13]=1;
    Check(vrv::groups::ChooseHumanGroup(-1,1,true,true,10,active,pending)==-1,
          "Bomber cannot use a seat reserved by another pending build");
    for(unsigned long id:{0x53434156UL,0x53435648UL,0x53455256UL,0x53525648UL,0x54554700UL})
        Check(vrv::groups::NativeClassCategory(id)==1,"native support class ids match the decoded engine contract");
    for(unsigned long id:{0x41504300UL,0x4152544cUL,0x41534c54UL,0x484f5652UL,0x4d525048UL,0x54544e4bUL,0x57494e47UL})
        Check(vrv::groups::NativeClassCategory(id)==2,"native combat class ids match the decoded engine contract");
    Check(vrv::groups::NativeClassCategory(0x424d4200)==0&&vrv::groups::NativeClassCategory(0x434e5354)==0&&vrv::groups::NativeClassCategory(0)==0,
          "Bomber, construction and unknown classes retain native allocation rules");
    std::printf("PASS: %d native group-capacity decisions.\n",checks);
}
