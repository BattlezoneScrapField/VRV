// T-686: the computer's recycler against the production CpuDirector::DeployRecycler
// (deploy_body.inc, cut from CpuDirector.cpp by Test-RecyclerDeploy.ps1), with a small
// world behind fake SDK calls. One step is a second; the director checks every 5 s.
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "DeployWatch.h"

typedef int Handle;
struct Vector { float x, y, z; Vector(float X = 0, float Y = 0, float Z = 0) : x(X), y(Y), z(Z) {} };
enum { DLL_TEAM_SLOT_RECYCLER = 1, Get_GOClass = 1, CMD_NONE = 0, CMD_DEPLOY = 10, kRECY = 7 };
#define MAX_CPUS 1

static int checks;
static void Check(bool ok, const char *label)
{
	++checks;
	if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); }
}

// The world: a recycler drives to its order's grid point at `drive` m/s, then stands and
// deploys for `deploySeconds`. A new order restarts both. Places in `blocked` never finish.
struct World
{
	float x = 0.f, z = 0.f, tx = 0.f, tz = 0.f;
	float drive = 6.f, pushed = 0.f;
	int command = CMD_NONE, deploySeconds = 18, progress = 0, orders = 0, seconds = 0, deployedAt = -1;
	bool deployed = false;
	float blockedWithin = 0.f; // no room within this of the start
	std::vector<float> radius;
} w;

static float DistanceFromStart(float x, float z) { return std::sqrt(x * x + z * z); }

Handle GetObjectByTeamSlot(int, int) { return kRECY; }
bool IsAround(Handle) { return true; }
void GetObjInfo(Handle, int, char *out) { strcpy_s(out, 64, w.deployed ? "CLASS_RECYCLER" : "CLASS_RECYCLERVEHICLE"); }
bool IsClass(const char *a, const char *b) { return !std::strcmp(a, b); }
bool IsDeployed(Handle) { return w.deployed; }
int GetCurrentCommand(Handle) { return w.command; }
void GetPosition(Handle, Vector &out) { out = Vector(w.x, 0.f, w.z); }
Vector GetVelocity(Handle)
{
	if(w.pushed > 0.f) return Vector(w.pushed, 0.f, 0.f);
	const float dx = w.tx - w.x, dz = w.tz - w.z;
	return (dx * dx + dz * dz > 0.25f) ? Vector(w.drive, 0.f, 0.f) : Vector(0.1f, 0.f, 0.f);
}
void SetCommand(Handle, int command, int, Handle, const Vector &where, int)
{
	w.command = command;
	w.tx = where.x; w.tz = where.z;
	w.progress = 0;
	++w.orders;
}
// A deterministic stand-in: the far end of the range, along +x from where it stands.
Vector SafeGroundNear(const Vector &near_, float minRadius, float maxRadius)
{
	Check(minRadius == vrv::deploywatch::kMIN_ELSEWHERE, "a place elsewhere is at least the minimum away");
	w.radius.push_back(maxRadius);
	return Vector(near_.x + maxRadius, 0.f, near_.z);
}
void VrvLog(const char *, ...) {}

struct CpuDirector
{
	int m_CPUTeamNum[MAX_CPUS] = { 6 }, m_CPUDeployTries[MAX_CPUS] = { 0 }, m_CPUDeployWaits[MAX_CPUS] = { 0 };
	Handle m_CPURecycler[MAX_CPUS] = { kRECY };
	bool m_CPUDeployed[MAX_CPUS] = { false };
	void DeployRecycler(int k);
};
#include "deploy_body.inc"

static void Step()
{
	++w.seconds;
	if(w.command != CMD_DEPLOY || w.deployed) return;
	if(w.pushed > 0.f) return;
	const float dx = w.tx - w.x, dz = w.tz - w.z, d = std::sqrt(dx * dx + dz * dz);
	if(d > 0.5f)
	{
		const float go = (d < w.drive) ? d : w.drive;
		w.x += dx / d * go; w.z += dz / d * go;
		return;
	}
	if(DistanceFromStart(w.x, w.z) < w.blockedWithin) return;
	if(++w.progress >= w.deploySeconds) { w.deployed = true; w.deployedAt = w.seconds; }
}

// Runs the game for up to `seconds`, first check at 5 s, as CpuDirector::Execute.
static void Run(CpuDirector &d, int seconds)
{
	for(int t = 1; t <= seconds && !d.m_CPUDeployed[0]; ++t)
	{
		Step();
		if(t % vrv::deploywatch::kCHECK_SECONDS == 0) d.DeployRecycler(0);
	}
}

