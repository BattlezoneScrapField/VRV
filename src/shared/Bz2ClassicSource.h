#pragma once
// P1-03 (Recursive Audit VI): Unified Battlezone II source resolver and
// effective dependency tracker shared by Bz2ClassicHost.cpp, WorkshopBootstrap.cpp,
// and offline tests. Eliminates duplicated BZ2 installation discovery so the
// projection cache always tracks the exact installation, candidate priority,
// consumed/negative/corrupt PAKs, and loose files actually used by Source::Open.
#include "Bz2Classic.h"
#include "RuntimeProjectionCache.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace vrv { namespace bz2classic {

inline constexpr const wchar_t *kPathFile = L"VRV-bz2.txt";
inline constexpr const char *kProbeFile = "minigun_a.odf";

inline std::vector<std::filesystem::path> DefaultCandidates()
{
    return {
        std::filesystem::path(L"C:\\Program Files (x86)\\Battlezone II"),
        std::filesystem::path(L"C:\\Program Files\\Battlezone II"),
        std::filesystem::path(L"C:\\Games\\Battlezone II")
    };
}

inline std::vector<const wchar_t *> DefaultPakNames()
{
    // Later overrides earlier: smtex.pak (small textures), data.pak (game),
    // patch13.pak (1.3 changes). UEPPreRelease.pak is intentionally excluded.
    return { L"smtex.pak", L"data.pak", L"patch13.pak" };
}

struct PakProbe {
    std::filesystem::path path;
    std::wstring leafName;
    bool exists = false;
    bool valid = false;
    bool corrupt = false;
    bool unreadable = false;
    bool symlinkRejected = false;
};

struct CandidateProbe {
    int priority = -1; // -1 for explicit VRV-bz2.txt, 0..N-1 for default candidates
    std::filesystem::path folder;
    bool explicitConfigured = false;
    bool folderExists = false;
    bool folderSymlink = false;
    bool selected = false;
    bool usedLooseFiles = false;
    bool looseScanIncomplete = false;
    std::vector<PakProbe> paks;
};

struct SourceDependencyEvidence {
    bool enabled = false;
    bool coverageComplete = false;
    std::string incompleteReason;

    bool explicitConfigured = false;
    std::filesystem::path configuredPath;

    bool found = false;
    int selectedPriority = -1;
    std::filesystem::path selectedFolder;
    bool usedLooseFiles = false;

    std::vector<CandidateProbe> candidatesChecked;
    std::vector<std::filesystem::path> consumedPaks;
    std::vector<std::filesystem::path> negativePaks;
    std::vector<std::filesystem::path> trackedCandidatePaks; // Existing (including corrupt) or negative PAKs in checked candidates
    std::vector<std::filesystem::path> consumedLooseFiles;
    std::vector<std::string> negativeLooseLookups;
    std::string looseInventoryDigest;
    std::string selectionKey;
};

inline std::string NarrowAscii(const std::wstring &name)
{
    std::string narrow;
    narrow.reserve(name.size());
    for (wchar_t c : name) narrow += (c >= 0 && c < 128) ? static_cast<char>(c) : '?';
    return narrow;
}

inline std::filesystem::path ParseConfiguredPath(const std::string &bz2TxtBytes)
{
    std::istringstream in(bz2TxtBytes);
    std::string line;
    if (!std::getline(in, line)) return {};
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xef &&
        static_cast<unsigned char>(line[1]) == 0xbb &&
        static_cast<unsigned char>(line[2]) == 0xbf) {
        line.erase(0, 3);
    }
    line = runtime::Unquote(runtime::Trim(line));
    return line.empty() ? std::filesystem::path() : std::filesystem::u8path(line);
}

inline std::filesystem::path ReadConfiguredPath(const std::filesystem::path &profileFolder, bool *readOk = nullptr)
{
    if (readOk) *readOk = true;
    if (profileFolder.empty()) return {};
    const auto cfgPath = profileFolder / kPathFile;
    std::error_code ec;
    if (!std::filesystem::exists(cfgPath, ec)) {
        if (ec && readOk) *readOk = false;
        return {};
    }
    if (projcache::detail::IsReparseOrSymlink(cfgPath) || !projcache::detail::IsPlainRegularFile(cfgPath)) {
        if (readOk) *readOk = false;
        return {};
    }
    std::ifstream in(cfgPath, std::ios::binary);
    if (!in) {
        if (readOk) *readOk = false;
        return {};
    }
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return ParseConfiguredPath(bytes);
}

