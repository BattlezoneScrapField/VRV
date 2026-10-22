#include "ClassicWrecks.h"
#include "VrvLog.h"
#include "WreckBox.h"
#include "WreckSplit.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <algorithm>
#include <iterator>
#include <map>
#include <string>

namespace
{
// The throw: share of the craft's own velocity kept, a kick up and sideways
// on top (m/s), and the tumble (rad/s on each axis, either way).
const float kINHERIT = 1.0f;
const float kUP_MIN = 2.0f, kUP_MAX = 4.0f;
const float kSIDE = 2.0f;
const float kSPIN_MIN = 1.5f, kSPIN_MAX = 4.5f;
// Ground contact of the wreck's box: bounce kept, the closing speed (m/s)
// below which it stops bouncing, Coulomb friction, spin lost per second
// while touching and the solver's passes over the contacts.
const float kBOUNCE = 0.3f, kMIN_BOUNCE = 1.5f, kFRICTION = 0.55f, kCONTACT_SPIN_DAMP = 0.8f;
const int kPASSES = 8;
// A hull does not stand on its nose or tail: a box this much longer than
// wide, its long axis within 35 degrees of upright on the ground, tips over
// (rad/s per second) toward where it leans.
const float kSTAND_RATIO = 1.3f, kSTAND_COS = 0.82f, kTOPPLE = 6.0f;
// Tracked wrecks (weight class 2): moving faster than this (m/s) they flip
// over toward where they drove, slower onto a side; thrown up (m/s on top
// of the usual), on (m/s) and over (rad/s). Walkers make no wreck: they fall
// in their own death animation.
const float kFLIP_SPEED = 3.0f;
const float kTRACKED_UP_MIN = 3.0f, kTRACKED_UP_MAX = 5.0f, kTRACKED_PUSH = 3.0f, kTRACKED_TURN_MIN = 3.0f, kTRACKED_TURN_MAX = 4.5f;
int g_TPS = 20;
float g_Gravity = 12.5f;
// Telemetry: the first few wrecks, twice a second, for their first seconds.
const int kTRACKED = 3;
const float kSAMPLE_SECONDS = 0.5f, kTRACK_SECONDS = 5.0f;

struct Track { Handle h; float born, next; char odf[64]; };
Track g_Track[kTRACKED];
int g_Tracked = 0;
// Telemetry: the first dead craft themselves, after their wreck was made:
// a dead craft still there is the engine's own crash model falling (the
// owner saw a whole craft vanish on touching the ground beside the wreck).
struct Corpse { Handle h; float died, seen; char cfg[64]; Vector at; int looks; };
Corpse g_Corpses[kTRACKED];
int g_CorpseCount = 0;

// One point of the box touching the ground, for the impulse solver.
struct Contact { Vector lever, normal, friction; float target, response, push; };

// A wreck's end far from the camera is heard as a soft rush and rumble
// (sound/vrv_far_boom*.wav, tools/New-DistantBoom.py) that arrives at the
// speed of sound, quieter and duller the farther it is, from its side.
// Nearer, the explosion's own sound plays. Local sound only: never game
// state, never saved.
const float kSOUND_SPEED = 343.0f, kECHO_NEAR = 120.0f, kECHO_FAR = 1400.0f;
const float kECHO_LOUDEST = 0.35f, kECHO_QUIETEST = 0.05f, kECHO_GAP = 0.25f;
const int kECHOES = 8;
struct Echo { float at, volume, rate; Vector where; };
Echo g_Echo[kECHOES];
int g_Echoes = 0, g_EchoVariant = 0;
float g_LastEcho = -100.0f;

// The last hits on each craft's hull (world 0, NoteWreckBlow), for the
// split of its wreck (WreckSplit.h): the killing blow is the damage of its
// last kBURST_SECONDS (one bullet of a burst is a hundredth of a hull, seen
// in play), struck where the last hit did. A craft dies on the turn of its
// last hit, so nothing here is saved; hits older than kBLOW_SECONDS at the
// death do not count.
struct LastBlow { vrv::split::Blow blow; float time, since, burst; const char *from; };
std::map<Handle,LastBlow> g_Blows;
// Kinds the game made before VRV's files were mounted (NoteKindsBeforeMount).
std::vector<std::string> g_Premounted;
const float kBLOW_SECONDS = 2.0f, kBURST_SECONDS = 1.0f;
// Split plans written to VRV.log, at most kSPLIT_LOGGED a mission.
const int kSPLIT_LOGGED = 24;
int g_SplitPlans = 0;

float Between(float Low, float High) { return Low + GetRandomFloat(High - Low); }
float Spin(void) { const float s = Between(kSPIN_MIN, kSPIN_MAX); return (GetRandomFloat(1.0f) < 0.5f) ? -s : s; }
float Length(const Vector &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

void QueueEcho(const Vector &Where)
{
	Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(camera, dir);
	const float distance = Length(Vector(Where.x - camera.x, Where.y - camera.y, Where.z - camera.z));
	if((distance < kECHO_NEAR) || (distance > kECHO_FAR) || (g_Echoes >= kECHOES))
		return;
	const float far = (distance - kECHO_NEAR) / (kECHO_FAR - kECHO_NEAR);
	Echo &E = g_Echo[g_Echoes++];
	E.at = (float)GetTime() + distance / kSOUND_SPEED;
	E.volume = kECHO_QUIETEST + (kECHO_LOUDEST - kECHO_QUIETEST) * powf(1.0f - far, 1.5f);
	E.rate = 44100.0f * (1.0f - 0.18f * far); // the sounds are 44.1 kHz; farther, deeper
	E.where = Where;
}

// Echoes whose sound has arrived play now, panned to where they came from.
void PlayEchoes(void)
{
	const float now = (float)GetTime();
	for(int i = 0; i < g_Echoes; )
	{
		Echo &E = g_Echo[i];
		if(E.at > now) { ++i; continue; }
		if(now - g_LastEcho >= kECHO_GAP)
		{
			Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
			GetCameraPosition(camera, dir);
			const float facing = sqrtf(dir.x * dir.x + dir.z * dir.z);
			const float tx = E.where.x - camera.x, tz = E.where.z - camera.z, to = sqrtf(tx * tx + tz * tz);
			float pan = 0.0f;
			if((facing > 0.001f) && (to > 0.001f))
				pan = 0.7f * (dir.z * tx - dir.x * tz) / (facing * to); // the camera's right is (dir.z, 0, -dir.x)
			StartAudio2D2(g_EchoVariant ? "vrv_far_boom2.wav" : "vrv_far_boom1.wav", E.volume, pan, E.rate, false, false, false, true);
			VrvLog("Wreck: distant rumble, volume %.2f, pan %.2f, rate %.0f", E.volume, pan, E.rate);
			g_EchoVariant ^= 1;
			g_LastEcho = now;
		}
		E = g_Echo[--g_Echoes];
	}
}

std::map<std::string,vrv::wreck::Box> g_Boxes;
const vrv::wreck::Box& WreckBox(const char* cfg)
{
	using namespace vrv::wreck;
	const auto found=g_Boxes.find(cfg);if(found!=g_Boxes.end()) return found->second;
	Box box;
	char file[96]="",geometry[256]="",collision[256]="";
	strcpy_s(file,cfg);if(char* colon=strchr(file,':')) *colon=0;
	const char* extension=strrchr(file,'.');
	if(!extension || _stricmp(extension,".odf")) strcat_s(file,".odf");
	float geometryScale=1.0f,collisionScale=1.0f;
	char pieceBox[160]="";
	if(OpenODF(file)) {
		GetODFString(file,"GameObjectClass","geometryName",sizeof(geometry),geometry,"");
		GetODFString(file,"GameObjectClass","collisionName",sizeof(collision),collision,"");
		GetODFFloat(file,"GameObjectClass","geometryScale",&geometryScale,1.0f);
		GetODFFloat(file,"GameObjectClass","collisionScale",&collisionScale,1.0f);
		GetODFString(file,"VrvWreck","box",sizeof(pieceBox),pieceBox,"");
		CloseODF(file);
	}
	// A wreck's piece names its own bounds (mesh units; its mesh keeps the
	// whole craft's box, RuntimeFx.h ProjectWreckPieces).
	float b[6];
	if(pieceBox[0] && sscanf_s(pieceBox,"%f %f %f %f %f %f",&b[0],&b[1],&b[2],&b[3],&b[4],&b[5])==6 && b[3]>0 && b[4]>0 && b[5]>0 &&
		geometryScale>0 && geometryScale<1000) {
		box.frame=Identity();
		box.frame.posit=Scale(Vector(b[0],b[1],b[2]),geometryScale);
		box.half=Scale(Vector(b[3],b[4],b[5]),geometryScale);
		VrvLog("Wreck box: %s from its piece bounds, half-extents %.2f %.2f %.2f",cfg,box.half.x,box.half.y,box.half.z);
		return g_Boxes.emplace(cfg,box).first->second;
	}
	std::string mesh=collision[0]?collision:geometry;
	const auto dot=mesh.find_last_of('.');if(dot!=std::string::npos) mesh.resize(dot);mesh+=".msh";
	size_t length=0;LoadFile(mesh.c_str(),NULL,length);
	bool loaded=false;
	if(length && length<=64u*1024u*1024u) {
		std::vector<char> bytes(length);
		if(LoadFile(mesh.c_str(),bytes.data(),length) && length<=bytes.size())
			loaded=ReadBox(bytes.data(),length,collision[0]?collisionScale:geometryScale,box);
	}
	if(!loaded) VrvLog("Wreck: %s has no supported mesh bounds (%s); using fallback box",cfg,mesh.c_str());
	else VrvLog("Wreck box: %s from %s, half-extents %.2f %.2f %.2f",cfg,mesh.c_str(),box.half.x,box.half.y,box.half.z);
	return g_Boxes.emplace(cfg,box).first->second;
}

// GetOmega/SetOmega hold the spin in the model's own axes, and the engine
// turns the model the other way round from the right-hand rule of Cross():
// a positive x spin lifts the front (seen in the game, VRV_SCENARIO=wreck).
// The solver works with world-axis right-hand spin.
Vector OmegaToWorld(const Matrix &Pose, const Vector &Omega) { return vrv::wreck::Scale(vrv::wreck::Rotate(Pose, Omega), -1.0f); }
Vector OmegaFromWorld(const Matrix &Pose, const Vector &Omega) { return vrv::wreck::Scale(vrv::wreck::Unrotate(Pose, Omega), -1.0f); }

// The 26 points of the box that meet the ground: corners, edge middles and
// face middles (index 13 is the centre), in model space.
Vector BoxPoint(const vrv::wreck::Box &Box, int Index)
{
	using namespace vrv::wreck;
	const float sx = (float)(Index % 3 - 1), sy = (float)((Index / 3) % 3 - 1), sz = (float)(Index / 9 - 1);
	return Add(Box.frame.posit, Rotate(Box.frame, Vector(sx * Box.half.x, sy * Box.half.y, sz * Box.half.z)));
}

// Terrain height and unit normal under a point.
float Ground(const Vector &Point, Vector &Normal)
{
	float floor = 0.0f;
	Normal = Vector(0.0f, 1.0f, 0.0f);
	if(!TerrainGetHeightAndNormal(Point, floor, Normal, false))
	{
		floor = TerrainFindFloor(Point.x, Point.z);
		Normal = Vector(0.0f, 1.0f, 0.0f);
	}
	const float length = Length(Normal);
	Normal = (length > 0.001f) ? vrv::wreck::Scale(Normal, 1.0f / length) : Vector(0.0f, 1.0f, 0.0f);
	return floor;
}

// How far the box's lowest point is under the terrain at this pose.
float BoxPenetration(const vrv::wreck::Box& box,const Matrix& pose)
{
	using namespace vrv::wreck;
	float depth=0;
	for(int i=0;i<27;++i) {
		if(i==13) continue;
		const Vector p=Add(pose.posit,Rotate(pose,BoxPoint(box,i)));
		Vector normal;
		const float d=Ground(p,normal)-p.y;if(d>depth) depth=d;
	}
	return depth;
}

// Push the box at lever (from its centre) with impulse J (unit mass).
void Push(const vrv::wreck::Box &Box, const Matrix &Pose, const Vector &Lever, const Vector &J, Vector &Vel, Vector &Omega)
{
	using namespace vrv::wreck;
	Vel = Add(Vel, J);
	Omega = Add(Omega, InverseInertia(Box, Pose, Cross(Lever, J)));
}

// Speed change of the point at lever along Dir per unit impulse along Dir.
float Response(const vrv::wreck::Box &Box, const Matrix &Pose, const Vector &Lever, const Vector &Dir)
{
	using namespace vrv::wreck;
	return 1.0f + Dot(Dir, Cross(InverseInertia(Box, Pose, Cross(Lever, Dir)), Lever));
}

// No private trajectory state: the engine saves/converts each object's pose,
// velocity and spin. Rediscovering wrecks also covers a save or network join.
// The wreck is a solid box of the model's size: every point that would
// reach the ground this tick gets a normal push (bounce or rest) and
// friction, which turn its fall and slide into spin. Returns how high the
// lowest point is above the ground.
float MoveWreck(Handle h,const vrv::wreck::Box& box)
{
	using namespace vrv::wreck;
	const float dt = 1.0f / (float)g_TPS;
	Matrix pose;GetPosition(h,pose);
	// The engine moves and turns the model's origin; the box turns about its
	// centre, whose velocity is the origin's plus the spin around the offset.
	const Vector offset=Rotate(pose,box.frame.posit);
	Vector omega=OmegaToWorld(pose,GetOmega(h));
	Vector vel=Add(GetVelocity(h),Cross(omega,offset));
	vel.y -= g_Gravity * dt;
	const Vector centre=Add(pose.posit,offset);
	Contact contacts[26];
	int count=0;
	float lowest=1.0e6f,sink=0.0f;
	for(int i=0;i<27;++i) {
		if(i==13) continue;
		const Vector lever=Sub(Rotate(pose,BoxPoint(box,i)),offset);
		const Vector p=Add(centre,lever);
		Vector normal;
		const float floor=Ground(p,normal);
		if(p.y-floor<lowest) lowest=p.y-floor;
		if(floor-p.y>sink) sink=floor-p.y;
		// Distance from the local ground plane, now and after this tick.
		const float gap=(p.y-floor)*normal.y;
		const float closing=Dot(Add(vel,Cross(omega,lever)),normal);
		if(gap+closing*dt>=0.0f) continue;
		Contact &C=contacts[count++];
		C.lever=lever;C.normal=normal;C.friction=Vector(0.0f,0.0f,0.0f);C.push=0.0f;
		C.response=Response(box,pose,lever,normal);
		// A hard hit bounces; anything slower may only close the gap.
		// (Speed from this tick's gravity alone never bounces a resting box.)
		C.target=(closing< -kMIN_BOUNCE-2.0f*g_Gravity*dt)?-kBOUNCE*closing:-((gap>0.0f)?gap:0.0f)/dt;
	}
	// On its end, a long box tips over toward where its top leans (straight
	// up, over its next axis): seen in play, Scion wrecks stood like stakes.
	if(count) {
		const Vector axes[3]={Rotate(pose,box.frame.right),Rotate(pose,box.frame.up),Rotate(pose,box.frame.front)};
		const float half[3]={box.half.x,box.half.y,box.half.z};
		int longest=0;for(int i=1;i<3;++i) if(half[i]>half[longest]) longest=i;
		const float wide=(half[(longest+1)%3]>half[(longest+2)%3])?half[(longest+1)%3]:half[(longest+2)%3];
		const Vector axis=axes[longest];
		if((half[longest]>kSTAND_RATIO*wide)&&(fabsf(axis.y)>kSTAND_COS)) {
			Vector lean=Scale(Vector(axis.x,0.0f,axis.z),(axis.y>0.0f)?1.0f:-1.0f);
			if(Length(lean)<0.02f) lean=Vector(axes[(longest+1)%3].x,0.0f,axes[(longest+1)%3].z);
			const float size=Length(lean);
			if(size>0.0001f) omega=Add(omega,Scale(Cross(Vector(0.0f,1.0f,0.0f),Scale(lean,1.0f/size)),kTOPPLE*dt));
		}
	}
	for(int pass=0;(pass<kPASSES)&&count;++pass) for(int i=0;i<count;++i) {
		Contact &C=contacts[i];
		// The ground only pushes: the sum of this point's pushes stays >= 0.
		const float closing=Dot(Add(vel,Cross(omega,C.lever)),C.normal);
		float push=C.push+(C.target-closing)/C.response;
		if(push<0.0f) push=0.0f;
		Push(box,pose,C.lever,Scale(C.normal,push-C.push),vel,omega);
		C.push=push;
		// Friction against this point's slide, at most kFRICTION times its push.
		const Vector point=Add(vel,Cross(omega,C.lever));
		const Vector slide=Sub(point,Scale(C.normal,Dot(point,C.normal)));
		const float speed=Length(slide);
		if(speed<0.0001f) continue;
		const Vector tangent=Scale(slide,1.0f/speed);
		Vector friction=Add(C.friction,Scale(tangent,-speed/Response(box,pose,C.lever,tangent)));
		const float limit=kFRICTION*C.push,size=Length(friction);
		if(size>limit) friction=Scale(friction,(size>0.0f)?limit/size:0.0f);
		Push(box,pose,C.lever,Sub(friction,C.friction),vel,omega);
		C.friction=friction;
	}
	if(count) omega=Scale(omega,expf(-kCONTACT_SPIN_DAMP*dt));
	const Vector originVel=Sub(vel,Cross(omega,offset));
	// Lift the box out of the ground, and out of where the engine's next
	// step would turn a long nose or wing into it.
	const float ahead=BoxPenetration(box,Predict(pose,originVel,omega,dt));
	const float lift=(ahead>sink)?ahead:sink;
	if(lift>0.0f) {pose.posit.y+=lift;SetPosition(h,pose);}
	if(count) SetOmega(h,OmegaFromWorld(pose,omega));
	SetVelocity(h,originVel);
	return lowest;
}
}

const vrv::wreck::Box &ClassicWreckBox(const char *cfg)
{
	return WreckBox(cfg);
}

// The dead craft a wreck was already tried for (ObjectKilled, or the removal
// below), so that one death makes one wreck.
static Handle g_Handled[64];
static int g_HandledNext = 0;
static bool Handled(Handle h)
{
	for(int i = 0; i < 64; ++i)
		if(g_Handled[i] == h)
			return true;
	g_Handled[g_HandledNext] = h;
	g_HandledNext = (g_HandledNext + 1) % 64;
	return false;
}
// Why a dead craft got no wreck, once per kind and reason in VRV.log.
static void SayOnce(const char *cfg, const char *why)
{
	static char said[48][96];
	static int saying = 0;
	char key[96];
	sprintf_s(key, "%s %s", cfg, why);
	for(int i = 0; i < saying; ++i)
		if(strcmp(said[i], key) == 0)
			return;
	if(saying < 48)
		strcpy_s(said[saying++], key);
	VrvLog("Wreck: %s", key);
}

void InitClassicWrecks(void)
{
	EnableHighTPS(g_TPS);
	if(g_TPS <= 0) g_TPS = 20;
	g_Gravity = 12.5f;
	const char *trn = GetMapTRNFilename();
	if(trn && trn[0] && OpenODF(trn))
	{
		GetODFFloat(trn, "World", "Gravity", &g_Gravity, 12.5f);
		CloseODF(trn);
	}
	if(!(g_Gravity >= 0.0f && g_Gravity <= 1000.0f)) g_Gravity = 12.5f;
	g_Tracked = 0; // telemetry only; simulation is reconstructed from the world
	g_CorpseCount = 0;
	g_Boxes.clear(); // asset metadata, reconstructed after load/join
	g_Echoes = 0;
	g_LastEcho = -100.0f;
	g_Blows.clear();
	g_SplitPlans = 0;
	memset(g_Handled, 0, sizeof(g_Handled)); // handles are the mission's own
	g_HandledNext = 0;
}

void NoteClassicWreckGone(Handle h)
{
	if(GetCurWorld() != 0)
		return;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg))
		return;
	if(_strnicmp(cfg, "vrv_wreck_", 10) != 0)
	{
		// A craft that died without the game calling ObjectKilled for it
		// (seen in play: service trucks left no wreck) gets its wreck as it
		// is removed.
		if(IsCraftButNotPerson(h) && (GetCurHealth(h) <= 0) && !Handled(h))
		{
			SayOnce(cfg, "died without ObjectKilled: wreck from its removal");
			SpawnClassicWreck(h);
		}
		return;
	}
	Vector where(0.0f, 0.0f, 0.0f);
	GetPosition(h, where);
	QueueEcho(where);
}

