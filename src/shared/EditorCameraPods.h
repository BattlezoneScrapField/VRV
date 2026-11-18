#pragma once
#include <set>
#include <string>
#include <cctype>
namespace vrv { namespace editorpods {
inline std::string Alias(char race){return std::string(1,race)+"vrv_cam_pod";}
inline bool IsAlias(const char* raw){
    if(!raw)return false;std::string name;
    for(size_t i=0;i<64 && raw[i] && raw[i]!='.' && raw[i]!=':';++i)name+=static_cast<char>(std::tolower(static_cast<unsigned char>(raw[i])));
    return name==Alias('i') || name==Alias('f') || name==Alias('e');
}
// Defer until native construction has installed its AI process. Never touch
// a human who already entered, a reused handle, or a normal spectator pod.
class Pending {
    std::set<int> handles_;
public:
    void Add(int h){if(h && handles_.size()<128)handles_.insert(h);}
    void Clear(){handles_.clear();}
    template<class Valid,class Player,class Piloted,class Empty> void Step(Valid valid,Player player,Piloted piloted,Empty empty){
        const auto handles=std::move(handles_);handles_.clear();
        for(int h:handles)if(valid(h) && !player(h) && piloted(h))empty(h);
    }
};
} }
