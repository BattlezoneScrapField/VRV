#include "DllBase.h"
#include "HostPolicy.h"
#include "SplashScreen.h"
#include "ClassicWrecks.h"
#include "EngineMessages.h"
#include "EngineJet.h"
#include "EngineWreck.h"
#include "EngineChunkBounce.h"
#include "ChunkBounceProfile.h"
#include "EngineWorldMotion.h"
#include "EngineGroupCapacity.h"
#include "EngineCommandInput.h"
#include "EngineCommandMarker.h"
#include "EngineOrderStream.h"
#include "EngineBuildQueue.h"
#include "EngineDyndataGuard.h"
#include "ProfilePath.h"
#include "NewUserDefaults.h"
#include "EngineObjectTrace.h"
#include "NativeHover.h"
#include "VrvLog.h"
#include "MotionProbe.h"
#include "FrameGuard.h"
#include "FrameAttribution.h"
#include "PerformanceCapture.h"
#include "BuildProvenance.h"
#include "SyncTrace.h"
#include "EngineChecksumTrace.h"
#include "BettyPreferences.h"
#include "HopAim.h"
#include "SatelliteRtsHost.h"
#include "SatelliteMinimapHost.h"
#include "CombatEvents.h"
#include "PilotFallingPhysics.h"
#include "EnginePilotSteer.h"
#include "EnginePilotRetreat.h"
#include "EngineMortarBike.h"
#include "EngineRetreatBoost.h"
#include "EngineLaserRocket.h"
#include "EngineCrosshairSharp.h"
#include "HudSharpPrefs.h"
#include "EngineRuntimeBoost.h"
#include "EngineRenderStores.h"
#include "EngineMeshBuildGuard.h"
#include "EngineThirdPerson.h"
#include "EngineExhaust.h"
#include "EngineStabilizedArmament.h"
#include "EngineTurretTarget.h"
#include "EngineRigApproach.h"
#include "CombatVisualsHost.h"
#include "EngineRadarGrid.h"
#include "EngineMapHeading.h"
#include "EngineMapFog.h"
#include "EngineMapRoutes.h"
#include "GotoMarker.h"
#include "CamPodWatchHost.h"
#include "EditorCameraPodsHost.h"
#include "VideoEditingHost.h"
#include "MdmDetonator.h"
#include "DoubleStats.h"
#include "WorldObjectIndex.h"
#include <cmath>
#include <memory>
#include <string>
#include <stdio.h>

// Globals, shared code

static int CurrentWorld;
static DLLBase *Missions[3];
DLLBase *Mission = NULL;

