#pragma once
#include <algorithm>
#include <limits>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace armoryscouts {
constexpr int kSeconds=300,kCap=5;
constexpr float kRange=80;
// public185 takes a craft's race from the first byte of its own CFG. The
// inherited Scout ODF does not correct a race-neutral alias name.
inline std::string Alias(char race){return std::string(1,race)+"vrv_armory_"+race;}
inline bool IsStock(const char* config){
    if(!config)return false;
    const char* name=config;
    if(config[0]>='a' && config[0]<='z' && !std::strncmp(config+1,"vrv_armory_",11))name=config+1;
    return !std::strncmp(name,"vrv_armory_",11) && name[11]>='a' && name[11]<='z' && !name[12] &&
        (name==config || config[0]==name[11]);
}
struct Site {int handle=0,team=0;float x=0,y=0,z=0;};
struct Timer {int handle=0,team=0,next=0;};
struct State {
    std::vector<Timer> timers;
    template<class Stock,class Spawn> void Step(int now,int tps,std::vector<Site> sites,Stock stock,Spawn spawn,int seconds=kSeconds,int cap=kCap) {
        if(now<0 || tps<=0 || tps>1000 || seconds<=0 || seconds>3600 || cap<=0)return;
        std::sort(sites.begin(),sites.end(),[](const Site& a,const Site& b){
            if(a.x!=b.x)return a.x<b.x;if(a.z!=b.z)return a.z<b.z;if(a.y!=b.y)return a.y<b.y;if(a.team!=b.team)return a.team<b.team;
            const unsigned sa=static_cast<unsigned>(a.handle)&0xfffffu,sb=static_cast<unsigned>(b.handle)&0xfffffu;
            return sa!=sb?sa<sb:a.handle<b.handle;
        });
        timers.erase(std::remove_if(timers.begin(),timers.end(),[&](const Timer& t){
            return std::none_of(sites.begin(),sites.end(),[&](const Site& s){return s.handle==t.handle;});
        }),timers.end());
        const int next=static_cast<int>((std::min)(static_cast<long long>(now)+seconds*tps,static_cast<long long>((std::numeric_limits<int>::max)())));
        for(const auto& site:sites) {
            auto at=std::find_if(timers.begin(),timers.end(),[&](const Timer& t){return t.handle==site.handle;});
            if(at==timers.end()){
                if(timers.size()<4096){timers.push_back({site.handle,site.team,next});if(stock(site)<cap)spawn(site);}
                continue;
            }
            // Capture transfers the clock, rather than awarding another build
            // bonus to every new owner. A saved clock also skips the bonus.
            if(at->team!=site.team){at->team=site.team;at->next=next;continue;}
            if(now<at->next)continue;
            at->next=next;
            if(stock(site)<cap)spawn(site);
        }
    }
    template<class Transfer> bool TransferState(bool loading,Transfer transfer) {
        int count=static_cast<int>(timers.size());
        if(!transfer(&count,1) || count<0 || count>4096)return false;
        if(loading)timers.resize(count);
        for(auto& timer:timers) {
            int data[3]={timer.handle,timer.team,timer.next};
            if(!transfer(data,3) || !data[0] || data[1]<=0 || data[1]>=16 || data[2]<0)return false;
            if(loading)timer={data[0],data[1],data[2]};
        }
        return true;
    }
    template<class Convert> void ConvertHandles(Convert convert){for(auto& timer:timers)timer.handle=convert(timer.handle);}
};
} }
