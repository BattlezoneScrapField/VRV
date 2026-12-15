#ifndef MAP_UTILS_H__
#define MAP_UTILS_H__

#include <ScriptUtils.h>
#include "SkirmishLayout.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <map>
#include <string>

// Small helpers for reading map paths and placing objects on the ground.

// Starting units are placed this high over the terrain so none ends up
// inside a cliff (VSR changelog: "terrain height + 5m").
const float kfSPAWN_HEIGHT = 5.0f;

// The public ST:Rock TRN predates the beta's spawn distance overrides.
// Keep explicit map values, including any supplied by a newer TRN.
inline void ReadSpawnpointRanges(const char *trn, float &maxAlly, float &minEnemy, float &randomMinEnemy)
{
	const char *name = trn;
	for(const char *p = trn; *p; ++p)
		if(*p == '/' || *p == '\\') name = p + 1;
	const bool rock = _stricmp(name, "strock.trn") == 0;
	GetODFFloat(trn, "DLL", "FriendlySpawnpointMaxAllyRange", &maxAlly, maxAlly);
	GetODFFloat(trn, "DLL", "FriendlySpawnpointMinEnemyRange", &minEnemy, rock ? 150.0f : minEnemy);
	GetODFFloat(trn, "DLL", "RandomSpawnpointMinEnemyRange", &randomMinEnemy, rock ? 150.0f : randomMinEnemy);
}

// True when the map has a path (or path point) with this name.
inline bool PathExists(const char *Name)
{
	size_t count = 0;
	GetPathPoints(Name, count, NULL);
	return count > 0;
}

// First point of a path. Only call after PathExists(Name).
inline Vector PathStart(const char *Name)
{
	char buf[64];
	strcpy_s(buf, Name);
	Vector pos;
	GetPosition(buf, 0, pos);
	return pos;
}

inline float DistanceXZ(const Vector &a, const Vector &b)
{
	const float dx = a.x - b.x;
	const float dz = a.z - b.z;
	return sqrtf(dx*dx + dz*dz);
}

// A point on the ground between MinRadius and MaxRadius from Near.
inline Vector GroundNear(const Vector &Near, float MinRadius, float MaxRadius)
{
	Vector pos = (MaxRadius > 0.0f) ? GetPositionNear(Near, MinRadius, MaxRadius) : Near;
	pos.y = TerrainFindFloor(pos.x, pos.z) + kfSPAWN_HEIGHT;
	return pos;
}

// Copies ODF1 (or ODF2 if ODF1 doesn't exist) into Out, with the first
// letter replaced by the race.
inline void RaceODF(char *Out, size_t OutSize, int Race, const char *ODF1, const char *ODF2)
{
	strcpy_s(Out, OutSize, ODF1);
	Out[0] = (char)Race;
	if(!DoesODFExist(Out))
	{
		strcpy_s(Out, OutSize, ODF2);
		Out[0] = (char)Race;
	}
}

// Turns h on the spot to face the map center (0, 0, 0), level.
inline void FaceMapCenter(Handle h)
{
	Matrix m;
	GetPosition(h, m);
	float fx = -m.posit.x;
	float fz = -m.posit.z;
	const float len = sqrtf(fx*fx + fz*fz);
	if(len < 1.0f)
		return;
	fx /= len;
	fz /= len;
	m.front = Vector(fx, 0.0f, fz);
	m.up = Vector(0.0f, 1.0f, 0.0f);
	m.right = Vector(fz, 0.0f, -fx); // up x front
	SetPosition(h, m);
}

// ODF with the race letter, as its Variant("_vsr": ivtank -> ivtank_vsr)
// when that exists. Returns whether the ODF in Out exists.
inline bool RaceVariantODF(char *Out, size_t OutSize, int Race, const char *ODF, const char *Variant)
{
	if(Race < 'a' || Race > 'z')
	{
		if(Race >= 'A' && Race <= 'Z')
			Race = Race - 'A' + 'a';
		else
			Race = 'i';
	}
	if((Variant != NULL) && (Variant[0] != '\0'))
	{
		sprintf_s(Out, OutSize, "%s%s", ODF, Variant);
		Out[0] = (char)Race;
		if(DoesODFExist(Out))
			return true;
	}
	strcpy_s(Out, OutSize, ODF);
	Out[0] = (char)Race;
	return DoesODFExist(Out);
}

// Strips the ":##" team-variation suffix and ".odf" extension that
// GetObjInfo(h, Get_CFG / Get_ODF, ...) may append on factory-built objects.
inline void CleanODFName(char *Name)
{
	if(Name == NULL)
		return;
	if(char *colon = strchr(Name, ':'))
		*colon = '\0';
	const size_t len = strlen(Name);
	if((len >= 4) && (_stricmp(Name + len - 4, ".odf") == 0))
		Name[len - 4] = '\0';
}

