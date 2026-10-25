#ifndef VRV_NATIVE_JET_H
#define VRV_NATIVE_JET_H
#include "JetBoost.h"
#include <cmath>
#include <string>

namespace vrv { namespace jet {
constexpr const char* Weapon="vrv_nativejet";
// An empty weapon record is not proof that its model has a hardpoint.
// Forced GiveWeapon dereferences that hardpoint without checking for null:
// the engine attaches a weapon record to the model node named by the craft
// ODF's weaponHard%d, and a slot without that key calls it with a null node
// (RVA2e269c reads [ecx+0xf4] with ecx==0). Only a declared hardpoint is safe.
enum Slot { Empty,Normal,Special,Own,Unavailable };
struct Plan { int slot; bool install,hasSpecial; };
// node[i] is true when the craft ODF declares a usable weaponHard(i+1).
// The highest declared slot is preferred: stock craft declare their Special
// node last, and the prototype the owner judged smooth used exactly that one.
inline Plan Choose(const Slot (&slots)[5],const bool (&node)[5])
{
    int own=-1,empty=-1;
    bool blocked=false;
    for(int i=0;i<5;++i) {
        if(slots[i]==Own) own=i;
        else if(slots[i]==Special) blocked=true;
        else if(slots[i]==Empty && node[i]) empty=i;
    }
    return {own>=0?own:empty,own<0 && empty>=0,blocked};
}
// Native BindDiscrete tokens, independent of the Windows display language.
inline std::string KeyToken(int key)
{
    if(key==0) return "";
    if((key>='A' && key<='Z') || (key>='0' && key<='9')) return std::string(1,static_cast<char>(key));
    if(key>=0x70 && key<=0x87) return "F"+std::to_string(key-0x6f);
    const struct {int code;const char* token;} keys[]={
        {2,"Mouse2"},{4,"Mouse3"},{5,"Mouse4"},{6,"Mouse5"},{8,"Backspace"},{9,"Tab"},{13,"Enter"},
        {16,"LeftShift"},{17,"LeftCtrl"},{18,"LeftAlt"},{19,"Pause"},{20,"CapsLock"},{32,"Space"},
        {33,"PageUp"},{34,"PageDown"},{35,"End"},{36,"Home"},{37,"Left"},{38,"Up"},{39,"Right"},{40,"Down"},
        {45,"Insert"},{46,"Delete"},{0xba,"Semicolon"},{0xbb,"Equals"},{0xbc,"Comma"},{0xbd,"Minus"},
        {0xbe,"Period"},{0xbf,"Slash"},{0xc0,"Grave"},{0xdb,"LeftBracket"},{0xdc,"Backslash"},
        {0xdd,"RightBracket"},{0xde,"Apostrophe"}};
    for(const auto& item:keys) if(key==item.code) return item.token;
    return "";
}
inline std::string BindingText(int first,int second)
{
    std::string text;
    for(const int key:{first,second}) {
        const auto token=KeyToken(key);
        if(!token.empty()) text+="BindDiscrete(\"jump\",\""+token+"\");\r\n";
    }
    return text;
}
// Presentation mirror only. Native weapon fuel/burn is saved and predicted
// by the engine; these historical JetBoost fields never drive MPI thrust.
inline void Monitor(JetBoost::State& state,float fuel,int tps,bool burning=false)
{
    if(tps<=0) tps=10;
    if(!std::isfinite(fuel) || fuel<0) fuel=0;
    if(fuel>1) fuel=1;
    const bool wasBurning=state.burnLeft>0;
    const int total=state.coolTotal;
    JetBoost::Reset(state);
    state.burnLeft=burning?1:0;
    // Fuel refills over burn+cooldown: the ODF's 1/10.6 per second.
    state.coolLeft=static_cast<int>(std::ceil((1.0f-fuel)*10.6f*tps));
    if(state.coolLeft>JetBoost::Turns(100,tps)) state.coolLeft=JetBoost::Turns(100,tps);
    state.coolTotal=(burning || wasBurning || total<=0)?state.coolLeft:total;
    state.armed=state.coolLeft==0;
}
} }
#endif