int main()
{
	using namespace vrv::deploywatch;

	// The rule itself.
	{
		int waits = 0;
		for(int i = 0; i < kSTILL_CHECKS - 1; ++i) Check(vrv::deploywatch::Check(waits, true, 0.f) == kWAIT, "standing under the limit: no new order");
		Check(StandingChecks(waits) == kSTILL_CHECKS - 1 && OrderChecks(waits) == kSTILL_CHECKS - 1, "the counter holds both numbers");
		Check(vrv::deploywatch::Check(waits, true, 0.f) == kNEW_PLACE && waits == 0, "standing past a full deployment: a new place");
		Check(kSTILL_CHECKS * kCHECK_SECONDS >= 40, "the limit is well above the longest deployment seen (25 s with its drive)");

		waits = 0;
		vrv::deploywatch::Check(waits, true, 0.f); vrv::deploywatch::Check(waits, true, 0.f); vrv::deploywatch::Check(waits, true, 5.f);
		Check(StandingChecks(waits) == 0 && OrderChecks(waits) == 3, "driving is progress: the standing count starts again");

		waits = 3;	// a save made before T-686: 3 checks
		Check(StandingChecks(waits) == 3 && OrderChecks(waits) == 0, "an old save's counter reads as checks standing");
		for(int i = 3; i < kSTILL_CHECKS - 1; ++i) Check(vrv::deploywatch::Check(waits, true, 0.f) == kWAIT, "an old save's recycler waits out the rest");
		Check(vrv::deploywatch::Check(waits, true, 0.f) == kNEW_PLACE, "then a new place");

		waits = 0;
		for(int i = 0; i < kORDER_CHECKS - 1; ++i) Check(vrv::deploywatch::Check(waits, true, 5.f) == kWAIT, "moving: no new order before the hard limit");
		Check(vrv::deploywatch::Check(waits, true, 5.f) == kNEW_PLACE, "moving for the whole hard limit: a new place");

		waits = 0x305;
		Check(vrv::deploywatch::Check(waits, false, 0.f) == kSAME_PLACE && waits == 0, "an order the AIP cancelled is given again at once, where it stands");

		Check(ElsewhereRadius(2) == 40.f && ElsewhereRadius(3) == 50.f, "the radius grows with the orders");
		Check(ElsewhereRadius(4) == kMAX_ELSEWHERE && ElsewhereRadius(19) == kMAX_ELSEWHERE, "and stops at the cap: order 19 was 210 m");
		Check(kMAX_ELSEWHERE == 60.f, "the cap is 60 m");
	}

	// The owner's game: 13 m to the grid point, then an 18 s deployment. One order.
	{
		w = World(); w.x = 0.f; w.tx = 0.f; w.deploySeconds = 18;
		CpuDirector d;
		Run(d, 5);
		Check(w.orders == 1 && d.m_CPUDeployTries[0] == 1, "the first check gives the first order");
		w.tx = 13.f;	// the grid point it drives to
		Run(d, 60);
		Check(d.m_CPUDeployed[0], "the recycler deploys");
		Check(w.orders == 1, "a 13 m drive and an 18 s deployment take one order");
		Check(w.deployedAt <= 40, "deployed within 40 s");
	}
	// A drive that takes half a minute: still one order.
	{
		w = World(); w.drive = 3.f; w.deploySeconds = 18;
		CpuDirector d;
		Run(d, 5);
		w.tx = 90.f;
		Run(d, 90);
		Check(d.m_CPUDeployed[0] && w.orders == 1, "30 s of driving and a deployment take one order");
	}
	// The slowest deployment seen.
	{
		w = World(); w.deploySeconds = 25;
		CpuDirector d;
		Run(d, 60);
		Check(d.m_CPUDeployed[0] && w.orders == 1, "a 25 s deployment is not replaced");
	}
	// No room where it stands: moves on after one order, not far.
	{
		w = World(); w.blockedWithin = 10.f;
		CpuDirector d;
		Run(d, 240);
		std::printf("  no room at the start: deployed at %d s after %d orders\n", w.deployedAt, w.orders);
		Check(d.m_CPUDeployed[0], "no room at the start: it deploys somewhere else");
		Check(w.orders == 2, "one order where it stands, the second elsewhere");
		Check(w.deployedAt <= 90, "and within 90 s");
		for(float r : w.radius) Check(r <= kMAX_ELSEWHERE, "never further than the cap");
	}
	// The numbers of the Wireless.bzn run: an order that needs 25 s, read as standing the
	// whole time. It must not be replaced.
	{
		w = World(); w.drive = 11.f; w.deploySeconds = 23;
		CpuDirector d;
		Run(d, 5);
		w.tx = 11.f;
		Run(d, 60);
		Check(d.m_CPUDeployed[0] && w.orders == 1, "Wireless.bzn: one order");
	}
	// Pushed about, never standing, no deployment: the hard limit still gives new orders.
	{
		w = World(); w.pushed = 3.f;
		CpuDirector d;
		Run(d, 5);
		Check(w.orders == 1, "first order");
		Run(d, kORDER_CHECKS * kCHECK_SECONDS - 5);
		Check(w.orders == 1, "one order for the whole hard limit");
		Run(d, kCHECK_SECONDS * 2);
		Check(w.orders == 2, "then a new one");
	}
	// An AIP's IdleAllCraft cancelled the order: the next check gives it again.
	{
		w = World();
		CpuDirector d;
		Run(d, 5);
		w.command = CMD_NONE;
		Run(d, 5);
		Check(w.orders == 2, "a cancelled order comes back at the next check");
		Check(w.radius.empty(), "where it stands, not elsewhere");
		Run(d, 60);
		Check(d.m_CPUDeployed[0] && w.orders == 2, "and the recycler deploys");
	}
	std::printf("PASS: %d computer recycler deployment checks.\n", checks);
	return 0;
}