// True when (x, z) is not on a steep slope or cliff wall and, when RefY is
// given (> -1.0e8f), stays near RefY's elevation.
inline bool IsFlatGround(float x, float z, float RefY = -1.0e9f, float MaxSlope = 0.55f, float MaxDeltaY = 12.0f)
{
	const float y = TerrainFindFloor(x, z);
	if((RefY > -1.0e8f) && (fabsf(y - RefY) > MaxDeltaY))
		return false;
	const float span = 8.0f;
	const float yE = TerrainFindFloor(x + span, z);
	const float yW = TerrainFindFloor(x - span, z);
	const float yN = TerrainFindFloor(x, z + span);
	const float yS = TerrainFindFloor(x, z - span);
	const float maxDiff = span * 2.0f * MaxSlope;
	if((fabsf(yE - yW) > maxDiff) || (fabsf(yN - yS) > maxDiff))
		return false;
	if((fabsf(yE - y) > span * MaxSlope * 1.3f) || (fabsf(yW - y) > span * MaxSlope * 1.3f) ||
		(fabsf(yN - y) > span * MaxSlope * 1.3f) || (fabsf(yS - y) > span * MaxSlope * 1.3f))
		return false;
	return true;
}

// T-1096: a starting unit stands on its recycler's ground, not on a hill, a
// ridge or a cliff top next to it: the spot is flat, at most kSTART_MAX_RISE
// above or below the recycler's ground (RefY), and no wall between From and
// the spot rises kSTART_MAX_WALL over the higher of the two ends.
const float kSTART_MAX_RISE = 12.0f;
const float kSTART_MAX_WALL = 20.0f;
inline bool OnStartGround(const Vector &From, float RefY, float x, float z)
{
	if(!IsFlatGround(x, z, RefY, 0.55f, kSTART_MAX_RISE))
		return false;
	const float y = TerrainFindFloor(x, z);
	const float top = ((y > RefY) ? y : RefY) + kSTART_MAX_WALL;
	for(int i = 1; i < 8; ++i)
	{
		const float t = 0.125f * (float)i;
		if(TerrainFindFloor(From.x + (x - From.x) * t, From.z + (z - From.z) * t) > top)
			return false;
	}
	return true;
}

// GroundNear for a starting unit (T-1096): random spots between MinRadius and
// MaxRadius from Near until one is OnStartGround; then the ring halves, twice.
// None qualifies: the spot nearest the recycler's height. Only the engine's
// random and the terrain decide, so every machine of a network game agrees.
inline Vector StartGroundNear(const Vector &Near, float MinRadius, float MaxRadius)
{
	const float refY = TerrainFindFloor(Near.x, Near.z);
	if(MaxRadius <= 0.0f)
		return Vector(Near.x, refY + kfSPAWN_HEIGHT, Near.z);
	Vector best(Near.x, refY, Near.z);
	float bestRise = 1.0e30f;
	float minR = MinRadius, maxR = MaxRadius;
	for(int pass = 0; pass < 3; ++pass, minR *= 0.5f, maxR *= 0.5f)
		for(int i = 0; i < 12; ++i)
		{
			const Vector p = GetPositionNear(Near, minR, maxR);
			const float y = TerrainFindFloor(p.x, p.z);
			if(OnStartGround(Near, refY, p.x, p.z))
				return Vector(p.x, y + kfSPAWN_HEIGHT, p.z);
			if(fabsf(y - refY) < bestRise)
			{
				bestRise = fabsf(y - refY);
				best = Vector(p.x, y, p.z);
			}
		}
	best.y += kfSPAWN_HEIGHT;
	return best;
}

// Like GroundNear, but avoids points on steep canyon walls or cliffs.
inline Vector SafeGroundNear(const Vector &Where, float MinRadius, float MaxRadius)
{
	const float refY = TerrainFindFloor(Where.x, Where.z);
	Vector first = GroundNear(Where, MinRadius, MaxRadius);
	if(IsFlatGround(first.x, first.z, refY, 0.55f, 10.0f))
		return first;
	const float r = 0.5f * (MinRadius + MaxRadius);
	for(int i = 0; i < 8; ++i)
	{
		const float angle = i * 0.7853982f;
		const float x = Where.x + r * portable_cos(angle);
		const float z = Where.z + r * portable_sin(angle);
		if(IsFlatGround(x, z, refY, 0.55f, 10.0f))
			return Vector(x, TerrainFindFloor(x, z), z);
	}
	return Vector(Where.x, refY, Where.z);
}

