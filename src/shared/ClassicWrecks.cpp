#include "ClassicWrecks.h"
#include "ExplosionWave.h"
#include "HostPolicy.h"
#include "VrvLog.h"
#include "WreckBox.h"
#include <ctype.h>
// EngineApi.cpp: GetVelocity and GetOmega read 0 for a craft in ObjectKilled.
bool Vrv185GetDyingMotion(Handle h, Vector &Velocity, Vector &Omega);
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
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
// The killing blow pushes the wreck away from its killer (T-669): m/s, a heavy
// hull's part of that, and how steeply it may push down (a shot from above would
// only bounce it off the ground). Nothing but the game's own state goes into a
// throw: ObjectKilled comes a turn after the hit (0.05 s, 12 of 12), so a record
// kept from the damage hook would differ on a machine that joined in between.
const float kPUSH = 7.0f, kPUSH_HEAVY = 0.5f, kPUSH_MAX_DOWN = 0.2f;
int g_TPS = 20;
float g_Gravity = 12.5f;
// Telemetry: the first few wrecks, twice a second, for their first seconds.
const int kTRACKED = 3;
const float kSAMPLE_SECONDS = 0.5f, kTRACK_SECONDS = 5.0f;

struct Track { Handle h; float born, next; char odf[64]; };
Track g_Track[kTRACKED];
int g_Tracked = 0;
int g_ThrowLogs = 0;
const int kTHROW_LOGS = 12;
// T-835: a few knocks per mission in VRV.log, at most one a second.
int g_BumpLogs = 0;
float g_BumpLogAt = -1.0f;
const int kBUMP_LOGS = 24;

// One point of the box touching the ground, for the impulse solver.
struct Contact { Vector lever, normal, friction; float target, response, push; };

// An explosion's sound wave (ExplosionWave.h, T-491): a craft's death, a
// building's and a wreck's end send out a front at the speed of sound; when
// it reaches the camera a pressure wave (sound/vrv_blast_wave*.wav) or, past
// the game's own hearing, a deep rumble (vrv_far_boom*.wav, both from
// tools/New-DistantBoom.py) plays from its side, Doppler shifted, and keeps
// its side and pitch while the camera turns and moves. Local sound only:
// never game state, never saved.
const int kWAVES = 24;
const float kWAVE_GAP = 0.0f;
struct Wave {
	float emitted, volume, tone, heard, cueDistance, nextCueLog, cueTotal, cueConsumed, cueLastTime, echoDelay;
	Vector where, source, passageOrigin, passageDirection, terrainNormal;
	vrv::wave::Signature sig;
	vrv::wave::Band band;
	char what[40];
	DLLAudioHandle sound, cue, echoCue;
	int cueSlot, echoSlot;
	bool isCraft, echoStarted;
};
Wave g_Wave[kWAVES];
int g_Waves = 0, g_WaveVariant = 0;
unsigned g_WaveOrdinal = 0;
float g_LastWave = -100.0f, g_CameraTime = -1.0f;
Vector g_Camera(0.0f, 0.0f, 0.0f), g_CameraVelocity(0.0f, 0.0f, 0.0f);
static bool g_MissingCueLogged = false;
static int g_PassSlot = 0;
static vrv::wave::Tuning g_WaveTuning = vrv::wave::DefaultTuning();
static bool g_EchoVoicesEnabled = false;

float Ground(const Vector &Point, Vector &Normal);

int PickFreePassSlot(void)
{
	using vrv::wave::kCLASSIC_SLOTS;
	for(int step = 0; step < kCLASSIC_SLOTS; ++step)
	{
		const int cand = (g_PassSlot + step) % kCLASSIC_SLOTS;
		bool busy = false;
		for(int i = 0; i < g_Waves; ++i)
			if((g_Wave[i].cue && g_Wave[i].cueSlot == cand) || (g_Wave[i].echoCue && g_Wave[i].echoSlot == cand)) { busy = true; break; }
		if(!busy)
		{
			g_PassSlot = (cand + 1) % kCLASSIC_SLOTS;
			return cand;
		}
	}
	const int fallback = g_PassSlot % kCLASSIC_SLOTS;
	g_PassSlot = (fallback + 1) % kCLASSIC_SLOTS;
	return fallback;
}