void SetWorldAndWreckGravity(float Gravity)
{
	g_Gravity = Gravity;
	SetGravity(Gravity);
}

void NoteWreckBlow(int World, Handle Victim, Handle Owner, Handle Source, float Damage)
{
	if((World != 0) || !(Damage > 0.0f) || !IsCraftButNotPerson(Victim))
		return;
	char cfg[64] = "";
	if(!GetObjInfo(Victim, Get_CFG, cfg) || !cfg[0])
		return;
	LastBlow &L = g_Blows[Victim];
	const float now = (float)GetTime();
	if((L.burst <= 0.0f) || (now - L.since > kBURST_SECONDS))
	{
		L.since = now;
		L.burst = 0.0f;
	}
	L.burst += Damage;
	const long hull = GetMaxHealth(Victim);
	L.blow.power = (hull > 0) ? L.burst / (float)hull : 0.0f;
	L.blow.known = false;
	L.time = now;
	L.from = "nowhere";
	// It struck the side that faces what dealt it: the damaging object, else
	// its owner.
	Handle from = 0;
	if(Source && (Source != Victim) && IsAround(Source)) { from = Source; L.from = "source"; }
	else if(Owner && (Owner != Victim) && IsAround(Owner)) { from = Owner; L.from = "owner"; }
	if(!from)
		return;
	using namespace vrv::wreck;
	const Box &box = WreckBox(cfg);
	Matrix pose;
	GetPosition(Victim, pose);
	Vector at(0.0f, 0.0f, 0.0f);
	GetPosition(from, at);
	const Vector local = Unrotate(box.frame, Unrotate(pose, Sub(at, Add(pose.posit, Rotate(pose, box.frame.posit)))));
	const float point[3] = { local.x, local.y, local.z }, half[3] = { box.half.x, box.half.y, box.half.z };
	L.blow.known = vrv::split::StruckAt(point, half, L.blow.at);
}