inline Vector SafeGroundNear(float x, float z, float MaxRadius = 35.0f)
{
	const float refY = TerrainFindFloor(x, z);
	if(IsFlatGround(x, z, refY, 0.55f, 10.0f))
		return Vector(x, refY, z);
	for(int ring = 1; ring <= 2; ++ring)
	{
		const float r = (0.5f * (float)ring) * MaxRadius;
		for(int i = 0; i < 8; ++i)
		{
			const float angle = i * 0.7853982f;
			const float px = x + r * portable_cos(angle);
			const float pz = z + r * portable_sin(angle);
			if(IsFlatGround(px, pz, refY, 0.55f, 10.0f))
				return Vector(px, TerrainFindFloor(px, pz), pz);
		}
	}
	return Vector(x, refY, z);
}

// Reads [Block] Key of an ODF (name without ".odf"). A key the ODF does
// not set is looked up in the ODFs its [GameObjectClass] classLabel names,
// as BZ2 ODF inheritance does (ivrecy_12svsr -> ivrecy_vsr). Returns
// whether a non-empty value was found. Weapons pass WeaponClass as the
// inheritance block; their classLabel is not under GameObjectClass.
inline bool GetODFStringInherited(const char *ODF, const char *Block, const char *Key, char *Out, size_t OutSize, const char *ClassBlock = "GameObjectClass")
{
	Out[0] = '\0';
	if((ODF == NULL) || (ODF[0] == '\0'))
		return false;

	char name[64];
	strcpy_s(name, ODF);
	CleanODFName(name);
	if(name[0] == '\0')
		return false;
	for(int depth = 0; depth < 8; ++depth)
	{
		char file[96];
		sprintf_s(file, "%s.odf", name);
		if(!OpenODF(file))
			return false;
		GetODFString(file, Block, Key, OutSize, Out, "");
		char label[64];
		GetODFString(file, ClassBlock, "classLabel", sizeof(label), label, "");
		CloseODF(file);
		if(Out[0] != '\0')
			return true;
		CleanODFName(label);
		if((label[0] == '\0') || (_stricmp(label, name) == 0) || !DoesODFExist(label))
			return false;
		strcpy_s(name, label);
	}
	return false;
}

// Forward speed from the unit's ODF, through ODF inheritance; 0 if unknown.
// Declared here before Heavy craft / Hitmarker slicing; defined below GetCachedODFInfo.
inline float CraftSpeed(Handle h);

// Heavy craft (Defend's guards and pickets, Heal All's first patients):
// assault tanks, walkers and artillery, and anything slower than this
// (m/s, velocForward; Speed from CraftSpeed, 0 unknown).
const float kHEAVY_SPEED = 24.0f;
inline bool IsHeavyCraft(const char *ObjClass, float Speed)
{
	return (_stricmp(ObjClass, "CLASS_ASSAULTTANK") == 0) || (_stricmp(ObjClass, "CLASS_ASSAULTHOVER") == 0) ||
		(_stricmp(ObjClass, "CLASS_WALKER") == 0) || (_stricmp(ObjClass, "CLASS_ARTILLERY") == 0) ||
		(_stricmp(ObjClass, "CLASS_TRACKEDVEHICLE") == 0) ||
		((Speed > 0.0f) && (Speed < kHEAVY_SPEED));
}

// The variant a recycler hands down to the units that start with it:
// [GameObjectClass] startingVariant, or else the end of the recycler's
// name from its first '_' (ivrecy_vsr -> "_vsr"). VSR changelog,
// "startingVariant".
inline void GetStartingVariant(const char *RecyclerODF, char *Out, size_t OutSize)
{
	if(GetODFStringInherited(RecyclerODF, "GameObjectClass", "startingVariant", Out, OutSize))
		return;
	if(RecyclerODF == NULL)
		return;

	char clean[64];
	strcpy_s(clean, RecyclerODF);
	CleanODFName(clean);
	const char *underscore = strchr(clean, '_');
	if(underscore != NULL)
		strcpy_s(Out, OutSize, underscore);
}

// The pilot a recycler (vehicle or building form) names for its team:
// [GameObjectClass] PilotRespawnWithSniper / PilotRespawnWithOutSniper.
// VSR changelog, "PilotRespawnWithSniper". Returns false when the recycler
// names none or the named ODF does not exist.
inline bool GetRecyclerPilotODF(const char *RecyclerODF, bool WithSniper, char *Out, size_t OutSize)
{
	return GetODFStringInherited(RecyclerODF, "GameObjectClass",
		WithSniper ? "PilotRespawnWithSniper" : "PilotRespawnWithOutSniper", Out, OutSize) && DoesODFExist(Out);
}

