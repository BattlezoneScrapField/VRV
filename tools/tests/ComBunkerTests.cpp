#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "ComBunkerToggle.h"
#include "SatelliteRts.h"

static int g_checks = 0;
static void Check(bool ok, const char *msg) {
    ++g_checks;
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

// Dummy mock objects for FindFriendlyPoweredCommTerminal test
struct MockObject {
    int team;
    bool around;
    bool alive;
    bool powered;
    const char *cls;
};

static std::vector<MockObject> s_mockObjects;

bool GetAllGameObjectHandles(size_t &count, Handle *out) {
    if (!out) {
        count = s_mockObjects.size();
        return false; // public SDK: size query returns false with required capacity
    }
    if(count<s_mockObjects.size()){count=s_mockObjects.size();return false;}
    const size_t n = s_mockObjects.size();
    for (size_t i = 0; i < n; ++i) {
        out[i] = static_cast<Handle>(i + 1);
    }
    count = n;
    return true;
}

bool IsAround(Handle h) {
    const size_t idx = static_cast<size_t>(h - 1);
    return idx < s_mockObjects.size() && s_mockObjects[idx].around;
}

bool IsAlive2(Handle h) {
    const size_t idx = static_cast<size_t>(h - 1);
    return idx < s_mockObjects.size() && s_mockObjects[idx].alive;
}

bool IsPowered(Handle h) {
    const size_t idx = static_cast<size_t>(h - 1);
    return idx < s_mockObjects.size() && s_mockObjects[idx].powered;
}

int GetTeamNum(Handle h) {
    const size_t idx = static_cast<size_t>(h - 1);
    return (idx < s_mockObjects.size()) ? s_mockObjects[idx].team : 0;
}

bool GetObjInfo(Handle h, int, char *out) {
    const size_t idx = static_cast<size_t>(h - 1);
    if (idx >= s_mockObjects.size() || !s_mockObjects[idx].cls) return false;
    strcpy_s(out, 64, s_mockObjects[idx].cls);
    return true;
}

int main() {
    using namespace vrv::combunker;
    using namespace vrv::satrts;

    // 1. Comm Terminal Class Matching
    Check(IsCommTerminalClass("CLASS_COMMBUNKER"), "CLASS_COMMBUNKER matches comm terminal");
    Check(IsCommTerminalClass("class_commbunker"), "Case-insensitive CLASS_COMMBUNKER matches");
    Check(IsCommTerminalClass("CLASS_COMMTOWER"), "CLASS_COMMTOWER matches comm terminal");
    Check(IsCommTerminalClass("CLASS_COMMVEHICLE"), "CLASS_COMMVEHICLE matches comm terminal");
    Check(!IsCommTerminalClass("CLASS_RECYCLER"), "CLASS_RECYCLER is not a comm terminal");
    Check(!IsCommTerminalClass("CLASS_FACTORY"), "CLASS_FACTORY is not a comm terminal");
    Check(!IsCommTerminalClass("CLASS_WINGMAN"), "CLASS_WINGMAN is not a comm terminal");
    Check(!IsCommTerminalClass(nullptr), "nullptr is safely rejected");

    // 2. Command Panel Slot 4 Ownership
    Check(CommandPanelOwnsSlot4(128, false, false), "Panel mode 128 owns slot 4 (builder/squad)");
    Check(CommandPanelOwnsSlot4(0, true, false), "Active squad member 4 owns slot 4");
    Check(CommandPanelOwnsSlot4(0, false, true), "AutoDeploy in slot 4 owns slot 4");
    Check(!CommandPanelOwnsSlot4(0, false, false), "Idle panel does not own slot 4");
    Check(!CommandPanelOwnsSlot4(1, false, false), "Squad 1 panel does not own slot 4");
    Check(!CommandPanelOwnsSlot4(2, false, false), "Squad 2 panel does not own slot 4");

    // 3. ShouldToggleComBunker Decision Logic
    // In FPS:
    Check(!ShouldToggleComBunker(false, true, true), "FPS: panel owning slot 4 suppresses bunker toggle");
    Check(!ShouldToggleComBunker(false, false, false), "FPS: no powered comm facility suppresses bunker toggle");
    Check(ShouldToggleComBunker(false, false, true), "FPS: unowned slot 4 with powered comm facility triggers toggle");
    // In Satellite View the view's own Logout wins over the stock panel:
    Check(ShouldToggleComBunker(true, true, true), "Satellite: an open command panel does not swallow the exit toggle");
    Check(ShouldToggleComBunker(true, false, false), "Satellite: unowned slot 4 exits to FPS even if comm lost");
    Check(ShouldToggleComBunker(true, false, true), "Satellite: unowned slot 4 exits to FPS");

    // 4. ResolveDigit Priority Matrix (SatelliteRts.h integration)
    SelectionController sel;
    Settings modernCfg{};
    modernCfg.profile = PROFILE_WASD;

    // Bare 4 with toggle enabled -> DIGIT_COMBUNKER_TOGGLE
    DigitDecision d1 = sel.ResolveDigit(4, false, false, false, false, true, 1.0, modernCfg);
    Check(d1.kind == DIGIT_COMBUNKER_TOGGLE, "Bare Key 4 with toggle enabled yields DIGIT_COMBUNKER_TOGGLE");

    // Bare 4 with toggle disabled -> DIGIT_RECALL_GROUP
    DigitDecision d2 = sel.ResolveDigit(4, false, false, false, false, false, 1.0, modernCfg);
    Check(d2.kind == DIGIT_RECALL_GROUP, "Bare Key 4 with toggle disabled yields DIGIT_RECALL_GROUP");

    // Ctrl+4 -> DIGIT_ASSIGN_GROUP regardless of toggle setting
    DigitDecision d3 = sel.ResolveDigit(4, true, false, false, false, true, 1.0, modernCfg);
    Check(d3.kind == DIGIT_ASSIGN_GROUP && d3.groupSlot == 4, "Ctrl+4 assigns control group 4");

    // Alt+4 with toggle enabled -> recalls group 4
    DigitDecision d4 = sel.ResolveDigit(4, false, false, true, false, true, 1.0, modernCfg);
    Check(d4.kind == DIGIT_RECALL_GROUP && d4.groupSlot == 4, "Alt+4 recalls group 4 when toggle enabled");

    // An open command panel still passes 1..0 to the engine, but bare 4 is
    // the Satellite view's Logout and must not be swallowed by it.
    DigitDecision d5 = sel.ResolveDigit(4, false, false, false, true, true, 1.0, modernCfg);
    Check(d5.kind == DIGIT_COMBUNKER_TOGGLE, "Open command panel keeps bare 4 as the Satellite Logout");

    // 5. FindFriendlyPoweredCommTerminal World Scanner
    s_mockObjects.clear();
    // Index 1 (handle 1): friendly unpowered bunker
    s_mockObjects.push_back({1, true, true, false, "CLASS_COMMBUNKER"});
    // Index 2 (handle 2): enemy powered bunker
    s_mockObjects.push_back({2, true, true, true, "CLASS_COMMBUNKER"});
    // Index 3 (handle 3): friendly destroyed powered bunker
    s_mockObjects.push_back({1, true, false, true, "CLASS_COMMBUNKER"});
    // Index 4 (handle 4): friendly powered factory
    s_mockObjects.push_back({1, true, true, true, "CLASS_FACTORY"});
    // Index 5 (handle 5): friendly powered comm tower
    s_mockObjects.push_back({1, true, true, true, "CLASS_COMMTOWER"});

    Handle found = FindFriendlyPoweredCommTerminal(1);
    Check(found == 5, "FindFriendlyPoweredCommTerminal locates the friendly powered comm tower (handle 5)");

    // If handle 5 loses power, no valid comm terminal remains for team 1
    s_mockObjects[4].powered = false;
    Handle notFound = FindFriendlyPoweredCommTerminal(1);
    Check(notFound == 0, "No valid comm terminal found when all friendly comm facilities are unpowered");

    s_mockObjects.assign(2048,{1,true,true,true,"CLASS_WINGMAN"});
    s_mockObjects.push_back({1,true,true,true,"CLASS_COMMBUNKER"});
    Check(FindFriendlyPoweredCommTerminal(1)==2049,"loaded large world finds a bunker beyond the old 1024-object buffer");
    s_mockObjects[2048].powered=false;
    Check(!FindFriendlyPoweredCommTerminal(1),"large-world scan still requires powered friendly communication");

    std::printf("PASS: %d Com Bunker toggle, priority resolution, and scanner checks.\n", g_checks);
    return 0;
}