// Whether and how a dead craft's wreck splits (WreckSplit.h), from its
// killing blow and three lockstep random numbers, written to VRV.log.
static vrv::split::Plan PlanSplit(Handle Dead, const char *Cfg, const char *Odf)
{
	vrv::split::Blow blow = { 0.0f, { 0.0f, 0.0f, 0.0f }, false };
	const char *from = "no blow";
	const auto found = g_Blows.find(Dead);
	if(found != g_Blows.end())
	{
		from = "an old blow";
		if((float)GetTime() - found->second.time <= kBLOW_SECONDS)
		{
			blow = found->second.blow;
			from = found->second.from;
		}
		g_Blows.erase(found);
	}
	const vrv::wreck::Box &box = WreckBox(Cfg);
	const float half[3] = { box.half.x, box.half.y, box.half.z };
	const float r1 = GetRandomFloat(1.0f);
	const float r2 = GetRandomFloat(1.0f);
	const float r3 = GetRandomFloat(1.0f);
	const vrv::split::Plan plan = vrv::split::Decide(blow, half, r1, r2, r3, vrv::split::DefaultRules());
	if(g_SplitPlans < kSPLIT_LOGGED)
	{
		++g_SplitPlans;
		char what[64] = "stays whole";
		static const char *const kEnds[2] = { "back", "front" };
		static const char *const kThirds[3] = { "back", "middle", "front" };
		if(plan.kind == vrv::split::LONG)
			sprintf_s(what, "two, cut at %.2f, the %s broken off", vrv::split::kLongCuts[plan.cut], kEnds[plan.broken]);
		else if(plan.kind == vrv::split::THIRDS)
			sprintf_s(what, "three, the %s piece struck", kThirds[plan.broken]);
		VrvLog("Wreck split: %s %s, kick %.1f m/s (blow %.2f of the hull, place from %s: %.2f %.2f %.2f)", Odf, what, plan.kick,
			blow.power, from, blow.at[0], blow.at[1], blow.at[2]);
	}
	return plan;
}