struct CachedODFInfo
{
	char name[48];
	char baseName[48];
	char baseClassLabel[48];
	char classChain[8][48];
	int numClassLabels;
	int scrapCost;
	float buildTime;
	int numReqs;
	char reqs[12][48];
	int numProvides;
	char provides[16][48];
	char buildItems[11][48];
	char upgradedBuildItems[11][48];
	bool exists;
	bool isBuilding;
	bool isScout;
	mutable bool hasSpeed = false;
	mutable float velocForward = 0.0f;
};

inline bool IsBuildingClassLabelName(const char *Label)
{
	if((Label == NULL) || (Label[0] == '\0'))
		return false;
	static const char *const kBuildingClasses[] = {
		"turret", "commbunker", "commtower", "powerplant", "powerlung",
		"barracks", "armory", "techcenter", "supplydepot", "servicebay",
		"factory", "recycler", "extractor", "sensor", "shieldtower",
		"teleportal", "i76building", "sign", "plant", "bomberbay",
		"silo", "building", "jammer", "jammertower", "motionsensor",
		"spraybuilding", "deploybuilding", "artifact"
	};
	for(size_t i = 0; i < sizeof(kBuildingClasses) / sizeof(kBuildingClasses[0]); ++i)
		if(_stricmp(Label, kBuildingClasses[i]) == 0)
			return true;
	return false;
}

inline bool IsCombatClassLabelName(const char *Label)
{
	if((Label == NULL) || (Label[0] == '\0'))
		return false;
	static const char *const kCombatClasses[] = {
		"wingman", "morphtank", "hover", "assaulttank", "assaulthover",
		"walker", "iv_walker", "fv_walker", "artillery", "turrettank"
	};
	for(size_t i = 0; i < sizeof(kCombatClasses) / sizeof(kCombatClasses[0]); ++i)
		if(_stricmp(Label, kCombatClasses[i]) == 0)
			return true;
	return false;
}

inline std::map<std::string, CachedODFInfo> &CachedODFStore()
{
	static std::map<std::string, CachedODFInfo> s_Cache;
	return s_Cache;
}

// A mission can mount ODFs that replace the files read before it (VRV's
// runtime data, a changed mod). The cache belongs to one mission's files.
inline void ClearCachedODFInfo()
{
	CachedODFStore().clear();
}

