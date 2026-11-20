// Compile the real mission class declarations and serialization methods
// against a byte-buffer SDK shim. Engine movement/audio are outside this test.
#include <vector>
#include <map>
#include <set>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"

static std::vector<unsigned char> bytes;
static size_t cursor;
static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}
bool Read(void *Data, int Size)
{
	if((Size < 0) || (cursor + Size > bytes.size())) return false;
	if(Size) memcpy(Data, &bytes[cursor], Size);
	cursor += Size;
	return true;
}
bool Write(const void *Data, int Size)
{
	if(Size < 0) return false;
	const unsigned char *begin = (const unsigned char *)Data;
	bytes.insert(bytes.end(), begin, begin + Size);
	return true;
}
void ConvertHandles(Handle *Data, int Count)
{
	for(int i = 0; i < Count; ++i) if(Data[i]) Data[i] += 100000;
}

// Fixture construction creates empty records; the test explicitly seeds
// every job it checks. These constructors do not run the engine's setup.
HealAll::HealAll() { memset(this, 0, sizeof(*this)); }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); }
UnitOrders::~UnitOrders() {}
// Engine object pointers are outside this typed serialization/handle fixture.
void UnitOrders::UpdateNativeJetSave(int) {}
void UnitOrders::RestoreNativeJets() {}
int GetCurWorld() { return 0; }
namespace vrv { namespace satrts {
static SelectionController s_stubGroups;
SelectionController &Groups() { return s_stubGroups; }
} }
namespace vrv { namespace doublestats {
// The stat multipliers travel the tail as percentages (DoubleStats.h).
inline int s_stubHp = 100;
inline int s_stubAmmo = 100;
inline bool s_notePostLoadCalled = false;
inline int HpPercent() { return s_stubHp; }
inline int AmmoPercent() { return s_stubAmmo; }
inline void NotePostLoad(int hp, int ammo) {
	s_stubHp = hp;
	s_stubAmmo = ammo;
	s_notePostLoadCalled = true;
}
}}

// Globals used only by the legacy DEF1 branch of PostLoadTail.
struct SavedTurret { Handle h; int job; Handle pool; int slot; float x, z; };
static SavedTurret s_LoadedTurrets[96];
static int s_NumLoadedTurrets;
static int s_ThreatReach[1]; // Loader only clears this derived cache.
static std::map<std::string, float> s_WeaponReach;
static std::map<std::string, float> s_FormationRadii;
static std::map<std::string, float> s_CollisionRadii;
#include "mpi_state_impl.inc"