// A split wreck: its pieces (RuntimeFx.h ProjectWreckPieces: <stem><code>)
// where the craft was, each thrown as a wreck is, and pushed apart along
// the hull's long axis, the broken-off piece hardest. False when a piece is
// missing (the wreck then lands whole).
static bool SpawnPieces(Handle Dead, const char *Odf, const char *Stem, const vrv::split::Plan &Plan, const Matrix &Pose)
{
	using namespace vrv::wreck;
	static const char *const kBack[3] = { "b25", "b50", "b75" }, *const kFront[3] = { "f75", "f50", "f25" };
	const char *codes[3] = { NULL, NULL, NULL };
	float push[3] = { 0.0f, 0.0f, 0.0f }; // along the axis, times the kick
	int count = 0;
	if(Plan.kind == vrv::split::THIRDS)
	{
		codes[0] = "b25"; codes[1] = "m50"; codes[2] = "f25";
		push[0] = -1.0f; push[1] = 0.0f; push[2] = 1.0f;
		count = 3;
	}
	else
	{
		codes[0] = kBack[Plan.cut]; codes[1] = kFront[Plan.cut];
		push[0] = (Plan.broken == 0) ? -1.0f : -0.5f;
		push[1] = (Plan.broken == 1) ? 1.0f : 0.5f;
		count = 2;
	}
	char names[3][64];
	for(int i = 0; i < count; ++i)
	{
		char file[96];
		sprintf_s(names[i], "%s%s", Stem, codes[i]);
		sprintf_s(file, "%s.odf", names[i]);
		if(!DoesFileExist(file))
		{
			SayOnce(names[i], "is a missing piece: the wreck lands whole");
			return false;
		}
	}
	// The cut axis: the whole wreck's box's long one, as the craft is turned.
	const Box &box = WreckBox(Odf);
	const Vector axis = Rotate(Pose, (box.half.x > box.half.z) ? box.frame.right : box.frame.front);
	const Vector own = GetVelocity(Dead);
	const Vector up(0.0f, Between(kUP_MIN, kUP_MAX), 0.0f);
	for(int i = 0; i < count; ++i)
	{
		const Handle piece = BuildObject(names[i], GetTeamNum(Dead), Pose.posit);
		if(piece == 0)
		{
			SayOnce(names[i], "could not be built");
			continue;
		}
		Matrix pose = Pose;
		SetPosition(piece, pose);
		const Vector throwOut = Add(Add(Scale(own, kINHERIT), up), Add(Vector(Between(-kSIDE, kSIDE), 0.0f, Between(-kSIDE, kSIDE)),
			Scale(axis, push[i] * Plan.kick)));
		const Vector spin(Spin(), Spin(), Spin());
		SetVelocity(piece, throwOut);
		SetOmega(piece, spin);
		if(g_Tracked < kTRACKED)
		{
			Track &T = g_Track[g_Tracked++];
			T.h = piece;
			T.born = T.next = (float)GetTime();
			strcpy_s(T.odf, names[i]);
			VrvLog("Wreck: piece %s thrown at %.1f m/s, spin %.1f", names[i], Length(throwOut), Length(spin));
		}
	}
	SayOnce(Odf, "split");
	return true;
}