inline const CachedODFInfo *GetCachedODFInfo(const char *ODF)
{
	if((ODF == NULL) || (ODF[0] == '\0'))
		return NULL;
	char clean[64];
	strcpy_s(clean, ODF);
	CleanODFName(clean);
	if((clean[0] == '\0') || (strlen(clean) >= 48))
		return NULL;

	// Every ODF asked for keeps its own entry, which never moves (a map's
	// entries stay put). A table of 384 gave its last slot to every new ODF
	// once full: an entry a caller still held (a tower's requirements while
	// their providers were looked up) became another ODF's, and every new
	// ODF was read again on each look.
	auto &s_Cache = CachedODFStore();
	char key[64];
	strcpy_s(key, clean);
	_strlwr_s(key);
	const auto known = s_Cache.find(key);
	if(known != s_Cache.end())
		return &known->second;

	CachedODFInfo &info = s_Cache[key];
	memset(&info, 0, sizeof(info));
	strcpy_s(info.name, clean);
	info.exists = DoesODFExist(clean);
	if(!info.exists)
		return &info;

	char cur[64];
	strcpy_s(cur, clean);
	for(int depth = 0; depth < 8; ++depth)
	{
		char file[96];
		sprintf_s(file, "%s.odf", cur);
		if(!OpenODF(file))
			break;
		char label[64] = "";
		GetODFString(file, "GameObjectClass", "classLabel", sizeof(label), label, "");
		CloseODF(file);
		CleanODFName(label);
		if((label[0] == '\0') || (_stricmp(label, cur) == 0) || (strlen(label) >= 48))
			break;
		strcpy_s(info.classChain[info.numClassLabels++], label);
		strcpy_s(info.baseClassLabel, label);
		if(!DoesODFExist(label))
			break;
		strcpy_s(cur, label);
	}

	char buf[64] = "";
	if(GetODFStringInherited(clean, "GameObjectClass", "baseName", buf, sizeof(buf)))
	{
		CleanODFName(buf);
		if(strlen(buf) < 48)
			strcpy_s(info.baseName, buf);
	}
	if(GetODFStringInherited(clean, "GameObjectClass", "scrapCost", buf, sizeof(buf)))
		info.scrapCost = atoi(buf);
	if(GetODFStringInherited(clean, "GameObjectClass", "buildTime", buf, sizeof(buf)))
		info.buildTime = static_cast<float>(atof(buf));

	const int reqCount = GetODFStringInherited(clean, "GameObjectClass", "requireCount", buf, sizeof(buf)) ? atoi(buf) : 0;
	const int maxReq = (reqCount < 12) ? reqCount : 12;
	for(int r = 1; r <= maxReq; ++r)
	{
		char key[24];
		char req[64] = "";
		sprintf_s(key, "requireName%d", r);
		if(GetODFStringInherited(clean, "GameObjectClass", key, req, sizeof(req)))
		{
			CleanODFName(req);
			if((req[0] != '\0') && (strlen(req) < 48))
				strcpy_s(info.reqs[info.numReqs++], req);
		}
	}

	int provCount = GetODFStringInherited(clean, "GameObjectClass", "provideCount", buf, sizeof(buf)) ? atoi(buf) : 12;
	if(provCount < 8)
		provCount = 8;
	else if(provCount > 16)
		provCount = 16;
	for(int p = 1; p <= provCount; ++p)
	{
		char key[24];
		char prov[64] = "";
		sprintf_s(key, "provideName%d", p);
		if(GetODFStringInherited(clean, "GameObjectClass", key, prov, sizeof(prov)) && (info.numProvides < 16))
		{
			CleanODFName(prov);
			if((prov[0] != '\0') && (strlen(prov) < 48))
				strcpy_s(info.provides[info.numProvides++], prov);
		}
	}

	// Recyclers and factories list their builds in [FactoryClass],
	// constructors (stock ivcons, fvcons and the VSR variants) in
	// [ConstructionRigClass]. Support up to 10 items (keys 1..9, 0), with
	// [BuildGroupN] buildItem1 as fallback if a mod uses build groups.
	for(int n = 1; n <= 10; ++n)
	{
		char key[16];
		char group[24];
		char item[64] = "";
		sprintf_s(key, "buildItem%d", n);
		sprintf_s(group, "BuildGroup%d", n);
		if(GetODFStringInherited(clean, "FactoryClass", key, item, sizeof(item)) ||
			GetODFStringInherited(clean, "ConstructionRigClass", key, item, sizeof(item)) ||
			GetODFStringInherited(clean, group, "buildItem1", item, sizeof(item)))
		{
			CleanODFName(item);
			if((item[0] != '\0') && (strlen(item) < 48) && DoesODFExist(item))
				strcpy_s(info.buildItems[n], item);
		}
		// The Hadean factory names the standard Hedoux as item 1 of its
		// submenu and its upgrade as item 2. Other groups can list distinct units.
		char label[64] = "";
		if(_stricmp(info.baseClassLabel, "factory") == 0 &&
			GetODFStringInherited(clean, group, "buildLabel", label, sizeof(label)) && _stricmp(label, "Hedoux") == 0 &&
			GetODFStringInherited(clean, group, "buildItem2", item, sizeof(item)))
		{
			CleanODFName(item);
			if(item[0] && strlen(item) < sizeof(info.upgradedBuildItems[n]) && DoesODFExist(item))
				strcpy_s(info.upgradedBuildItems[n], item);
		}
	}

	info.isBuilding = IsBuildingClassLabelName(info.baseClassLabel);
	if(!info.isBuilding && !((info.name[0] != '\0') && (_strnicmp(info.name + 1, "vcmdr", 5) == 0)))
	{
		if((info.name[0] != '\0') && (_strnicmp(info.name + 1, "vscout", 6) == 0))
			info.isScout = true;
		else if((info.baseName[0] != '\0') && (_strnicmp(info.baseName + 1, "vscout", 6) == 0))
			info.isScout = true;
		for(int c = 0; !info.isScout && (c < info.numClassLabels); ++c)
			if((info.classChain[c][0] != '\0') && (_strnicmp(info.classChain[c] + 1, "vscout", 6) == 0))
				info.isScout = true;
		for(int p = 0; !info.isScout && (p < info.numProvides); ++p)
			if(_stricmp(info.provides[p], "VIRTUAL_CLASS_SCOUT") == 0)
				info.isScout = true;
	}
	return &info;
}

// Forward speed from the unit's ODF, through ODF inheritance; 0 if unknown.
inline float CraftSpeed(Handle h)
{
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || (cfg[0] == '\0'))
		return 0.0f;
	CleanODFName(cfg);
	const CachedODFInfo *info = (cfg[0] != '\0') ? GetCachedODFInfo(cfg) : NULL;
	if(info && info->hasSpeed)
		return info->velocForward;
	float speed = 0.0f;
	static const char *sections[] = { "HoverCraftClass", "TrackedVehicleClass", "WalkerClass" };
	for(int s = 0; s < 3; ++s)
	{
		char value[32];
		if(GetODFStringInherited(cfg, sections[s], "velocForward", value, sizeof(value)))
		{
			speed = (float)atof(value);
			break;
		}
	}
	if(info)
	{
		info->velocForward = speed;
		info->hasSpeed = true;
	}
	return speed;
}