struct PassageMix { float pan, rate, volume, fade; };
PassageMix MixPassage(const Wave &W, float Now, const Vector &Camera, const Vector &Direction, float Progress = 0.0f)
{
	using namespace vrv::wave;
	const float age = (Now > W.heard && W.heard >= 0.0f) ? (Now - W.heard) : 0.0f;
	const float passSpeed = kPASS_SPEED * g_WaveTuning.speed;
	const float along = PassageOffset(age, g_WaveTuning.speed);
	const Vector offset(W.passageOrigin.x + W.passageDirection.x * along - Camera.x,
		W.passageOrigin.y + W.passageDirection.y * along - Camera.y,
		W.passageOrigin.z + W.passageDirection.z * along - Camera.z);
	const float range = Distance(offset.x, offset.y, offset.z), unit = range > 0.001f ? range : 1.0f;
	const float rawShift = Doppler(offset.x / unit, offset.y / unit, offset.z / unit,
		-W.passageDirection.x * passSpeed, -W.passageDirection.y * passSpeed, -W.passageDirection.z * passSpeed,
		g_CameraVelocity.x, g_CameraVelocity.y, g_CameraVelocity.z);
	const float shift = ScaleShift(rawShift, g_WaveTuning.shift);
	// T-525: per-explosion base pitch + unclipped multi-path wah-wah pitch modulation
	const float wah = PassageWah(W.sig, age, g_WaveTuning.wah);
	float rate = kCLASSIC_RATE * W.sig.pitch * g_WaveTuning.pitch * shift * wah;
	if(rate < 4000.0f) rate = 4000.0f;
	if(rate > kMAX_RATE) rate = kMAX_RATE;
	const float fade = PassageFade(age, Progress);
	const float shimmer = 1.0f + 0.8f * (wah - 1.0f);
	float volume = PassageVolume(W.cueDistance, range) * (shimmer > 0.5f ? shimmer : 0.5f) * fade * g_WaveTuning.volume;
	if(volume < 0.0f) volume = 0.0f;
	if(volume > 1.0f) volume = 1.0f;
	return {Pan(Direction.x, Direction.z, offset.x, offset.z), rate, volume, fade};
}

PassageMix MixTerrainEcho(const Wave &W, float Now, const Vector &Camera, const Vector &Direction, float Progress = 0.0f)
{
	using namespace vrv::wave;
	const float echoNow = (Now > W.heard + W.echoDelay) ? (Now - W.echoDelay) : W.heard;
	PassageMix mix = MixPassage(W, echoNow, Camera, Direction, Progress);
	const float normalPan = Pan(Direction.x, Direction.z, W.terrainNormal.x, W.terrainNormal.z);
	float pan = -0.62f * mix.pan + 0.38f * normalPan;
	if(pan < -kPAN) pan = -kPAN;
	if(pan > kPAN) pan = kPAN;
	float rate = mix.rate * 0.84f;
	if(rate < 4000.0f) rate = 4000.0f;
	float volume = mix.volume * 0.48f * g_WaveTuning.reflection;
	if(volume < 0.0f) volume = 0.0f;
	if(volume > 1.0f) volume = 1.0f;
	return {pan, rate, volume, mix.fade};
}
// Kinds the game made before VRV's files were mounted (NoteKindsBeforeMount).
std::vector<std::string> g_Premounted;