namespace {
// This callback only uses the input state published by the mission:
// no mission pointer, no IFace call, no panel update and no engine helper. A
// nested CalcCRC or a log write inside the dispatch was enough to break the
// engine's own command handling (Tab stopped closing the command panel while
// the detour was installed), so the CRCs are computed once when the hook is
// installed and the callback compares plain integers.
unsigned long commandCRC[7]={};
const int commandKeys[7]={0,6,7,8,9,4,5};
unsigned long commandContextCRC[8]={};
const char* commandContextNames[8]={"control.command.item~.trigger","control.command.item1.trigger",
	"control.command.item2.trigger","control.command.item3.trigger","control.command.item4.trigger",
	"control.command.item5.trigger","control.command.cancel","control.command.action.trigger"};
unsigned long rigDigitCRC[10]={};
bool NativeCommandInput(unsigned long crc)
{
	// T-1081: a driven constructor's build list owns the digits while it is up.
	if(vrv::input::RigMenuArmed())
		for(int d=0;d<10;++d) if(crc==rigDigitCRC[d]) {vrv::input::RigMenuKeys()|=1<<d;return true;}
	for(int i=0;i<8;++i) if(crc==commandContextCRC[i]) {
		// Capture a published recycler row before native dispatch retires the menu.
		// An unlisted 4/5 keeps the original Hold/member/submenu/production behavior.
		// The recycler's native slot 4 does nothing, so the menu stays open: a
		// captured AutoDeploy keeps this panel's epoch for the mission to close it
		// (T-488), as 6-9 do. Nothing publishes 5 since T-1091 (the medics are 6-8,
		// a service truck's 5 is the native Pick Me Up).
		if(crc==commandCRC[5] && vrv::input::QueueKey(4)) return false;
		if(crc==commandCRC[6] && vrv::input::QueueKey(5)) return false;
		if(i==7 && vrv::input::ShiftGroundArmed()) {
			vrv::input::ShiftGroundOrderRequested() = 1;
			return true;
		}
		vrv::input::NativeContextChanged();
		return false;
	}
	for(int i=0;i<7;++i)
	{
		if(crc!=commandCRC[i]) continue;
		const int key=commandKeys[i];
		const bool queued=vrv::input::QueueKey(key);
		return queued && (vrv::input::CoveredMorphRows() & vrv::input::KeyBit(key)) != 0;
	}
	return false;
}
void PrepareNativeCommands()
{
	for(int i=0;i<8;++i) commandContextCRC[i]=CalcCRC(commandContextNames[i]);
	for(int d=0;d<10;++d) {
		char name[64];sprintf_s(name,"control.command.item%d.trigger",d);
		rigDigitCRC[d]=CalcCRC(name);
	}
	for(int i=0;i<7;++i) {
		char name[64];sprintf_s(name,"control.command.item%d.trigger",commandKeys[i]);
		commandCRC[i]=CalcCRC(name);
	}
	if(!vrv::input::CommandHook::ProbeEnabled()) {
		VrvLog("Native command input: disabled; original command dispatcher preserved");
		return;
	}
	if(vrv::input::nativeCommands.Install(GetModuleHandleW(nullptr),NativeCommandInput))
		VrvLog("Native command input: keyboard tactical routing installed");
	else if(vrv::input::nativeCommands.Active()) VrvLog("Native command input: unavailable (site %s)",
		vrv::nativepatch::Name(vrv::input::nativeCommands.Current()));
	else VrvLog("Native command input: unavailable (engine version/signature or patch conflict)");
}
void NativeArchiveOrders(const uint32_t* registers)
{
	vrv::orders::engineStream.Observed();
	try {if(IsNetworkOn()) vrv::orders::engineStream.Archive(registers);}
	catch(...) {VrvLog("MPI order archive: allocation failed; native input preserved");}
}
void NativeReplayOrders(const uint32_t* registers)
{
	vrv::orders::engineStream.Observed();
	try {if(IsNetworkOn() && GetCurWorld()==0) vrv::orders::engineStream.Replay(registers);}
	catch(...) {VrvLog("MPI order replay: allocation failed");}
}
void PrepareNativeOrderStream()
{
	if(vrv::orders::playerGroupGuard.Install(GetModuleHandleW(nullptr))) VrvLog("Native player group disconnect guard: active");
	else if(vrv::orders::playerGroupGuard.Active()) VrvLog("Native player group disconnect guard: unavailable (site %s)",
		vrv::nativepatch::Name(vrv::orders::playerGroupGuard.Current()));
	else VrvLog("Native player group disconnect guard: unavailable (engine signature or patch conflict)");
	if(vrv::orders::engineStream.Install(GetModuleHandleW(nullptr),NativeArchiveOrders,NativeReplayOrders))
		VrvLog("Native MPI order stream: active (engine history, world zero)");
	else VrvLog("Native MPI order stream: unavailable (engine version/signature or patch conflict; archive %s, replay %s)",
		vrv::nativepatch::Name(vrv::orders::engineStream.ArchiveState()),vrv::nativepatch::Name(vrv::orders::engineStream.ReplayState()));
}
vrv::messages::TextFilter ammoTextFilter;
vrv::messages::TriggerFilter bettyTriggerFilter;
vrv::betty::Preferences &bettyPreferences=vrv::betty::Current();
bool bettyReady=false;
void RefreshBettyText()
{
	static int hasHealVars = -1;
	if(hasHealVars < 0) hasHealVars = DoesFileExist("vrv_heal_vars.cfg") ? 1 : 0;
	if(!hasHealVars) return;
	if(!bettyReady) {
		IFace_Exec("vrv_heal_vars.cfg");
		bettyPreferences.Load(vrv::profile::Folder());
		IFace_SetInteger("vrv.betty.ia",bettyPreferences.ia);
		IFace_SetInteger("vrv.betty.mpi",bettyPreferences.mpi);
		bettyReady=true;
	}
	const int ia=IFace_GetInteger("vrv.betty.ia")==1?1:0,mpi=IFace_GetInteger("vrv.betty.mpi")==1?1:0;
	if(ia!=bettyPreferences.ia || mpi!=bettyPreferences.mpi) {
		bettyPreferences.ia=ia;bettyPreferences.mpi=mpi;
		bettyPreferences.Store(vrv::profile::Folder());
	}
	ammoTextFilter.SetEnabled(IsNetworkOn()?mpi==1:ia==1);
	bettyTriggerFilter.SetEnabled(bettyPreferences.TriggersEnabled(IsNetworkOn()));
}
void FilterAmmoText()
{
	bettyReady=false;
	if(ammoTextFilter.Install(GetModuleHandleW(nullptr))) VrvLog("Betty text filter: active (Betty HUD/chat text)");
	else if(ammoTextFilter.Current()!=vrv::nativepatch::State::Inactive)
		VrvLog("Betty text filter: unavailable (site %s)",vrv::nativepatch::Name(ammoTextFilter.Current()));
	else VrvLog("Betty text filter: unavailable (engine version/signature or patch conflict)");
	if(bettyTriggerFilter.Install(GetModuleHandleW(nullptr))) VrvLog("Betty trigger filter: active (IA/MPI Off blocks Betty WAV events)");
	else if(bettyTriggerFilter.Current()!=vrv::nativepatch::State::Inactive)
		VrvLog("Betty trigger filter: unavailable (site %s)",vrv::nativepatch::Name(bettyTriggerFilter.Current()));
	else VrvLog("Betty trigger filter: unavailable (engine version/signature or patch conflict)");
	bettyPreferences.Load(vrv::profile::Folder());
	bettyTriggerFilter.SetEnabled(bettyPreferences.TriggersEnabled(IsNetworkOn()));
}
void PrepareClassicWreckCrash()
{
	const bool active=vrv::physics::nativeWreckCrash.Install(GetModuleHandleW(nullptr),[](int handle) {
		if(vrv::ragdoll::OwnsWalkerCrash(handle)) return true;
		return ClassicWreckReplacesCrash(handle);
	});
	SetClassicWreckCrashOwned(active);
	if(active) VrvLog("Native wreck crash ownership: active");
	else if(vrv::physics::nativeWreckCrash.Active()) VrvLog("Native wreck crash ownership: unavailable (site %s)",
		vrv::nativepatch::Name(vrv::physics::nativeWreckCrash.Current()));
	else VrvLog("Native wreck crash ownership: unavailable (engine version/signature or patch conflict)");
}
// Shipbits bounce on the ground before their end (T-858). Local tuning
// (T-859, Ctrl+. > Bulletholes) and counts refresh at each start/load.
// Network games keep the stateless fixed defaults in every world: per-player
// restitution or counts would make the lockstep machines drift apart.
void PrepareChunkBounce()
{
	const vrv::physics::Settings settings=IsNetworkOn()?vrv::physics::Settings{}:vrv::physics::ReadProfile();
	const bool active=vrv::physics::nativeChunkBounce.StartMission(GetModuleHandleW(nullptr),vrv::physics::BounceChunk,settings);
	if(active && settings.bounces>0)
		VrvLog("Native chunk bounce: active, %d%% of the hit speed, at most %d bounces",static_cast<int>(settings.restitution*100.0f+0.5f),settings.bounces);
	else if(active)
		VrvLog("Native chunk bounce: active, %d%% of the hit speed, until it falls under the minimum%s",
			static_cast<int>(settings.restitution*100.0f+0.5f),IsNetworkOn()?" (networked: the fixed bounce)":"");
	else if(vrv::physics::nativeChunkBounce.Active()) VrvLog("Native chunk bounce: unavailable (site %s)",
		vrv::nativepatch::Name(vrv::physics::nativeChunkBounce.Current()));
	else VrvLog("Native chunk bounce: unavailable (engine version/signature or patch conflict)");
}
void NativeWorldMotion()
{
	if(!IsNetworkOn()) {
		// Single-player firing/navigation reports need the same opt-in unit
		// evidence. Keep all network motion work out of this observation path.
		if(vrv::sync::enabled) vrv::sync::Observe(GetCurWorld(),
			vrv::physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr))));
		return;
	}
	const int world=GetCurWorld();
	const int turn=vrv::physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
	vrv::motion::Scope timing(vrv::motion::Phase::World,world,turn);
	if(turn>=0) vrv::hover::PredictWorld(world,turn);
	if(world==0) UpdateClassicWrecks();else UpdatePredictedClassicWrecks();
	vrv::motion::SampleWorld(world,turn);
	vrv::sync::Observe(world,turn);
	static unsigned seen=0;
	if(world>=0 && world<3 && !(seen&(1U<<world))) {
		seen|=1U<<world;VrvLog("Native world motion: world %d, turn %d",world,turn);
	}
}
void PrepareNativeWorldMotion()
{
	vrv::motion::InitializeProbe();
	vrv::sync::Initialize();
	VrvLog("Native world motion: %s",vrv::physics::nativeWorldMotion.Install(GetModuleHandleW(nullptr),NativeWorldMotion)?
		"active (Aces and wrecks in prediction worlds)":"unavailable (engine version/signature or patch conflict)");
}
bool PreparePilotSteering()
{
	const bool active=vrv::pilotsteer::adapter.Install(GetModuleHandleW(nullptr));
	VrvLog("Pilot flick input: %s",active?
		"active (64x turn headroom, native mouse gain)":"FAILED (mission rejected: engine signature or patch conflict)");
	return active;
}
void PrepareHostPolicy()
{
	const auto status = vrv::hostpolicy::SyncSession(IsNetworkOn(), GetVarItemStr(vrv::hostpolicy::CarrierVar));
	if(IsNetworkOn())
		VrvLog("Host policy: %s (mask 0x%08x, status %d)",
			vrv::hostpolicy::Encode(vrv::hostpolicy::SessionMask()).c_str(),
			static_cast<unsigned>(vrv::hostpolicy::SessionMask()), static_cast<int>(status));
}
void PreparePilotFallingPhysics()
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::PilotDescent)) {
		vrv::physics::pilotFalling.Remove();
		VrvLog("Pilot falling physics: disabled by host policy");
		return;
	}
	VrvLog("Pilot falling physics: %s",vrv::physics::pilotFalling.Install(GetModuleHandleW(nullptr))?
		"active (WASD descent slowdown decoupled)":"unavailable (engine version/signature or patch conflict)");
}
void PrepareLaserRocket()
{
	VrvLog("Laser rocket adapter: %s",vrv::laserrocket::Install(GetModuleHandleW(nullptr))?
		"active":"unavailable (engine version/signature or patch conflict)");
}
using CrosshairSharpControlFn = int (__cdecl *)(int action, int value);
static CrosshairSharpControlFn s_HostCrosshairSharp = nullptr;