class Source {
public:
    using LogFn = std::function<void(const std::string &)>;

    bool Open(const std::filesystem::path &folder, CandidateProbe *probeOut = nullptr, const LogFn &logFn = {})
    {
        namespace fs = std::filesystem;
        Reset();
        CandidateProbe probe{};
        probe.folder = folder;

        std::error_code error;
        if (projcache::detail::IsReparseOrSymlink(folder)) {
            probe.folderExists = true;
            probe.folderSymlink = true;
            if (probeOut) *probeOut = std::move(probe);
            return false;
        }
        if (!fs::is_directory(folder, error) || error) {
            probe.folderExists = false;
            if (probeOut) *probeOut = std::move(probe);
            return false;
        }
        probe.folderExists = true;
        m_Folder = folder;

        for (const wchar_t *name : DefaultPakNames()) {
            PakProbe pp{};
            pp.leafName = name;
            pp.path = folder / name;
            std::error_code pEc;
            if (projcache::detail::IsReparseOrSymlink(pp.path)) {
                pp.exists = true;
                pp.symlinkRejected = true;
                probe.paks.push_back(std::move(pp));
                continue;
            }
            const auto st = fs::symlink_status(pp.path, pEc);
            if (!fs::exists(st)) {
                if (pEc && pEc != std::errc::no_such_file_or_directory) pp.unreadable = true;
                probe.paks.push_back(std::move(pp));
                continue;
            }
            if (!fs::is_regular_file(st)) {
                probe.paks.push_back(std::move(pp));
                continue;
            }
            pp.exists = true;
            auto stream = std::make_unique<std::ifstream>(pp.path, std::ios::binary);
            const uint64_t size = fs::file_size(pp.path, pEc);
            if (!*stream || pEc) {
                pp.unreadable = true;
                probe.paks.push_back(std::move(pp));
                continue;
            }
            if (size < 24) {
                pp.corrupt = true;
                if (logFn) logFn("BZ2 Effects: " + pp.path.u8string() + " is not a BZ2 pak");
                probe.paks.push_back(std::move(pp));
                continue;
            }
            std::string head(24, '\0');
            uint32_t files = 0, table = 0;
            if (!stream->read(&head[0], 24) || !PakHeader(head, files, table) || table >= size) {
                pp.corrupt = true;
                if (logFn) logFn("BZ2 Effects: " + pp.path.u8string() + " is not a BZ2 pak");
                probe.paks.push_back(std::move(pp));
                continue;
            }
            const uint64_t most = static_cast<uint64_t>(files) * 272u;
            std::string bytes(static_cast<size_t>((std::min)(size - table, most)), '\0');
            stream->seekg(static_cast<std::streamoff>(table));
            Pak pak;
            pak.path = pp.path;
            if (!stream->read(&bytes[0], static_cast<std::streamsize>(bytes.size())) || !PakTable(bytes, files, size, pak.entries)) {
                pp.corrupt = true;
                if (logFn) logFn("BZ2 Effects: " + pp.path.u8string() + ": its table could not be read");
                probe.paks.push_back(std::move(pp));
                continue;
            }
            pp.valid = true;
            pak.stream = std::move(stream);
            m_Paks.push_back(std::move(pak));
            const size_t at = m_Paks.size() - 1;
            for (size_t e = 0; e < m_Paks[at].entries.size(); ++e) {
                m_Index[runtime::Lower(m_Paks[at].entries[e].name)] = { at, e };
            }
            probe.paks.push_back(std::move(pp));
        }

        if (m_Paks.empty()) {
            // Loose files (a folder BZ2's paks were unpacked into).
            std::error_code walkEc;
            fs::recursive_directory_iterator it(folder, fs::directory_options::skip_permission_denied, walkEc), end;
            if (walkEc) {
                probe.looseScanIncomplete = true;
            } else {
                int seen = 0;
                for (; it != end; ) {
                    if (seen >= 100000) {
                        probe.looseScanIncomplete = true;
                        break;
                    }
                    ++seen;
                    if (it.depth() > 3) {
                        it.disable_recursion_pending();
                        it.increment(walkEc);
                        if (walkEc) { probe.looseScanIncomplete = true; break; }
                        continue;
                    }
                    const auto ep = it->path();
                    if (projcache::detail::IsReparseOrSymlink(ep)) {
                        probe.looseScanIncomplete = true;
                        it.disable_recursion_pending();
                        it.increment(walkEc);
                        if (walkEc) break;
                        continue;
                    }
                    std::error_code statEc;
                    const bool isReg = it->is_regular_file(statEc);
                    if (statEc) {
                        probe.looseScanIncomplete = true;
                    } else if (isReg) {
                        const std::string name = runtime::Lower(NarrowAscii(ep.filename().wstring()));
                        const size_t dot = name.rfind('.');
                        const std::string extension = (dot == name.npos) ? std::string() : name.substr(dot);
                        if ((extension == ".odf" || extension == ".tga") && !m_Loose.count(name)) {
                            m_Loose[name] = ep;
                        }
                    }
                    it.increment(walkEc);
                    if (walkEc) { probe.looseScanIncomplete = true; break; }
                }
            }
            probe.usedLooseFiles = !m_Loose.empty();
        }

        const bool ok = (m_Index.count(kProbeFile) != 0) || (m_Loose.count(kProbeFile) != 0);
        probe.selected = ok;
        if (ok && m_Paks.empty() && !probe.looseScanIncomplete) {
            projcache::detail::Sha256 inv;
            inv.Update("BZ2_LOOSE_INV_V1\n");
            for (const auto &kv : m_Loose) {
                std::error_code relEc;
                const auto rel = fs::relative(kv.second, folder, relEc);
                const std::string relStr = relEc ? kv.second.u8string() : rel.generic_u8string();
                inv.Update(kv.first + "|" + runtime::Lower(relStr) + "\n");
            }
            m_LooseInventoryDigest = inv.FinalHex();
        }
        m_LooseScanIncomplete = probe.looseScanIncomplete;
        if (probeOut) *probeOut = std::move(probe);
        return ok;
    }