void NoteKindsBeforeMount(void)
{
	g_Premounted.clear();
	size_t all = 0;
	GetAllGameObjectHandles(all, NULL);
	std::vector<Handle> handles(all);
	if(all && GetAllGameObjectHandles(all, handles.data()))
		for(size_t i = 0; i < all; ++i)
		{
			char cfg[64] = "";
			if(!GetObjInfo(handles[i], Get_CFG, cfg) || !cfg[0]) continue;
			if(char *colon = strchr(cfg, ':'))
				*colon = '\0';
			if(std::find(g_Premounted.begin(), g_Premounted.end(), cfg) == g_Premounted.end())
				g_Premounted.push_back(cfg);
		}
	std::string kinds;
	for(const auto &kind : g_Premounted)
		kinds += (kinds.empty() ? "" : " ") + kind;
	VrvLog("Wreck: kinds made before VRV's files were mounted: %s", kinds.empty() ? "none" : kinds.c_str());
}

void SpawnClassicWreck(Handle Dead)
{
	if(GetCurWorld() != 0)
		return;
	Handled(Dead);
	char cfg[64] = "";
	if(!GetObjInfo(Dead, Get_CFG, cfg) || !cfg[0])
		return;
	if(char *colon = strchr(cfg, ':'))
		*colon = '\0'; // "ivscout_vsr:1": the craft's own ODF
	// The craft names its wreck ([VrvWreck] odf, RuntimeFx.h ProjectWrecks).
	// Without the line it is no craft with a wreck (a walker, a building, a
	// person, a craft VRV did not project, a game without the projection)
	// and dies as the game makes it: a craft says so once per kind.
	char odf[64] = "", file[96] = "";
	sprintf_s(file, "%s.odf", cfg);
	if(OpenODF(file))
	{
		GetODFString(file, "VrvWreck", "odf", sizeof(odf), odf, "");
		CloseODF(file);
	}
	if(!odf[0])
	{
		if(IsCraftButNotPerson(Dead))
			SayOnce(cfg, "has no wreck");
		return;
	}
	// Its class came before VRV's files: the game's crash model falls
	// already, a wreck beside it would be a second craft.
	if(!IsNetworkOn() && std::find(g_Premounted.begin(), g_Premounted.end(), cfg) != g_Premounted.end())
	{
		SayOnce(cfg, "was made before VRV's files were mounted: the game's own crash");
		return;
	}
	sprintf_s(file, "%s.odf", odf);
	if(!DoesFileExist(file))
	{
		SayOnce(cfg, "names a wreck that is not there");
		return;
	}
	Vector pos(0.0f, 0.0f, 0.0f);
	GetPosition2(Dead, pos);
	if((pos.x == 0.0f) && (pos.y == 0.0f) && (pos.z == 0.0f))
	{
		SayOnce(cfg, "has no position at its death");
		return;
	}
	int tier = 1;
	char stem[64] = "";
	if(OpenODF(file))
	{
		GetODFInt(file, "VrvWreck", "tier", &tier, 1);
		GetODFString(file, "VrvWreck", "pieces", sizeof(stem), stem, "");
		CloseODF(file);
	}
	Matrix pose;
	GetPosition2(Dead, pose);
	if(g_CorpseCount < kTRACKED)
	{
		Corpse &C = g_Corpses[g_CorpseCount++];
		C.h = Dead;
		C.died = C.seen = (float)GetTime();
		strcpy_s(C.cfg, cfg);
		C.at = pose.posit;
		C.looks = 0;
	}
	const vrv::split::Plan plan = PlanSplit(Dead, cfg, odf);
	if((plan.kind != vrv::split::WHOLE) && stem[0] && SpawnPieces(Dead, odf, stem, plan, pose))
		return;
	const Handle wreck = BuildObject(odf, GetTeamNum(Dead), pos);
	if(wreck == 0)
	{
		SayOnce(odf, "could not be built");
		return;
	}
	// Every kind's first wreck, past the three followed in detail below.
	SayOnce(odf, "built");
	SetPosition(wreck, pose);
	const Vector own = GetVelocity(Dead);
	Vector throwOut(own.x * kINHERIT + Between(-kSIDE, kSIDE), own.y * kINHERIT + Between(kUP_MIN, kUP_MAX),
		own.z * kINHERIT + Between(-kSIDE, kSIDE));
	Vector spin(Spin(), Spin(), Spin());
	if(tier >= 2)
	{
		// A heavy hull goes over: moving, toward where it drove (it flips
		// end over end); standing, onto a side. Its top turns that way.
		const float flat = sqrtf(own.x * own.x + own.z * own.z);
		Vector toward;
		if(flat > kFLIP_SPEED)
			toward = Vector(own.x / flat, 0.0f, own.z / flat);
		else
		{
			const float side = (GetRandomFloat(1.0f) < 0.5f) ? -1.0f : 1.0f;
			const float across = sqrtf(pose.right.x * pose.right.x + pose.right.z * pose.right.z);
			toward = (across > 0.01f) ? Vector(side * pose.right.x / across, 0.0f, side * pose.right.z / across) : Vector(side, 0.0f, 0.0f);
		}
		throwOut = vrv::wreck::Add(throwOut, Vector(toward.x * kTRACKED_PUSH, Between(kTRACKED_UP_MIN, kTRACKED_UP_MAX),
			toward.z * kTRACKED_PUSH));
		const float turn = Between(kTRACKED_TURN_MIN, kTRACKED_TURN_MAX);
		spin = OmegaFromWorld(pose, vrv::wreck::Scale(vrv::wreck::Cross(Vector(0.0f, 1.0f, 0.0f), toward), turn));
		spin.y += Between(-0.5f, 0.5f);
	}
	SetVelocity(wreck, throwOut);
	SetOmega(wreck, spin);
	if(g_Tracked < kTRACKED)
	{
		Track &T = g_Track[g_Tracked++];
		T.h = wreck;
		T.born = T.next = (float)GetTime();
		strcpy_s(T.odf, odf);
		VrvLog("Wreck: %s (weight %d) at (%.0f, %.0f) thrown at %.1f m/s (craft %.1f m/s), spin %.1f, team %d (craft %d, perceived %d)",
			odf, tier, pos.x, pos.z, Length(throwOut), Length(own), Length(spin), GetTeamNum(wreck), GetTeamNum(Dead), GetPerceivedTeam(wreck));
	}
}