void PrepareCrosshairSharp()
{
	const bool hudSharp = vrv::hudsharp::LoadFromFolder(vrv::profile::Folder()).enabled != 0;
	s_HostCrosshairSharp = nullptr;
	if(HMODULE prep = GetModuleHandleW(L"VrvPrepare.dll")) {
		if(auto fn = reinterpret_cast<CrosshairSharpControlFn>(GetProcAddress(prep, "VrvCrosshairSharpControl"))) {
			if(fn(0, 0) != 0) {
				s_HostCrosshairSharp = fn;
				fn(1, hudSharp ? 1 : 0);
				vrv::hudsharp::LiveSink() = [](bool enabled) {
					if(s_HostCrosshairSharp && s_HostCrosshairSharp(1, enabled ? 1 : 0) != 0)
						VrvLog("HUD/MapRadar/Menu filter: %s", enabled ? "pixel-sharp (POINT + snap)" : "bilinear (native)");
				};
				VrvLog("Crosshair/HUD sharp sampler: active via VrvPrepare (%s)",
					hudSharp ? "POINT/CLAMP/MaxLOD=0 + integer snap for reticles, cursor, MapRadar, radar/HUD sprites and menu/UI fonts"
					         : "reticles/cursor sharp; MapRadar, radar/HUD sprites and menu/UI fonts bilinear");
				return;
			}
		}
	}
	vrv::crosshairsharp::adapter.SetHudSharp(hudSharp);
	vrv::hudsharp::LiveSink() = [](bool enabled) {
		const bool changed = vrv::crosshairsharp::adapter.HudSharp() != enabled;
		vrv::crosshairsharp::adapter.SetHudSharp(enabled);
		if(changed) VrvLog("HUD/MapRadar/Menu filter: %s", enabled ? "pixel-sharp (POINT + snap)" : "bilinear (native)");
	};
	VrvLog("Crosshair/HUD sharp sampler: %s",vrv::crosshairsharp::adapter.Install(GetModuleHandleW(nullptr))?
		(hudSharp ? "active (POINT/CLAMP/MaxLOD=0 + integer snap for reticles, cursor, MapRadar, radar/HUD sprites and fonts)"
		          : "active (reticles/cursor sharp; MapRadar, radar/HUD sprites and fonts bilinear)")
		:"unavailable (engine version/signature or patch conflict)");
}
void PrepareRuntimeBoost()
{
	const auto status=vrv::perf::runtimeBoost.Start();
	VrvLog("Runtime boost: timer1ms=%d ecoQosOff=%d(mask=0x%lx) procBoost=%d mmcss=%d threadBoost=%d execState=%d",
		status.timer1ms?1:0,status.ecoQosDisabled?1:0,status.throttlingMask,
		status.priorityClassBoosted?1:0,status.mmcssGames?1:0,status.threadBoosted?1:0,status.executionStateActive?1:0);
}
void PrepareRenderStores()
{
	// T-1089 (SRC-955): the two render loops clear the same 16 bytes with a
	// direct store. The adapter refuses any image whose loop digests differ,
	// so a build, hook or version change leaves the engine untouched.
	// T-1094: the page write is a transaction. T-1100: on by default (owner,
	// 13 December 2026); VRV_BZEA=0 or off turns it off and undoes what an
	// earlier mission left. The line keeps the request apart from the verified
	// state. The loaded DLL's hash is in the provenance line logged before it.
	namespace rs = vrv::renderstores;
	const auto request = rs::ReadRequest();
	const bool requested = rs::Requested(request);
	const auto result = rs::Install(GetModuleHandleW(nullptr), request);
	const auto& patch = rs::Instance();
	VrvLog("Render store accelerator (BZEA %d): requested=%s by %s, engine=%s -> %s [state=%s, protection owed=%d, flush owed=%d]",
		rs::kBzeaVersion, requested ? "on" : "off", rs::Source(request),
		vrv::engine185::VerifiedApiImage(GetModuleHandleW(nullptr)) ? "public 2.0.185" : "unverified",
		rs::Describe(result), rs::Name(patch.Current()), patch.Unlocked() ? 1 : 0, patch.FlushOwed() ? 1 : 0);
}
// T-1101: the two lazy per-mesh builds in MeshRoot drawing run under one lock
// and publish their bit after the build, so the render helper thread and the
// main thread never build or read the same new mesh at once. VRV_MESHBUILD=0
// leaves the stock code (A/B control). T-1106: each site is a page
// transaction; the line names why an install did not finish and what the
// guard still holds (a site, an owed protection or flush, a conflict).
void PrepareMeshBuildGuard()
{
	namespace mb=vrv::meshbuild;
	char value[8]="";size_t size=0;
	if(getenv_s(&size,value,sizeof(value),"VRV_MESHBUILD")==0 && (!strcmp(value,"0") || !_stricmp(value,"off"))) {
		// Off also undoes what an earlier mission of this DLL left.
		const bool settled=!mb::guard.Active() || mb::guard.Remove();
		VrvLog("Mesh build guard: off (VRV_MESHBUILD)%s [state=%s]",settled?"":", earlier patch not settled yet",mb::Name(mb::guard.Current()));
		return;
	}
	const std::wstring log=vrv::profile::Folder().empty()?std::wstring():vrv::profile::Folder()+L"VRV.log";
	const bool on=mb::guard.Install(GetModuleHandleW(nullptr),log.c_str());
	VrvLog("Mesh build guard: %s [state=%s]",on?mb::Describe(mb::Refusal::None):mb::Describe(mb::guard.Refused()),mb::Name(mb::guard.Current()));
}
void LogModuleProvenance()
{
	static bool logged = false;
	if(logged) return;
	logged = true;
	HMODULE self = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		reinterpret_cast<LPCWSTR>(&LogModuleProvenance), &self) || !self) {
		VrvLog("VRV provenance: version=%s build=%s rev=%s cfg=%s arch=%s status=SELF_HANDLE_UNAVAILABLE pid=%lu",
			VRV_VERSION_STR, VRV_BUILD_ID_STR, VRV_GIT_REV_STR, VRV_BUILD_CONFIG_STR, VRV_BUILD_ARCH_STR, GetCurrentProcessId());
		return;
	}
	const auto rep = vrv::provenance::VerifyLoadedModule(self);
	const auto banner = vrv::provenance::FormatProvenanceBanner(
		rep, VRV_VERSION_STR, VRV_BUILD_ID_STR, VRV_GIT_REV_STR, VRV_BUILD_CONFIG_STR, VRV_BUILD_ARCH_STR);
	// VRV-815: the process id binds the banner to one game process, so a
	// benchmark that finds an older banner in a reused or unrotated VRV.log
	// can tell it from the run it owns.
	VrvLog("%s pid=%lu", banner.c_str(), GetCurrentProcessId());
}
void PrepareMapRoutes()
{
	VrvLog("Map radar routes overlay: %s",
		vrv::maproutes::adapter.Install(GetModuleHandleW(nullptr)) ? "active" : "unavailable (engine signature)");
	vrv::radargrid::renderer.SetRoutes(true);
}
void PrepareTurretTarget()
{
	VrvLog("Native combat/turret pilot-last targeting: %s",
		vrv::turrettarget::adapter.Install(GetModuleHandleW(nullptr)) ? "active" : "unavailable (engine signature)");
}
void PrepareRigApproach()
{
	VrvLog("Native builder near-side approach: %s",
		vrv::rigapproach::adapter.Install(GetModuleHandleW(nullptr)) ? "active" : "unavailable (engine signature)");
}
void PrepareNativeGroupCapacity()
{
	VrvLog("Native group capacity: %s",vrv::groups::nativeCapacity.Install(GetModuleHandleW(nullptr))?
		"active (first visible group with room)":"unavailable (engine version/signature or patch conflict)");
}
// T-640: a destroyed control deletes only its own iface.dyndata item, never a
// NODELETE or unrelated variable whose key its heap address happens to share.
void PrepareDyndataGuard()
{
	const std::wstring log=vrv::profile::Folder().empty()?std::wstring():vrv::profile::Folder()+L"VRV.log";
	const bool active=vrv::dyndata::guard.Install(GetModuleHandleW(nullptr),log.c_str());
	const auto* counters=vrv::dyndata::Guard::Counters();
	if(!active||!counters){VrvLog("Control teardown guard: unavailable (engine signature or patch conflict)");return;}
	VrvLog("Control teardown guard: active (%ld own items deleted, %ld kept, %ld of them NODELETE%s%s)",
		counters->deleted,counters->kept,counters->keptNoDelete,counters->kept?"; last ":"",counters->kept?counters->lastItem:"");
}
void PrepareNativeBuildQueue()
{
	// The stock ArmoryProcess start/refund paths dereference the front queue
	// class without a test; a saved or cancelled build whose class failed to
	// resolve left both peers faulting at 12b9e3 (T-404 dumps).
	VrvLog("Native production queue guard: %s",vrv::production::buildQueues.Install(GetModuleHandleW(nullptr))?
		"active (unresolved queue cancelled instead of faulting)":"unavailable (engine signature or patch conflict)");
}
float CommandMarkerHeight(float x,float z) {return TerrainFindFloor(x,z);}
void CommandMarkerCamera(vrv::marker::Point& camera)
{
	Vector position,direction;GetCameraPosition(position,direction);
	camera={position.x,position.y,position.z};
}
void PrepareNativeCommandMarker()
{
	VrvLog("Native command marker: %s",vrv::marker::nativeMarker.Install(GetModuleHandleW(nullptr),CommandMarkerHeight,CommandMarkerCamera)?
		"active (pixel F-slot number)":"unavailable (original terrain marker preserved)");
	vrv::video::Install();
	VrvLog("Third person views: %s",vrv::thirdperson::Install(GetModuleHandleW(nullptr))?"active":"unavailable (engine signature or patch conflict)");
	VrvLog("Engine exhaust: %s",vrv::exhaust::Install(GetModuleHandleW(nullptr))?"short plume active":"native plume (engine signature)");
	VrvLog("Tracked armament stabilization: %s",vrv::stabilizedarmament::Install(GetModuleHandleW(nullptr))?"active (SP + deterministic MPI)":"unavailable (engine signature)");
	VrvLog("Combat visuals: %s",vrv::combatvisuals::Install(GetModuleHandleW(nullptr))?"native drawing and impact observer active":"unavailable (engine signature or patch conflict)");
}
}