// True when the ODF's [GameObjectClass] classLabel is Label, directly or
// through the ODFs its classLabel names (apserv_vsr -> apserv ->
// "servicepod").
inline bool ODFHasClassLabel(const char *ODF, const char *Label)
{
	if((Label == NULL) || (Label[0] == '\0'))
		return false;
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	if((info == NULL) || !info->exists)
		return false;
	for(int i = 0; i < info->numClassLabels; ++i)
		if(_stricmp(info->classChain[i], Label) == 0)
			return true;
	return false;
}

// The last classLabel of the ODF's chain, the engine class it builds
// (ivtank_vsr -> ivtank -> "wingman"). False when there is none.
inline bool GetBaseClassLabel(const char *ODF, char *Out, size_t OutSize)
{
	Out[0] = '\0';
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	if((info == NULL) || !info->exists || (info->baseClassLabel[0] == '\0'))
		return false;
	strcpy_s(Out, OutSize, info->baseClassLabel);
	return true;
}

inline bool IsBuildingODF(const char *ODF)
{
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	return (info != NULL) && info->exists && info->isBuilding;
}

inline bool IsScoutODF(const char *ODF)
{
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	return (info != NULL) && info->exists && info->isScout;
}

// Maximum height difference around (x, z) over a building footprint of radius Span.
inline float BuildingFootprintDelta(float x, float z, float Span = 8.0f)
{
	const float y = TerrainFindFloor(x, z);
	static const float kOffsets[8][2] = {
		{  1.0f,  0.0f }, { -1.0f,  0.0f }, {  0.0f,  1.0f }, {  0.0f, -1.0f },
		{  0.7f,  0.7f }, {  0.7f, -0.7f }, { -0.7f,  0.7f }, { -0.7f, -0.7f }
	};
	float maxDelta = 0.0f;
	for(int i = 0; i < 8; ++i)
	{
		const float yi = TerrainFindFloor(x + Span * kOffsets[i][0], z + Span * kOffsets[i][1]);
		const float d = fabsf(yi - y);
		if(d > maxDelta)
			maxDelta = d;
	}
	return maxDelta;
}

// Finds a flat, dry, unobstructed ground spot in [MinRadius, MaxRadius] around Near
// for placing a building at exact ground level (no +kfSPAWN_HEIGHT, preventing
// permanent 5m terrain plateaus / "hernias"). Returns false when the ring has no
// sufficiently flat ground.
inline bool TryBuildingGroundNear(const Vector &Near, float MinRadius, float MaxRadius, Vector &Out)
{
	if(MaxRadius <= 0.0f)
	{
		Out = Near;
		Out.y = TerrainFindFloor(Out.x, Out.z);
		// T-403: increased from 0.65f to 1.25f to accommodate bunker foundation slope
		return BuildingFootprintDelta(Out.x, Out.z) <= 1.25f;
	}
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count > 0)
	{
		handles.resize(count);
		if(!GetAllGameObjectHandles(count, &handles[0]))
			count = 0;
	}
	bool found = false;
	float bestDelta = 1.0e30f;
	Vector bestPos = Near;
	// Every caller places a starting building: on its recycler's ground (T-1096).
	const float refY = TerrainFindFloor(Near.x, Near.z);
	for(int attempt = 0; attempt < 28; ++attempt)
	{
		Vector p = GetPositionNear(Near, MinRadius, MaxRadius);
		const float floorY = TerrainFindFloor(p.x, p.z);
		if(floorY < 0.0f || !OnStartGround(Near, refY, p.x, p.z))
			continue;
		p.y = floorY;
		bool blocked = false;
		for(size_t i = 0; i < count; ++i)
		{
			const Handle h = handles[i];
			if((h == 0) || !IsAround(h))
				continue;
			Vector objPos;
			GetPosition(h, objPos);
			if(DistanceXZ(p, objPos) < 16.0f)
			{
				blocked = true;
				break;
			}
		}
		if(blocked)
			continue;
		const float delta = BuildingFootprintDelta(p.x, p.z, 8.0f);
		if(delta < bestDelta)
		{
			bestDelta = delta;
			bestPos = p;
			found = true;
			if(delta <= 0.25f)
				break;
		}
	}
	if(found && (bestDelta <= 1.25f))
	{
		Out = bestPos;
		Out.y = TerrainFindFloor(Out.x, Out.z);
		return true;
	}
	return false;
}