float Between(float Low, float High) { return Low + GetRandomFloat(High - Low); }
float Spin(void) { const float s = Between(kSPIN_MIN, kSPIN_MAX); return (GetRandomFloat(1.0f) < 0.5f) ? -s : s; }
float Length(const Vector &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

// IsAudioPlaying takes its handle by reference and clears it whenever it
// answers "finished" - and in the frame right after StartAudio2D2 it can answer
// that before the voice has started mixing. Handing it the handle we mean to
// keep therefore kills the sound for good on that first answer. Ask a copy, and
// treat a sound with time left to run as still playing: an early false then
// costs nothing, while a real end still clears the handle.
bool StillPlaying(DLLAudioHandle &Handle)
{
	if(!Handle) return false;
	DLLAudioHandle probe = Handle;
	if(IsAudioPlaying(probe)) return true;
	if(GetAudioFileDuration(Handle) > 0.0f) return true;
	Handle = 0;
	return false;
}

// The explosion at Where (its source moving at Source) happens now.
void QueueWave(const Vector &Where, const Vector &Source, const char *What, bool IsCraft = true)
{
	using namespace vrv::wave;
	Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(camera, dir);
	const float distance = Distance(Where.x - camera.x, Where.y - camera.y, Where.z - camera.z);
	const Band band = BandFor(distance);
	if(distance > kFAR)
		return;
	if(g_Waves >= kWAVES)
	{
		int oldest = 0;
		for(int i = 1; i < g_Waves; ++i)
			if(g_Wave[i].emitted < g_Wave[oldest].emitted) oldest = i;
		if(g_Wave[oldest].sound) StopAudio(g_Wave[oldest].sound);
		if(g_Wave[oldest].cue) StopAudio(g_Wave[oldest].cue);
		if(g_Wave[oldest].echoCue) StopAudio(g_Wave[oldest].echoCue);
		g_Wave[oldest] = g_Wave[--g_Waves];
	}
	Wave &W = g_Wave[g_Waves++];
	W.emitted = (float)GetTime();
	W.volume = Volume(band, distance);
	W.tone = Tone(band, distance);
	W.where = Where;
	W.source = Source;
	W.sig = PassageSignature(++g_WaveOrdinal, Where.x, Where.y, Where.z, W.emitted);
	W.band = band;
	strncpy_s(W.what, What, _TRUNCATE);
	W.sound = 0;
	W.cue = 0;
	W.echoCue = 0;
	W.cueSlot = -1;
	W.echoSlot = -1;
	W.echoDelay = 0.06f;
	W.terrainNormal = Vector(0.0f, 1.0f, 0.0f);
	W.cueTotal = 0.0f;
	W.cueConsumed = 0.0f;
	W.cueLastTime = 0.0f;
	W.nextCueLog = 0.0f;
	W.heard = -1.0f;
	W.isCraft = IsCraft;
	W.echoStarted = false;
}

// Fronts that reach the camera start their sound, panned to where they came
// from; sounds that play follow the camera's turns and speed.
void PlayWaves(void)
{
	using namespace vrv::wave;
	const float now = (float)GetTime();
	Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(camera, dir);
	if(now > g_CameraTime)
	{
		if(g_CameraTime >= 0.0f)
			CameraVelocity(camera.x - g_Camera.x, camera.y - g_Camera.y, camera.z - g_Camera.z, now - g_CameraTime,
				g_CameraVelocity.x, g_CameraVelocity.y, g_CameraVelocity.z);
		g_Camera = camera;
		g_CameraTime = now;
	}
	for(int i = 0; i < g_Waves; )
	{
		Wave &W = g_Wave[i];
		const float tx = W.where.x - camera.x, ty = W.where.y - camera.y, tz = W.where.z - camera.z;
		const float distance = Distance(tx, ty, tz);
		if(W.heard < 0.0f && !Arrived(W.emitted, now, distance)) { ++i; continue; }
		const float to = (distance > 0.001f) ? distance : 1.0f;
		const float pan = Pan(dir.x, dir.z, tx, tz);
		const float doppler = Doppler(tx / to, ty / to, tz / to, W.source.x, W.source.y, W.source.z,
			g_CameraVelocity.x, g_CameraVelocity.y, g_CameraVelocity.z);
		const float rate = Rate(W.band, W.tone, doppler);
		if(W.heard >= 0.0f)
		{
			if(StillPlaying(W.sound)) {
				SetPan(W.sound, pan);
				SetRate(W.sound, rate);
			}
			const float age = now - W.heard;
			const float dt = (now > W.cueLastTime) ? (now - W.cueLastTime) : 0.0f;
			W.cueLastTime = now;
			const float progress = (W.cueTotal > 0.1f) ? (W.cueConsumed / W.cueTotal) : 0.0f;
			if(StillPlaying(W.cue)) {
				const auto cue = MixPassage(W, now, camera, dir, progress);
				W.cueConsumed += dt * (cue.rate / kCLASSIC_RATE);
				if(cue.fade <= 0.0005f) {
					SetVolume(W.cue, 0.0f, true);
					StopAudio(W.cue);
					W.cue = 0;
					W.cueSlot = -1;
				} else {
					SetPan(W.cue, cue.pan);
					SetRate(W.cue, cue.rate);
					SetVolume(W.cue, cue.volume, true);
					// T-1028: omit per-0.25s Blast passage sync log spam (554 NTFS flushes/match);
					// start (line 349) and missing-file (line 353) diagnostics stay intact.
				}
			} else {
				W.cueSlot = -1;
			}
			if(W.isCraft && g_EchoVoicesEnabled && !W.echoStarted && age >= W.echoDelay && age < kPASS_FADE_START &&
				g_WaveTuning.reflection > 0.01f && g_WaveTuning.volume > 0.001f)
			{
				W.echoStarted = true;
				const int echoSlot = PickFreePassSlot();
				char echoName[32];
				sprintf_s(echoName, "vrv_classic_pass_%d.wav", echoSlot);
				const char *useEcho = DoesFileExist(echoName) ? echoName : NULL;
				if(useEcho) {
					const auto echo = MixTerrainEcho(W, now, camera, dir, progress);
					W.echoCue = StartAudio2D2(useEcho, echo.volume, echo.pan, echo.rate, false, false, false, true);
					if(W.echoCue) W.echoSlot = echoSlot;
				}
			}
			if(StillPlaying(W.echoCue)) {
				const auto echo = MixTerrainEcho(W, now, camera, dir, progress);
				if(echo.fade <= 0.0005f) {
					SetVolume(W.echoCue, 0.0f, true);
					StopAudio(W.echoCue);
					W.echoCue = 0;
					W.echoSlot = -1;
				} else {
					SetPan(W.echoCue, echo.pan);
					SetRate(W.echoCue, echo.rate);
					SetVolume(W.echoCue, echo.volume, true);
				}
			} else {
				W.echoSlot = -1;
			}
			if(!W.sound && !W.cue && !W.echoCue) { W = g_Wave[--g_Waves]; continue; }
			++i;
			continue;
		}
		W.heard = now;
		W.cueDistance = distance;
		W.passageDirection = distance > 0.001f ? Vector(tx / distance, ty / distance, tz / distance) : Vector(0.0f, 0.0f, 1.0f);
		const float horizontal = sqrtf(W.passageDirection.x * W.passageDirection.x + W.passageDirection.z * W.passageDirection.z);
		const Vector side = horizontal > 0.001f ? Vector(W.passageDirection.z / horizontal, 0.0f, -W.passageDirection.x / horizontal) : Vector(1.0f, 0.0f, 0.0f);
		W.passageOrigin = Vector(camera.x + side.x * kPASS_OFFSET, camera.y, camera.z + side.z * kPASS_OFFSET);
		const Vector mid((W.where.x + camera.x) * 0.5f, (W.where.y + camera.y) * 0.5f, (W.where.z + camera.z) * 0.5f);
		const float midFloor = Ground(mid, W.terrainNormal);
		const float srcFloor = TerrainFindFloor(W.where.x, W.where.z), camFloor = TerrainFindFloor(camera.x, camera.z);
		const float terrainSlope = sqrtf(W.terrainNormal.x * W.terrainNormal.x + W.terrainNormal.z * W.terrainNormal.z);
		(void)midFloor;
		W.echoDelay = TerrainBounceDelay(distance, W.where.y - srcFloor, camera.y - camFloor, terrainSlope);
		const auto cue = MixPassage(W, now, camera, dir, 0.0f);
		// The copy exists only under VRV's runtime projection (WorkshopBootstrap).
		// Engine deduplicates 2D sounds by filename; pick an idle projected alias
		// (vrv_classic_pass_0.wav .. 23) for true concurrent polyphonic stacking (T-521/T-525).
		if(W.isCraft) {
			const int slot = PickFreePassSlot();
			char cueName[32];
			sprintf_s(cueName, "vrv_classic_pass_%d.wav", slot);
			const char *useSound = DoesFileExist(cueName) ? cueName : (DoesFileExist(kCLASSIC_SOUND) ? kCLASSIC_SOUND : NULL);
			if(useSound) {
				W.cue = StartAudio2D2(useSound, cue.volume, cue.pan, cue.rate, false, false, false, true);
				if(W.cue) {
					W.cueSlot = (useSound == cueName) ? slot : -1;
					const float total = GetAudioFileDuration(W.cue);
					W.cueTotal = (total > 0.1f) ? total : 1.666f;
					W.cueConsumed = 0.0f;
					W.cueLastTime = now;
					W.nextCueLog = 0.0f;
				}
				VrvLog("Blast passage: %s at %.0f m, %s, heard %.2f s later, pitch %.2f, wah %.1f rad/s, rate %.0f, handle %d",
					W.what, distance, useSound, now - W.emitted, W.sig.pitch, W.sig.wahRate, cue.rate, W.cue);
			} else if(!g_MissingCueLogged) {
				g_MissingCueLogged = true;
				VrvLog("Blast passage: no %s (no %s or no runtime projection), no passing cue", kCLASSIC_SOUND, kCLASSIC_SOURCE);
			}
		}
		// When classic cue is active, ordin_a is the sole sound and vrv_blast_wave is omitted (T-520).
		// Generic wave sound plays only if classic cue is missing or for far rumble.
		// Wrecks never play the classic cue or near blast wave (T-522, first explosion only).
		const bool isWreck = !_strnicmp(W.what, "vrv_wreck_", 10);
		if(W.band != NONE && (!isWreck || W.band == FAR) && (!W.cue || W.band == FAR)) {
			const char *const sound = (W.band == WAVE) ? (g_WaveVariant ? "vrv_blast_wave2.wav" : "vrv_blast_wave1.wav")
				: (g_WaveVariant ? "vrv_far_boom2.wav" : "vrv_far_boom1.wav");
			W.sound = StartAudio2D2(sound, W.volume, pan, rate, false, false, false, true);
			VrvLog("Wave: %s at %.0f m %s, heard %.2f s later (sound %.2f s), %s, volume %.2f, pan %.2f, doppler %.3f, rate %.0f",
			W.what, distance, Side(pan, Behind(dir.x, dir.z, tx, tz)), now - W.emitted, distance / kSOUND_SPEED,
			(W.band == WAVE) ? "wave" : "rumble", W.volume, pan, doppler, rate);
			g_WaveVariant ^= 1;
		}
		g_LastWave = now;
		if(W.sound || W.cue || W.echoCue) { ++i; continue; }
		W = g_Wave[--g_Waves];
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
	// Each key as the game takes it: from the ODF, else from the ODF its
	// classLabel names, on up. A variant (ivscout_vsr) names no mesh of its
	// own: read from the craft's ODF alone, every VSR craft had the fallback
	// box (VRV.log "has no supported mesh bounds (.msh)"), and its shield
	// glints and jet puffs missed its hull.
	bool haveGeometryScale=false,haveCollisionScale=false;
	for(int depth=0;depth<8;++depth) {
		if(!OpenODF(file)) break;
		if(!geometry[0]) GetODFString(file,"GameObjectClass","geometryName",sizeof(geometry),geometry,"");
		if(!collision[0]) GetODFString(file,"GameObjectClass","collisionName",sizeof(collision),collision,"");
		float scale=1.0f;
		if(!haveGeometryScale && GetODFFloat(file,"GameObjectClass","geometryScale",&scale,1.0f)) {geometryScale=scale;haveGeometryScale=true;}
		if(!haveCollisionScale && GetODFFloat(file,"GameObjectClass","collisionScale",&scale,1.0f)) {collisionScale=scale;haveCollisionScale=true;}
		char label[64]="";
		GetODFString(file,"GameObjectClass","classLabel",sizeof(label),label,"");
		CloseODF(file);
		if(geometry[0] && collision[0]) break;
		char next[96];
		sprintf_s(next,"%s.odf",label);
		if(!label[0] || !_stricmp(next,file) || !DoesFileExist(next)) break;
		strcpy_s(file,next);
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

// T-835: where the live units are this turn (CollectUnits), and the ones by
// a wreck as WreckBox.h Bump takes them (NearUnits).
struct UnitSpot { Handle h; Vector p; };
static std::vector<UnitSpot> g_UnitSpots;
const int kNEAR_UNITS = 8;
const float kNEAR_REACH = 30.0f; // m from a wreck's centre to a unit's origin worth a closer look
const vrv::wreck::Box &UnitBox(Handle h, const char *cfg)
{
	// A pilot: a box of a standing person on its feet.
	static const vrv::wreck::Box person = [] { vrv::wreck::Box b; b.half = Vector(0.4f, 0.9f, 0.4f); b.frame.posit = Vector(0.0f, 0.9f, 0.0f); return b; }();
	return IsPerson(h) ? person : WreckBox(cfg);
}
// The units that may touch a wreck centred at Centre, nearest first; equal
// distances by position, never by handle (handle values differ after a join).
int NearUnits(const Vector &Centre, vrv::wreck::Hull *Out)
{
	using namespace vrv::wreck;
	struct Near { float distance; Vector p; Handle h; };
	static std::vector<Near> found;
	found.clear();
	for(const UnitSpot &spot : g_UnitSpots)
	{
		const float distance = Length(Sub(spot.p, Centre));
		if(distance <= kNEAR_REACH) found.push_back({ distance, spot.p, spot.h });
	}
	const int count = (int)found.size();
	std::sort(found.begin(), found.end(), [](const Near &a, const Near &b) {
		if(a.distance != b.distance) return a.distance < b.distance;
		if(a.p.x != b.p.x) return a.p.x < b.p.x;
		if(a.p.z != b.p.z) return a.p.z < b.p.z;
		if(a.p.y != b.p.y) return a.p.y < b.p.y;
		const unsigned sa = static_cast<unsigned>(a.h) & 0xfffffu, sb = static_cast<unsigned>(b.h) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a.h < b.h);
	});
	int used = 0;
	for(int i = 0; i < count && used < kNEAR_UNITS; ++i)
	{
		char cfg[64] = "";
		if(!GetObjInfo(found[i].h, Get_CFG, cfg)) continue;
		vrv::wreck::Hull &b = Out[used];
		b.box = UnitBox(found[i].h, cfg);
		GetPosition(found[i].h, b.pose);
		const Vector reach = Add(b.box.half, Vector(fabsf(b.box.frame.posit.x), fabsf(b.box.frame.posit.y), fabsf(b.box.frame.posit.z)));
		if(found[i].distance > Length(reach) + kNEAR_REACH * 0.5f) continue;
		b.vel = GetVelocity(found[i].h);
		b.omega = OmegaToWorld(b.pose, GetOmega(found[i].h));
		++used;
	}
	return used;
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
	// T-835: units knock it about like a ball and never feel it; the ground
	// below then keeps it out of the terrain as before.
	if(!g_UnitSpots.empty()) {
		vrv::wreck::Hull near[kNEAR_UNITS];
		const int nearCount=NearUnits(centre,near);
		if(nearCount) {
			const float before=Length(vel);
			const int touches=Bump(box,pose,near,nearCount,dt,vel,omega);
			const float now=(float)GetTime();
			if(touches && GetCurWorld()==0 && g_BumpLogs<kBUMP_LOGS && now-g_BumpLogAt>=1.0f) {
				++g_BumpLogs;g_BumpLogAt=now;
				char cfg[64]="";GetObjInfo(h,Get_CFG,cfg);
				VrvLog("Wreck bump: %s knocked %.1f -> %.1f m/s by %d unit(s), %d touches",cfg,before,Length(vel),nearCount,touches);
			}
		}
	}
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
static std::set<Handle> g_Handled;
static std::set<Handle> g_Wrecks;
// T-835: the craft and people that knock wrecks about, kept like the wrecks
// (AddObject and the once-a-second scan) so no turn scans the whole world.
static std::set<Handle> g_Units;
static int g_WreckScanTurn = 0;
static bool g_WreckScanDue = true;
static bool Handled(Handle h)
{
	return !h || !g_Handled.insert(h).second;
}
// Live units of this world: the registry's handles, remapped in a predicted
// world. Dead ones (health 0, or a craft whose wreck was made) never push.
static void CollectUnits(bool Predicted)
{
	g_UnitSpots.clear();
	for(auto it = g_Units.begin(); it != g_Units.end(); )
	{
		const Handle source = *it;
		if(!Predicted && !IsAround(source)) { it = g_Units.erase(it); continue; }
		++it;
		const Handle h = Predicted ? GetHandle(source & 0xfffff) : source;
		if(!h || (h & 0xfffff) != (source & 0xfffff) || !IsAround(h) || g_Handled.count(source) || GetCurHealth(h) <= 0) continue;
		UnitSpot spot = { h, Vector() };
		GetPosition(h, spot.p);
		g_UnitSpots.push_back(spot);
	}
}
// Why a dead craft got no wreck, or a dying object no wave: once per kind
// and reason in VRV.log.
static void SayOnce(const char *cfg, const char *why)
{
	static char said[48][96];
	static int saying = 0;
	char key[96];
	// Cut, not sprintf_s: a long ODF name past the key would end the game.
	_snprintf_s(key, _TRUNCATE, "%s %s", cfg, why);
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
	g_Boxes.clear(); // asset metadata, reconstructed after load/join
	for(int i = 0; i < g_Waves; ++i) {
		if(g_Wave[i].sound) StopAudio(g_Wave[i].sound);
		if(g_Wave[i].cue) StopAudio(g_Wave[i].cue);
		if(g_Wave[i].echoCue) StopAudio(g_Wave[i].echoCue);
	}
	g_Waves = 0; // sound only: nothing to keep across a load
	g_WaveOrdinal = 0;
	g_LastWave = -100.0f;
	g_CameraTime = -1.0f;
	g_MissingCueLogged = false;
	g_PassSlot = 0;
	g_WaveTuning = vrv::wave::DefaultTuning();
	g_EchoVoicesEnabled = false;
	g_Handled.clear(); // membership only: local handle values never order work
	g_ThrowLogs = 0;
	g_BumpLogs = 0;
	g_BumpLogAt = -1.0f;
	g_Wrecks.clear();
	g_Units.clear();
	g_WreckScanTurn = 0;
	g_WreckScanDue = true; // loaded objects need discovery on the first update
}

void NoteClassicWreckAdded(Handle h)
{
	if(GetCurWorld() != 0 || !h) return;
	char cfg[64] = "";
	if(GetObjInfo(h, Get_CFG, cfg) && !_strnicmp(cfg, "vrv_wreck_", 10))
		g_Wrecks.insert(h);
	else if(IsCraftOrPerson(h))
		g_Units.insert(h);
}

void NoteClassicWreckGone(Handle h)
{
	if(GetCurWorld() != 0)
		return;
	g_Wrecks.erase(h);
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg))
		return;
	if(_strnicmp(cfg, "vrv_wreck_", 10) != 0)
	{
		// A craft that died without the game calling ObjectKilled for it
		// (seen in play: service trucks left no wreck) gets its wreck as it
		// is removed.
		if(IsCraftButNotPerson(h) && (GetCurHealth(h) <= 0) && !g_Handled.count(h))
		{
			SayOnce(cfg, "died without ObjectKilled: wreck from its removal");
			NoteExplosionWave(h);
			SpawnClassicWreck(h);
		}
		// A building blows up as it is removed (unless ObjectKilled had it).
		else if(IsBuilding(h) && (GetCurHealth(h) <= 0) && !g_Handled.count(h))
			NoteExplosionWave(h);
		return;
	}
	NoteExplosionWave(h);
}

// Whether a dying object blows up: a craft (not a pilot), a building, a
// classic wreck's end. Scrap picked up goes the same way, and IsBuilding lets
// it through (seen in play: every wave of two PLAY NOW minutes was npscrx,
// T-517); its entity type does not. The rest says so once per kind.
static bool BlowsUp(Handle h, const char *cfg)
{
	if(!_strnicmp(cfg, "vrv_wreck_", 10))
		return true;
	char type[64] = "";
	GetObjInfo(h, Get_EntityType, type);
	if(!strcmp(type, "CLASS_ID_CRAFT") || !strcmp(type, "CLASS_ID_VEHICLE") || !strcmp(type, "CLASS_ID_STRUCT") || !strcmp(type, "CLASS_ID_BUILDING"))
		return true;
	char why[80];
	sprintf_s(why, "makes no explosion wave: %s", type[0] ? type : "no entity type");
	SayOnce(cfg, why);
	return false;
}

static bool IsCraftUnit(Handle h, const char *cfg)
{
	if(!_strnicmp(cfg, "vrv_wreck_", 10))
		return false;
	char type[64] = "";
	if(GetObjInfo(h, Get_EntityType, type) && type[0])
		return !strcmp(type, "CLASS_ID_CRAFT") || !strcmp(type, "CLASS_ID_VEHICLE");
	return IsCraftButNotPerson(h) && !IsPerson(h);
}

void NoteExplosionWave(Handle h)
{
	if((GetCurWorld() != 0) || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::WreckAudio))
		return;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || !BlowsUp(h, cfg))
		return;
	// GetPosition gives (0, 0, 0) for an object in ObjectKilled or
	// DeleteObject (seen in play: every wave came from the map's origin).
	Vector where(0.0f, 0.0f, 0.0f);
	GetPosition2(h, where);
	if((where.x == 0.0f) && (where.y == 0.0f) && (where.z == 0.0f))
		return;
	const bool isCraft = IsCraftUnit(h, cfg);
	Vector velocity(0.0f, 0.0f, 0.0f), omega(0.0f, 0.0f, 0.0f);
	Vrv185GetDyingMotion(h, velocity, omega);
	QueueWave(where, velocity, cfg, isCraft);
}