// ------------------- Stub behaviors to be overwridden by virtual fcn -------------------- 

void DLLBase::InitialSetup(void)
{
}

bool DLLBase::Save(bool missionSave)
{
	return TRUE;
}

bool DLLBase::Load(bool missionSave)
{
	return TRUE;
}

bool DLLBase::PostLoad(bool missionSave)
{
	return TRUE;
}

void DLLBase::AddObject(Handle h)
{
}

void DLLBase::DeleteObject(Handle h)
{
}

void DLLBase::Execute(void)
{
}

void DLLBase::PostRun(void)
{
}

void DLLBase::DeletePlayer(DPID id)
{
}

void DLLBase::SetWorld(int nextWorld)
{
}

void DLLBase::ProcessCommand(unsigned long crc)
{
}

void DLLBase::SetRandomSeed(unsigned long seed)
{
}

bool DLLBase::AddPlayer(DPID id, int Team, bool ShouldCreateThem)
{
	_ASSERTE(FALSE);
	return false;
}

EjectKillRetCodes DLLBase::PlayerEjected(Handle DeadObjectHandle)
{
	return DoEjectPilot;
}

EjectKillRetCodes DLLBase::ObjectKilled(int DeadObjectHandle, int KillersHandle)
{
	if(!IsPlayer(DeadObjectHandle)) // J.Random AI-controlled Object is toast
		return DLLHandled;
	else // Player dead
		return DoEjectPilot;
}

EjectKillRetCodes DLLBase::ObjectSniped(int DeadObjectHandle, int KillersHandle)
{
	if(!IsPlayer(DeadObjectHandle)) // J.Random AI-controlled Object is toast
		return DLLHandled;
	else // Player dead
		return DoRespawnSafest;
}

const char *DLLBase::GetNextRandomVehicleODF(int Team)
{
	_ASSERTE(FALSE);
	return "player";
}


// Notification to the DLL: a sniper shell has hit a piloted
// craft. The exe passes the current world, shooters handle, victim
// handle, and the ODF string of the ordnance involved in the
// snipe. Returns a code detailing what to do.
//
// !! Note : If DLLs want to do any actions to the world based on this
// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
// action to do in the next Execute() call.
PreSnipeReturnCodes DLLBase::PreSnipe(const int curWorld, Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	// Default handler for this function: behave like 1.0-1.3.6.4.  If
	// a derived class overrides this function, it can implement
	// custom logic.
	return PRESNIPE_KILLPILOT;
}


// Notification to the DLL: ordnance has hit something. This passes
// the shooters handle, victim handle, ordnance's team, and the ODF
// string of the ordnance involved. Note that the shooters handle
// *might* be invalid -- consider a mortar (or other slow ordnance)
// launched by a craft just before that craft explodes. By the time
// that mortar lands, the shooter is dead.  Thus the ordnance's team
// is also passed as a possible fallback for identification.
//
// This call may not quite catch all ordnance hit events yet; anything
// derived from a Bullet will probably work well. Anything else may or
// may not work.  For sniper shells hitting targets, they should
// always generate a PreOrdnanceHitCallback (in the lockstep world),
// followed by (an optional) PreSnipeCallback if the sniper shell hit
// a snipable cockpit, etc. In visual worlds, sniper shells will only
// generate the PreSnipeCallback.
void DLLBase::PreOrdnanceHit(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	// Do nothing. Derived classes might want to override this
	// function and do something useful.
}


// Notification to the DLL: called when a pilot tries to enter an
// empty craft, and all other checks (i.e. craft is empty, masks
// match, etc) have passed. DLLs can prevent that pilot from
// entering the craft if desired.
//
// !! Note : If DLLs want to do any actions to the world based on this
// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
// action to do in the next Execute() call.
PreGetInReturnCodes DLLBase::PreGetIn(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle)
{
	// Default handler for this function: behave like 1.0-1.3.6.4.  If
	// a derived class overrides this function, it can implement
	// custom logic.
	return PREGETIN_ALLOW;
}


// Notification to the DLL: called when a pilot/craft is about to
// pickup a power up, and all other checks have passed. DLLs can
// prevent that pick up if desired.
//
// !! Note : If DLLs want to do any actions to the world based on this
// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
// action to do in the next Execute() call.
PrePickupPowerupReturnCodes DLLBase::PrePickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
	// Default handler for this function: behave like 1.0-1.3.6.4.  If
	// a derived class overrides this function, it can implement
	// custom logic.
	return PREPICKUPPOWERUP_ALLOW;
}

// Notification to the DLL: called when a pilot/craft has changed targets
void DLLBase::PostTargetChangedCallback(Handle craft, Handle previousTarget, Handle currentTarget)
{
	// Default handler for this function: no-operation.  If a derived
	// class overrides this function, it can implement custom logic.
}


// Stub callback for PreSnipeCallback to turn it into a virtual
// function call via the DLLBase class
PreSnipeReturnCodes DLLAPI DLLBasePreSnipeCallback(const int curWorld, Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	if(Mission)
	{
		return Mission->PreSnipe(curWorld, shooterHandle, victimHandle, ordnanceTeam, pOrdnanceODF);
	}
	else
	{
		// Things are in a bad place here, we should have the Mission
		// global filled out. Don't crash here, but things will
		// probably crash soonish :(
		return PRESNIPE_KILLPILOT;
	}
}


// Stub callback for PreOrdnanceHitCallback to turn it into a virtual
// function call via the DLLBase class
void DLLAPI DLLBasePreOrdnanceHitCallback(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	if(Mission)
	{
		Mission->PreOrdnanceHit(shooterHandle, victimHandle, ordnanceTeam, pOrdnanceODF);
	}
	else
	{
		// Things are in a bad place here, we should have the Mission
		// global filled out. Don't crash here, but things will
		// probably crash soonish :(
	}
}

// Stub callback for PreGetInCallback to turn it into a virtual
// function call via the DLLBase class
PreGetInReturnCodes DLLAPI DLLBasePreGetInCallback(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle)
{
	const PreGetInReturnCodes result = Mission ? Mission->PreGetIn(curWorld, pilotHandle, emptyCraftHandle) : PREGETIN_ALLOW;
	if(result == PREGETIN_ALLOW && curWorld == 0 && pilotHandle)
		vrv::ragdoll::NoteBoarding(pilotHandle);
	return result;
}

// Stub callback for PrePickupPowerup to turn it into a virtual
// function call via the DLLBase class
PrePickupPowerupReturnCodes DLLAPI DLLBasePrePickupPowerupCallback(const int curWorld, Handle me, Handle powerupHandle)
{
	if(Mission)
	{
		return Mission->PrePickupPowerup(curWorld, me, powerupHandle);
	}
	else
	{
		// Things are in a bad place here, we should have the Mission
		// global filled out. Don't crash here, but things will
		// probably crash soonish :(
		return PREPICKUPPOWERUP_ALLOW;
	}
}

// Stub callback for PostTargetChangedCallback to turn it into a virtual
// function call via the DLLBase class
void DLLAPI DLLBasePostTargetChangedCallback(Handle craft, Handle previousTarget, Handle currentTarget)
{
	if(Mission)
	{
		return Mission->PostTargetChangedCallback(craft, previousTarget, currentTarget);
	}
	else
	{
		// Things are in a bad place here, we should have the Mission
		// global filled out. Don't crash here, but things will
		// probably crash soonish :(
	}
}


void DLLBase::PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)
{
}

void DLLBase::PostBulletInit(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF)
{
}

void DLLBase::PostPickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
}