    // Read a file by name, recording consumed loose files and negative loose lookups.
    std::string Read(const std::string &name)
    {
        namespace fs = std::filesystem;
        const std::string lower = runtime::Lower(name);
        if (m_Paks.empty()) {
            const auto loose = m_Loose.find(lower);
            if (loose == m_Loose.end()) {
                m_NegativeLooseLookups.insert(lower);
                return {};
            }
            m_ConsumedLoose.insert(loose->second);
            std::error_code error;
            if (projcache::detail::IsReparseOrSymlink(loose->second)) {
                m_ReadCoverageBroken = true;
                return {};
            }
            const uint64_t size = fs::file_size(loose->second, error);
            if (error || size > 16u * 1024u * 1024u) {
                if (error) m_ReadCoverageBroken = true;
                return {};
            }
            std::ifstream in(loose->second, std::ios::binary);
            if (!in) {
                m_ReadCoverageBroken = true;
                return {};
            }
            return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        }
        const auto found = m_Index.find(lower);
        if (found == m_Index.end()) return {};
        Pak &pak = m_Paks[found->second.first];
        const PakEntry &entry = pak.entries[found->second.second];
        if (entry.stored > 64u * 1024u * 1024u || entry.size > 64u * 1024u * 1024u) return {};
        std::string stored(entry.stored, '\0');
        pak.stream->clear();
        pak.stream->seekg(static_cast<std::streamoff>(entry.offset));
        if (entry.stored && !pak.stream->read(&stored[0], static_cast<std::streamsize>(entry.stored))) return {};
        std::string file;
        return Unpack(entry, stored, file) ? file : std::string();
    }

