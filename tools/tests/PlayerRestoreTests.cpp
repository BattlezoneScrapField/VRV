#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>
#define private public
#include "PlayerRestore.h"
#undef private

struct Ship {
    bool alive=true,player=false;
    int team=1,score=0,kills=0,deaths=0,mask=0;
    long hull=100,ammo=100;
    float local[5]={};
    std::string name="CAPTAIN",pilot,weapons[5];
};
static Ship ships[4];
static bool allowBuild,odfExists;
static int buildCalls,userCalls,removed,checks;
static Matrix builtWhere;
static bool DoesODFExist(const char* name) {return odfExists&&std::strcmp(name,"tank")==0;}
static bool IsAround(Handle h) {return h>0&&h<4&&ships[h].alive;}
static bool IsPlayer(Handle h) {return ships[h].player;}
static int GetTeamNum(Handle h) {return ships[h].team;}
static const char* GetPlayerName(Handle h) {return ships[h].name.c_str();}
static Handle BuildObject(const char*,int team,const Matrix& where) {
    ++buildCalls;if(!allowBuild) return 0;
    ships[3]=Ship();ships[3].team=team;builtWhere=where;return 3;
}
static long GetMaxHealth(Handle) {return 100;}
static long GetMaxAmmo(Handle) {return 100;}
static void SetCurHealth(Handle h,long value) {ships[h].hull=value;}
static void SetCurAmmo(Handle h,long value) {ships[h].ammo=value;}
static void SetPilotClass(Handle h,const char* value) {ships[h].pilot=value;}
static void GiveWeapon(Handle h,int slot,const char* value) {ships[h].weapons[slot]=value;}
static void SetWeaponMask(Handle h,int value) {ships[h].mask=value;}
static void SetCurLocalAmmo(Handle h,float value,int slot) {ships[h].local[slot]=value;}
static void SetAsUser(Handle h,int team) {++userCalls;ships[h].player=true;ships[h].team=team;}
static void RemoveObject(Handle h) {++removed;ships[h].alive=false;}
static void SetScore(Handle h,int value) {ships[h].score=value;}
static void SetKills(Handle h,int value) {ships[h].kills=value;}
static void SetDeaths(Handle h,int value) {ships[h].deaths=value;}
static void VrvLog(const char*,...) {}
PlayerRestore::PlayerRestore() {std::memset(this,0,sizeof(*this));m_Mode=MODE_BY_SLOT;}
#include "player_restore_impl.inc"
static void Check(bool pass,const char* what) {++checks;if(!pass) {std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
static void Prepare(PlayerRestore& restore,int team=1) {
    restore=PlayerRestore();for(auto& ship:ships) ship=Ship();
    ships[2].player=true;allowBuild=false;odfExists=true;buildCalls=userCalls=removed=0;
    const int slot=restore.Index(team,PlayerRestore::SAVED);
    restore.m_Valid[slot]=1;
    strcpy_s(restore.Text(restore.m_ODF[slot]),32,"tank");
    strcpy_s(restore.Text(restore.m_Name[slot]),32,"Captain");
    strcpy_s(restore.Text(restore.m_Pilot[slot]),32,"pilot");
    strcpy_s(restore.Text(restore.m_Weapon[slot][0]),32,"gun");
    restore.m_Matrix[slot][12]=123;restore.m_Matrix[slot][14]=456;
    restore.m_Health[slot]=.75f;restore.m_Ammo[slot]=.4f;restore.m_WeaponMask[slot]=3;
    restore.m_Score[slot]=90;restore.m_Kills[slot]=8;restore.m_Deaths[slot]=2;restore.m_Invulnerable[slot]=17;
    for(int w=0;w<5;++w) restore.m_LocalAmmo[slot][w]=static_cast<float>(w+3);
}
int main() {
    PlayerRestore restore;Prepare(restore);const int saved=restore.Index(1,PlayerRestore::SAVED);int invulnerable=99;
    Check(restore.Restore(1,2,invulnerable)==0,"a failed engine spawn returns no restored ship");
    Check(restore.m_Valid[saved]==1,"failed rejoin spawning retains the saved player record for retry");
    Check(userCalls==0&&removed==0&&ships[2].alive&&invulnerable==0,"failed restoration leaves the joining craft and user binding intact");
    allowBuild=true;const Handle restored=restore.Restore(1,2,invulnerable);
    Check(restored==3&&buildCalls==2&&!restore.m_Valid[saved],"retry restores the retained record and consumes it only after success");
    Check(userCalls==1&&removed==1&&!ships[2].alive&&ships[3].player&&invulnerable==17,"successful restore transfers user and invulnerability exactly once");
    Check(ships[3].hull==75&&ships[3].ammo==40&&ships[3].score==90&&ships[3].kills==8&&ships[3].deaths==2,"retry retains hull, ammo and player statistics");
    Check(ships[3].pilot=="pilot"&&ships[3].weapons[0]=="gun"&&ships[3].mask==3&&ships[3].local[4]==7,"retry retains pilot, weapons, mask and local ammunition");
    Check(builtWhere.values[12]==123&&builtWhere.values[14]==456,"retry retains saved spatial placement");
    Check(restore.Restore(1,2,invulnerable)==0&&buildCalls==2,"a successfully consumed record cannot duplicate a ship");
    Prepare(restore);odfExists=false;
    Check(restore.Restore(1,2,invulnerable)==0&&restore.m_Valid[saved]&&buildCalls==0,"missing ODF preserves the record without spawning");
    for(bool occupied:{false,true}) {
        Prepare(restore);restore.m_Ship[saved]=1;ships[1].team=occupied?1:2;ships[1].player=occupied;
        Check(restore.Restore(1,2,invulnerable)==0&&restore.m_Valid[saved]&&ships[1].alive&&removed==0,"foreign or player-occupied old craft is never stolen and failed replacement retains the record");
    }
    Prepare(restore);restore.m_Ship[saved]=1;
    Check(restore.Restore(1,2,invulnerable)==1&&buildCalls==0&&userCalls==1&&!restore.m_Valid[saved],"eligible surviving old craft is reused and consumes its record once");
    Prepare(restore,3);restore.m_Mode=PlayerRestore::MODE_BY_NAME;const int named=restore.Index(3,PlayerRestore::SAVED);
    Check(restore.Restore(1,2,invulnerable)==0&&restore.m_Valid[named],"by-name restore across a team change also preserves a failed spawn");
    allowBuild=true;
    Check(restore.Restore(1,2,invulnerable)==3&&!restore.m_Valid[named]&&ships[3].team==1,"case-insensitive by-name retry restores on the joining team");
    std::printf("PASS: %d player rejoin restoration checks.\n",checks);
}
