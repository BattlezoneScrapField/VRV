// Execute the production factory with minimal mission and network boundaries.
#include <cstdio>
#include <cstdlib>
static bool network = false;
static bool nativeBundle = false, iaPage = false;
bool IsNetworkOn() { return network; }
bool DoesFileExist(const char *) { return nativeBundle; }
void VrvLog(const char *,...) {}
int IFace_GetInteger(const char *) { return iaPage ? 1 : 0; }
int GetVarItemInt(const char *) { return 0; }
static int nativePreparations = 0;
bool PrepareWorkshopRuntimeData() { ++nativePreparations; return true; }
struct DLLBase { virtual ~DLLBase() {} virtual int Kind() const = 0; };
struct Strategy02 : DLLBase { int Kind() const override { return 1; } };
struct instantMission : DLLBase { int Kind() const override { return 2; } };
// The router's stream/callback behavior is executed separately against the
// production header. Here observe only the factory's selected initial route.
namespace vrv {
template<class Instant,class Strategy> struct NativeMissionRouter : DLLBase {
    bool instant;
    explicit NativeMissionRouter(bool value):instant(value) {}
    int Kind() const override {return instant?2:1;}
};
}
#include "strategy_factory_impl.inc"
int main()
{
    for (int pass = 0; pass != 8; ++pass)
    {
        network = (pass & 1) != 0;
        nativeBundle = (pass & 2) != 0;
        iaPage = (pass & 4) != 0;
        const int before = nativePreparations;
        DLLBase *mission = BuildMission();
        int expected = 1;
        int prepareCalls = 1;
#ifdef VRV_DIRECT_SOURCE_MAPS
        if (nativeBundle && iaPage && !network) expected = 2;
#endif
        if (!mission || mission->Kind() != expected || nativePreparations != before + prepareCalls)
        {
            std::fprintf(stderr, "FAIL: network=%d selected the wrong mission\n", network);
            delete mission;
            return EXIT_FAILURE;
        }
        delete mission;
    }
    std::puts("PASS: 8 strategy factory routing checks.");
    return EXIT_SUCCESS;
}