bool ProjectClassicPassage(std::map<std::string, std::string> &Files, std::string (*Read)(const std::string &))
{
	using namespace vrv::wave;
	const std::string source = Read(kCLASSIC_SOURCE);
	std::string passage = PassageWav(source);
	VrvLog("Native classic passage: %s %u bytes -> %s %u bytes at %.0f Hz", kCLASSIC_SOURCE, static_cast<unsigned>(source.size()),
		kCLASSIC_SOUND, static_cast<unsigned>(passage.size()), kCLASSIC_RATE);
	if(passage.empty()) return false;
	Files.emplace(kCLASSIC_SOUND, passage);
	for(int i = 0; i < kCLASSIC_SLOTS; ++i)
	{
		char alias[32];
		sprintf_s(alias, "vrv_classic_pass_%d.wav", i);
		Files.emplace(alias, passage);
	}
	return true;
}

void SetExplosionWaveTuning(float Volume, float Pitch, float Shift, float Wah, float Reflection, float Speed)
{
	g_WaveTuning.volume = (Volume < 0.0f) ? 0.0f : (Volume > 2.0f) ? 2.0f : Volume;
	g_WaveTuning.pitch = (Pitch < 0.5f) ? 0.5f : (Pitch > 1.5f) ? 1.5f : Pitch;
	g_WaveTuning.shift = (Shift < 0.0f) ? 0.0f : (Shift > 2.0f) ? 2.0f : Shift;
	g_WaveTuning.wah = (Wah < 0.0f) ? 0.0f : (Wah > 2.0f) ? 2.0f : Wah;
	g_WaveTuning.reflection = (Reflection < 0.0f) ? 0.0f : (Reflection > 2.0f) ? 2.0f : Reflection;
	g_WaveTuning.speed = (Speed < 0.25f) ? 0.25f : (Speed > 3.0f) ? 3.0f : Speed;
	g_EchoVoicesEnabled = true;
}