// Ground placement for any ODF: vehicles get +kfSPAWN_HEIGHT so they never clip
// into slopes, while buildings sit flush on flat terrain (pos.y = TerrainFindFloor)
// so they never raise a 5m terrain plateau.
inline Vector GroundNearForODF(const char *ODF, const Vector &Near, float MinRadius, float MaxRadius)
{
	// Only starting units come here: on the recycler's ground (T-1096).
	if(!IsBuildingODF(ODF))
		return StartGroundNear(Near, MinRadius, MaxRadius);
	Vector pos;
	if(TryBuildingGroundNear(Near, MinRadius, MaxRadius, pos))
		return pos;
	pos = StartGroundNear(Near, MinRadius, MaxRadius);
	pos.y = TerrainFindFloor(pos.x, pos.z);
	return pos;
}

// True when object h (already verified as live/powered on Team) provides
// the tech requirement Req (ODF name, baseName, classLabel, or provideName1..N).
inline bool ObjectProvidesRequirement(Handle h, const char *Req)
{
	if((h == 0) || (Req == NULL) || (Req[0] == '\0'))
		return false;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || (cfg[0] == '\0'))
		return false;
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	if((info == NULL) || !info->exists)
		return false;
	if(_stricmp(info->name, Req) == 0)
		return true;
	if((info->baseName[0] != '\0') && (_stricmp(info->baseName, Req) == 0))
		return true;
	for(int c = 0; c < info->numClassLabels; ++c)
		if(_stricmp(info->classChain[c], Req) == 0)
			return true;
	for(int p = 0; p < info->numProvides; ++p)
		if(_stricmp(info->provides[p], Req) == 0)
			return true;
	return false;
}

// True when Team currently has all prerequisite buildings/objects required
// by ODF's [GameObjectClass] requireCount / requireName1..N.
inline bool CanTeamBuildODF(int Team, const char *ODF)
{
	if((Team <= 0) || (Team >= MAX_TEAMS) || (ODF == NULL) || (ODF[0] == '\0'))
		return false;
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	if((info == NULL) || !info->exists)
		return false;
	if(info->numReqs <= 0)
		return true;

	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count == 0)
		return false;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, &handles[0]))
		return false;

	for(int r = 0; r < info->numReqs; ++r)
	{
		bool met = false;
		for(size_t i = 0; i < count; ++i)
		{
			const Handle h = handles[i];
			if((h == 0) || (GetTeamNum(h) != Team) || !IsAround(h) || (GetCurHealth(h) <= 0))
				continue;
			if(IsBuilding(h) && !IsPowered(h))
				continue;
			if(ObjectProvidesRequirement(h, info->reqs[r]))
			{
				met = true;
				break;
			}
		}
		if(!met)
			return false;
	}
	return true;
}

// True when the ODF builds a pilot or soldier (classLabel "person"), e.g. a
// pilot in the deathmatch vehicle list.
inline bool IsPersonODF(const char *ODF)
{
	return ODFHasClassLabel(ODF, "person");
}

// The first [FactoryClass] buildItem1..9 of a producer (recycler, factory)
// whose classLabel is Label, through ODF inheritance. Returns false when
// it builds none.
inline bool FindBuildItem(const char *ProducerODF, const char *Label, char *Out, size_t OutSize)
{
	const CachedODFInfo *info = GetCachedODFInfo(ProducerODF);
	if((info != NULL) && info->exists)
	{
		for(int n = 1; n <= 10; ++n)
		{
			if((info->buildItems[n][0] != '\0') && ODFHasClassLabel(info->buildItems[n], Label))
			{
				strcpy_s(Out, OutSize, info->buildItems[n]);
				return true;
			}
		}
	}
	Out[0] = '\0';
	return false;
}


// Spawn-time grouping. Runtime recovery must not override manual groups.
inline void UnitGroupRoleKey(Handle h, char *OutKey, size_t OutSize)
{
	OutKey[0] = '\0';
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	if(!_stricmp(objClass, "CLASS_SERVICE") || !_stricmp(objClass, "CLASS_SERVICEH"))
	{
		strcpy_s(OutKey, OutSize, "ROLE_SERVICE");
		return;
	}
	if(!_stricmp(objClass, "CLASS_SCAVENGER") || !_stricmp(objClass, "CLASS_SCAVENGERH"))
	{
		strcpy_s(OutKey, OutSize, "ROLE_SCAVENGER");
		return;
	}
	if(!_stricmp(objClass, "CLASS_TURRETTANK"))
	{
		strcpy_s(OutKey, OutSize, "ROLE_TURRET");
		return;
	}
	char cfg[64] = "";
	GetObjInfo(h, Get_CFG, cfg);
	CleanODFName(cfg);
	strcpy_s(OutKey, OutSize, (cfg[0] != '\0') ? cfg : objClass);
}

