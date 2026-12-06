#include "BuildProvenance.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

using namespace vrv::provenance;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL BuildProvenanceTests: %s\n", why);
        std::exit(1);
    }
}

int main() {
    const std::string sha1(64, '1');
    const std::string sha2(64, '2');
    const std::string sha3(64, '3');
    const std::string sha4(64, '4');
    const std::string sha5(64, '5');
    const std::string sha6(64, '6');
    const std::string shaStale(64, '9');

    const std::string fullSixJson =
        "{\n"
        "  \"schema\": 1,\n"
        "  \"version\": \"0.4.9b\",\n"
        "  \"buildId\": \"0.4.9b+native.abc123.20261206T042000Z\",\n"
        "  \"gitRev\": \"abc123\",\n"
        "  \"config\": \"native\",\n"
        "  \"arch\": \"x86\",\n"
        "  \"timestamp\": \"2026-12-06T04:20:00Z\",\n"
        "  \"modules\": {\n"
        "    \"deathmatch01.dll\": \"" + sha1 + "\",\n"
        "    \"instant.dll\": \"" + sha2 + "\",\n"
        "    \"mpinstant.dll\": \"" + sha3 + "\",\n"
        "    \"stratctf.dll\": \"" + sha4 + "\",\n"
        "    \"strategy02.dll\": \"" + sha5 + "\",\n"
        "    \"vrvprepare.dll\": \"" + sha6 + "\"\n"
        "  }\n"
        "}\n";

    // 1. Parse valid 6-module manifest
    BuildManifest m{};
    Check(ParseManifestJson(fullSixJson, m), "valid 6-module manifest parses");
    Check(m.version == "0.4.9b", "manifest version parsed");
    Check(m.buildId == "0.4.9b+native.abc123.20261206T042000Z", "manifest buildId parsed");
    Check(m.modules.size() == 6 && HasExactExpectedSixModules(m), "manifest contains exact 6 expected VRV modules");
    Check(m.modules["instant.dll"] == sha2, "manifest instant.dll sha parsed");

    const std::map<std::string, std::string> allFiveSiblings{
        {"deathmatch01.dll", sha1},
        {"mpinstant.dll", sha3},
        {"stratctf.dll", sha4},
        {"strategy02.dll", sha5},
        {"vrvprepare.dll", sha6}
    };

    // 2. Complete 6-module match (only 1 module loaded in process, all 5 siblings present on disk)
    {
        const auto r = VerifyModuleSet(m, m.buildId, "Instant.dll", sha2, allFiveSiblings, true, {"instant.dll"});
        Check(r.status == VerifyStatus::LoadedBuildMatch, "complete 6-module set reports LOADED_BUILD_MATCH");
        Check(r.loadedStatus == LoadedModuleStatus::Match, "loadedStatus == Match");
        Check(r.manifestStatus == ManifestStatus::Complete6Modules, "manifestStatus == Complete6Modules");
        Check(r.deploymentStatus == DeploymentStatus::CompleteMatch, "deploymentStatus == CompleteMatch");
        Check(r.mismatchedSiblings.empty() && r.missingSiblings.empty(), "no mismatched or missing siblings");
        Check(r.processLoadedModules.size() == 1 && r.processLoadedModules[0] == "instant.dll",
              "does not require all 6 DLLs to be simultaneously loaded in process");
    }

    // 3. P1-05 core defect fix: missing sibling MUST NOT return LOADED_BUILD_MATCH!
    {
        auto fourSiblings = allFiveSiblings;
        fourSiblings.erase("stratctf.dll");
        const auto r = VerifyModuleSet(m, m.buildId, "Instant.dll", sha2, fourSiblings, true, {"instant.dll"});
        Check(r.status == VerifyStatus::LoadedModuleMatchMissingSiblings,
              "P1-05: missing sibling returns LOADED_MODULE_MATCH_MISSING_SIBLINGS (not LOADED_BUILD_MATCH)");
        Check(r.loadedStatus == LoadedModuleStatus::Match, "P1-05: loadedStatus independently reports Match");
        Check(r.manifestStatus == ManifestStatus::Complete6Modules, "P1-05: manifestStatus independently reports Complete6Modules");
        Check(r.deploymentStatus == DeploymentStatus::MissingSiblings, "P1-05: deploymentStatus independently reports MissingSiblings");
        Check(r.missingSiblings.size() == 1 && r.missingSiblings[0] == "stratctf.dll", "exact missing sibling recorded");
        const auto banner = FormatProvenanceBanner(r, "0.4.9b", m.buildId.c_str(), "abc123", "native", "x86");
        Check(banner.find("missing=stratctf.dll") != std::string::npos, "P1-05: provenance log banner logs missing siblings");
    }

    // 4. Stale sibling DLL -> MIXED_BUILD_DETECTED
    {
        auto mixedSiblings = allFiveSiblings;
        mixedSiblings["strategy02.dll"] = shaStale;
        const auto r = VerifyModuleSet(m, m.buildId, "Instant.dll", sha2, mixedSiblings);
        Check(r.status == VerifyStatus::MixedBuildDetected, "stale sibling reports MIXED_BUILD_DETECTED");
        Check(r.loadedStatus == LoadedModuleStatus::Match, "loaded module itself still reports Match");
        Check(r.deploymentStatus == DeploymentStatus::MixedBuild, "deploymentStatus reports MixedBuild");
        Check(r.mismatchedSiblings.size() == 1 && r.mismatchedSiblings[0] == "strategy02.dll", "identifies exact stale sibling");
        const auto banner = FormatProvenanceBanner(r, "0.4.9b", m.buildId.c_str(), "abc123", "native", "x86");
        Check(banner.find("mismatched=strategy02.dll") != std::string::npos, "provenance log banner logs mismatched siblings");
    }

    // 5. Loaded DLL itself is stale -> SHA256_MISMATCH
    {
        const auto r = VerifyModuleSet(m, m.buildId, "Instant.dll", shaStale, allFiveSiblings);
        Check(r.status == VerifyStatus::Sha256Mismatch, "stale loaded DLL reports SHA256_MISMATCH");
        Check(r.loadedStatus == LoadedModuleStatus::Sha256Mismatch, "loadedStatus == Sha256Mismatch");
    }

    // 6. Manifest belongs to a different build ID -> BUILD_ID_MISMATCH
    {
        const auto r = VerifyModuleSet(m, "0.4.9b+native.other.20261206T050000Z", "Instant.dll", sha2, allFiveSiblings);
        Check(r.status == VerifyStatus::BuildIdMismatch, "different compiled buildId reports BUILD_ID_MISMATCH");
        Check(r.loadedStatus == LoadedModuleStatus::BuildIdMismatch, "loadedStatus == BuildIdMismatch");
    }

    // 7. Hash unavailable -> SELF_HASH_UNAVAILABLE
    {
        const auto r = VerifyModuleSet(m, m.buildId, "Instant.dll", "", allFiveSiblings);
        Check(r.status == VerifyStatus::SelfHashUnavailable, "empty self sha reports SELF_HASH_UNAVAILABLE");
        Check(r.loadedStatus == LoadedModuleStatus::HashUnavailable, "loadedStatus == HashUnavailable");
    }

    // 8. Incomplete manifest (<6 modules) rejected when requiring complete 6-module manifest
    {
        BuildManifest partial = m;
        partial.modules.erase("vrvprepare.dll");
        std::vector<std::string> miss;
        Check(!HasExactExpectedSixModules(partial, &miss) && miss.size() == 1 && miss[0] == "vrvprepare.dll",
              "HasExactExpectedSixModules detects missing vrvprepare.dll");
        const auto r = VerifyModuleSet(partial, partial.buildId, "Instant.dll", sha2, allFiveSiblings, true);
        Check(r.status == VerifyStatus::ManifestIncomplete && r.manifestStatus == ManifestStatus::IncompleteModules,
              "P1-05: incomplete manifest rejected with MANIFEST_INCOMPLETE");
    }

    // 9. Strict JSON parser rejects malformed JSON, duplicate top keys, duplicate module keys, bad SHA, trailing garbage
    {
        BuildManifest bad{};
        Check(!ParseManifestJson("{ \"version\": \"0.4.9b\" }", bad), "missing buildId/modules rejected");
        Check(!ParseManifestJson(fullSixJson + " trailing", bad), "trailing garbage rejected");

        const std::string dupTopKey =
            "{\"schema\":1,\"version\":\"0.4.9b\",\"version\":\"0.4.9b\",\"buildId\":\"b1\",\"modules\":{\"instant.dll\":\"" + sha2 + "\"}}";
        Check(!ParseManifestJson(dupTopKey, bad), "P1-05: duplicate top-level JSON key rejected");

        const std::string dupModKey =
            "{\"schema\":1,\"version\":\"0.4.9b\",\"buildId\":\"b1\",\"modules\":{\"instant.dll\":\"" + sha2 + "\",\"Instant.dll\":\"" + sha2 + "\"}}";
        Check(!ParseManifestJson(dupModKey, bad), "P1-05: case-insensitive duplicate module key rejected");

        const std::string badSha =
            "{\"schema\":1,\"version\":\"0.4.9b\",\"buildId\":\"b1\",\"modules\":{\"instant.dll\":\"not-a-sha\"}}";
        Check(!ParseManifestJson(badSha, bad), "P1-05: invalid non-64-hex SHA rejected");

        const std::string unknownKey =
            "{\"schema\":1,\"version\":\"0.4.9b\",\"buildId\":\"b1\",\"evil\":\"x\",\"modules\":{\"instant.dll\":\"" + sha2 + "\"}}";
        Check(!ParseManifestJson(unknownKey, bad), "unknown top-level key rejected");
    }

    // 10. VFS precedence & stale DLL shadow detection
    {
        std::vector<std::pair<std::string, std::map<std::string, std::string>>> roots{
            {"addon\\local", {{"instant.dll", shaStale}}},
            {"workshop\\3820486276\\VRV\\Missions", {{"instant.dll", sha2}, {"strategy02.dll", sha5}}}
        };
        const auto res = ResolveVfsPrecedence(roots, "Instant.dll");
        Check(res.winnerPath == "addon\\local\\instant.dll", "higher-priority addon shadows workshop");
        Check(res.winnerSha256 == shaStale, "winner SHA reflects shadowed stale DLL");
        Check(res.shadowedPaths.size() == 1 && res.shadowedPaths[0] == "workshop\\3820486276\\VRV\\Missions\\instant.dll",
              "workshop copy reported as shadowed");

        const auto res2 = ResolveVfsPrecedence(roots, "Strategy02.dll");
        Check(res2.winnerPath == "workshop\\3820486276\\VRV\\Missions\\strategy02.dll", "unshadowed DLL resolves from workshop");
        Check(res2.shadowedPaths.empty(), "no shadow for Strategy02.dll");
    }

    // 11. Real Windows CNG SHA-256 verification on a temp file ("abc" NIST vector)
#if defined(_WIN32)
    {
        namespace fs = std::filesystem;
        const auto tmp = fs::temp_directory_path() / L"vrv_prov_sha256_test.bin";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            out.write("abc", 3);
        }
        std::string hex;
        Check(ComputeFileSha256(tmp, hex), "ComputeFileSha256 succeeds");
        Check(hex == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
              "ComputeFileSha256 matches NIST SHA-256('abc') test vector");
        std::error_code ec;
        fs::remove(tmp, ec);
    }
#endif

    std::printf("PASS BuildProvenanceTests (%d checks)\n", gChecks);
    return 0;
}