void DLLBase::ChatMessageSent(int senderTeam, long sentTurn, const char* message)
{
}

void DLLAPI DLLBasePreDamageCallback(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)
{
	vrv::perf::AttrScope attrScope(vrv::perf::AttrBucket::HookOutsideUpdate);
	if(Mission)
		Mission->PreDamage(curWorld, h, pContext, dmg);
}

void DLLAPI DLLBasePostBulletInitCallback(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF)
{
#ifdef VRV_TEST_HOOKS
	static const bool trackedCameraProbe=[]{
		char scenario[32]{};
		size_t size=0;
		return !getenv_s(&size,scenario,sizeof(scenario),"VRV_SCENARIO") && !strcmp(scenario,"baseboarding");
	}();
	if(trackedCameraProbe && GetCurWorld()==0 && shooterHandle==GetPlayerHandle()) {
		const auto& aim=vrv::trackedturret::aim[0];
		const auto& f=ordnanceMat.front;
		if(aim.hasDirection) VrvLog("TEST tracked camera: shot %s aim dot %.5f",pOrdnanceODF,
			f.x*aim.direction[0]+f.y*aim.direction[1]+f.z*aim.direction[2]);
	}
#endif
	if(GetCurWorld()==0) vrv::combat::Shot(shooterHandle,pOrdnanceODF,ordnanceLifespan);
	if(Mission && Mission->WantPostBulletInit)
		Mission->PostBulletInit(shooterHandle, ordnanceMat, ordnanceVel, ordnanceTeam, ordnanceLifespan, pOrdnanceODF);
}

void DLLAPI DLLBasePostPickupPowerupCallback(const int curWorld, Handle me, Handle powerupHandle)
{
	if(Mission)
		Mission->PostPickupPowerup(curWorld, me, powerupHandle);
}

void DLLAPI DLLBaseChatMessageSentCallback(int senderTeam, long sentTurn, const char* message)
{
	if(Mission)
		Mission->ChatMessageSent(senderTeam, sentTurn, message);
}


// ------------------------ Interface to C++ Mission class ------------------------ 

namespace {
void SubscribeMissionCallbacks()
{
	WantBotKillMessages(); // Fresh missions need AI death callbacks as well as restored games.
	// Subscribe to the 1.3.6.5+ callbacks so that all derived DLLs get
	// it for free.
	SetPreSnipeCallback(DLLBasePreSnipeCallback);
	SetPreOrdnanceHitCallback(DLLBasePreOrdnanceHitCallback);
	SetPreGetInCallback(DLLBasePreGetInCallback);
	SetPrePickupPowerupCallback(DLLBasePrePickupPowerupCallback);
	SetPostTargetChangedCallback(DLLBasePostTargetChangedCallback);

	// BZCC-only callbacks, opt-in per mission.
	SetPreDamageCallback(Mission->WantPreDamage?DLLBasePreDamageCallback:nullptr);
	VrvLog("Mission callbacks: pre-damage %s, post-bullet %s, pickup %s, chat %s",Mission->WantPreDamage?"on":"off",
		Mission->WantPostBulletInit?"on":"off",Mission->WantPostPickupPowerup?"on":"off",Mission->WantChatMessageSent?"on":"off");
	// Cosmetic shot snapshots also serve IA; mission callbacks retain their opt-in.
	SetPostBulletInitCallback(DLLBasePostBulletInitCallback);
	SetPostPickupPowerupCallback(Mission->WantPostPickupPowerup?DLLBasePostPickupPowerupCallback:nullptr);
	SetChatMessageSentCallback(Mission->WantChatMessageSent?DLLBaseChatMessageSentCallback:nullptr);
}

// A mission's start, once per mission (PostRun ends it): a new picture for
// the next load (SplashScreen.h), made beside the start, and where the
// start's time goes, in VRV.log at the first turn. The engine's own work is
// the gaps between the DLL's calls.
struct MissionStart
{
	bool open=false;
	ULONGLONG begun=0,mark=0,objectTime=0;
	unsigned objects=0;
	std::string timing;

	void Begin()
	{
		if(open) return;
		open=true;
		begun=mark=GetTickCount64();
		objectTime=0;objects=0;
		timing.clear();
		QueueSplashRotation();
	}
	bool Timing() const { return open && begun!=0; }
	// The engine's time since the last mark (the DLL's AddObject calls
	// taken out), then the DLL's own in the call.
	ULONGLONG Enter(const char *Gap)
	{
		const ULONGLONG now=GetTickCount64();
		if(Timing() && now-mark>objectTime+1) Note(Gap,now-mark-objectTime);
		if(Timing() && objectTime) {Note("objects",objectTime);objectTime=0;}
		return now;
	}
	void Leave(const char *What,ULONGLONG Entered)
	{
		mark=GetTickCount64();
		if(Timing()) Note(What,mark-Entered);
	}
	void Object(ULONGLONG Entered)
	{
		if(!Timing()) return;
		++objects;
		objectTime+=GetTickCount64()-Entered;
	}
	void Note(const char *What,ULONGLONG Ms)
	{
		char part[64];
		sprintf_s(part,"%s%s %llu",timing.empty()?"":", ",What,Ms);
		timing+=part;
	}
	void FirstTurn()
	{
		if(!Timing()) return;
		Enter("engine");
		VrvLog("Mission start timing (ms): %s; %u objects added; total %llu",timing.c_str(),objects,GetTickCount64()-begun);
		begun=0;
	}
	void End()
	{
		open=false;begun=0;
	}
} missionStart;
}

void DLLAPI InitialSetup(void)
{
#if defined(VRV_PUBLIC_185)
	if(!vrv::engine185::Install()) {
		VrvLog("Public 2.0.185 event adapters: FAILED (native signature conflict)");
		return; // Load rejects this mission rather than running partial rules.
	}
	VrvLog("Public 2.0.185 event adapters: active");
#endif
	if(!PreparePilotSteering())return;
	// Audit XI P1-04: mission setup/load frames are Loading, never gameplay.
	vrv::perf::SetLoading(true);
	vrv::performance::frameWindow.SetState(vrv::performance::FrameWindow::FrameClass::Loading);
	vrv::performance::frameWindow.MarkTransition(3);
	missionStart.Begin();
	if(vrv::defaults::Apply()) VrvLog("New-user defaults: ready");
	const ULONGLONG entered=missionStart.Enter("engine");
	PrepareHostPolicy();
	FilterAmmoText();
	PrepareClassicWreckCrash();
	PrepareChunkBounce();
	PrepareNativeWorldMotion();
	PrepareNativeGroupCapacity();
	PrepareNativeBuildQueue();
	PrepareDyndataGuard();
	PrepareNativeCommands();
	PrepareNativeCommandMarker();
	PrepareNativeOrderStream();
	vrv::satrts::InstallHooks();
	vrv::satrts::InvalidateRouteCache();
	vrv::perf::BumpRenderLifecycleEpoch();
	vrv::worldindex::Arm(true);
	VrvLogSetAsync(true);
	LogModuleProvenance();
	vrv::worldindex::SetActiveWorld(GetCurWorld());
	vrv::satmap::Install(); // The minimap turned with the Satellite camera (T-645).
	PrepareMapRoutes();
	PreparePilotFallingPhysics();
	PrepareLaserRocket();
	PrepareCrosshairSharp();
	PrepareRuntimeBoost();
	PrepareRenderStores();
	PrepareMeshBuildGuard();
	PrepareTurretTarget();
	PrepareRigApproach();
	vrv::objects::Initialize();
	vrv::checksum::Initialize();
	if (Mission == NULL)
		Mission = BuildMission();
	Mission->InitialSetup();
	SubscribeMissionCallbacks();
	missionStart.Leave("setup",entered);
}

bool DLLAPI Save(bool misnSave)
{
	if (Mission == NULL)
		return true;
	// A Camera Pod is created by this DLL at runtime and is not part of the
	// mission, so a save that stored it as the player's craft came back as
	// "SObject Object lost" and the loaded mission died a second later.
	// Save from the craft the pod was entered from, then give the pod back.
	const Handle pod = GetPlayerHandle();
	const Handle craft = vrv::video::CameraPodReturnCraft();
	if (craft && craft != pod && vrv::editorpods::Valid(pod)) {
		if (!IsAround(craft)) {
			AddToMessagesBox("Camera Pod: the craft this pod was entered from is gone; the save was cancelled.");
			VrvLog("Save refused: the Camera Pod has no live craft to save from");
			return false;
		}
		const int team = GetTeamNum(craft);
		SetAsUser(craft, team);
		const bool saved = Mission->Save(misnSave);
		if (IsAround(pod)) SetAsUser(pod, team);
		VrvLog("Save: stored the craft the Camera Pod was entered from, not the runtime pod");
		return saved;
	}
	return Mission->Save(misnSave);
}

