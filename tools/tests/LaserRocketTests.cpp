// Unit and invariant tests for Original ISDF Laser-Guided Rocket Launcher (T-540)
// Compiles standalone in Debug and Release without game engine dependencies.
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

#if defined(_MSC_VER)
#pragma warning(disable: 4127) // conditional expression is constant
#endif

#include "LaserRocket.h"

static int g_Checks = 0;
#define CHECK(expr) do { \
	if (!(expr)) { \
		printf("CHECK FAILED: %s at line %d\n", #expr, __LINE__); \
		std::exit(1); \
	} \
	++g_Checks; \
} while(0)

struct TestVertex { float x, y, z, r, g, b, a, u, v; };
struct TestMesh {
	std::array<TestVertex, 64> vertices{};
	std::array<std::uint16_t, 64> indices{};
	int vertexCount = 0;
	int indexCount = 0;
};

static void TestParametersAndBaseline()
{
	using namespace vrv::laserrocket;
	CHECK(kDEFAULT_MAX_RANGE == 300.0f);
	CHECK(kLIFETIME_SECONDS == 4.0f);
	CHECK(kMAX_GUIDANCE_TICKS == 120); // 4.0 s @ 30 ticks
	CHECK(kROCKET_SPEED == 160.0f);
	CHECK(kCOOLDOWN_SECONDS == 1.3f);

	// Baseline Shadow missile: faster, half its lifetime, half the old fire rate
	const float shadowSpeed = 100.0f;
	const float shadowLifetime = 8.0f;
	const float oldLaserCooldown = 0.65f;
	CHECK(kROCKET_SPEED > shadowSpeed * 1.5f);
	CHECK(kLIFETIME_SECONDS == shadowLifetime * 0.5f);
	CHECK(kCOOLDOWN_SECONDS == oldLaserCooldown * 2.0f);
}

static void TestGuidanceLifecycle()
{
	using namespace vrv::laserrocket;
	GuidanceState s{};
	CHECK(!s.active);
	CHECK(s.ticksRemaining == 0);

	// Fire weapon
	OnFired(s, 1, 10);
	CHECK(s.active);
	CHECK(s.ticksRemaining == 10);
	CHECK(s.shooterTeam == 1);

	// Simulation steps
	OnTick(s);
	CHECK(s.active);
	CHECK(s.ticksRemaining == 9);

	for (int i = 0; i < 8; ++i) OnTick(s);
	CHECK(s.active);
	CHECK(s.ticksRemaining == 1);

	// Final tick terminates guidance
	OnTick(s);
	CHECK(!s.active);
	CHECK(s.ticksRemaining == 0);

	// Early termination (weapon switch / death / eject)
	OnFired(s, 2, 50);
	CHECK(s.active);
	OnTerminated(s);
	CHECK(!s.active);
	CHECK(s.ticksRemaining == 0);
}

static void TestRaycastTerrain()
{
	using namespace vrv::laserrocket;

	// Flat ground at y = 0
	auto flatGround = [](float, float) -> float { return 0.0f; };

	Vector3 origin{ 0.0f, 20.0f, 0.0f };
	Vector3 dir{ 0.0f, -1.0f, 1.0f }; // 45 degree angle down-forward
	Vector3 hit{}, normal{};

	bool hitFound = RaycastTerrain(origin, dir, 300.0f, flatGround, hit, normal);
	CHECK(hitFound);
	CHECK(std::abs(hit.y - 0.0f) < 0.1f);
	CHECK(std::abs(hit.z - 20.0f) < 0.2f);
	CHECK(std::abs(normal.y - 1.0f) < 0.05f);

	// Sloped hill
	auto hillGround = [](float /*x*/, float z) -> float {
		if (z >= 40.0f && z <= 80.0f) return (z - 40.0f) * 0.5f; // slope up to 20m
		return 0.0f;
	};

	Vector3 origin2{ 0.0f, 10.0f, 0.0f };
	Vector3 dir2{ 0.0f, 0.0f, 1.0f }; // horizontal ray forward at height 10m
	hitFound = RaycastTerrain(origin2, dir2, 300.0f, hillGround, hit, normal);
	CHECK(hitFound);
	// Ray is at y=10. Hill reaches y=10 when (z - 40)*0.5 = 10 -> z = 60m.
	CHECK(std::abs(hit.z - 60.0f) < 0.25f);
	CHECK(std::abs(hit.y - 10.0f) < 0.25f);

	// Ray pointed up into sky: misses terrain, returns max range fallback
	Vector3 dirUp{ 0.0f, 1.0f, 0.0f };
	hitFound = RaycastTerrain(origin, dirUp, 200.0f, flatGround, hit, normal);
	CHECK(!hitFound);
	CHECK(hit.y >= 200.0f);
}

