// T-936: one service pod credits one refresh to one craft, once. The engine
// calls PrePickupPowerup every frame a craft overlaps a pod the callback keeps
// allowing (a full pocket never takes it), so the same (craft, pod) pair
// arrives thousands of times; the credit must answer once: one log line, one
// stocked charge, one queued effect, and nothing for any repeat. The header's
// engine side (ScriptUtils.h, MapUtils.h, VrvLog.h) is stubbed by
// Test-ServiceRefresh.ps1 in the work dir; the pocket and the trip rules are
// the real engine-free headers the mission DLL compiles.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include <ScriptUtils.h>

static std::map<Handle, std::string> g_ClassOf, g_OdfOf;
static std::map<Handle, bool> g_AliveOf;
static int g_Logs = 0, g_Blasts = 0;

static bool IsAround(Handle h) { return g_AliveOf.count(h) && g_AliveOf[h]; }
static bool GetObjInfo(Handle h, ObjectInfoType, char out[64]) { strcpy_s(out, 64, g_ClassOf[h].c_str()); return true; }
static bool Vrv185GetEntityOdf(Handle h, char out[64], size_t) { strcpy_s(out, 64, g_OdfOf[h].c_str()); return true; }
static int GetCurWorld() { return 0; }
static void GetPosition(Handle, Matrix &m) { m.posit.x = 1.0f; m.posit.y = 2.0f; m.posit.z = 3.0f; }
static void BuildExplosion(const char *, const Vector &, Handle) { ++g_Blasts; }
void VrvLog(const char *, ...) { ++g_Logs; }

#include "ServiceRefresh.h"

static int checks = 0;
static void Check(bool pass, const char *text)
{
	++checks;
	if(!pass)
	{
		std::fprintf(stderr, "FAIL: %s\n", text);
		std::exit(1);
	}
}

static Handle Craft(int id)
{
	g_AliveOf[id] = true;
	g_ClassOf[id] = "CLASS_CRAFT";
	return id;
}

static Handle Pod(int id)
{
	g_AliveOf[id] = true;
	g_ClassOf[id] = "CLASS_POWERUP_SERVICE";
	return id;
}

int main()
{
	using namespace vrv::servicefx;

	const Handle craft = Craft(1), other = Craft(2);
	const Handle pod = Pod(10), pod2 = Pod(11);

	// The class route classifies the pod without any ODF walk.
	Check(ServicePod(pod), "a live CLASS_POWERUP_SERVICE handle is a service pod");
	g_AliveOf[pod] = false;
	Check(!ServicePod(pod), "a dead handle is no service pod");
	g_AliveOf[pod] = true;

	// First callback: one charge, one log line, one pending refresh.
	vrv::pocket::Of(craft).charges = 0;
	int before = g_Logs;
	PrePickedUp(0, craft, pod);
	Check(g_Logs == before + 1, "the first callback of a pod logs once");
	Check(vrv::pocket::Of(craft).charges == 1, "the first callback stocks one charge");
	Check(PendingUnits().size() == 1 && PendingUnits()[0] == craft, "the first callback queues one refresh");

	// Every repeated callback of the same (craft, pod): nothing at all.
	for(int i = 0; i < 1000; ++i)
		PrePickedUp(0, craft, pod);
	Check(g_Logs == before + 1, "a thousand repeats of the same pod log nothing more");
	Check(vrv::pocket::Of(craft).charges == 1, "a thousand repeats stock no extra charge");
	Check(PendingUnits().size() == 1, "a thousand repeats queue no extra refresh");

	// Another craft on the same pod: its own first credit.
	PrePickedUp(0, other, pod);
	Check(g_Logs == before + 2, "another craft's first callback on the same pod is its own credit");
	Check(PendingUnits().size() == 2, "another craft queues its own refresh");

	// A different pod for the first craft: a new credit.
	PrePickedUp(0, craft, pod2);
	Check(g_Logs == before + 3, "a new pod is a new credit for the same craft");
	Check(vrv::pocket::Of(craft).charges == 2, "the new pod stocks the second charge");

	// World 1 never credits or queues anything.
	{
		const int pending = (int)PendingUnits().size();
		int beforeWorld = g_Logs;
		PrePickedUp(1, craft, Pod(12));
		Check(g_Logs == beforeWorld && PendingUnits().size() == pending, "world 1 credits nothing and queues nothing");
	}

	// Flush emits one effect per queued credit and clears the queue; a repeat
	// after the flush still owes nothing.
	const int queued = (int)PendingUnits().size();
	Flush();
	Check(g_Blasts == queued && PendingUnits().empty(), "flush emits one effect per queued credit and clears the queue");
	PrePickedUp(0, craft, pod);
	Check(g_Logs == before + 3 && PendingUnits().empty(), "a repeat after the flush logs nothing and queues nothing");

	std::printf("PASS: %d service refresh credit checks\n", checks);
	return 0;
}
