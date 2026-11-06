// BZ2 Effects in the game (Bz2ClassicHost.h, Bz2Classic.h, T-663): where the
// player's Battlezone II is, its paks or its loose files read, and the
// projection at a mission start.
#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include "Bz2Classic.h"
#include "Bz2ClassicHost.h"
#include "ExtrasHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace bz2classic {

namespace {

namespace fs = std::filesystem;

// Where Battlezone II is: the first line of the profile's VRV-bz2.txt (its
// folder, with its paks or its files loose), else where its installers put it.
const wchar_t *const kPATH_FILE = L"VRV-bz2.txt";
const wchar_t *const kCANDIDATES[] = {
	L"C:\\Program Files (x86)\\Battlezone II", L"C:\\Program Files\\Battlezone II",
	L"C:\\Games\\Battlezone II",
};
// Its paks, the later over the earlier: smtex.pak the small textures,
// data.pak the game, patch13.pak 1.3's changes. UEPPreRelease.pak (the
// unofficial expansion pack) is not BZ2's own look.
const wchar_t *const kPAKS[] = { L"smtex.pak", L"data.pak", L"patch13.pak" };
// A file BZ2 surely has: a folder without it is not Battlezone II.
const char *const kPROBE = "minigun_a.odf";

std::string LowerName(std::string name) { return runtime::Lower(name); }
std::string Narrow(const std::wstring &name)
{
	std::string narrow;
	for(wchar_t c : name) narrow += c < 128 ? static_cast<char>(c) : '?';
	return narrow;
}

class Source
{
public:
	bool Open(const fs::path &folder)
	{
		std::error_code error;
		if(!fs::is_directory(folder, error)) return false;
		m_Folder = folder;
		for(const wchar_t *name : kPAKS)
		{
			const fs::path path = folder / name;
			if(!fs::is_regular_file(path, error)) continue;
			auto stream = std::make_unique<std::ifstream>(path, std::ios::binary);
			const uint64_t size = fs::file_size(path, error);
			if(!*stream || error || size < 24) continue;
			std::string head(24, '\0');
			uint32_t files = 0, table = 0;
			if(!stream->read(&head[0], 24) || !PakHeader(head, files, table) || table >= size) { VrvLog("BZ2 Effects: %ls is not a BZ2 pak", path.c_str()); continue; }
			const uint64_t most = static_cast<uint64_t>(files) * 272u;
			std::string bytes(static_cast<size_t>((std::min)(size - table, most)), '\0');
			stream->seekg(static_cast<std::streamoff>(table));
			Pak pak;
			if(!stream->read(&bytes[0], static_cast<std::streamsize>(bytes.size())) || !PakTable(bytes, files, size, pak.entries)) { VrvLog("BZ2 Effects: %ls: its table could not be read", path.c_str()); continue; }
			pak.stream = std::move(stream);
			m_Paks.push_back(std::move(pak));
			const size_t at = m_Paks.size() - 1;
			for(size_t e = 0; e < m_Paks[at].entries.size(); ++e) m_Index[LowerName(m_Paks[at].entries[e].name)] = { at, e };
		}
		if(m_Paks.empty())
		{
			// Loose files (a folder BZ2's paks were unpacked into).
			fs::recursive_directory_iterator it(folder, fs::directory_options::skip_permission_denied, error), end;
			for(int seen = 0; !error && it != end && seen < 100000; it.increment(error), ++seen)
			{
				if(it.depth() > 3) { it.disable_recursion_pending(); continue; }
				if(!it->is_regular_file(error)) continue;
				const std::string name = LowerName(Narrow(it->path().filename().wstring()));
				const size_t dot = name.rfind('.');
				const std::string extension = dot == name.npos ? std::string() : name.substr(dot);
				if((extension == ".odf" || extension == ".tga") && !m_Loose.count(name)) m_Loose[name] = it->path();
			}
		}
		return m_Index.count(kPROBE) || m_Loose.count(kPROBE);
	}
	// A file by name, "" when BZ2 has none (or it cannot be read).
	std::string Read(const std::string &name)
	{
		const std::string lower = LowerName(name);
		const auto loose = m_Loose.find(lower);
		if(loose != m_Loose.end())
		{
			std::error_code error;
			const uint64_t size = fs::file_size(loose->second, error);
			if(error || size > 16u * 1024u * 1024u) return std::string();
			std::ifstream in(loose->second, std::ios::binary);
			return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
		}
		const auto found = m_Index.find(lower);
		if(found == m_Index.end()) return std::string();
		Pak &pak = m_Paks[found->second.first];
		const PakEntry &entry = pak.entries[found->second.second];
		if(entry.stored > 64u * 1024u * 1024u || entry.size > 64u * 1024u * 1024u) return std::string();
		std::string stored(entry.stored, '\0');
		pak.stream->clear();
		pak.stream->seekg(static_cast<std::streamoff>(entry.offset));
		if(entry.stored && !pak.stream->read(&stored[0], static_cast<std::streamsize>(entry.stored))) return std::string();
		std::string file;
		return Unpack(entry, stored, file) ? file : std::string();
	}
	std::wstring Describe() const
	{
		return m_Folder.wstring() + (m_Paks.empty() ? L" (its files)" : L" (its paks)");
	}
private:
	struct Pak { std::unique_ptr<std::ifstream> stream; std::vector<PakEntry> entries; };
	fs::path m_Folder;
	std::vector<Pak> m_Paks;
	std::map<std::string, std::pair<size_t, size_t>> m_Index;
	std::map<std::string, fs::path> m_Loose;
};

// The folder the profile's file names, "" without one.
fs::path Named()
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return fs::path();
	std::ifstream in(fs::path(profile) / kPATH_FILE, std::ios::binary);
	std::string line;
	if(!in || !std::getline(in, line)) return fs::path();
	if(line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xef && static_cast<unsigned char>(line[1]) == 0xbb && static_cast<unsigned char>(line[2]) == 0xbf) line.erase(0, 3);
	line = runtime::Unquote(runtime::Trim(line));
	return line.empty() ? fs::path() : fs::u8path(line);
}