    std::wstring Describe() const
    {
        return m_Folder.wstring() + (m_Paks.empty() ? L" (its files)" : L" (its paks)");
    }

    bool UsesLooseFiles() const noexcept { return m_Paks.empty() && !m_Loose.empty(); }
    bool LooseScanIncomplete() const noexcept { return m_LooseScanIncomplete; }
    bool ReadCoverageBroken() const noexcept { return m_ReadCoverageBroken; }
    const std::filesystem::path &Folder() const noexcept { return m_Folder; }
    const std::string &LooseInventoryDigest() const noexcept { return m_LooseInventoryDigest; }
    const std::set<std::filesystem::path> &ConsumedLooseFiles() const noexcept { return m_ConsumedLoose; }
    const std::set<std::string> &NegativeLooseLookups() const noexcept { return m_NegativeLooseLookups; }
    std::vector<std::filesystem::path> LoadedPakPaths() const
    {
        std::vector<std::filesystem::path> out;
        out.reserve(m_Paks.size());
        for (const auto &p : m_Paks) out.push_back(p.path);
        return out;
    }

private:
    void Reset()
    {
        m_Folder.clear();
        m_Paks.clear();
        m_Index.clear();
        m_Loose.clear();
        m_ConsumedLoose.clear();
        m_NegativeLooseLookups.clear();
        m_LooseInventoryDigest.clear();
        m_LooseScanIncomplete = false;
        m_ReadCoverageBroken = false;
    }

    struct Pak {
        std::filesystem::path path;
        std::unique_ptr<std::ifstream> stream;
        std::vector<PakEntry> entries;
    };
    std::filesystem::path m_Folder;
    std::vector<Pak> m_Paks;
    std::map<std::string, std::pair<size_t, size_t>> m_Index;
    std::map<std::string, std::filesystem::path> m_Loose;
    std::set<std::filesystem::path> m_ConsumedLoose;
    std::set<std::string> m_NegativeLooseLookups;
    std::string m_LooseInventoryDigest;
    bool m_LooseScanIncomplete = false;
    bool m_ReadCoverageBroken = false;
};

inline void FinalizeEvidence(const Source &source, SourceDependencyEvidence &ev)
{
    ev.consumedPaks.clear();
    ev.negativePaks.clear();
    ev.trackedCandidatePaks.clear();
    ev.consumedLooseFiles.clear();
    ev.negativeLooseLookups.clear();
    ev.looseInventoryDigest.clear();

    bool complete = ev.coverageComplete;
    std::string reason = ev.incompleteReason;

    std::set<std::filesystem::path> trackedPakSet;
    for (const auto &cp : ev.candidatesChecked) {
        if (cp.folderSymlink) {
            complete = false;
            if (reason.empty()) reason = "bz2_candidate_symlink:" + cp.folder.u8string();
        }
        if (cp.looseScanIncomplete) {
            complete = false;
            if (reason.empty()) reason = "bz2_loose_scan_incomplete:" + cp.folder.u8string();
        }
        for (const auto &pp : cp.paks) {
            if (pp.symlinkRejected || pp.unreadable) {
                complete = false;
                if (reason.empty()) reason = "bz2_pak_unreadable:" + pp.path.u8string();
            }
            if (trackedPakSet.insert(pp.path).second) {
                ev.trackedCandidatePaks.push_back(pp.path);
            }
            if (cp.selected) {
                if (pp.valid) ev.consumedPaks.push_back(pp.path);
                else if (!pp.exists) ev.negativePaks.push_back(pp.path);
            } else if (!pp.exists && cp.folderExists) {
                ev.negativePaks.push_back(pp.path);
            }
        }
    }

    if (ev.found) {
        ev.usedLooseFiles = source.UsesLooseFiles();
        if (source.LooseScanIncomplete() || source.ReadCoverageBroken()) {
            complete = false;
            if (reason.empty()) reason = "bz2_loose_coverage_incomplete";
        }
        if (ev.usedLooseFiles) {
            ev.looseInventoryDigest = source.LooseInventoryDigest();
            if (ev.looseInventoryDigest.empty()) {
                complete = false;
                if (reason.empty()) reason = "bz2_loose_inventory_missing";
            }
            for (const auto &p : source.ConsumedLooseFiles()) ev.consumedLooseFiles.push_back(p);
            for (const auto &n : source.NegativeLooseLookups()) ev.negativeLooseLookups.push_back(n);
        }
    }

    ev.coverageComplete = complete;
    ev.incompleteReason = reason;

    // Build canonical deterministic selectionKey capturing explicit path,
    // selected installation, priority, PAK validity/corruption states, and
    // loose inventory digest.
    std::ostringstream sk;
    sk << "v1|en=" << (ev.enabled ? 1 : 0)
       << "|exp=" << (ev.explicitConfigured ? 1 : 0)
       << "|cfg=" << projcache::detail::HexEncode(ev.configuredPath.u8string())
       << "|found=" << (ev.found ? 1 : 0)
       << "|prio=" << ev.selectedPriority
       << "|sel=" << projcache::detail::HexEncode(ev.selectedFolder.u8string())
       << "|loose=" << (ev.usedLooseFiles ? 1 : 0);
    if (!ev.looseInventoryDigest.empty()) {
        sk << "|linv=" << ev.looseInventoryDigest;
    }
    sk << "|cands=";
    for (size_t i = 0; i < ev.candidatesChecked.size(); ++i) {
        const auto &cp = ev.candidatesChecked[i];
        if (i > 0) sk << ";";
        sk << cp.priority << ":" << (cp.folderExists ? 1 : 0) << ":" << (cp.selected ? 1 : 0)
           << ":" << (cp.usedLooseFiles ? 1 : 0) << ":";
        for (const auto &pp : cp.paks) {
            sk << (pp.valid ? 'V' : (pp.corrupt ? 'C' : (pp.exists ? 'E' : '0')));
        }
    }
    ev.selectionKey = sk.str();
}