void SetWorldAndWreckGravity(float Gravity)
{
	g_Gravity = Gravity;
	SetGravity(Gravity);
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

static bool g_CrashOwned = false;

void SetClassicWreckCrashOwned(bool Owned)
{
	g_CrashOwned = Owned;
}

bool ClassicWreckReplacesCrash(Handle Dead)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Wrecks)) return false;
	if((!IsNetworkOn() && !g_CrashOwned) || !Dead) return false;
	char cfg[64]="",file[96]="",wreck[64]="";
	if(!GetObjInfo(Dead,Get_CFG,cfg) || !cfg[0]) return false;
	if(char* colon=strchr(cfg,':')) *colon=0;
	sprintf_s(file,"%s.odf",cfg);
	if(!OpenODF(file)) return false;
	GetODFString(file,"VrvWreck","odf",sizeof(wreck),wreck,"");
	CloseODF(file);
	if(_strnicmp(wreck,"vrv_wreck_",10) || strchr(wreck,'/') || strchr(wreck,'\\') || strchr(wreck,':') || strstr(wreck,"..")) return false;
	sprintf_s(file,"%s.odf",wreck);
	return DoesFileExist(file);
}

void SpawnClassicWreck(Handle Dead, Handle Killer)
{
	if((GetCurWorld() != 0) || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Wrecks))
		return;
	if(Handled(Dead)) return;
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
	// "none": a kind that leaves no wreck on purpose (Chillzone.h).
	if(!odf[0] || !_stricmp(odf, "none"))
	{
		if(IsCraftButNotPerson(Dead))
			SayOnce(cfg, "has no wreck");
		return;
	}
	// Its class came before VRV's files: without native crash ownership, the
	// game's crash model falls already and a wreck beside it would be a second craft.
	if(!IsNetworkOn() && !g_CrashOwned && std::find(g_Premounted.begin(), g_Premounted.end(), cfg) != g_Premounted.end())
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
	if(OpenODF(file))
	{
		GetODFInt(file, "VrvWreck", "tier", &tier, 1);
		CloseODF(file);
	}
	const Handle wreck = BuildObject(odf, GetTeamNum(Dead), pos);
	if(wreck == 0)
	{
		SayOnce(odf, "could not be built");
		return;
	}
	// Every kind's first wreck, past the three followed in detail below.
	SayOnce(odf, "built");
	Matrix pose;
	GetPosition2(Dead, pose);
	SetPosition(wreck, pose);
	// What the craft was doing, and where the blow came from.
	Vector own(0.0f, 0.0f, 0.0f), ownSpin(0.0f, 0.0f, 0.0f), away(0.0f, 0.0f, 0.0f);
	Vrv185GetDyingMotion(Dead, own, ownSpin);
	float killerDistance = 0.0f;
	if(Killer && (Killer != Dead) && IsAround(Killer))
	{
		Vector killerAt(0.0f, 0.0f, 0.0f);
		GetPosition2(Killer, killerAt);
		const Vector line = vrv::wreck::Sub(pos, killerAt);
		killerDistance = Length(line);
		if(killerDistance > 0.01f)
		{
			away = vrv::wreck::Scale(line, 1.0f / killerDistance);
			if(away.y < -kPUSH_MAX_DOWN)
				away.y = -kPUSH_MAX_DOWN;
		}
	}
	const float push = kPUSH * ((tier >= 2) ? kPUSH_HEAVY : 1.0f);
	Vector throwOut(own.x * kINHERIT + Between(-kSIDE, kSIDE) + (away.x * push), own.y * kINHERIT + Between(kUP_MIN, kUP_MAX) + (away.y * push),
		own.z * kINHERIT + Between(-kSIDE, kSIDE) + (away.z * push));
	Vector spin(Spin(), Spin(), Spin());
	if(tier >= 2)
	{
		// A heavy hull goes over: moving, toward where it drove (it flips
		// end over end); standing, away from the blow, or with none onto a
		// side. Its top turns that way.
		const float flat = sqrtf(own.x * own.x + own.z * own.z);
		const float blown = sqrtf(away.x * away.x + away.z * away.z);
		Vector toward;
		if(flat > kFLIP_SPEED)
			toward = Vector(own.x / flat, 0.0f, own.z / flat);
		else if(blown > 0.01f)
			toward = Vector(away.x / blown, 0.0f, away.z / blown);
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
	// Same pose as the craft: its turn, in its own axes, goes on as it was.
	spin = vrv::wreck::Add(spin, ownSpin);
	SetVelocity(wreck, throwOut);
	SetOmega(wreck, spin);
	NoteClassicWreckAdded(wreck);
	if(g_ThrowLogs < kTHROW_LOGS)
	{
		++g_ThrowLogs;
		VrvLog("Wreck throw: %s craft (%.1f, %.1f, %.1f) %.1f m/s, killer %d at %.0f m, pushed %.1f m/s, thrown (%.1f, %.1f, %.1f)",
			odf, own.x, own.y, own.z, Length(own), (int)Killer, killerDistance, Length(away) * push, throwOut.x, throwOut.y, throwOut.z);
	}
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
	if(vrv::hostpolicy::SessionEffective(vrv::hostpolicy::WreckAudio))
		PlayWaves();
	else if(g_Waves > 0)
	{
		for(int i = 0; i < g_Waves; ++i) {
			if(g_Wave[i].sound) StopAudio(g_Wave[i].sound);
			if(g_Wave[i].cue) StopAudio(g_Wave[i].cue);
			if(g_Wave[i].echoCue) StopAudio(g_Wave[i].echoCue);
		}
		g_Waves = 0;
	}
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Wrecks))
		return;
	const float now = (float)GetTime();
	// AddObject and SpawnClassicWreck cover new hulls. Discover saved hulls
	// immediately, then reconcile once a second for engine-created objects
	// whose AddObject notification might have preceded their final ODF.
	if(g_WreckScanDue || ++g_WreckScanTurn >= g_TPS)
	{
		g_WreckScanDue = false;
		g_WreckScanTurn = 0;
		size_t count = 0;
		GetAllGameObjectHandles(count, NULL);
		static std::vector<Handle> handles;
		handles.resize(count);
		g_Units.clear(); // rebuilt from the world: drops the gone
		if(count && GetAllGameObjectHandles(count, handles.data()))
			for(size_t i = 0; i < count; ++i)
				NoteClassicWreckAdded(handles[i]);
	}
	if(g_Wrecks.empty()) g_UnitSpots.clear(); else CollectUnits(false);
	for(auto it = g_Wrecks.begin(); it != g_Wrecks.end(); )
	{
		const Handle h = *it;
		char cfg[64] = "";
		if(!IsAround(h) || !GetObjInfo(h, Get_CFG, cfg) || _strnicmp(cfg, "vrv_wreck_", 10))
		{
			it = g_Wrecks.erase(it);
			continue;
		}
		++it;
		const float lowest = MoveWreck(h, WreckBox(cfg));
		for(int t = 0; t < g_Tracked; ++t)
		{
			Track &T = g_Track[t];
			if((T.h != h) || (now < T.next))
				continue;
			VrvLog("Wreck: %s %.1f s: lowest point %.2f m above the ground, %.1f m/s, spin %.1f", T.odf, now - T.born,
				lowest, Length(GetVelocity(T.h)), Length(GetOmega(T.h)));
			T.next = now + kSAMPLE_SECONDS;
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

void UpdatePredictedClassicWrecks(void)
{
	if(GetCurWorld()<1 || GetCurWorld()>2 || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Wrecks)) return;
	if(g_Wrecks.empty()) return;
	CollectUnits(true);
	for(const Handle source:g_Wrecks) {
		const Handle h=GetHandle(source&0xfffff);
		if(!h || (h&0xfffff)!=(source&0xfffff) || !IsAround(h)) continue;
		char cfg[64]="";
		if(!GetObjInfo(h,Get_CFG,cfg) || _strnicmp(cfg,"vrv_wreck_",10)) continue;
		MoveWreck(h,WreckBox(cfg));
	}
}