bool DLLAPI Load(bool misnSave)
{
	// Loaded objects already contain their saved maxima. Keep AddObject
	// inert until PostLoad restores the rules and marks the loaded handles.
	vrv::doublestats::Reset();
#if defined(VRV_PUBLIC_185)
	if(!vrv::engine185::Install()) {
		VrvLog("Public 2.0.185 event adapters: FAILED (native signature conflict)");
		return false;
	}
#endif
	if(!PreparePilotSteering())return false;
	missionStart.Begin();
	if(vrv::defaults::Apply()) VrvLog("New-user defaults: ready");
	const ULONGLONG entered=missionStart.Enter("engine");
	PrepareHostPolicy();
	FilterAmmoText();
	PrepareClassicWreckCrash();
	PrepareChunkBounce();
	PrepareNativeWorldMotion();
	PrepareNativeGroupCapacity();
	PrepareNativeBuildQueue();
	PrepareDyndataGuard();
	PrepareNativeCommands();
	PrepareNativeCommandMarker();
	PrepareNativeOrderStream();
	vrv::satrts::InstallHooks();
	vrv::satrts::InvalidateRouteCache();
	vrv::perf::BumpRenderLifecycleEpoch();
	vrv::worldindex::Arm(true);
	VrvLogSetAsync(true);
	LogModuleProvenance();
	vrv::worldindex::SetActiveWorld(GetCurWorld());
	vrv::satmap::Install(); // The minimap turned with the Satellite camera (T-645).
	PrepareMapRoutes();
	PrepareLaserRocket();
	PrepareCrosshairSharp();
	PrepareRuntimeBoost();
	PrepareRenderStores();
	PrepareMeshBuildGuard();
	PrepareTurretTarget();
	PrepareRigApproach();
	vrv::objects::Initialize();
	vrv::checksum::Initialize(true);
	// Classic wrecks need ObjectKilled for AI craft as well as players,
	// including Instant Action and restored games.
	WantBotKillMessages();
	InitClassicWrecks();
	if (Mission == NULL)
		Mission = BuildMission();
	// Saved games and network joins can enter through Load without a new
	// InitialSetup; PostRun removed the previous subscriptions.
	SubscribeMissionCallbacks();
	const bool loaded=Mission->Load(misnSave);
	// The mission tail restores the authoritative HostPolicy mask inside Mission->Load();
	// configure PilotDescent only once the loaded policy is available.
	if(loaded) PreparePilotFallingPhysics();
	missionStart.Leave("load",entered);
	return loaded;
}

bool DLLAPI PostLoad(bool misnSave)
{
	if (Mission == NULL)
		return true;
	const ULONGLONG entered=missionStart.Enter("engine");
	const bool loaded=Mission->PostLoad(misnSave);
	if(loaded) {
		vrv::satrts::InvalidateRouteCache();
		vrv::perf::BumpRenderLifecycleEpoch();
		vrv::worldindex::InvalidateAll();
		vrv::combat::MeasureResync();
		// Loading ended: the UI tick classifies the first gameplay frames, and
		// the few straddling the boundary are explicit transition frames.
		vrv::perf::SetLoading(false);
		vrv::performance::frameWindow.MarkTransition(3);
	}
	missionStart.Leave("postload",entered);
	return loaded;
}

void DLLAPI AddObject(Handle h)
{
	vrv::perf::AttrScope attrScope(vrv::perf::AttrBucket::HookOutsideUpdate);
	const ULONGLONG entered=GetTickCount64();
	vrv::worldindex::OnObjectAdded(GetCurWorld());
	if(GetCurWorld()==0) vrv::combat::MeasureAdd(h);
	vrv::objects::Lifecycle("add",h);
	if(GetCurWorld()==0 && IsAround(h) && IsBuilding(h)) {
		const Vector pos=GetPosition(h);
		vrv::satrts::InvalidateRouteRegion(pos.x, pos.z, 96.0f, true);
	}
	vrv::editorpods::Add(h);
	vrv::doublestats::Apply(h);
	NoteClassicWreckAdded(h);
	vrv::mdm::Add(h);
	if (Mission)
		Mission->AddObject(h);
	missionStart.Object(entered);
}

static Handle s_LastPlayerPilot = 0;

void DLLAPI DeleteObject(Handle h)
{
	vrv::perf::AttrScope attrScope(vrv::perf::AttrBucket::HookOutsideUpdate);
	const int curWorld = GetCurWorld();
	vrv::worldindex::BeginDeleteObject(curWorld);
	if(vrv::ragdoll::Enabled() && GetCurHealth(h) <= 0)
	{
		Handle curPlayer = GetPlayerHandle();
		const bool boardedCraft = (h != 0) && (h == s_LastPlayerPilot) &&
			(curPlayer != 0) && (curPlayer != h) && IsAround(curPlayer) &&
			IsAlive(curPlayer) && !IsPerson(curPlayer) && GetDistance(h, curPlayer) < 20.0f;
		if(boardedCraft)
			vrv::ragdoll::NoteBoarding(h);
		else
			vrv::ragdoll::ObserveDeath(h, 0);
	}
	vrv::objects::Lifecycle("delete",h);
	vrv::doublestats::Remove(h);
	if(curWorld==0) {
		if(IsAround(h) && IsBuilding(h)) {
			const Vector pos=GetPosition(h);
			vrv::satrts::InvalidateRouteRegion(pos.x, pos.z, 96.0f, true);
		}
		vrv::satrts::NotifyUnitRemoved(h);
	}
	NoteClassicWreckGone(h);
	vrv::mdm::Remove(h);
	if (Mission)
		Mission->DeleteObject(h);
	vrv::worldindex::EndDeleteObject(curWorld);
}

namespace {
static vrv::hopaim::Saved s_HopAim;

static void UpdateHopAim(void)
{
	if (GetCurWorld() != 0) return;
	// Camera state is local. Writing a pilot matrix from it in lockstep world
	// zero would give each peer a different simulation state.
	if (IsNetworkOn())
	{
		vrv::hopaim::Clear(s_HopAim);
		return;
	}
	const Handle me = GetPlayerHandle();
	if (!me)
	{
		vrv::hopaim::Advance(s_HopAim);
		return;
	}
	const int team = GetLocalPlayerTeamNumber();
	const bool person = IsPerson(me);
	if (person)
	{
		if (vrv::hopaim::Due(s_HopAim, team, person))
		{
			Matrix m;
			GetPosition(me, m);
			const vrv::hopaim::Point pilotEye{ m.posit.x, m.posit.y + 1.8f, m.posit.z };
			// No verified surface trace is available here. Preserve the outgoing
			// direction; a selected object or an invented 100 m convergence point
			// can pull the reticle away from what the player was actually aiming at.
			const float aimLength = std::sqrt(s_HopAim.dir.x * s_HopAim.dir.x +
				s_HopAim.dir.y * s_HopAim.dir.y + s_HopAim.dir.z * s_HopAim.dir.z);
			const vrv::hopaim::Direction compensatedDir{
				s_HopAim.dir.x / aimLength, s_HopAim.dir.y / aimLength, s_HopAim.dir.z / aimLength };

			float fx = compensatedDir.x;
			float fz = compensatedDir.z;
			const float len = std::sqrt(fx * fx + fz * fz);
			if (len > 1e-4f)
			{
				fx /= len;
				fz /= len;
				m.front = Vector(fx, 0.0f, fz);
				m.up = Vector(0.0f, 1.0f, 0.0f);
				m.right = Vector(fz, 0.0f, -fx);
				SetPosition(me, m);
				vrv::worldindex::InvalidateSpatial(0);
			}
			const Vector pCamPos(pilotEye.x, pilotEye.y, pilotEye.z);
			const Vector pCamDir(compensatedDir.x, compensatedDir.y, compensatedDir.z);
			SetCameraPosition(pCamPos, pCamDir);
			vrv::hopaim::Clear(s_HopAim);
		}
	}
	else
	{
		Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
		GetCameraPosition(camera, dir);
		vrv::hopaim::Arm(s_HopAim, team,
			vrv::hopaim::Point{ camera.x, camera.y, camera.z },
			vrv::hopaim::Direction{ dir.x, dir.y, dir.z });
	}
	vrv::hopaim::Advance(s_HopAim);
}
}