bool Find(Source &source)
{
	const fs::path named = Named();
	if(!named.empty())
	{
		if(source.Open(named)) return true;
		VrvLog("BZ2 Effects: %ls (VRV-bz2.txt) holds no Battlezone II (data.pak or its files)", named.c_str());
		return false;
	}
	for(const wchar_t *candidate : kCANDIDATES)
	{
		Source tried;
		if(tried.Open(candidate)) { source = std::move(tried); return true; }
	}
	return false;
}

// The game's effect files: those whose own text holds a weapon, ordnance or
// explosion class (a craft's ODF is never read from BZ2).
bool EffectText(const std::string &text)
{
	const std::string lower = LowerName(text);
	return lower.find("[weaponclass]") != lower.npos || lower.find("[ordnanceclass]") != lower.npos || lower.find("[explosionclass]") != lower.npos;
}

} // namespace

int Project(const std::map<std::string, std::string> &games, std::map<std::string, std::string> &projected)
{
	const int classic = vrv::extras::Chosen("classicfx");
	if(classic != 1) return 0;
	// With other players every machine must load the same ODFs (the engine's
	// asset check compares them), and not all of them have BZ2 or the switch.
	if(IsNetworkOn() && CountPlayers() > 1)
	{
		VrvLog("BZ2 Effects: the game's own in a network game with other players");
		return 0;
	}
	Source source;
	if(!Find(source))
	{
		VrvLog("BZ2 Effects: on, but no Battlezone II found: its folder goes in the profile's VRV-bz2.txt");
		return 0;
	}
	std::map<std::string, std::string> cache;
	const Read bz2 = [&](const std::string &name) -> const std::string & {
		const std::string lower = LowerName(name);
		auto found = cache.find(lower);
		if(found == cache.end()) found = cache.emplace(lower, source.Read(lower)).first;
		return found->second;
	};
	std::vector<std::string> names;
	for(const auto &game : games)
		if(game.first.size() > 4 && LowerName(game.first.substr(game.first.size() - 4)) == ".odf" && EffectText(game.second)) names.push_back(game.first);
	const auto files = EffectFiles(names, bz2);
	// BZ2's textures, as the game draws them (Bz2Classic.h Dds).
	std::set<std::string> made;
	int failed = 0;
	for(const auto &texture : Textures(files, bz2))
	{
		const std::string &tga = bz2(texture);
		Image image;
		if(tga.empty()) continue; // a name BZ2 itself lacks (patch13's smoke2.tga): the game's
		if(!DecodeTga(tga, image)) { ++failed; continue; }
		const std::string name = DdsName(OwnTexture(texture));
		if(projected.count(name)) continue;
		projected.emplace(name, Dds(image));
		made.insert(texture);
	}
	int count = 0;
	for(const auto &name : names)
	{
		if(projected.count(name)) continue;
		const auto game = games.find(name);
		std::string out = ProjectFile(name, game->second, bz2, made);
		if(out == game->second) continue;
		projected.emplace(name, std::move(out));
		++count;
	}
	VrvLog("BZ2 Effects: %d of the game's %d weapon, ordnance and explosion file(s) drawn as BZ2 draws them, %d texture(s)%s, from %ls",
		count, static_cast<int>(names.size()), static_cast<int>(made.size()), failed ? " (some could not be read)" : "", source.Describe().c_str());
	return count;
}

} }
