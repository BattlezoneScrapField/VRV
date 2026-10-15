#ifndef MAP_UTILS_H__
#define MAP_UTILS_H__

#include <ScriptUtils.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

// Small helpers for reading map paths and placing objects on the ground.

// Starting units are placed this high over the terrain so none ends up
// inside a cliff (VSR changelog: "terrain height + 5m").
const float kfSPAWN_HEIGHT = 5.0f;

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

// Reads [Block] Key of an ODF (name without ".odf"). A key the ODF does
// not set is looked up in the ODFs its [GameObjectClass] classLabel names,
// as BZ2 ODF inheritance does (ivrecy_12svsr -> ivrecy_vsr). Returns
// whether a non-empty value was found.
inline bool GetODFStringInherited(const char *ODF, const char *Block, const char *Key, char *Out, size_t OutSize)
{
	Out[0] = '\0';
	if((ODF == NULL) || (ODF[0] == '\0'))
		return false;

	char name[64];
	strcpy_s(name, ODF);
	for(int depth = 0; depth < 4; ++depth)
	{
		char file[96];
		sprintf_s(file, "%s.odf", name);
		if(!OpenODF(file))
			return false;
		GetODFString(file, Block, Key, OutSize, Out, "");
		char label[64];
		GetODFString(file, "GameObjectClass", "classLabel", sizeof(label), label, "");
		CloseODF(file);
		if(Out[0] != '\0')
			return true;
		if((label[0] == '\0') || (_stricmp(label, name) == 0) || !DoesODFExist(label))
			return false;
		strcpy_s(name, label);
	}
	return false;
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

	const char *underscore = strchr(RecyclerODF, '_');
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

// True when the ODF builds a pilot or soldier ([GameObjectClass]
// classLabel = "person", directly or through the ODFs its classLabel
// names), e.g. a pilot in the deathmatch vehicle list.
inline bool IsPersonODF(const char *ODF)
{
	char name[64];
	if((ODF == NULL) || (ODF[0] == '\0'))
		return false;
	strcpy_s(name, ODF);

	for(int depth = 0; depth < 4; ++depth)
	{
		char file[96];
		sprintf_s(file, "%s.odf", name);
		if(!OpenODF(file))
			return false;
		char label[64];
		GetODFString(file, "GameObjectClass", "classLabel", sizeof(label), label, "");
		CloseODF(file);
		if(_stricmp(label, "person") == 0)
			return true;
		if((label[0] == '\0') || (_stricmp(label, name) == 0) || !DoesODFExist(label))
			return false;
		strcpy_s(name, label);
	}
	return false;
}

#endif // MAP_UTILS_H__