inline bool IsCombatGroupClass(const char *ObjClass)
{
	const char *classes[] = { "CLASS_WINGMAN", "CLASS_HOVER", "CLASS_ASSAULTTANK", "CLASS_ASSAULTHOVER",
		"CLASS_WALKER", "CLASS_MORPHTANK", "CLASS_ARTILLERY", "CLASS_TURRETTANK", "CLASS_TURRETTANKT", "CLASS_APC" };
	for(size_t i = 0; i < sizeof(classes) / sizeof(classes[0]); ++i)
		if(_stricmp(ObjClass, classes[i]) == 0)
			return true;
	return false;
}

inline int UnitGroupCategory(const char* cls)
{
	if(IsCombatGroupClass(cls)) return 2;
	for(const char* support:{"CLASS_SERVICE","CLASS_SERVICEH","CLASS_SCAVENGER","CLASS_SCAVENGERH","CLASS_TUG"})
		if(!_stricmp(cls,support)) return 1;
	return 0;
}

inline bool IsStartingCombatClass(const char *cls)
{
	return IsCombatGroupClass(cls) && _stricmp(cls,"CLASS_TURRETTANK") && _stricmp(cls,"CLASS_TURRETTANKT");
}

inline int SetAutomaticSquadGroup(Handle h, int Needed = 1, bool CombineCombat = false)
{
	if(Needed < 1 || Needed > 10) return -1;
	if(!h || !IsAround(h) || IsPlayer(h) || !IsCraftButNotPerson(h) || IsBuilding(h))
		return -1;
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	if(!_stricmp(cls, "CLASS_RECYCLERVEHICLE") || !_stricmp(cls, "CLASS_CONSTRUCTIONRIG") || !_stricmp(cls, "CLASS_CONSTRUCTIONRIGT"))
	{
		SetGroup(h, 0);
		return 0;
	}
	const int team = GetTeamNum(h), last = SkirmishLayout::LastSquadGroup(IsTeamplayOn());
	char key[64] = "";
	UnitGroupRoleKey(h, key, sizeof(key));
	int counts[11] = { 0 };
	bool matching[11] = { false }, compatible[11];
	for(int g=0;g<=10;++g) compatible[g]=true;
	const int category=UnitGroupCategory(cls);
	const bool combine = CombineCombat && IsStartingCombatClass(cls);
	std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count + 1);
	if(count && !GetAllGameObjectHandles(count, &handles[0]))
		return -1;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle other = handles[i];
		if(other == h || GetTeamNum(other) != team || !IsAround(other) || !IsCraftButNotPerson(other) || IsBuilding(other))
			continue;
		const int group = GetGroup(other);
		if(group < 1 || group > last)
			continue;
		char otherKey[64] = "", otherClass[64] = "";
		UnitGroupRoleKey(other, otherKey, sizeof(otherKey));
		GetObjInfo(other, Get_GOClass, otherClass);
		const bool same = (_stricmp(key, otherKey) == 0);
		matching[group] = matching[group] || same;
		compatible[group] = compatible[group] && category!=0 && UnitGroupCategory(otherClass)==category &&
			(!combine || IsStartingCombatClass(otherClass));
		++counts[group];
	}
	if(combine) for(int g=1;g<=last;++g) matching[g] = counts[g]>0 && compatible[g];
	const int chosen = SkirmishLayout::ChooseSquadGroup(last, counts, matching, category ? compatible : NULL, Needed);
	if(chosen > 0)
		SetGroup(h, chosen);
	return chosen;
}

// Allocate a newly spawned force before the player can give group orders.
// Medics and scavengers get their shared groups before combat fills the slots.
// MPI mobile combat fills a common battle group before opening the next;
// turrets retain their deployment group. Later production remains by type.
inline void SetStartingSquadGroups(const std::vector<Handle> &Units)
{
	for(size_t i = 0; i < Units.size(); ++i)
		if(Units[i] && IsCraftButNotPerson(Units[i]) && !IsBuilding(Units[i]) && !IsPlayer(Units[i]))
			SetGroup(Units[i], 0);
	for(int pass = 0; pass < 4; ++pass)
		for(size_t i = 0; i < Units.size(); ++i)
		{
			const Handle h = Units[i];
			if(!h || !IsCraftButNotPerson(h) || IsBuilding(h) || IsPlayer(h))
				continue;
			char key[64] = "";
			UnitGroupRoleKey(h, key, sizeof(key));
			const int rank = !_stricmp(key, "ROLE_SERVICE") ? 0 : !_stricmp(key, "ROLE_SCAVENGER") ? 1 :
				!_stricmp(key, "ROLE_TURRET") ? 2 : 3;
			if(rank == pass)
				SetAutomaticSquadGroup(h,1,IsNetworkOn());
		}
}

#endif // MAP_UTILS_H__
