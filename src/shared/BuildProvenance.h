#pragma once
// P1-05 (Recursive Audit V): Build / deploy / load provenance verification.
// Provides compile-time build identity, strict JSON manifest validation
// (rejecting malformed JSON, duplicate keys/modules, and incomplete module sets),
// independent status reporting for loaded-module identity, manifest completeness,
// and deployment completeness, plus runtime SHA-256 verification of the actually
// loaded module and on-disk sibling set without requiring all 6 mission DLLs to
// be simultaneously loaded into one process.

#include "GeneratedBuildIdentity.h"
#ifndef VRV_VERSION_STR
#define VRV_VERSION_STR "dev"
#endif
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

#if defined(_WIN32)
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#endif

namespace vrv { namespace provenance {

inline constexpr std::array<const char *, 6> kExpectedModules = {
    "deathmatch01.dll",
    "instant.dll",
    "mpinstant.dll",
    "stratctf.dll",
    "strategy02.dll",
    "vrvprepare.dll"
};

enum class LoadedModuleStatus {
    Match = 0,
    Sha256Mismatch,
    BuildIdMismatch,
    NotInManifest,
    HashUnavailable,
    ManifestUnavailable
};

enum class ManifestStatus {
    Complete6Modules = 0,
    IncompleteModules,
    Invalid,
    Missing
};

enum class DeploymentStatus {
    CompleteMatch = 0,
    MissingSiblings,
    MixedBuild,
    ModuleMismatch,
    Unverified
};

enum class VerifyStatus {
    LoadedBuildMatch = 0,
    LoadedModuleMatchMissingSiblings,
    MixedBuildDetected,
    Sha256Mismatch,
    BuildIdMismatch,
    ManifestMissing,
    ManifestInvalid,
    ManifestIncomplete,
    SelfHashUnavailable
};

inline const char *LoadedStatusName(LoadedModuleStatus s) {
    switch (s) {
    case LoadedModuleStatus::Match:               return "MATCH";
    case LoadedModuleStatus::Sha256Mismatch:      return "SHA256_MISMATCH";
    case LoadedModuleStatus::BuildIdMismatch:     return "BUILD_ID_MISMATCH";
    case LoadedModuleStatus::NotInManifest:       return "NOT_IN_MANIFEST";
    case LoadedModuleStatus::HashUnavailable:     return "HASH_UNAVAILABLE";
    case LoadedModuleStatus::ManifestUnavailable: return "MANIFEST_UNAVAILABLE";
    default:                                      return "UNKNOWN";
    }
}

inline const char *ManifestStatusName(ManifestStatus s) {
    switch (s) {
    case ManifestStatus::Complete6Modules:  return "COMPLETE_6";
    case ManifestStatus::IncompleteModules: return "INCOMPLETE";
    case ManifestStatus::Invalid:           return "INVALID";
    case ManifestStatus::Missing:           return "MISSING";
    default:                                return "UNKNOWN";
    }
}

inline const char *DeploymentStatusName(DeploymentStatus s) {
    switch (s) {
    case DeploymentStatus::CompleteMatch:   return "COMPLETE_MATCH";
    case DeploymentStatus::MissingSiblings: return "MISSING_SIBLINGS";
    case DeploymentStatus::MixedBuild:      return "MIXED_BUILD";
    case DeploymentStatus::ModuleMismatch:  return "MODULE_MISMATCH";
    case DeploymentStatus::Unverified:      return "UNVERIFIED";
    default:                                return "UNKNOWN";
    }
}

inline const char *StatusName(VerifyStatus s) {
    switch (s) {
    case VerifyStatus::LoadedBuildMatch:                 return "LOADED_BUILD_MATCH";
    case VerifyStatus::LoadedModuleMatchMissingSiblings: return "LOADED_MODULE_MATCH_MISSING_SIBLINGS";
    case VerifyStatus::MixedBuildDetected:               return "MIXED_BUILD_DETECTED";
    case VerifyStatus::Sha256Mismatch:                   return "SHA256_MISMATCH";
    case VerifyStatus::BuildIdMismatch:                  return "BUILD_ID_MISMATCH";
    case VerifyStatus::ManifestMissing:                  return "MANIFEST_MISSING";
    case VerifyStatus::ManifestInvalid:                  return "MANIFEST_INVALID";
    case VerifyStatus::ManifestIncomplete:               return "MANIFEST_INCOMPLETE";
    case VerifyStatus::SelfHashUnavailable:              return "SELF_HASH_UNAVAILABLE";
    default:                                             return "UNKNOWN";
    }
}

struct BuildManifest {
    int schema = 0;
    std::string version;
    std::string buildId;
    std::string gitRev;
    std::string config;
    std::string arch;
    std::string timestamp;
    std::map<std::string, std::string> modules; // lowercase dll name -> lowercase sha256 hex
};

inline std::string LowerAscii(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

inline bool IsHex64(const std::string &s) {
    if (s.size() != 64) return false;
    for (char c : s) {
        const bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
        if (!ok) return false;
    }
    return true;
}

inline bool HasExactExpectedSixModules(
    const BuildManifest &m,
    std::vector<std::string> *missingOut = nullptr,
    std::vector<std::string> *unexpectedOut = nullptr)
{
    if (missingOut) missingOut->clear();
    if (unexpectedOut) unexpectedOut->clear();
    std::set<std::string> expected;
    for (const char *name : kExpectedModules) expected.insert(name);
    for (const auto &name : expected) {
        if (!m.modules.count(name) && missingOut) missingOut->push_back(name);
    }
    for (const auto &kv : m.modules) {
        if (!expected.count(kv.first) && unexpectedOut) unexpectedOut->push_back(kv.first);
    }
    if (m.modules.size() != kExpectedModules.size()) return false;
    for (const auto &name : expected) {
        if (!m.modules.count(name)) return false;
    }
    return true;
}

namespace detail {

class StrictJsonReader {
public:
    explicit StrictJsonReader(const std::string &src) : s_(src) {}

    void SkipWs() {
        while (pos_ < s_.size()) {
            const char c = s_[pos_];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') ++pos_;
            else break;
        }
    }

    bool AtEnd() {
        SkipWs();
        return pos_ == s_.size();
    }

    bool Consume(char ch) {
        SkipWs();
        if (pos_ >= s_.size() || s_[pos_] != ch) return false;
        ++pos_;
        return true;
    }

    bool Peek(char ch) {
        SkipWs();
        return pos_ < s_.size() && s_[pos_] == ch;
    }

    bool ReadString(std::string &out) {
        out.clear();
        SkipWs();
        if (pos_ >= s_.size() || s_[pos_] != '"') return false;
        ++pos_;
        while (pos_ < s_.size()) {
            const char c = s_[pos_++];
            if (c == '"') return true;
            if (static_cast<unsigned char>(c) < 0x20) return false;
            if (c == '\\') {
                if (pos_ >= s_.size()) return false;
                const char esc = s_[pos_++];
                switch (esc) {
                case '"':  out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/':  out.push_back('/'); break;
                case 'b':  out.push_back('\b'); break;
                case 'f':  out.push_back('\f'); break;
                case 'n':  out.push_back('\n'); break;
                case 'r':  out.push_back('\r'); break;
                case 't':  out.push_back('\t'); break;
                default: return false;
                }
            } else {
                out.push_back(c);
            }
        }
        return false;
    }

    bool ReadInt(int &out) {
        SkipWs();
        if (pos_ >= s_.size()) return false;
        bool neg = false;
        if (s_[pos_] == '-') { neg = true; ++pos_; }
        if (pos_ >= s_.size() || s_[pos_] < '0' || s_[pos_] > '9') return false;
        long long v = 0;
        while (pos_ < s_.size() && s_[pos_] >= '0' && s_[pos_] <= '9') {
            v = v * 10 + (s_[pos_++] - '0');
            if (v > 1000000000LL) return false;
        }
        out = static_cast<int>(neg ? -v : v);
        return true;
    }

private:
    const std::string &s_;
    size_t pos_ = 0;
};

} // namespace detail

// Strict JSON parser for vrv-build-manifest.json:
// Rejects malformed JSON, trailing garbage, duplicate top-level keys,
// duplicate module keys (case-insensitive), invalid SHA-256 values, and
// missing required fields.
inline bool ParseManifestJson(const std::string &json, BuildManifest &out) {
    out = BuildManifest{};
    // Strip optional UTF-8 BOM
    size_t start = 0;
    if (json.size() >= 3 &&
        static_cast<unsigned char>(json[0]) == 0xEF &&
        static_cast<unsigned char>(json[1]) == 0xBB &&
        static_cast<unsigned char>(json[2]) == 0xBF) {
        start = 3;
    }
    const std::string clean = start ? json.substr(start) : json;
    detail::StrictJsonReader r(clean);
    if (!r.Consume('{')) return false;

    std::set<std::string> seenTopKeys;
    bool hasVersion = false, hasBuildId = false, hasModules = false;

    if (!r.Peek('}')) {
        for (;;) {
            std::string key;
            if (!r.ReadString(key) || key.empty()) return false;
            if (!seenTopKeys.insert(key).second) return false; // Duplicate top-level key rejected
            if (!r.Consume(':')) return false;

            if (key == "schema") {
                if (!r.ReadInt(out.schema) || out.schema != 1) return false;
            } else if (key == "version") {
                if (!r.ReadString(out.version) || out.version.empty()) return false;
                hasVersion = true;
            } else if (key == "buildId") {
                if (!r.ReadString(out.buildId) || out.buildId.empty()) return false;
                hasBuildId = true;
            } else if (key == "gitRev") {
                if (!r.ReadString(out.gitRev)) return false;
            } else if (key == "config") {
                if (!r.ReadString(out.config)) return false;
            } else if (key == "arch") {
                if (!r.ReadString(out.arch)) return false;
            } else if (key == "timestamp") {
                if (!r.ReadString(out.timestamp)) return false;
            } else if (key == "modules") {
                if (!r.Consume('{')) return false;
                std::set<std::string> seenMods;
                if (!r.Peek('}')) {
                    for (;;) {
                        std::string modKey, shaVal;
                        if (!r.ReadString(modKey) || modKey.empty()) return false;
                        const std::string modLow = LowerAscii(modKey);
                        if (!seenMods.insert(modLow).second) return false; // Duplicate module rejected
                        if (!r.Consume(':')) return false;
                        if (!r.ReadString(shaVal) || !IsHex64(shaVal)) return false;
                        out.modules[modLow] = LowerAscii(shaVal);
                        if (r.Consume(',')) continue;
                        break;
                    }
                }
                if (!r.Consume('}')) return false;
                hasModules = true;
            } else {
                // Reject unknown top-level keys to keep manifest schema strict
                return false;
            }

            if (r.Consume(',')) continue;
            break;
        }
    }

    if (!r.Consume('}') || !r.AtEnd()) return false;
    return hasVersion && hasBuildId && hasModules && !out.modules.empty();
}

struct VerificationReport {
    VerifyStatus status = VerifyStatus::ManifestMissing;
    LoadedModuleStatus loadedStatus = LoadedModuleStatus::ManifestUnavailable;
    ManifestStatus manifestStatus = ManifestStatus::Missing;
    DeploymentStatus deploymentStatus = DeploymentStatus::Unverified;

    std::string loadedModuleName;
    std::string loadedModulePath;
    std::string compiledBuildId;
    std::string manifestBuildId;
    std::string actualSha256;
    std::string expectedSha256;
    std::vector<std::string> mismatchedSiblings;
    std::vector<std::string> missingSiblings;
    std::vector<std::string> manifestMissingModules;
    std::vector<std::string> manifestUnexpectedModules;
    std::vector<std::string> processLoadedModules;
};

// Pure verification against a parsed manifest and observed module SHA-256 map.
// Independently evaluates loaded-module identity, 6-module manifest completeness,
// and on-disk sibling deployment completeness without requiring all 6 mission
// DLLs to be simultaneously loaded in process memory.
inline VerificationReport VerifyModuleSet(
    const BuildManifest &manifest,
    const std::string &compiledBuildId,
    const std::string &selfName,
    const std::string &selfSha256,
    const std::map<std::string, std::string> &siblingSha256s,
    bool requireComplete6ModuleManifest = true,
    const std::vector<std::string> &processLoadedModules = {})
{
    VerificationReport r{};
    r.loadedModuleName     = LowerAscii(selfName);
    r.compiledBuildId      = compiledBuildId;
    r.manifestBuildId      = manifest.buildId;
    r.actualSha256         = LowerAscii(selfSha256);
    r.processLoadedModules = processLoadedModules;

    const bool complete6 = HasExactExpectedSixModules(manifest, &r.manifestMissingModules, &r.manifestUnexpectedModules);
    r.manifestStatus = complete6 ? ManifestStatus::Complete6Modules : ManifestStatus::IncompleteModules;

    if (!IsHex64(r.actualSha256)) {
        r.loadedStatus     = LoadedModuleStatus::HashUnavailable;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status           = VerifyStatus::SelfHashUnavailable;
        return r;
    }

    if (requireComplete6ModuleManifest && !complete6) {
        r.loadedStatus     = LoadedModuleStatus::ManifestUnavailable;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status           = VerifyStatus::ManifestIncomplete;
        return r;
    }

    if (!compiledBuildId.empty() && manifest.buildId != compiledBuildId) {
        r.loadedStatus     = LoadedModuleStatus::BuildIdMismatch;
        r.deploymentStatus = DeploymentStatus::ModuleMismatch;
        r.status           = VerifyStatus::BuildIdMismatch;
        return r;
    }

    const auto itSelf = manifest.modules.find(r.loadedModuleName);
    if (itSelf == manifest.modules.end()) {
        r.loadedStatus     = LoadedModuleStatus::NotInManifest;
        r.deploymentStatus = DeploymentStatus::ModuleMismatch;
        r.status           = VerifyStatus::ManifestInvalid;
        return r;
    }

    r.expectedSha256 = itSelf->second;
    if (r.actualSha256 != r.expectedSha256) {
        r.loadedStatus     = LoadedModuleStatus::Sha256Mismatch;
        r.deploymentStatus = DeploymentStatus::ModuleMismatch;
        r.status           = VerifyStatus::Sha256Mismatch;
        return r;
    }
    r.loadedStatus = LoadedModuleStatus::Match;

    for (const auto &kv : manifest.modules) {
        if (kv.first == r.loadedModuleName) continue;
        const auto sib = siblingSha256s.find(kv.first);
        if (sib == siblingSha256s.end()) {
            r.missingSiblings.push_back(kv.first);
        } else if (LowerAscii(sib->second) != kv.second) {
            r.mismatchedSiblings.push_back(kv.first);
        }
    }

    if (!r.mismatchedSiblings.empty()) {
        r.deploymentStatus = DeploymentStatus::MixedBuild;
        r.status           = VerifyStatus::MixedBuildDetected;
        return r;
    }
    if (!r.missingSiblings.empty()) {
        r.deploymentStatus = DeploymentStatus::MissingSiblings;
        r.status           = VerifyStatus::LoadedModuleMatchMissingSiblings;
        return r;
    }

    r.deploymentStatus = DeploymentStatus::CompleteMatch;
    r.status           = VerifyStatus::LoadedBuildMatch;
    return r;
}

inline std::string JoinCsv(const std::vector<std::string> &items) {
    std::string out;
    for (const auto &item : items) {
        if (!out.empty()) out += ',';
        out += item;
    }
    return out;
}

// Formats a single deterministic provenance banner for VRV.log.
inline std::string FormatProvenanceBanner(
    const VerificationReport &rep,
    const char *version,
    const char *buildId,
    const char *gitRev,
    const char *config,
    const char *arch)
{
    std::string line = "VRV provenance: version=";
    line += version ? version : "";
    line += " build=";
    line += buildId ? buildId : "";
    line += " rev=";
    line += gitRev ? gitRev : "";
    line += " cfg=";
    line += config ? config : "";
    line += " arch=";
    line += arch ? arch : "";
    line += " module=";
    line += rep.loadedModulePath;
    line += " sha256=";
    line += rep.actualSha256;
    line += " status=";
    line += StatusName(rep.status);
    line += " loaded=";
    line += LoadedStatusName(rep.loadedStatus);
    line += " manifest=";
    line += ManifestStatusName(rep.manifestStatus);
    line += " deploy=";
    line += DeploymentStatusName(rep.deploymentStatus);
    if (!rep.mismatchedSiblings.empty()) {
        line += " mismatched=";
        line += JoinCsv(rep.mismatchedSiblings);
    }
    if (!rep.missingSiblings.empty()) {
        line += " missing=";
        line += JoinCsv(rep.missingSiblings);
    }
    if (!rep.manifestMissingModules.empty()) {
        line += " manifestMissing=";
        line += JoinCsv(rep.manifestMissingModules);
    }
    if (!rep.processLoadedModules.empty()) {
        line += " processLoaded=";
        line += JoinCsv(rep.processLoadedModules);
    }
    return line;
}

// VFS precedence resolver model: given ordered search roots (highest priority
// first) and a module name, returns the winning path and any shadowed copies.
struct PrecedenceResult {
    std::string winnerPath;
    std::string winnerSha256;
    std::vector<std::string> shadowedPaths;
};

inline PrecedenceResult ResolveVfsPrecedence(
    const std::vector<std::pair<std::string, std::map<std::string, std::string>>> &orderedRoots,
    const std::string &moduleName)
{
    PrecedenceResult res{};
    const std::string key = LowerAscii(moduleName);
    for (const auto &root : orderedRoots) {
        const auto it = root.second.find(key);
        if (it == root.second.end()) continue;
        const std::string full = root.first + "\\" + key;
        if (res.winnerPath.empty()) {
            res.winnerPath = full;
            res.winnerSha256 = LowerAscii(it->second);
        } else {
            res.shadowedPaths.push_back(full);
        }
    }
    return res;
}

#if defined(_WIN32)
inline bool ComputeFileSha256(const std::filesystem::path &path, std::string &outHex) {
    outHex.clear();
    using NTSTATUS_T = LONG;
    using OpenAlgFn  = NTSTATUS_T (WINAPI *)(void **, LPCWSTR, LPCWSTR, ULONG);
    using CloseAlgFn = NTSTATUS_T (WINAPI *)(void *, ULONG);
    using CreateHashFn = NTSTATUS_T (WINAPI *)(void *, void **, PUCHAR, ULONG, PUCHAR, ULONG, ULONG);
    using HashDataFn   = NTSTATUS_T (WINAPI *)(void *, PUCHAR, ULONG, ULONG);
    using FinishHashFn = NTSTATUS_T (WINAPI *)(void *, PUCHAR, ULONG, ULONG);
    using DestroyHashFn = NTSTATUS_T (WINAPI *)(void *);

    HMODULE bcrypt = LoadLibraryW(L"bcrypt.dll");
    if (!bcrypt) return false;
    auto pOpen    = reinterpret_cast<OpenAlgFn>(GetProcAddress(bcrypt, "BCryptOpenAlgorithmProvider"));
    auto pClose   = reinterpret_cast<CloseAlgFn>(GetProcAddress(bcrypt, "BCryptCloseAlgorithmProvider"));
    auto pCreate  = reinterpret_cast<CreateHashFn>(GetProcAddress(bcrypt, "BCryptCreateHash"));
    auto pHash    = reinterpret_cast<HashDataFn>(GetProcAddress(bcrypt, "BCryptHashData"));
    auto pFinish  = reinterpret_cast<FinishHashFn>(GetProcAddress(bcrypt, "BCryptFinishHash"));
    auto pDestroy = reinterpret_cast<DestroyHashFn>(GetProcAddress(bcrypt, "BCryptDestroyHash"));
    if (!pOpen || !pClose || !pCreate || !pHash || !pFinish || !pDestroy) {
        FreeLibrary(bcrypt);
        return false;
    }

    FILE *f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f) {
        FreeLibrary(bcrypt);
        return false;
    }

    void *alg = nullptr;
    void *hash = nullptr;
    bool ok = false;
    if (pOpen(&alg, L"SHA256", nullptr, 0) == 0) {
        if (pCreate(alg, &hash, nullptr, 0, nullptr, 0, 0) == 0) {
            std::vector<unsigned char> buf(65536);
            ok = true;
            for (;;) {
                const size_t n = std::fread(buf.data(), 1, buf.size(), f);
                if (n > 0) {
                    if (pHash(hash, buf.data(), static_cast<ULONG>(n), 0) != 0) {
                        ok = false;
                        break;
                    }
                }
                if (n < buf.size()) {
                    if (std::ferror(f)) ok = false;
                    break;
                }
            }
            unsigned char digest[32]{};
            if (ok && pFinish(hash, digest, sizeof(digest), 0) == 0) {
                static const char kHex[] = "0123456789abcdef";
                outHex.resize(64);
                for (int i = 0; i < 32; ++i) {
                    outHex[i * 2]     = kHex[(digest[i] >> 4) & 0xF];
                    outHex[i * 2 + 1] = kHex[digest[i] & 0xF];
                }
            } else {
                ok = false;
            }
            pDestroy(hash);
        }
        pClose(alg, 0);
    }
    std::fclose(f);
    FreeLibrary(bcrypt);
    return ok && outHex.size() == 64;
}

inline std::vector<std::string> EnumerateProcessLoadedVrvModules() {
    std::vector<std::string> loaded;
    for (const char *name : kExpectedModules) {
        std::wstring wname(name, name + std::strlen(name));
        if (GetModuleHandleW(wname.c_str()) != nullptr) {
            loaded.push_back(name);
        }
    }
    return loaded;
}

inline VerificationReport VerifyLoadedModule(HMODULE self, const std::filesystem::path &manifestOverride = {}) {
    VerificationReport r{};
    r.compiledBuildId = VRV_BUILD_ID_STR;
    r.processLoadedModules = EnumerateProcessLoadedVrvModules();
    std::wstring pathBuf(32768, L'\0');
    const DWORD len = GetModuleFileNameW(self, pathBuf.data(), static_cast<DWORD>(pathBuf.size()));
    if (!len || len >= pathBuf.size()) {
        r.loadedStatus = LoadedModuleStatus::HashUnavailable;
        r.manifestStatus = ManifestStatus::Missing;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status = VerifyStatus::SelfHashUnavailable;
        return r;
    }
    pathBuf.resize(len);
    const std::filesystem::path modPath(pathBuf);
    r.loadedModulePath = modPath.u8string();
    r.loadedModuleName = LowerAscii(modPath.filename().u8string());

    if (!ComputeFileSha256(modPath, r.actualSha256)) {
        r.loadedStatus = LoadedModuleStatus::HashUnavailable;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status = VerifyStatus::SelfHashUnavailable;
        return r;
    }

    const std::filesystem::path manifestPath = manifestOverride.empty()
        ? (modPath.parent_path() / L"vrv-build-manifest.json")
        : manifestOverride;
    std::ifstream in(manifestPath, std::ios::binary);
    if (!in) {
        r.loadedStatus = LoadedModuleStatus::ManifestUnavailable;
        r.manifestStatus = ManifestStatus::Missing;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status = VerifyStatus::ManifestMissing;
        return r;
    }
    const std::string json((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    BuildManifest manifest{};
    if (!ParseManifestJson(json, manifest)) {
        r.loadedStatus = LoadedModuleStatus::ManifestUnavailable;
        r.manifestStatus = ManifestStatus::Invalid;
        r.deploymentStatus = DeploymentStatus::Unverified;
        r.status = VerifyStatus::ManifestInvalid;
        return r;
    }

    std::map<std::string, std::string> siblings;
    const auto dir = modPath.parent_path();
    for (const auto &kv : manifest.modules) {
        if (kv.first == r.loadedModuleName) continue;
        std::error_code ec;
        const auto sibPath = dir / std::filesystem::u8path(kv.first);
        if (!std::filesystem::is_regular_file(sibPath, ec)) continue;
        std::string sha;
        if (ComputeFileSha256(sibPath, sha)) {
            siblings[kv.first] = std::move(sha);
        }
    }

    auto rep = VerifyModuleSet(manifest, VRV_BUILD_ID_STR, r.loadedModuleName, r.actualSha256, siblings, true, r.processLoadedModules);
    rep.loadedModulePath = r.loadedModulePath;
    return rep;
}
#endif

} } // namespace vrv::provenance
