#include <string>
#include <filesystem>
#include <fstream>
#include <set>
#include <cstdio>
#include <cstdlib>
static std::wstring fixtureOutput;
bool GetOutputPath(size_t& size,wchar_t* text) {size=fixtureOutput.size()+1;if(text) wcscpy_s(text,size,fixtureOutput.c_str());return true;}
#include "logger_impl.inc"
#include "BettyPreferences.h"
#include "LogHistory.h"
static void Check(bool ok,const char* message) {if(!ok) {std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}}
int main(int argc,char** argv) {
    if(argc!=3) return 2;
    fixtureOutput=std::filesystem::path(argv[1]).wstring();const int session=atoi(argv[2]);
    const auto root=vrv::profile::Folder();
    vrv::betty::Preferences defaults;
    for(int ia:{0,1}) for(int mpi:{0,1}) {
        vrv::betty::Preferences choice;choice.ia=ia;choice.mpi=mpi;
        Check(choice.TriggersEnabled(false)==(ia==1),"IA Off suppresses Betty triggers and On enables them");
        Check(choice.TriggersEnabled(true)==(mpi==1),"MPI Off suppresses Betty radio independently of the IA setting");
    }
    vrv::betty::Preferences loaded;
    if(session!=12) {
        if(session==0) {
            Check(!defaults.Load(root)&&defaults.ia==0&&defaults.mpi==0,"both Betty modes default Off without a profile");
            defaults.ia=1;Check(defaults.Store(root),"store local presentation preferences");
        }
        Check(loaded.Load(root)&&loaded.ia==1&&loaded.mpi==0,"IA Betty choice persists independently of MPI");
    }
    VrvLog("session %d first",session);VrvLog("session %d second",session);
    if(session==11) {
        loaded.ia=0;loaded.mpi=1;Check(loaded.Store(root),"MPI preference can be changed independently");
        vrv::betty::Preferences mpi;Check(mpi.Load(root)&&mpi.ia==0&&mpi.mpi==1,"MPI Betty choice persists without enabling IA");
        std::set<int> sessions;int logs=0;
        for(const auto& file:std::filesystem::directory_iterator(root)) {
            const auto name=file.path().filename().wstring();
            if(name!=L"VRV.log"&&!vrv::logging::ArchiveName(name)) continue;
            ++logs;std::ifstream in(file.path());std::string first,second;std::getline(in,first);std::getline(in,second);
            int n=-1;Check(sscanf_s(first.c_str(),"session %d first",&n)==1,"archive retains complete first line");
            Check(second=="session "+std::to_string(n)+" second","append keeps both lines in the same session");sessions.insert(n);
        }
        Check(logs==10&&sessions.size()==10&&*sessions.begin()==2&&*sessions.rbegin()==11,"exactly the latest ten complete logs survive twelve launches");
        Check(std::filesystem::exists(std::filesystem::path(root)/L"VRV-not-our-archive.log"),"unrelated log files are never pruned");
    }
    if(session==12) {
        // SRC-842: a verbose session must not leave a ten-megabyte log. Past
        // four megabytes the writer archives the file and starts a new one.
        const std::string filler(4096,'x');
        VrvLog("big %d first %s",session,filler.c_str());
        for(int i=0;i<1500;++i) VrvLog("big %d line %d %s",session,i,filler.c_str());
        VrvLog("big %d last",session);
        const auto current=std::filesystem::path(root)/L"VRV.log";
        Check(std::filesystem::exists(current),"the rolled log file still exists");
        const auto size=std::filesystem::file_size(current);
        Check(size<(5ull<<20),"a verbose session keeps VRV.log under five megabytes");
        bool banner=false;
        for(const auto& file:std::filesystem::directory_iterator(root)) {
            const auto name=file.path().filename().wstring();
            if(!vrv::logging::ArchiveName(name)) continue;
            std::ifstream in(file.path());std::string line;
            while(std::getline(in,line)) if(line.rfind("big 12 first",0)==0) banner=true;
        }
        Check(banner,"the content before the rollover is archived, not lost");
    }
    std::printf("PASS: local presentation settings and log session %d.\n",session);
    return 0;
}