static void TestLaserDotMesh()
{
	using namespace vrv::laserrocket;
	GuidanceState s{};
	TestMesh mesh{};
	Vector3 camPos{ 0.0f, 5.0f, -10.0f };

	// Inactive: no mesh generated (primary user requirement)
	CHECK(!BuildLaserDotMesh(s, camPos, mesh, 0.35f));
	CHECK(mesh.vertexCount == 0);
	CHECK(mesh.indexCount == 0);

	// Active but no hit: no mesh generated
	OnFired(s, 1, 100);
	s.hasSurfaceHit = false;
	CHECK(!BuildLaserDotMesh(s, camPos, mesh, 0.35f));
	CHECK(mesh.vertexCount == 0);

	// Active with surface hit: quad generated
	s.hasSurfaceHit = true;
	s.hitPoint = { 10.0f, 0.0f, 50.0f };
	s.hitNormal = { 0.0f, 1.0f, 0.0f };

	CHECK(BuildLaserDotMesh(s, camPos, mesh, 0.35f));
	CHECK(mesh.vertexCount == 4);
	CHECK(mesh.indexCount == 6);

	// Check laser color: red with high alpha
	for (int i = 0; i < 4; ++i)
	{
		CHECK(mesh.vertices[i].r > 0.9f);
		CHECK(mesh.vertices[i].g < 0.3f);
		CHECK(mesh.vertices[i].b < 0.3f);
		CHECK(mesh.vertices[i].a > 0.8f);
	}

	// Two triangles: indices 0..5
	CHECK(mesh.indices[0] == 0 && mesh.indices[1] == 1 && mesh.indices[2] == 2);
	CHECK(mesh.indices[3] == 0 && mesh.indices[4] == 2 && mesh.indices[5] == 3);
	// Looking straight down must retain a non-degenerate billboard.
	CHECK(BuildLaserDotMesh(s, {10.0f,20.0f,50.0f}, mesh));
	const Vector3 edgeA{mesh.vertices[1].x-mesh.vertices[0].x,mesh.vertices[1].y-mesh.vertices[0].y,mesh.vertices[1].z-mesh.vertices[0].z};
	const Vector3 edgeB{mesh.vertices[3].x-mesh.vertices[0].x,mesh.vertices[3].y-mesh.vertices[0].y,mesh.vertices[3].z-mesh.vertices[0].z};
	CHECK(Length(edgeA)>0.1f && Length(edgeB)>0.1f && std::abs(Dot(edgeA,edgeB))<0.001f);
	CHECK(!BuildLaserDotMesh(s, camPos, mesh, std::numeric_limits<float>::quiet_NaN()));
	CHECK(mesh.vertexCount==0 && mesh.indexCount==0);
}

static void TestOdfDefinitions(const std::string &repoRoot)
{
	// Validate vrv_lmsl.odf
	std::string lmslPath = repoRoot + "/mod/Data/Weapons/vrv_lmsl.odf";
	std::ifstream lmslFile(lmslPath);
	CHECK(lmslFile.is_open());
	std::string content((std::istreambuf_iterator<char>(lmslFile)), std::istreambuf_iterator<char>());
	CHECK(content.find("classLabel = \"lasermissile\"") != std::string::npos);
	CHECK(content.find("shotSpeed = 160.0") != std::string::npos);
	CHECK(content.find("omegaTurn = 3.5") != std::string::npos);
	CHECK(content.find("lifeSpan = 4.0") != std::string::npos);
	CHECK(content.find("damageValue(N) = 150") != std::string::npos);
	CHECK(content.find("damageValue(L) = 135") != std::string::npos);
	CHECK(content.find("damageValue(H) = 105") != std::string::npos);
	CHECK(content.find("damageValue(S) = 135") != std::string::npos);
	CHECK(content.find("damageValue(D) = 105") != std::string::npos);
	CHECK(content.find("damageValue(A) = 150") != std::string::npos);

	// Validate vrv_glmsl.odf
	std::string glmslPath = repoRoot + "/mod/Data/Weapons/vrv_glmsl.odf";
	std::ifstream glmslFile(glmslPath);
	CHECK(glmslFile.is_open());
	std::string gContent((std::istreambuf_iterator<char>(glmslFile)), std::istreambuf_iterator<char>());
	CHECK(gContent.find("classLabel = \"cannon\"") != std::string::npos);
	CHECK(gContent.find("[CannonClass]") != std::string::npos);
	CHECK(gContent.find("shotLead = 0") != std::string::npos);
	CHECK(gContent.find("lockDelay") == std::string::npos);
	CHECK(gContent.find("ordName = \"vrv_lmsl\"") != std::string::npos);
	CHECK(gContent.find("shotDelay = 1.3") != std::string::npos);
	CHECK(gContent.find("shotDelay = 0.65") == std::string::npos);
	CHECK(gContent.find("wpnName = \"Laser Rocket\"") != std::string::npos);

	// Validate vrv_aplmsl.odf
	std::string aplmslPath = repoRoot + "/mod/Data/Weapons/vrv_aplmsl.odf";
	std::ifstream aplmslFile(aplmslPath);
	CHECK(aplmslFile.is_open());
	std::string apContent((std::istreambuf_iterator<char>(aplmslFile)), std::istreambuf_iterator<char>());
	CHECK(apContent.find("classLabel = \"aprocket\"") != std::string::npos);
	CHECK(apContent.find("weaponName = \"vrv_glmsl\"") != std::string::npos);

	// Validate ibarmo.odf Armory slot integration
	std::string ibarmoPath = repoRoot + "/mod/Data/Config/ibarmo.odf";
	std::ifstream ibarmoFile(ibarmoPath);
	CHECK(ibarmoFile.is_open());
	std::string ibContent((std::istreambuf_iterator<char>(ibarmoFile)), std::istreambuf_iterator<char>());
	CHECK(ibContent.find("buildItem5 = \"vrv_aplmsl\"") != std::string::npos);
}

int main(int argc, char **argv)
{
	std::string repoRoot = ".";
	if (argc > 1) repoRoot = argv[1];

	TestParametersAndBaseline();
	TestGuidanceLifecycle();
	TestRaycastTerrain();
	TestLaserDotMesh();
	TestOdfDefinitions(repoRoot);

	printf("PASS: %d laser-guided rocket checks.\n", g_Checks);
	return 0;
}