void DLLAPI Update(void)
{
	// T-1066 / P0-09: this call is the DLL's whole per-turn work, and the engine
	// may run ten of them inside one slow frame. Nesting-aware AttrScope splits
	// DllUpdate from MissionExecute and inner nav/rig/render-prep scopes cleanly.
	vrv::perf::AttrScope dllAttrScope(vrv::perf::AttrBucket::DllUpdate);
	const std::uint64_t entered = vrv::motion::Trace::Now();
	const int curWorld = GetCurWorld();
	vrv::worldindex::BeginTurn(curWorld);
	missionStart.FirstTurn();
	if(GetCurWorld() == 0)
	{
		vrv::video::ArmPerformance();
		Handle curPlayer = GetPlayerHandle();
		if(curPlayer && IsAround(curPlayer) && IsPerson(curPlayer) && IsAlive(curPlayer))
			s_LastPlayerPilot = curPlayer;
	}
	RefreshBettyText();
	{
		vrv::perf::AttrScope msnAttrScope(vrv::perf::AttrBucket::MissionExecute);
		vrv::motion::Scope timing(vrv::motion::Phase::Mission,vrv::motion::trace.Enabled()?GetCurWorld():-1,
			vrv::motion::trace.Enabled()?vrv::physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr))):-1);
		if (Mission)
			Mission->Execute();
		if(!IsNetworkOn() || !vrv::physics::nativeWorldMotion.Active()) UpdateClassicWrecks();
	}
	vrv::motion::FlushProbe();
	vrv::objects::Flush();
	UpdateHopAim();
	vrv::campod::Tick();
	vrv::editorpods::Tick();
	vrv::mdm::Update();
	vrv::motion::turnCost.Add(vrv::motion::Trace::Now() - entered);
}

void DLLAPI PostRun(void)
{
	s_LastPlayerPilot = 0;
	// A new mission starts outside any previous mission's late frames, so its
	// first optional presentation work is not held by the lasts one's frame.
	vrv::perf::Reset();
	vrv::perf::attribution.Reset();
	vrv::worldindex::Arm(false);
	VrvLogFlush();
	VrvLogSetAsync(false);
	missionStart.End();
	vrv::hostpolicy::ResetSession();
	vrv::doublestats::Reset();
	vrv::campod::Reset();
	vrv::video::End();
	vrv::editorpods::pending.Clear();
	vrv::mdm::Reset();
	if(vrv::meshbuild::guard.Active()) {
		const auto& c=vrv::meshbuild::Guard::Counters();
		VrvLog("Mesh build guard: %ld group and %ld edge builds, %ld of them on the render helper thread, %ld draws waited for another thread's build, %ld meshes with bad group data, %ld bits lost to a stale engine store set again without a rebuild, %ld partly initialized meshes rebuilt instead of drawn",
			c.groupBuilds,c.edgeBuilds,c.helperBuilds,c.waited,c.badGroups,c.lostBits,c.reclaimed);
		const auto table=vrv::meshbuild::Guard::CompletionTable();
		VrvLog("Mesh build guard completion table: capacity %zu used %zu, %ld growths, %ld refusals, %ld degraded builds, journal %zu, %ld completions dropped, %ld bits set again over dropped completions, %ld faulted builds (%ld unrecorded)",
			table.capacity,table.used,table.growths,table.exhausted,table.degraded,table.journal,table.dropped,table.droppedBits,c.faultedBuilds,c.faultsDropped);
		if(!vrv::meshbuild::guard.Remove()) VrvLog("Mesh build guard: restore not finished (retried when this DLL runs a mission again) [state=%s]",vrv::meshbuild::Name(vrv::meshbuild::guard.Current()));
	}
	if(!vrv::radargrid::renderer.Remove()) VrvLog("Radar grid adapter: restore unavailable");
	if(!vrv::maproutes::adapter.Remove()) VrvLog("Map radar routes overlay: restore unavailable");
	vrv::radarroutes::Clear();
	vrv::radarroutes::ResetSettings();
	if(!vrv::mapheading::stick.Remove()) VrvLog("Map radar stick: restore unavailable");
	if(vrv::mapfog::fog.Installed())
		VrvLog("Map radar fog: %u repaints, %u map pictures, frames %u from the map's bounds and %u from the panel",
			vrv::mapfog::fog.Repaints(), vrv::mapfog::fog.Generation(), vrv::mapfog::fog.BoundsFrames(), vrv::mapfog::fog.PanelFrames());
	if(!vrv::mapfog::fog.Remove()) VrvLog("Map radar fog: restore unavailable");
	vrv::satmap::Remove();
	vrv::satrts::RemoveHooks();
	vrv::hopaim::Clear(s_HopAim);
	if(!vrv::laserrocket::Remove()) VrvLog("Laser rocket adapter: restore unavailable");
	vrv::hudsharp::LiveSink() = nullptr;
	if(s_HostCrosshairSharp) {
		s_HostCrosshairSharp = nullptr;
	} else {
		if(!vrv::crosshairsharp::adapter.Remove()) VrvLog("Crosshair sharp sampler: restore unavailable");
	}
	{
		// T-1094: every outcome but "nothing was applied" is logged. T-1100:
		// the ledger survives this DLL, so a restore refused here is taken over
		// by the next mission's DLL.
		namespace rs = vrv::renderstores;
		const auto stores = rs::Remove();
		const auto& patch = rs::Instance();
		if(stores != rs::Result::Idle)
			VrvLog("Render store accelerator restore: %s [state=%s, protection owed=%d, flush owed=%d]",
				rs::Describe(stores), rs::Name(patch.Current()), patch.Unlocked() ? 1 : 0, patch.FlushOwed() ? 1 : 0);
	}
	vrv::perf::runtimeBoost.Stop();
	vrv::checksum::Shutdown();
	vrv::objects::Shutdown();
#if defined(VRV_PUBLIC_185)
	if(!vrv::engine185::Remove()) VrvLog("Public 2.0.185 event adapters: restore unavailable");
#endif
	vrv::motion::FlushProbe(true);
	if(vrv::production::rejectedQueues)
		VrvLog("Native production queue guard: %u unresolved queue(s) cancelled this session",vrv::production::rejectedQueues);
	if(!vrv::production::buildQueues.Remove()) VrvLog("Native production queue guard: restore unavailable");
	// T-1107 D4 evidence: commands the engine dispatched off the thread that installed the hook.
	VrvLog("Native command input dispatches this process: %ld (%ld off the main thread)",
		vrv::input::nativeCommands.Calls(),vrv::input::nativeCommands.OffThreadCalls());
	if(!vrv::input::nativeCommands.Remove()) VrvLog("Native command input: restore unavailable (site %s)",
		vrv::nativepatch::Name(vrv::input::nativeCommands.Current()));
	if(!vrv::combatvisuals::Remove()) VrvLog("Combat visuals: restore unavailable");
	if(!vrv::thirdperson::Remove()) VrvLog("Third person views: restore unavailable");
	if(!vrv::exhaust::render.Remove()) VrvLog("Engine exhaust: restore unavailable");
	if(!vrv::stabilizedarmament::barrelUpdated.Remove()) VrvLog("Tracked armament stabilization: restore unavailable");
	if(!vrv::turrettarget::adapter.Remove()) VrvLog("Native combat/turret pilot-last targeting: restore unavailable");
	if(!vrv::rigapproach::adapter.Remove()) VrvLog("Native builder near-side approach: restore unavailable");
	if(!vrv::marker::nativeMarker.Remove()) VrvLog("Native command marker: restore unavailable");
	// T-1108 D4 evidence: observer calls the engine made off the thread that installed the stream.
	VrvLog("Native MPI order stream observations this process: %ld (%ld off the main thread)",
		vrv::orders::engineStream.Calls(),vrv::orders::engineStream.OffThreadCalls());
	if(!vrv::orders::engineStream.Remove()) VrvLog("Native MPI order stream: restore unavailable (archive %s, replay %s)",
		vrv::nativepatch::Name(vrv::orders::engineStream.ArchiveState()),vrv::nativepatch::Name(vrv::orders::engineStream.ReplayState()));
	if(!vrv::orders::playerGroupGuard.Remove()) VrvLog("Native player group disconnect guard: restore unavailable (site %s)",
		vrv::nativepatch::Name(vrv::orders::playerGroupGuard.Current()));
	vrv::motion::trace.Reset(false);
	vrv::hover::ClearPrediction();
	vrv::hover::jetProtected.clear();
	if(!vrv::physics::nativeWorldMotion.Remove()) VrvLog("Native world motion: restore unavailable");
	if(!vrv::physics::pilotFalling.Remove()) VrvLog("Pilot falling physics: restore unavailable");
	if(!vrv::pilotsteer::adapter.Remove()) VrvLog("Pilot flick input: restore unavailable");
	if(!vrv::pilotinput::adapter.Remove()) VrvLog("Pilot retreat input: restore unavailable");
	if(!vrv::mortarbike::adapter.Remove()) VrvLog("Mortar bike chase adapter: restore unavailable");
	if(!vrv::retreatboost::adapter.Remove()) VrvLog("AI veteran retreat boost: restore unavailable");
	vrv::retreatboost::ClearManagedTrips();
	SetClassicWreckCrashOwned(false);
	// T-1107 D4 evidence: decisions the engine took off the thread that installed the hook.
	VrvLog("Native wreck crash decisions this process: %ld (%ld off the main thread)",
		vrv::physics::nativeWreckCrash.Calls(),vrv::physics::nativeWreckCrash.OffThreadCalls());
	if(!vrv::physics::nativeWreckCrash.Remove()) VrvLog("Native wreck crash ownership: restore unavailable (site %s)",
		vrv::nativepatch::Name(vrv::physics::nativeWreckCrash.Current()));
	// T-1107 D4 evidence: contacts the engine asked off the thread that installed the hook.
	VrvLog("Native chunk bounce contacts this process: %ld (%ld off the main thread)",
		vrv::physics::nativeChunkBounce.Calls(),vrv::physics::nativeChunkBounce.OffThreadCalls());
	if(!vrv::physics::nativeChunkBounce.Remove()) VrvLog("Native chunk bounce: restore unavailable (site %s)",
		vrv::nativepatch::Name(vrv::physics::nativeChunkBounce.Current()));
	if(!vrv::physics::nativeJetInput.Remove()) VrvLog("Native jet input: restore unavailable");
	// T-1108 D4 evidence: calls the engine made through Betty filters off the installing thread.
	VrvLog("Betty text filter calls this process: %ld (%ld off the main thread)",
		ammoTextFilter.Calls(),ammoTextFilter.OffThreadCalls());
	if(!ammoTextFilter.Remove()) VrvLog("Betty ammo text filter: restore unavailable (site %s)",
		vrv::nativepatch::Name(ammoTextFilter.Current()));
	VrvLog("Betty trigger filter calls this process: %ld (%ld off the main thread)",
		bettyTriggerFilter.Calls(),bettyTriggerFilter.OffThreadCalls());
	if(!bettyTriggerFilter.Remove()) VrvLog("Betty trigger filter: restore unavailable (site %s)",
		vrv::nativepatch::Name(bettyTriggerFilter.Current()));
	if (Mission == NULL)
		return;
	Mission->PostRun();

	// Every world got its own instance in SetWorld(); free all of them and
	// leave no dangling pointers behind for a later Load().
	if (CurrentWorld >= 0)
		Missions[CurrentWorld] = Mission;
	for (int i = 0; i < 3; ++i)
	{
		delete Missions[i];
		Missions[i] = NULL;
	}
	Mission = NULL;
}