void UpdateClassicWrecks(void)
{
	if(GetCurWorld() != 0)
		return;
	PlayEchoes();
	const float now = (float)GetTime();
	for(auto it = g_Blows.begin(); it != g_Blows.end();)
		it = (now - it->second.time > kBLOW_SECONDS) ? g_Blows.erase(it) : std::next(it);
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	std::vector<Handle> handles(count);
	if(count && GetAllGameObjectHandles(count, handles.data()))
		for(size_t i = 0; i < count; ++i)
		{
			char cfg[64] = "";
			if(!GetObjInfo(handles[i], Get_CFG, cfg) || (_strnicmp(cfg, "vrv_wreck_", 10) != 0))
				continue;
			const float lowest = MoveWreck(handles[i], WreckBox(cfg));
			for(int t = 0; t < g_Tracked; ++t)
			{
				Track &T = g_Track[t];
				if((T.h != handles[i]) || (now < T.next))
					continue;
				VrvLog("Wreck: %s %.1f s: lowest point %.2f m above the ground, %.1f m/s, spin %.1f", T.odf, now - T.born,
					lowest, Length(GetVelocity(T.h)), Length(GetOmega(T.h)));
				T.next = now + kSAMPLE_SECONDS;
			}
		}
	for(int i = 0; i < g_CorpseCount; ++i)
	{
		// What is there 0.2 s and 1 s after a death, within 20 m.
		Corpse &C = g_Corpses[i];
		if((C.looks < 2) && (now - C.died >= (C.looks ? 1.0f : 0.2f)))
		{
			++C.looks;
			size_t all = 0;
			GetAllGameObjectHandles(all, NULL);
			std::vector<Handle> near(all);
			std::string seen;
			if(all && GetAllGameObjectHandles(all, near.data()))
				for(size_t k = 0; k < all; ++k)
				{
					Vector p(0.0f, 0.0f, 0.0f);
					GetPosition(near[k], p);
					char what[64] = "";
					if((Length(Vector(p.x - C.at.x, p.y - C.at.y, p.z - C.at.z)) > 20.0f) || !GetObjInfo(near[k], Get_CFG, what)) continue;
					seen += std::string(seen.empty() ? "" : ", ") + what;
				}
			VrvLog("Wreck: %.1f s after %s died, within 20 m: %s", now - C.died, C.cfg, seen.empty() ? "nothing" : seen.c_str());
		}
		if(C.h == 0)
			continue;
		if(IsAround(C.h))
		{
			if(now - C.seen >= kSAMPLE_SECONDS)
			{
				Vector p(0.0f, 0.0f, 0.0f), n;
				GetPosition(C.h, p);
				VrvLog("Wreck: dead %s still there %.1f s after its death, %.2f m above the ground, %.1f m/s", C.cfg, now - C.died,
					p.y - Ground(p, n), Length(GetVelocity(C.h)));
				C.seen = now;
			}
		}
		else
		{
			VrvLog("Wreck: dead %s gone %.1f s after its death", C.cfg, now - C.died);
			C.h = 0;
		}
	}
	for(int i = 0; i < g_Tracked; ++i)
	{
		Track &T = g_Track[i];
		if(T.h == 0)
			continue;
		if(!IsAround(T.h))
		{
			VrvLog("Wreck: %s gone after %.1f s", T.odf, now - T.born);
			T.h = 0;
		}
		else if(now - T.born > kTRACK_SECONDS)
			T.h = 0;
	}
}
