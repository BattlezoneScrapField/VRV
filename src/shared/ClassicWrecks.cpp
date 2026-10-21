#include "ClassicWrecks.h"
#include "VrvLog.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace
{
// The throw: share of the craft's own velocity kept, a kick up and sideways
// on top (m/s), and the tumble (rad/s on each axis, either way).
const float kINHERIT = 0.8f;
const float kUP_MIN = 8.0f, kUP_MAX = 14.0f;
const float kSIDE = 10.0f;
const float kSPIN_MIN = 1.5f, kSPIN_MAX = 4.5f;
// Telemetry: the first few wrecks, twice a second, for their first seconds.
const int kTRACKED = 3;
const float kSAMPLE_SECONDS = 0.5f, kTRACK_SECONDS = 6.0f;

struct Track { Handle h; float born, next; char odf[64]; };
Track g_Track[kTRACKED];
int g_Tracked = 0;

float Between(float Low, float High) { return Low + GetRandomFloat(High - Low); }
float Spin(void) { const float s = Between(kSPIN_MIN, kSPIN_MAX); return (GetRandomFloat(1.0f) < 0.5f) ? -s : s; }
float Length(const Vector &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
}

void SpawnClassicWreck(Handle Dead)
{
	if(GetCurWorld() != 0)
		return;
	char cfg[64] = "";
	if(!GetObjInfo(Dead, Get_CFG, cfg) || !cfg[0])
		return;
	if(char *colon = strchr(cfg, ':'))
		*colon = '\0'; // "ivscout_vsr:1": the craft's own ODF
	char odf[80] = "";
	sprintf_s(odf, "vrv_wreck_%s", cfg);
	for(char *c = odf; *c; ++c)
		*c = (char)tolower((unsigned char)*c);
	char file[96] = "";
	sprintf_s(file, "%s.odf", odf);
	if(!DoesFileExist(file))
		return; // not a hover craft, or a game without the runtime projection
	Vector pos(0.0f, 0.0f, 0.0f);
	GetPosition2(Dead, pos);
	if((pos.x == 0.0f) && (pos.y == 0.0f) && (pos.z == 0.0f))
		return;
	const Handle wreck = BuildObject(odf, GetTeamNum(Dead), pos);
	if(wreck == 0)
		return;
	const Vector own = GetVelocity(Dead);
	const Vector throwOut(own.x * kINHERIT + Between(-kSIDE, kSIDE), own.y * kINHERIT + Between(kUP_MIN, kUP_MAX),
		own.z * kINHERIT + Between(-kSIDE, kSIDE));
	SetVelocity(wreck, throwOut);
	SetOmega(wreck, Vector(Spin(), Spin(), Spin()));
	if(g_Tracked < kTRACKED)
	{
		Track &T = g_Track[g_Tracked++];
		T.h = wreck;
		T.born = T.next = (float)GetTime();
		strcpy_s(T.odf, odf);
		VrvLog("Wreck: %s at (%.0f, %.0f) thrown at %.1f m/s (craft %.1f m/s)", odf, pos.x, pos.z, Length(throwOut), Length(own));
	}
}

void UpdateClassicWrecks(void)
{
	if((g_Tracked == 0) || (GetCurWorld() != 0))
		return;
	const float now = (float)GetTime();
	for(int i = 0; i < g_Tracked; ++i)
	{
		Track &T = g_Track[i];
		if((T.h == 0) || (now < T.next))
			continue;
		if(!IsAround(T.h) || (now - T.born > kTRACK_SECONDS))
		{
			VrvLog("Wreck: %s gone after %.1f s", T.odf, now - T.born);
			T.h = 0;
			continue;
		}
		Vector p(0.0f, 0.0f, 0.0f);
		GetPosition(T.h, p);
		VrvLog("Wreck: %s %.1f s: %.1f m above the ground, %.1f m/s, spin %.1f", T.odf, now - T.born,
			p.y - TerrainFindFloor(p.x, p.z), Length(GetVelocity(T.h)), Length(GetOmega(T.h)));
		T.next = now + kSAMPLE_SECONDS;
	}
}
