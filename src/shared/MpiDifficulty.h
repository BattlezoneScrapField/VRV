#pragma once
namespace vrv { namespace difficulty {
enum Level { Easy, Medium, Hard };
inline int Normalize(int value) {return value>=Easy && value<=Hard ? value : Easy;}
// Public185 GameObject damage policy, independently transcribed as a rule:
// the player's own fire is special; other friendly AI fire is unmodified.
// IncomingEnemy means a hostile shooter damaging that player's friendly side.
inline float Multiplier(int level,bool playerShot,bool hostileVictim,bool incomingEnemy) {
    if(playerShot) {
        if(level==Easy) return hostileVictim ? 2.5f : 0.5f;
        if(level==Hard && hostileVictim) return 0.75f;
    } else if(level==Easy && incomingEnemy) return 0.5f;
    return 1.0f;
}
template<class PlayerShip,class Player,class Relation>
inline float Apply(int level,int victim,int shooter,float damage,PlayerShip playerShip,Player player,Relation relation) {
    level=Normalize(level);
    const bool playerShot=shooter!=0 && player(shooter);
    bool hostileVictim=false,incomingEnemy=false;
    if(playerShot) hostileVictim=victim!=0 && relation(victim,shooter)==3;
    else if(shooter && victim && level==Easy) {
        for(int team=1;team<16 && !incomingEnemy;++team) {
            const int human=playerShip(team);
            incomingEnemy=human!=0 && relation(shooter,human)==3 && relation(victim,human)!=3;
        }
    }
    return damage*Multiplier(level,playerShot,hostileVictim,incomingEnemy);
}
}}