int main()
{
	UnitOrders source, joined;
	source.m_LastTPS = 15;
	source.m_TurretSecureShare = 60;
	source.m_NumNewUnits = 2;
	source.m_NewUnit[0] = 11;
	source.m_NewUnitTurn[0] = 307;
	source.m_NewUnitCmd[0] = 3;
	source.m_FighterPrevWho[0] = 12;
	source.m_HuntRepairSpot[0] = 13;
	source.m_RescueUnit[1] = 14;
	source.m_RescueUnit[2] = 15;
	source.m_RescueWindowUntil[1] = 400;
	source.m_RescueWindowUntil[2] = 500;
	source.m_FighterTarget[0] = 16;
	source.m_FighterGotoWho[0] = 17;
	source.m_HuntFlankUntil[0] = 600;
	source.m_FighterBreakTurn[0] = 300;
	Check(source.TransferRuntime(false), "order runtime saves");
	const std::vector<unsigned char> orderBytes = bytes;
	cursor = 0;
	Check(joined.TransferRuntime(true), "order runtime loads");
	Check(cursor == bytes.size(), "order reader consumes exactly its block");
	Check(joined.m_NewUnitTurn[0] == 307 && joined.m_NewUnitCmd[0] == 3, "pending rollout is retained");
	Check(joined.m_RescueUnit[1] == 14 && joined.m_RescueUnit[2] == 15, "players retain separate rescuers");
	Check(joined.m_RescueWindowUntil[1] == 400 && joined.m_RescueWindowUntil[2] == 500, "pickup windows survive join");
	bytes.clear();
	Check(joined.TransferRuntime(false), "joined order runtime resaves");
	Check(bytes == orderBytes, "order runtime round trip is byte-identical");
	joined.m_TailLoaded = true;
	joined.m_BaseNav[1] = 18; joined.m_BaseNav[2] = 19;
	Check(joined.PostLoadTail(false), "joined order handles convert");
	Check(joined.m_BaseNav[1] == 100018 && joined.m_BaseNav[2] == 100019,
		"base navigation handles for both human teams remap after a join");
	Check(joined.m_NewUnit[0] == 100011 && joined.m_FighterPrevWho[0] == 100012, "rollout and previous-order handles remap");
	Check(joined.m_HuntRepairSpot[0] == 100013 && joined.m_FighterTarget[0] == 100016, "repair and combat handles remap");
	Check(joined.m_RescueUnit[1] == 100014 && joined.m_RescueUnit[2] == 100015 &&
		joined.m_FighterGotoWho[0] == 100017, "both players and the nav target remap");
	{
		UnitOrders jetOut, jetIn;
		jetOut.m_JetShip[1] = 201; jetOut.m_JetCraft[1] = -2;
		jetOut.m_Jets[1].burnTotal = 600000; jetOut.m_Jets[1].burnLeft = 450000; jetOut.m_Jets[1].burnUsed = 150000;
		jetOut.m_Jets[1].coolTotal = 2500000; jetOut.m_Jets[1].coolLeft = 2500000; jetOut.m_Jets[1].armed = false;
		jetOut.m_JetShip[2] = 202; jetOut.m_JetCraft[2] = -1;
		jetOut.m_Jets[2].burnTotal = 12; jetOut.m_Jets[2].burnLeft = 9; jetOut.m_Jets[2].burnUsed = 3;
		jetOut.m_Jets[2].coolTotal = 50; jetOut.m_Jets[2].coolLeft = 50; jetOut.m_Jets[2].armed = true;
		bytes.clear();
		Check(jetOut.TransferJets(false, 7), "native microsecond and legacy turn Jet records save");
		const std::vector<unsigned char> jetBytes = bytes;
		cursor = 0;
		Check(jetIn.TransferJets(true, 7) && cursor == bytes.size(), "native microsecond and legacy turn Jet records load");
		Check(jetIn.m_JetCraft[1] == -3 && jetIn.m_Jets[1].burnLeft == 450000 && jetIn.m_Jets[1].coolTotal == 2500000,
			"slot-free native microsecond Jet state survives join/save transfer");
		Check(jetIn.m_JetCraft[2] == -1 && jetIn.m_Jets[2].burnLeft == 9 && jetIn.m_Jets[2].coolTotal == 50,
			"legacy turn-unit Jet state remains distinct on load");
		bytes.clear();
		Check(jetIn.TransferJets(false, 7) && bytes == jetBytes, "Jet state round trip is byte-identical");
	}

	{
		vrv::doublestats::s_stubHp = 130;
		vrv::doublestats::s_stubAmmo = 200;
		vrv::doublestats::s_notePostLoadCalled = false;
		UnitOrders doubleOut, doubleIn;
		bytes.clear();
		Check(doubleOut.TransferDoubleStats(false), "DoubleStats order tail saves");
		cursor = 0;
		Check(doubleIn.TransferDoubleStats(true) && cursor == bytes.size(), "DoubleStats order tail loads");
		Check(doubleIn.m_HpPercent == 130 && doubleIn.m_AmmoPercent == 200, "DoubleStats percentages survive save/load");
		vrv::doublestats::s_stubHp = 100;
		vrv::doublestats::s_stubAmmo = 100;
		doubleIn.m_TailLoaded = true;
		Check(doubleIn.PostLoadTail(false), "DoubleStats post-load tail runs");
		Check(vrv::doublestats::s_notePostLoadCalled && vrv::doublestats::s_stubHp == 130 && vrv::doublestats::s_stubAmmo == 200,
			"DoubleStats NotePostLoad receives the restored percentages");
	}

	{
		// A loaded save builds its pods afresh and the session clears the
		// process registry (AnnouncerHost); this block is what puts each
		// craft's own charges back (T-914, SRC-796).
		using namespace vrv::pocket;
		Reset();
		Of(21).charges = 1;
		Of(21).cooldown = 12.5;
		Of(22).charges = 2;
		Of(22).cooldown = 0.0;
		Charges()[0].charges = kMAX_CHARGES; // not a craft: never written
		bytes.clear();
		Check(source.TransferPocket(false), "pocket service charges save");
		Check(bytes.size() == sizeof(int) + 2 * 3 * sizeof(int), "one record per craft's charges, no zero handle");
		const std::vector<unsigned char> pocketBytes = bytes;
		cursor = 0;
		Check(joined.TransferPocket(true) && cursor == bytes.size(), "pocket service charges load");
		Check(joined.m_PocketTailLoaded && Pending().size() == 2, "a loaded block waits for its handles to convert");
		Of(999).charges = kMAX_CHARGES;
		joined.ConvertPocket();
		Check(Charges().count(999) == 0, "conversion drops the registry the new session built");
		Check(Charges().count(21) == 0 && Charges().count(22) == 0, "no craft answers to its raw saved handle");
		Check(Of(100021).charges == 1 && Of(100021).cooldown > 12.499 && Of(100021).cooldown < 12.501,
			"a craft keeps its charges and cooldown across a load");
		Check(Of(100022).charges == 2 && Of(100022).cooldown == 0.0, "a full pocket stays full and ready");
		Check(!joined.m_PocketTailLoaded, "conversion happens once");
		bytes.clear();
		Check(joined.TransferPocket(false), "a loaded pool saves again");
		int savedHandle = 0;
		memcpy(&savedHandle, &bytes[sizeof(int)], sizeof(savedHandle));
		Check(savedHandle == 100021, "the resave names the converted craft");
		// What a corrupt or out-of-range record cannot do: hand out more
		// charges or a longer cooldown, or name no craft at all.
		bytes.clear();
		int bad = -1;
		Write(&bad, 1);
		cursor = 0;
		Check(!joined.TransferPocket(true), "a negative count refuses");
		bytes.clear();
		bad = vrv::pocket::kMAX_SAVED + 1;
		Write(&bad, 1);
		cursor = 0;
		Check(!joined.TransferPocket(true), "a count past the block refuses");
		bytes.clear();
		bad = 1;
		Write(&bad, 1);
		cursor = 0;
		Check(!joined.TransferPocket(true), "a truncated record refuses");
		const int cases[][3] = {
			{ 0, 1, 0 },       // no handle
			{ 5, 3, 0 },       // more charges than the rules allow
			{ 5, -1, 0 },      // fewer charges than none
			{ 5, 1, -1 },      // a negative cooldown
			{ 5, 1, 3600001 }, // a cooldown past every rule
		};
		for(const auto &record : cases)
		{
			bytes.clear();
			bad = 1;
			Write(&bad, 1);
			for(int value : record)
				Write(&value, 1);
			cursor = 0;
			Check(!joined.TransferPocket(true), "an out-of-range saved charge refuses");
		}
		Reset();
		Of(7).charges = 2;
		source.ConvertPocket();
		Check(Of(7).charges == 2, "conversion without a loaded block leaves the pool alone");
		Of(8).charges = 3;
		Check(!source.TransferPocket(false), "the pool never writes charges the rules forbid");
		Of(8).charges = 0;
		Of(8).cooldown = 3600.001;
		Check(!source.TransferPocket(false), "the pool never writes a cooldown past every rule");
		Of(8).cooldown = -1.0;
		Check(!source.TransferPocket(false), "the pool never writes a negative cooldown");
	}

	UnitDefense defense, resumed;
	defense.m_NumUnits = defense.m_NumTurrets = defense.m_NumFoes = 1;
	defense.m_NumScavEntries = defense.m_NumGuns = defense.m_NumSoft = 1;
	defense.m_NumPods = defense.m_NumScrapZones = defense.m_NumDeposits = defense.m_NumShotPosts = 1;
	defense.m_Unit[0].h = 20;
	defense.m_Unit[0].post = 21;
	defense.m_Unit[0].target = 22;
	defense.m_Unit[0].respondPost = 23;
	defense.m_Unit[0].orderWho = 24;
	defense.m_Unit[0].repairSpot = 25;
	defense.m_Unit[0].job = true;
	defense.m_Unit[0].role = 4; // ROLE_SECURE, distinct from a restarted Defend job.
	defense.m_Unit[0].nextPatrol = 700;
	defense.m_Turret[0].h = 30;
	defense.m_Turret[0].pool = 31;
	defense.m_Turret[0].fight = 32;
	defense.m_Turret[0].job = 4;
	defense.m_Turret[0].slot = 31; // Accepted Secure policy and angle in the existing saved integer.
	defense.m_Foe[0].h = 40;
	defense.m_ScavEntry[0].h = 41;
	defense.m_Gun[0].h = 42;
	defense.m_Soft[0].h = 43;
	defense.m_Pod[0].h = 44;
	defense.m_ScrapZone[0].sample = 45;
	defense.m_Deposit[0] = 46;
	defense.m_ShotPost[0] = 47;
	defense.m_ScanTurn = 300;
	defense.m_NextTick = 310;
	defense.m_NextAssign[1] = 900;
	bytes.clear();
	Check(defense.TransferRuntime(false), "defense runtime saves");
	const std::vector<unsigned char> defenseBytes = bytes;
	cursor = 0;
	Check(resumed.TransferRuntime(true), "defense runtime loads");
	Check(cursor == bytes.size(), "defense reader consumes exactly its block");
	Check(resumed.m_Unit[0].job && resumed.m_Unit[0].role == 4 && resumed.m_Unit[0].nextPatrol == 700,
		"join preserves a secure job instead of restarting Defend");
	Check(resumed.m_ScanTurn == 300 && resumed.m_NextTick == 310 && resumed.m_NextAssign[1] == 900,
		"scan and assignment schedule is retained");
	bytes.clear();
	Check(resumed.TransferRuntime(false), "joined defense runtime resaves");
	Check(bytes == defenseBytes, "defense round trip is byte-identical");
	Check(resumed.PostLoadTail(false), "defense handles convert");
	Check(resumed.m_NumLoadedUnits == 0, "DEF2 never restarts jobs through the legacy loader");
	Check(resumed.m_Unit[0].h == 100020 && resumed.m_Unit[0].repairSpot == 100025 &&
		resumed.m_Unit[0].post == 100021 && resumed.m_Unit[0].target == 100022 &&
		resumed.m_Unit[0].respondPost == 100023 && resumed.m_Unit[0].orderWho == 100024, "all defender handles remap");
	Check(resumed.m_Turret[0].h == 100030 && resumed.m_Turret[0].pool == 100031 &&
		resumed.m_Turret[0].fight == 100032, "all turret handles remap");
	Check(resumed.m_Turret[0].job==4&&resumed.m_Turret[0].slot==31,"held Secure policy and angle survive save and handle conversion");
	Check(resumed.m_Foe[0].h == 100040 && resumed.m_ScavEntry[0].h == 100041 &&
		resumed.m_Gun[0].h == 100042 && resumed.m_Soft[0].h == 100043 &&
		resumed.m_Pod[0].h == 100044 && resumed.m_ScrapZone[0].sample == 100045 &&
		resumed.m_Deposit[0] == 100046 && resumed.m_ShotPost[0] == 100047, "all scan cache handles remap");
	bytes = defenseBytes;
	const int invalid = -1;
	memcpy(&bytes[0], &invalid, sizeof(invalid));
	cursor = 0;
	Check(!resumed.TransferRuntime(true), "negative record count refuses before reading records");
	bytes = defenseBytes;
	bytes.pop_back();
	cursor = 0;
	Check(!resumed.TransferRuntime(true), "truncated snapshot refuses");
	// The old DEF2 payload encoding remains readable under its original bounds.
	bytes.clear();
	int tag=0x32464544;
	Write(&tag,1); bytes.insert(bytes.end(),defenseBytes.begin(),defenseBytes.end());
	cursor=0; UnitDefense legacy;
	Check(legacy.LoadTail(false)&&cursor==bytes.size()&&legacy.m_NumUnits==1&&legacy.m_NumTurrets==1,
		"DEF2 reads the unchanged legacy count/element record layout");
	const int beyondLegacy=193;
	memcpy(bytes.data()+sizeof(int),&beyondLegacy,sizeof(beyondLegacy)); cursor=0;
	Check(!legacy.LoadTail(false),"DEF2 keeps its original192-unit validation bound");
	UnitDefense expanded;
	expanded.m_Unit.resize(512); expanded.m_NumUnits=512;
	expanded.m_Turret.resize(200); expanded.m_NumTurrets=200;
	for(int i=0;i<512;++i){expanded.m_Unit[i].h=1000+i;expanded.m_Unit[i].job=true;expanded.m_Unit[i].role=4;}
	for(int i=0;i<200;++i){expanded.m_Turret[i].h=3000+i;expanded.m_Turret[i].job=1;}
	expanded.m_Turret[199].job=6; expanded.m_Turret[199].slot=85;
	expanded.m_SecureRequests.push_back({1000,1,-1,120});
	bytes.clear();
	Check(expanded.SaveTail(false),"DEF4 writes expanded registries and Secure intent");
	int writtenTag=0; memcpy(&writtenTag,bytes.data(),sizeof(writtenTag));
	Check(writtenTag==0x34464544,"Secure intent uses an explicit DEF4 version");
	const auto expandedBytes=bytes;
	cursor=0; UnitDefense complete;
	Check(complete.LoadTail(false)&&cursor==bytes.size()&&complete.m_NumUnits==512&&complete.m_NumTurrets==200,
		"DEF4 restores all512 defenders and200 turrets");
	Check(complete.m_SecureRequests.size()==1&&complete.m_SecureRequests[0].h==1000&&complete.m_SecureRequests[0].retryTurn==120,
		"Secure intent and its retry deadline survive join-state transfer");
	Check(complete.m_Turret[199].job==6&&complete.m_Turret[199].slot==85,"perimeter turret job and its order depth survive state transfer");
	bytes.clear(); Check(complete.SaveTail(false)&&bytes==expandedBytes,"expanded registry round trip is byte-identical");
	Check(complete.PostLoadTail(false)&&complete.m_Unit[511].h==101511&&complete.m_Turret[199].h==103199,
		"every expanded-registry handle remaps on join");
	Check(complete.m_SecureRequests[0].h==101000,"Secure intent remaps with its controlled unit");
	bytes=expandedBytes;bytes.pop_back();cursor=0;UnitDefense truncated;
	Check(!truncated.LoadTail(false),"a truncated Secure intent record refuses");
	bytes=expandedBytes;const int invalidTeam=MAX_TEAMS;
	memcpy(bytes.data()+bytes.size()-3*sizeof(int),&invalidTeam,sizeof(int));cursor=0;
	Check(!truncated.LoadTail(false),"Secure intent with an invalid team refuses");
	bytes.clear();tag=0x33464544;Write(&tag,1);Check(expanded.TransferRuntime(false),"historical DEF3 payload writes without a sidecar");
	cursor=0;UnitDefense previous;
	Check(previous.LoadTail(false)&&cursor==bytes.size()&&previous.m_NumUnits==512&&previous.m_NumTurrets==200,
		"DEF3 expanded registries remain readable without consuming a sidecar");
	// VRV 0.3.8 to 0.3.10 wrote DEF3 turrets without the Defend base repair
	// trip, 56 bytes each; 0.3.11 grew the record under the same tag, and such
	// a save lost its whole tail ("SAVEGAME CORRUPT AT OFFSET", seen loading
	// the owner's test save). UnitOrders' older tail says which layout it is.
	{
		UnitDefense old;
		old.m_Unit.resize(1); old.m_NumUnits=1; old.m_Unit[0].h=11; old.m_Unit[0].job=true;
		old.m_Turret.resize(2); old.m_NumTurrets=2;
		for(int i=0;i<2;++i){ old.m_Turret[i].h=21+i; old.m_Turret[i].job=6; old.m_Turret[i].slot=40+i; old.m_Turret[i].fightStarted=7; old.m_Turret[i].repairSpot=99; }
		old.m_Foe[0].h=31; old.m_NumFoes=1;
		bytes.clear();tag=0x33464544;Write(&tag,1);
		Check(old.TransferRuntime(false),"a historical DEF3 payload to cut the old turret layout from");
		const std::vector<unsigned char> current=bytes;
		const size_t turrets=2*sizeof(int)+sizeof(UnitDefense::Unit); // tag, unit count, the unit
		int n=0; memcpy(&n,&current[turrets],sizeof(n)); Check(n==2,"two turrets saved");
		std::vector<unsigned char> cut(current.begin(),current.begin()+turrets+sizeof(int));
		for(int i=0;i<2;++i)
		{
			const size_t at=turrets+sizeof(int)+i*sizeof(UnitDefense::Turret);
			cut.insert(cut.end(),current.begin()+at,current.begin()+at+56);
		}
		cut.insert(cut.end(),current.begin()+turrets+sizeof(int)+2*sizeof(UnitDefense::Turret),current.end());
		bytes=cut; cursor=0; UnitDefense loaded;
		Check(loaded.LoadTail(false,true)&&cursor==bytes.size()&&loaded.m_NumTurrets==2&&loaded.m_Turret[1].h==22&&loaded.m_Turret[1].slot==41&&
			loaded.m_Turret[1].fightStarted==7&&loaded.m_Turret[1].repairSpot==0&&loaded.m_NumFoes==1&&loaded.m_Foe[0].h==31,
			"a DEF3 of 0.3.10 reads its 56-byte turrets and everything after them");
		cursor=0; UnitDefense wrong;
		Check(!(wrong.LoadTail(false)&&wrong.m_NumTurrets==2&&wrong.m_Turret[1].h==22&&wrong.m_NumFoes==1&&wrong.m_Foe[0].h==31),
			"read as the 0.3.11 layout, the same bytes come out wrong");
	}
	printf("PASS: %d executed join-state, round-trip and handle-remapping checks.\n", checks);
}