bool DLLAPI AddPlayer(DPID id, int Team, bool ShouldCreateThem)
{
	if (Mission == NULL)
		return false;
	return Mission->AddPlayer(id, Team, ShouldCreateThem);
}

void DLLAPI DeletePlayer(DPID id)
{
	if (Mission)
		Mission->DeletePlayer(id);
}

EjectKillRetCodes DLLAPI PlayerEjected(Handle DeadObjectHandle)
{
	const auto result=Mission?Mission->PlayerEjected(DeadObjectHandle):DoEjectPilot;
	if(result==DoEjectPilot&&GetCurWorld()==0)vrv::combat::Bail(DeadObjectHandle);
	return result;
}

EjectKillRetCodes DLLAPI ObjectKilled(int DeadObjectHandle,int KillersHandle)
{
	vrv::ragdoll::ObserveDeath(DeadObjectHandle, KillersHandle);
	// VRV: the explosion's sound wave and a hover craft's classic wreck, in
	// every mission DLL.
	NoteExplosionWave(DeadObjectHandle);
	SpawnClassicWreck(DeadObjectHandle, KillersHandle);
	if (Mission == NULL)
		return DLLHandled;
	return Mission->ObjectKilled(DeadObjectHandle, KillersHandle);
}

EjectKillRetCodes DLLAPI ObjectSniped(int DeadObjectHandle,int KillersHandle)
{
	if (Mission == NULL)
		return DLLHandled;
	return Mission->ObjectSniped(DeadObjectHandle, KillersHandle);
}

const char * DLLAPI GetNextRandomVehicleODF(int Team)
{
	if (Mission == NULL)
		return "player";
	return Mission->GetNextRandomVehicleODF(Team);
}

void DLLAPI SetWorld(int nextWorld)
{
	if (CurrentWorld >= 0)
		Missions[CurrentWorld] = Mission;
	Mission = Missions[nextWorld];
	CurrentWorld = nextWorld;
	vrv::worldindex::SetActiveWorld(nextWorld);

	// The engine may enter a visual world before its mission instance exists.
	// Construct that world's instance before forwarding SetWorld.
	if (Mission == NULL)
	{
		missionStart.Begin();
		const ULONGLONG entered=missionStart.Enter("engine");
		Mission = BuildMission();
		missionStart.Leave("build",entered);
	}

	Mission->SetWorld(nextWorld);
}

void DLLAPI ProcessCommand(unsigned long crc)
{
	if(crc==CalcCRC("script.vrv.escape.refresh")) RefreshBettyText();
	if(vrv::motion::trace.Enabled() && crc==CalcCRC("script.vrv.tactical.key6"))
		vrv::motion::trace.Request(vrv::motion::RequestStage::UiKey,GetCurWorld(),-1,GetLocalPlayerTeamNumber(),6,0,-1);
	if (Mission)
		Mission->ProcessCommand(crc);
	if(vrv::motion::trace.Enabled() && crc==CalcCRC("script.vrv.escape.refresh")) vrv::motion::PulseProbe();
}

void DLLAPI SetRandomSeed(unsigned long seed)
{
	if (Mission)
		Mission->SetRandomSeed(seed);
}

static MisnExport misnExport;
MisnImport misnImport;

MisnExport * __cdecl GetMisnAPI(MisnImport *import)
{
	misnImport = *import;
	memset(&misnExport, 0, sizeof(misnExport));
	misnExport.version = LATEST_DLL_VERSION;
	misnExport.VersionModifier = LATEST_DLL_VERSION_MODIFIER;
	misnExport.misnImport = &misnImport;
	misnExport.InitialSetup= InitialSetup;
	misnExport.Save = Save;
	misnExport.Load = Load;
	misnExport.PostLoad = PostLoad;
	misnExport.AddObject = AddObject;
	misnExport.DeleteObject = DeleteObject;
	misnExport.Update = Update;
	misnExport.PostRun = PostRun;
	misnExport.AddPlayer = AddPlayer;
	misnExport.DeletePlayer = DeletePlayer;
	misnExport.PlayerEjected = PlayerEjected;
	misnExport.ObjectKilled = ObjectKilled;
	misnExport.ObjectSniped = ObjectSniped;
	misnExport.GetNextRandomVehicleODF = GetNextRandomVehicleODF;
	misnExport.SetWorld = SetWorld;
	misnExport.ProcessCommand = ProcessCommand;
	misnExport.SetRandomSeed = SetRandomSeed;
	CurrentWorld = 0;
	return &misnExport;
}
