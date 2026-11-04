#pragma once
#include <cstring>
#include <initializer_list>

namespace vrv { namespace combat {
enum SourceKind { DirectSource, MineSource, BomberSource, TowerSource };
inline SourceKind SourceOf(const char* cls) {
    if(!cls)return DirectSource;
    if(!std::strcmp(cls,"CLASS_BOMBER"))return BomberSource;
    if(!std::strcmp(cls,"CLASS_TURRET"))return TowerSource;
    for(const char* mine:{"CLASS_MINE","CLASS_MINE_PROXIMITY","CLASS_MINE_TRIP","CLASS_MINE_MAGNET","CLASS_MINE_WEAPON","CLASS_FLAREMINE","CLASS_SEEKER"})
        if(!std::strcmp(cls,mine))return MineSource;
    return DirectSource;
}
// Only an explicit native owner connects a mine to a human. Bomber/tower
// credit follows the human commanding that team; ordinary AI stays separate.
template<class Owner,class Team,class Player,class Human>
int CreditHandle(int source,SourceKind kind,Owner owner,Team team,Player player,Human human) {
    if(!source||kind==DirectSource||human(source))return 0;
    int seen[8]={},count=0,current=source;
    while(current&&count<8){
        for(int i=0;i<count;++i)if(seen[i]==current)return 0;
        seen[count++]=current;
        const int next=owner(current);if(!next)break;
        if(team(next)!=team(source))return 0;
        if(human(next))return next;
        current=next;
    }
    if(kind==MineSource)return 0;
    const int t=team(source);if(t<1||t>=16)return 0;
    const int h=player(t);return h&&human(h)&&team(h)==t?h:0;
}
// These are native object-to-dispenser relationships, not name heuristics.
// Metadata and art are still read from the active weapon ODF and sprite table.
inline const char* MineWeapon(const char* odf) {
    struct Pair {const char*object,*weapon;};
    static const Pair known[]={{"proxmine","gproxmin"},{"mitsmin1","gmitsmin"},{"mitsmin2","gmitsmin"},
        {"boltmine","gboltmin"},{"flaremine","gflare"},{"flaremine_s","gflare_s"},{"seeker_fd","gseeker"},{"seeker_f","gseeker"}};
    for(const auto&p:known)if(odf&&!std::strcmp(odf,p.object))return p.weapon;
    return "";
}
} }
