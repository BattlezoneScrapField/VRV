#include "EditorPath.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <limits>

static int checks = 0;
static void Check(bool ok, const char* msg) {
    ++checks;
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

static float FakeHeight(float x, float z) {
    return 10.0f + std::sin(x * 0.05f) * 2.0f + std::cos(z * 0.05f) * 2.0f;
}

int main() {
    using namespace vrv::editorpath;

    // 1. Verify Presets
    Check(kPRESET_COUNT >= 14, "Preset count >= 14");
    const PathPreset* p1 = FindPreset("Player_1");
    Check(p1 != nullptr, "FindPreset Player_1 found");
    Check(p1->category == CAT_SPAWN, "Player_1 is CAT_SPAWN");
    Check(p1->required1v1, "Player_1 required for 1v1");

    const PathPreset* edge = FindPreset("edge_path");
    Check(edge != nullptr, "FindPreset edge_path found");
    Check(edge->category == CAT_BOUNDARY, "edge_path is CAT_BOUNDARY");
    Check(edge->defaultType == 2, "edge_path default is Loop (2)");

    const PathPreset* atk = FindPreset("attack1");
    Check(atk != nullptr, "FindPreset attack1 found");
    Check(atk->category == CAT_ATTACK, "attack1 is CAT_ATTACK");

    // Case-insensitivity check
    Check(FindPreset("PLAYER_1") == p1, "FindPreset case-insensitive");
    Check(FindPreset("EDGE_PATH") == edge, "FindPreset case-insensitive edge");

    // 2. Color heuristics
    float col[4] = {};
    GetPathColor("Player_1", col);
    Check(col[1] > 0.8f && col[0] < 0.3f, "Player_1 color is green");
    GetPathColor("Enemy_11", col);
    Check(col[0] > 0.8f && col[1] < 0.4f, "Enemy_11 color is red");
    GetPathColor("edge_path", col);
    Check(col[2] > 0.8f && col[0] < 0.3f, "edge_path color is cyan");

    // 3. AI Checklist Scoring
    std::vector<PathEntry> emptyMap;
    AiChecklist emptyCheck = EvaluateChecklist(emptyMap);
    Check(emptyCheck.score == 0, "Empty map score is 0");
    Check(!emptyCheck.hasPlayer1, "Empty map lacks Player_1");

    // Map with Player 1 and Enemy 11
    std::vector<PathEntry> basicMap = {
        { "Player_1", 1, 0 },
        { "Enemy_11", 1, 0 }
    };
    AiChecklist basicCheck = EvaluateChecklist(basicMap);
    Check(basicCheck.hasPlayer1 && basicCheck.hasEnemy11, "Basic map has P1 and E11");
    Check(basicCheck.score == 40, "Basic map score is 40 (20+20)");

    // Full 1v1 Duel Map
    std::vector<PathEntry> full1v1 = {
        { "Player_1", 1, 0 },
        { "Enemy_11", 1, 0 },
        { "edge_path", 4, 2 }, // closed loop boundary
        { "attack1", 4, 0 },
        { "attack2", 3, 0 },
        { "attack3", 3, 0 },
        { "11patrol1", 4, 2 },
        { "11patrol2", 3, 2 },
        { "11mlay1", 3, 0 },
        { "11mlay2", 3, 0 },
        { "hold1", 1, 0 },
        { "hold2", 1, 0 }
    };
    AiChecklist fullCheck = EvaluateChecklist(full1v1);
    Check(fullCheck.hasPlayer1, "Full map has Player_1");
    Check(fullCheck.hasEnemy11, "Full map has Enemy_11");
    Check(fullCheck.hasEdgePath, "Full map has edge_path (4 pts)");
    Check(fullCheck.attackCount == 3, "Full map has 3 attack routes");
    Check(fullCheck.patrolCount == 2, "Full map has 2 patrol routes");
    Check(fullCheck.mlayCount == 2, "Full map has 2 mlay routes");
    Check(fullCheck.holdCount == 2, "Full map has 2 hold points");
    Check(fullCheck.score == 100, "Full 1v1 map achieves 100% readiness score");

    // 4. Procedural Geometry Generation
    DynamicMesh<256, 512> mesh;

    // Boundary wall segment
    float bottomCol[4] = { 0.1f, 0.85f, 1.0f, 0.85f };
    float topCol[4] = { 0.1f, 0.85f, 1.0f, 0.0f };
    bool okWall = BuildBoundaryWallSegment(0.0f, 0.0f, 50.0f, 0.0f, 35.0f, bottomCol, topCol, 0.5f, 0.5f, FakeHeight, mesh);
    Check(okWall, "Boundary wall segment built successfully");
    Check(mesh.vertexCount == 4, "Wall segment produced 4 vertices");
    Check(mesh.indexCount == 12, "Wall segment produced 12 indices (2-sided quads)");
    Check(mesh.vertices[0].a == 0.85f, "Bottom alpha is 0.85");
    Check(mesh.vertices[2].a == 0.0f, "Top alpha is 0.0 (faded)");
    Check(mesh.vertices[2].y > mesh.vertices[0].y + 30.0f, "Top vertex is 35m elevated");

    // Diamond marker
    mesh.Clear();
    bool okDiamond = BuildDiamondMarker(100.0f, 200.0f, 2.5f, bottomCol, 0.5f, 0.5f, FakeHeight, mesh);
    Check(okDiamond, "Diamond marker built successfully");
    Check(mesh.vertexCount == 4, "Diamond produced 4 vertices");
    Check(mesh.indexCount == 6, "Diamond produced 6 indices (2 triangles)");

    // Beacon pillar
    mesh.Clear();
    bool okBeacon = BuildBeaconPillar(50.0f, 50.0f, 1.0f, 15.0f, bottomCol, topCol, 0.5f, 0.5f, FakeHeight, mesh);
    Check(okBeacon, "Beacon pillar built successfully");
    Check(mesh.vertexCount == 8, "Cross-pillar produced 8 vertices");
    Check(mesh.indexCount == 24, "Cross-pillar produced 24 indices");

    // Floating digit
    mesh.Clear();
    bool okDigit = BuildFloatingDigit(1, 10.0f, 10.0f, 10.0f, 0.0f, 0.0f, 1.0f, bottomCol, 0.5f, 0.5f, mesh);
    Check(okDigit, "Floating digit built successfully");
    Check(mesh.vertexCount > 0, "Floating digit produced vertices");
    Check(mesh.indexCount > 0, "Floating digit produced indices");

    // Failed geometry must leave the pending draw batch intact.
    mesh.Clear();
    int samples = 0;
    const auto badHeight = [&](float, float) {
        return ++samples == 3 ? std::numeric_limits<float>::quiet_NaN() : 10.0f;
    };
    Check(!BuildDiamondMarker(0, 0, 2, bottomCol, 0.5f, 0.5f, badHeight, mesh), "bad terrain rejects quad");
    Check(mesh.vertexCount == 0 && mesh.indexCount == 0, "bad quad leaves no partial vertices");
    DynamicMesh<4, 12> smallMesh;
    Check(!BuildBeaconPillar(0, 0, 1, 15, bottomCol, topCol, 0.5f, 0.5f, FakeHeight, smallMesh), "small batch rejects whole beacon");
    Check(smallMesh.vertexCount == 0 && smallMesh.indexCount == 0, "beacon failure is atomic");
    Check(!BuildFloatingDigit(8, 0, 0, 0, 0, 10, 1, bottomCol, 0.5f, 0.5f, smallMesh), "small batch rejects whole digit");
    Check(smallMesh.vertexCount == 0 && smallMesh.indexCount == 0, "digit failure is atomic");
    Check(!mesh.CanFit(-1, 0), "negative mesh capacity request rejected");
    Check(!BuildBoundaryWallSegment(0, 0, std::numeric_limits<float>::quiet_NaN(), 0, 35, bottomCol, topCol, 0.5f, 0.5f, FakeHeight, mesh), "nonfinite wall rejected");
    Check(mesh.vertexCount == 0 && mesh.indexCount == 0, "invalid wall leaves batch intact");

    auto missingMine = full1v1;
    missingMine.pop_back();
    Check(EvaluateChecklist(missingMine).score < 100, "100 percent requires every weighted checklist category");
    Check(!EvaluateChecklist({{"edge_path", 4, 0}}).hasEdgePath, "open boundary is incomplete");
    Check(!EvaluateChecklist({{"Player1", 1, 0}, {"Enemy11", 1, 0}}).hasPlayer1, "unsupported spawn aliases do not pass readiness");
    const auto falseRoutes = EvaluateChecklist({{"attackAnything", 3, 0}, {"attack99", 3, 0}, {"11patrolX", 3, 2}});
    Check(falseRoutes.attackCount == 0 && falseRoutes.patrolCount == 0, "arbitrary prefixes do not count as AI routes");
    const auto duplicates = EvaluateChecklist({{"attack1", 3, 0}, {"ATTACK1", 3, 0}, {"11patrol1", 1, 2}});
    Check(duplicates.attackCount == 1 && duplicates.patrolCount == 0, "routes count once and require enough points");

    float hitX = -1, hitZ = -1;
    Check(GroundAim(0, 100, 0, 0, -1, 1, [](float, float z) { return z; }, hitX, hitZ), "aim finds sloping ground");
    Check(std::fabs(hitZ - 50) < 0.01f && hitX == 0, "aim intersects terrain rather than camera ground plane");
    Check(!GroundAim(0, 100, 0, 0, 1, 0, [](float, float) { return 0.0f; }, hitX, hitZ), "sky aim has no placement target");
    Check(kPRESET_COUNT >= 100 && FindPreset("Player_15") && FindPreset("Enemy_15") && FindPreset("baseLoc") && FindPreset("attack8") && FindPreset("11patrol8") && FindPreset("stage32") && FindPreset("Capturegoal16"), "presets cover all template paths and staging routes");
    UndoHistory history;
    PathState saved = {{"custom", 1, {1,2,3,4}}};
    Check(history.Push(saved), "undo stores exact path state");
    Check(!history.Undo([](const PathState&) { return false; }) && history.Count()==1, "failed restore retains undo entry");
    Check(history.Undo([&](const PathState& value) { return value==saved; }) && history.Count()==0, "successful restore consumes one entry");
    for(int i=0;i<40;++i)history.Push(saved);
    Check(history.Count()==UndoHistory::kDepth, "undo history has a bounded depth");
    for(const auto& preset:kPRESETS) {
        const auto lines=GuideLines(preset.helpEn);std::string rebuilt;
        for(const auto& line:lines){Check(line.size()<=50,"guide line fits its visible row");if(!line.empty()){if(!rebuilt.empty())rebuilt+=' ';rebuilt+=line;}}
        Check(rebuilt==preset.helpEn,"guide preserves full description without clipping");
    }

    std::printf("PASS: All %d checks passed.\n", checks);
    return 0;
}