// Single authoritative BZ2 source resolver preserving the exact Source::Open
// contract: if VRV-bz2.txt names a folder, ONLY that folder is tried; else
// candidates are tried in priority order until the first usable installation opens.
inline bool ResolveSource(
    const std::filesystem::path &profileFolder,
    const std::vector<std::filesystem::path> &candidates,
    Source &outSource,
    SourceDependencyEvidence &outEvidence,
    const Source::LogFn &logFn = {})
{
    outEvidence = SourceDependencyEvidence{};
    outEvidence.enabled = true;
    outEvidence.coverageComplete = true;

    bool cfgReadOk = true;
    const auto named = ReadConfiguredPath(profileFolder, &cfgReadOk);
    if (!cfgReadOk) {
        outEvidence.coverageComplete = false;
        outEvidence.incompleteReason = "bz2_config_unreadable";
        FinalizeEvidence(outSource, outEvidence);
        return false;
    }

    if (!named.empty()) {
        outEvidence.explicitConfigured = true;
        outEvidence.configuredPath = named;
        CandidateProbe cp{};
        const bool ok = outSource.Open(named, &cp, logFn);
        cp.priority = -1;
        cp.explicitConfigured = true;
        outEvidence.candidatesChecked.push_back(std::move(cp));
        if (ok) {
            outEvidence.found = true;
            outEvidence.selectedPriority = -1;
            outEvidence.selectedFolder = named;
        }
        FinalizeEvidence(outSource, outEvidence);
        return ok;
    }

    for (size_t i = 0; i < candidates.size(); ++i) {
        Source tried;
        CandidateProbe cp{};
        const bool ok = tried.Open(candidates[i], &cp, logFn);
        cp.priority = static_cast<int>(i);
        cp.explicitConfigured = false;
        outEvidence.candidatesChecked.push_back(std::move(cp));
        if (ok) {
            outSource = std::move(tried);
            outEvidence.found = true;
            outEvidence.selectedPriority = static_cast<int>(i);
            outEvidence.selectedFolder = candidates[i];
            FinalizeEvidence(outSource, outEvidence);
            return true;
        }
    }

    FinalizeEvidence(outSource, outEvidence);
    return false;
}

} } // namespace vrv::bz2classic
