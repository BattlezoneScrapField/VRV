#include "BaseLayout.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
static int checks,failures;
static void Check(bool pass,const char *label) {++checks;if(!pass) {++failures;fprintf(stderr,"FAIL: %s\n",label);} }
int main(int argc,char **argv) {
    using namespace vrv::layout;using namespace vrv::runtime;
    const std::string original="[Start]\nconsClass=\"builder\"\nscrapCount=40\n[Plan1]\nplanType=\"BaseBuildMinimums\"\nplanPriority=150\nbuildType1=\"tower\"\nbuildCount1=3\nbuildType2=\"factory\"\n[Plan2]\nplanType=\"Attacker\"\nattackType1=\"tank\"\n";
    const auto projected=ProjectAip(original,6);const auto ini=ParseIni(projected);const auto sites=Sites(projected,6);
    Check(sites.size()==2,"base plans get one stable site per building type");
    Check(IniValue(ini,"plan1","buildcount1")=="3"&&IniValue(ini,"plan1","planpriority")=="150","native building counts and priorities remain intact");
    Check(IniValue(ini,"start","scrapcount")=="40"&&Unquote(IniValue(ini,"plan2","attacktype1"))=="tank","economy and combat plans remain intact");
    Check(SiteName("tower",6)!=SiteName("tower",7),"multiple CPU teams never share a layout path");
    Check(SiteName("TOWER",6)==SiteName("tower",6),"site identity is case independent and reproducible after load");
    const auto explicitPlan=original+"[Plan3]\nplanType=\"BaseBuildMinimums\"\nbuildType1=\"tech\"\nbuildLoc1=\"map_chokepoint\"\n";
    Check(Unquote(IniValue(ParseIni(ProjectAip(explicitPlan,6)),"plan3","buildloc1"))=="map_chokepoint","map-author explicit construction anchors are preserved");
    Check(ProjectAip("[Plan1]\nplanType=\"BuildMinimums\"\nbuildType1=\"tank\"\n",6).empty(),"unit-production plans do not receive building overrides");
    Check(ProjectAip("[Plan1]\nplanType=\"BaseBuildLoop\"\nbuildType1=\"tower\"\n",6).empty(),"unsupported loop semantics are preserved instead of rewriting production logic");
    const auto comments=AipData("value=\"literal // ; /* text */\" // comment\n/* [Plan1]\nBuildType1=\"fake\" */\nreal=1; comment\n");
    Check(comments.find("fake")==comments.npos&&comments.find("literal // ; /* text */")!=comments.npos&&comments.find("real=1")!=comments.npos,
        "AIP projection ignores block/line comments while preserving quoted comment characters");
    const auto fallback=Teams("vsr_f6_0.aip");Check(fallback==std::vector<int>({2,3,4,5,6}),"existing team6 fallback has separate projected plans for FFA teams2 through5");
    Check(Teams("vsr_i10_0.aip")==std::vector<int>({10}),"team-specific plan retains its own team");
    Check(AipName(AipName("plan.aip",6),6)=="vrv_base_6_plan.aip","saved projected AIP names are not prefixed twice");
    for(int role=DEFENSE;role<=OTHER;++role) for(int i=0;i<35;++i) {
        const auto p=Candidate(static_cast<Role>(role),2,i);
        Check(role==DEFENSE?p.forward>0:p.forward<=0,"every logical layout candidate stays ahead for guns, behind or on the flanks for core buildings");
        if(role!=DEFENSE && i<28) Check(p.forward<=-60.0f,"core buildings try every spot behind the base before its flanks");
    }
    if(argc>1) {
        std::map<std::string,std::string> originals;
        for(int i=1;i<argc;++i) for(const auto &entry:std::filesystem::recursive_directory_iterator(argv[i])) {
            if(!entry.is_regular_file()||Lower(entry.path().extension().string())!=".aip") continue;
            const auto name=Lower(entry.path().filename().string());if(!SafeName(name,".aip")||originals.count(name)) continue;
            std::ifstream input(entry.path(),std::ios::binary);std::ostringstream text;text<<input.rdbuf();originals.emplace(name,text.str());
        }
        const auto outputs=ProjectAips(originals);size_t bytes=0;for(const auto &file:outputs) bytes+=file.second.size();
        printf("Installed AIP projection: %zu sources, %zu aliases, %zu bytes.\n",originals.size(),outputs.size(),bytes);
        Check(outputs.size()<4096&&bytes<48*1024*1024,"installed layout projection fits the bounded runtime cache alongside AI/UI outputs");
    }
    printf("%s: %d base AIP/layout checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);return failures?1:0;
}
