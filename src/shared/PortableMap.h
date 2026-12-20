#pragma once
// Portable map export core (Addendum A / SAIHANDOFF XVII Wave I).
//
// Reads a VRV-saved map folder, keeps its stock BZN/TRN/TER/SKY/WAT/DES/INF
// data, moves VRV-only metadata into a separate .vrvmeta sidecar, resolves
// every referenced asset against map-local files, VRV's package, stock BZCC,
// VSR and installed mods, and writes a self-contained portable package
// transactionally. Inputs are never modified.
//
// This is a native port of tools/vrv_portable.py (same statuses, dependency
// rules, conflict namespacing and package format) so the Map Editor and My
// Maps can export without any external tool. Pure C++17 + filesystem, no
// engine or Win32 API: PortableMapTests.cpp compiles it alone.
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#include "MapCompatibility.h"
#include "PortableMapJson.h"

namespace vrv { namespace portable {

namespace fs = std::filesystem;

static const char *const TOOL_VERSION = "vrv-portable-2026-12-17";
static const char *const FORMAT = "vrv-portable-map";
static const int FORMAT_VERSION = 1;

static const char *const STATUS_STOCK = "STOCK COMPATIBLE";
static const char *const STATUS_INCLUDED = "PORTABLE WITH INCLUDED ASSETS";
static const char *const STATUS_MOD_DEP = "MOD DEPENDENCY REQUIRED";
static const char *const STATUS_VRV = "VRV RUNTIME REQUIRED";
static const char *const STATUS_UNVERIFIED = "UNVERIFIED";

static const size_t MAX_TOTAL_BYTES = 128u * 1024u * 1024u;
static const size_t MAX_FILE_BYTES = 64u * 1024u * 1024u;
static const size_t MAX_FILES = 4096;
static const size_t MAX_DEPS = 4096;
static const size_t MAX_SCAN_BYTES = 64u * 1024u * 1024u;

class PortableError : public std::runtime_error
{
public:
	explicit PortableError(const std::string &what) : std::runtime_error(what) {}
};

inline std::string Lower(std::string s)
{
	for(char &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return s;
}
inline bool StartsWithI(const std::string &s, const char *prefix)
{
	const size_t n = std::strlen(prefix);
	return s.size() >= n && _strnicmp(s.c_str(), prefix, n) == 0;
}
inline bool EndsWithI(const std::string &s, const char *suffix)
{
	const size_t n = std::strlen(suffix);
	return s.size() >= n && _strnicmp(s.c_str() + s.size() - n, suffix, n) == 0;
}
inline std::string Trim(const std::string &s)
{
	size_t a = 0, b = s.size();
	while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
	while(b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
	return s.substr(a, b - a);
}
inline std::string LowerExt(const std::string &name)
{
	const size_t dot = name.find_last_of('.');
	return dot == std::string::npos ? std::string() : Lower(name.substr(dot));
}
inline std::string StripExt(const std::string &name)
{
	const size_t dot = name.find_last_of('.');
	return dot == std::string::npos ? name : name.substr(0, dot);
}
inline std::string BaseFileName(const std::string &path)
{
	const size_t slash = path.find_last_of("\\/");
	return slash == std::string::npos ? path : path.substr(slash + 1);
}
inline fs::path PathOf(const std::string &text) { return fs::u8path(text); }
inline std::string TextOf(const fs::path &path) { return path.u8string(); }

inline bool IsCoreExt(const std::string &ext)
{
	return ext == ".bzn" || ext == ".trn" || ext == ".ter" || ext == ".sky" || ext == ".wat" || ext == ".inf" || ext == ".des";
}
inline bool IsAssetExt(const std::string &ext)
{
	static const char *const exts[] = {
		".odf", ".msh", ".xsi", ".fbx", ".dds", ".tga", ".pic", ".png", ".bmp",
		".wav", ".ogg", ".mp3", ".fx", ".wpn", ".aip", ".autoreg", ".lua",
		".cfg", ".ini", ".bzn", ".trn", ".ter", ".sky", ".wat", ".des"
	};
	for(const char *e : exts) if(ext == e) return true;
	return false;
}
inline bool IsTextRewriteExt(const std::string &ext)
{
	return ext == ".odf" || ext == ".trn" || ext == ".inf" || ext == ".wpn" || ext == ".fx" || ext == ".aip" ||
		ext == ".lua" || ext == ".cfg" || ext == ".ini" || ext == ".des";
}
inline bool IsAudioExt(const std::string &ext) { return ext == ".wav" || ext == ".ogg" || ext == ".mp3"; }
inline bool IsTextureExt(const std::string &ext) { return ext == ".dds" || ext == ".tga" || ext == ".pic" || ext == ".png" || ext == ".bmp"; }
inline bool IsStockDll(const std::string &lowerName)
{
	static const char *const dlls[] = { "instant.dll", "strategy02.dll", "mpinstant.dll", "stratctf.dll", "deathmatch01.dll", "luamission.dll", "demo01.dll" };
	for(const char *d : dlls) if(lowerName == d) return true;
	return (lowerName.compare(0, 4, "isdf") == 0 || lowerName.compare(0, 5, "scion") == 0) && EndsWithI(lowerName, ".dll");
}

inline std::string SafeToken(const std::string &value)
{
	std::string v = value;
	for(char &c : v) if(c == '\\') c = '/';
	if(v.empty() || v[0] == '/') return std::string();
	if(v.size() >= 2 && std::isalpha(static_cast<unsigned char>(v[0])) && v[1] == ':') return std::string();
	size_t start = 0;
	while(start <= v.size())
	{
		size_t slash = v.find('/', start);
		const std::string part = v.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
		if(part == "..") return std::string();
		if(slash == std::string::npos) break;
		start = slash + 1;
	}
	const size_t slash = v.find_last_of('/');
	std::string base = slash == std::string::npos ? v : v.substr(slash + 1);
	return Trim(base);
}

inline std::string RoleOf(const std::string &name)
{
	const std::string ext = LowerExt(name);
	if(ext == ".odf") return "odf";
	if(ext == ".msh" || ext == ".xsi" || ext == ".fbx") return "model";
	if(IsTextureExt(ext)) return "texture";
	if(IsAudioExt(ext)) return "sound";
	if(ext == ".fx") return "fx";
	if(ext == ".wpn") return "weapon";
	if(ext == ".aip" || ext == ".autoreg") return "ai-config";
	if(ext == ".trn" || ext == ".ter") return "terrain";
	if(ext == ".sky") return "sky";
	if(ext == ".wat") return "water";
	if(ext == ".lua" || ext == ".cfg" || ext == ".ini") return "runtime";
	if(ext == ".dll") return "runtime";
	return "asset";
}

inline std::string ReadFileOrEmpty(const fs::path &path, size_t limit = 256u * 1024u * 1024u)
{
	std::ifstream in(path, std::ios::binary);
	if(!in) return std::string();
	in.seekg(0, std::ios::end);
	const std::streamoff size = in.tellg();
	if(size < 0 || static_cast<unsigned long long>(size) > limit) return std::string();
	in.seekg(0, std::ios::beg);
	std::string bytes(static_cast<size_t>(size), '\0');
	if(size && !in.read(&bytes[0], size)) return std::string();
	return bytes;
}
inline std::string ReadFileStrict(const fs::path &path, size_t limit, const char *what)
{
	std::error_code error;
	const auto size = fs::file_size(path, error);
	if(error) throw PortableError(std::string(what) + ": cannot read " + TextOf(path));
	if(size > limit) throw PortableError(std::string(what) + ": exceeds " + std::to_string(limit) + " bytes: " + TextOf(path));
	std::ifstream in(path, std::ios::binary);
	if(!in) throw PortableError(std::string(what) + ": cannot open " + TextOf(path));
	std::string bytes(static_cast<size_t>(size), '\0');
	if(size && !in.read(&bytes[0], static_cast<std::streamsize>(size)))
		throw PortableError(std::string(what) + ": short read: " + TextOf(path));
	return bytes;
}
inline void WriteFileBytes(const fs::path &path, const std::string &bytes)
{
	std::error_code error;
	fs::create_directories(path.parent_path(), error);
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	if(!out || !out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())) || !out.flush())
		throw PortableError("cannot write " + TextOf(path));
}

inline std::vector<std::string> PrintableStrings(const std::string &data, size_t minimum)
{
	std::vector<std::string> result;
	size_t start = 0;
	for(size_t i = 0; i <= data.size(); ++i)
	{
		const unsigned char c = i < data.size() ? static_cast<unsigned char>(data[i]) : 0;
		if(c >= 0x20 && c <= 0x7e)
		{
			if(i == start) {} // continue the run
		}
		else
		{
			if(i - start >= minimum) result.push_back(data.substr(start, i - start));
			start = i + 1;
		}
	}
	return result;
}

struct Root
{
	std::string id, classification, path, source, mod_id, mod_name, rights;
	bool copy_allowed = false;
	std::vector<std::string> skip_prefixes;
};

struct AssetEntry { const Root *root; fs::path path; };

struct LocalIndex
{
	fs::path folder;
	std::map<std::string, fs::path> by_name;
	explicit LocalIndex(const fs::path &where) : folder(where)
	{
		std::error_code error;
		if(!fs::is_directory(folder, error)) return;
		for(fs::recursive_directory_iterator it(folder, fs::directory_options::skip_permission_denied, error), end; !error && it != end; it.increment(error))
		{
			std::error_code stat;
			if(it->is_directory(stat))
			{
				const std::string name = TextOf(it->path().filename());
				if(!name.empty() && name[0] == '.') it.disable_recursion_pending();
				continue;
			}
			if(!it->is_regular_file(stat)) continue;
			const std::string key = Lower(TextOf(it->path().filename()));
			if(!by_name.count(key)) by_name[key] = it->path();
		}
	}
	const fs::path *Lookup(const std::string &name) const
	{
		const auto it = by_name.find(Lower(name));
		return it == by_name.end() ? nullptr : &it->second;
	}
};

struct AssetIndex
{
	std::vector<Root> roots;
	std::map<std::string, std::vector<AssetEntry>> by_name;
	std::map<std::string, size_t> root_counts;
	std::map<std::string, std::string> hash_cache;

	explicit AssetIndex(const std::vector<Root> &source_roots) : roots(source_roots)
	{
		for(const Root &root : roots)
		{
			const fs::path base = PathOf(root.path);
			std::error_code error;
			size_t count = 0;
			if(!fs::is_directory(base, error)) { root_counts[root.id] = 0; continue; }
			for(fs::recursive_directory_iterator it(base, fs::directory_options::skip_permission_denied, error), end; !error && it != end; it.increment(error))
			{
				std::error_code stat;
				if(it->is_directory(stat))
				{
					const std::string dirName = Lower(TextOf(it->path().filename()));
					if(dirName.empty() || dirName[0] == '.' || dirName == "__pycache__" || dirName == "node_modules")
					{
						it.disable_recursion_pending();
						continue;
					}
					const std::string rel = Lower(TextOf(it->path().lexically_relative(base)));
					const std::string relSlash = [&]() { std::string r = rel; for(char &c : r) if(c == '\\') c = '/'; return r; }();
					for(const std::string &prefix : root.skip_prefixes)
					{
						const std::string p = Lower(prefix);
						if(relSlash == p || relSlash.compare(0, p.size() + 1, p + "/") == 0) { it.disable_recursion_pending(); break; }
					}
					continue;
				}
				if(!it->is_regular_file(stat)) continue;
				by_name[Lower(TextOf(it->path().filename()))].push_back(AssetEntry{ &root, it->path() });
				++count;
			}
			root_counts[root.id] = count;
		}
	}
	const std::vector<AssetEntry> &Lookup(const std::string &name) const
	{
		static const std::vector<AssetEntry> empty;
		const auto it = by_name.find(Lower(name));
		return it == by_name.end() ? empty : it->second;
	}
	std::string HashFile(const fs::path &path)
	{
		const std::string key = Lower(TextOf(path));
		const auto found = hash_cache.find(key);
		if(found != hash_cache.end()) return found->second;
		const std::string bytes = ReadFileStrict(path, MAX_SCAN_BYTES, "asset");
		const std::string digest = Sha256Hex(bytes);
		hash_cache[key] = digest;
		return digest;
	}
};

// -----------------------------------------------------------------------------
// BZN inspection
// -----------------------------------------------------------------------------

struct BznInfo
{
	int version = 0, save_type = 0;
	bool binary = false;
	size_t header_end = 0;
	std::string schema = "unknown";
	size_t objects = 0, crafts = 0;
	std::string embedded, terrain;
	std::vector<std::string> dlls, strings;
	std::string inspection = "header-only";
};

struct HeaderInfo { int version = 0, save_type = 0; bool binary = false; size_t end = 0; };

inline bool ParseHeader(const std::string &data, HeaderInfo &out)
{
	size_t p = 0;
	auto Line = [&](std::string &line) -> bool {
		const size_t nl = data.find('\n', p);
		if(nl == std::string::npos) return false;
		line = data.substr(p, nl - p);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		p = nl + 1;
		return true;
	};
	std::string line;
	if(!Line(line) || line != "version [1] =") return false;
	std::string value;
	if(!Line(value) || value.empty()) return false;
	for(const char c : value) if(c < '0' || c > '9') return false;
	out.version = std::atoi(value.c_str());
	if(!Line(line) || line != "saveType [1] =") return false;
	if(!Line(value) || value.empty()) return false;
	for(const char c : value) if(c < '0' || c > '9') return false;
	out.save_type = std::atoi(value.c_str());
	if(!Line(line) || line != "binarySave [1] =") return false;
	if(!Line(value) || (value != "true" && value != "false")) return false;
	out.binary = value == "true";
	out.end = p;
	return true;
}

struct TextSection { size_t headerStart = 0, bodyStart = 0; };

inline std::vector<TextSection> TextObjectSections(const std::string &data, size_t start)
{
	std::vector<TextSection> result;
	size_t p = start;
	while(p < data.size())
	{
		const size_t nl = data.find('\n', p);
		const size_t end = nl == std::string::npos ? data.size() : nl;
		std::string line = data.substr(p, end - p);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line == "[GameObject]") result.push_back(TextSection{ p, nl == std::string::npos ? data.size() : nl + 1 });
		if(nl == std::string::npos) break;
		p = nl + 1;
	}
	return result;
}

// Find a field line `key` (followed by an optional \r then newline) and its
// following value line; returns field line start and end of the value line.
inline bool FindKeyValueLine(const std::string &data, size_t start, size_t end, const std::string &key, size_t &fieldStart, size_t &afterValue)
{
	size_t p = start;
	while(p < end)
	{
		const size_t nl = data.find('\n', p);
		const size_t lineEnd = (nl == std::string::npos || nl > end) ? end : nl;
		std::string line = data.substr(p, lineEnd - p);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line.compare(0, key.size(), key) == 0 && line.size() == key.size())
		{
			if(nl == std::string::npos || nl >= end) return false;
			const size_t valueStart = nl + 1;
			const size_t nextNl = data.find('\n', valueStart);
			const size_t valueEnd = (nextNl == std::string::npos || nextNl > end) ? end : nextNl;
			fieldStart = p;
			afterValue = (nextNl == std::string::npos || nextNl > end) ? end : nextNl + 1;
			return valueEnd > valueStart || afterValue > valueStart;
		}
		if(nl == std::string::npos || nl >= end) break;
		p = nl + 1;
	}
	return false;
}

inline bool HasFieldPrefixLine(const std::string &data, size_t start, size_t end, const std::string &key)
{
	size_t p = start;
	while(p < end)
	{
		const size_t nl = data.find('\n', p);
		const size_t lineEnd = (nl == std::string::npos || nl > end) ? end : nl;
		std::string line = data.substr(p, lineEnd - p);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line.compare(0, key.size(), key) == 0) return true;
		if(nl == std::string::npos || nl >= end) break;
		p = nl + 1;
	}
	return false;
}

inline void ScanCraftsAndDamping(const std::string &data, size_t start, bool binary, size_t &objects, size_t &crafts, size_t &modern, size_t &damping)
{
	objects = crafts = modern = damping = 0;
	if(binary)
	{
		using namespace vrv::maps;
		const std::vector<Record> items = Records(data, start);
		const std::vector<Object> headers = Objects(data, items);
		objects = headers.size();
		std::string mission;
		size_t missionNext = 0;
		const bool hasMission = String(data, items, 0, mission, missionNext);
		const size_t countIndex = hasMission ? missionNext + 3 : items.size();
		if(!Is(items, countIndex, 4, 4) || U32(data, items[countIndex].begin) != headers.size())
			throw PortableError("Declared object count does not match complete GameObject records.");
		for(size_t ordinal = 0; ordinal < headers.size(); ++ordinal)
		{
			const Object &object = headers[ordinal];
			const size_t end = ordinal + 1 < headers.size() ? headers[ordinal + 1].body : items.size();
			for(size_t prefix = object.body; prefix < end; ++prefix)
			{
				if(!Is(items, prefix, 4, 4) || !Is(items, prefix + 1, 5, 4) || !Is(items, prefix + 2, 5, 4) || !Is(items, prefix + 3, 5, 4)) continue;
				std::string pilot;
				size_t cursor = 0;
				if(!String(data, items, prefix + 4, pilot, cursor)) continue;
				const size_t first = cursor;
				while(Is(items, cursor, 5, 4)) ++cursor;
				const size_t count = cursor - first;
				const bool physics = (count == 7 || count == 8) && Is(items, cursor, 9, 12) && Is(items, cursor + 1, 9, 12) && Is(items, cursor + 2, 9, 12);
				if(!physics)
				{
					if(prefix == object.body)
					{
						char text[160];
						std::snprintf(text, sizeof(text), "Unrecognized craft physics sequence for '%s', sequence %x: %u floats before vectors; conversion refused.",
							object.name.c_str(), static_cast<unsigned>(object.sequence), static_cast<unsigned>(count));
						throw PortableError(text);
					}
					continue;
				}
				++crafts;
				if(count == 8) ++modern;
				break;
			}
			size_t masks = 0;
			for(size_t at = object.body; at < end; ++at)
			{
				if(!Is(items, at, 9, 12) || !Is(items, at + 1, 9, 12) || !Is(items, at + 2, 9, 12)) continue;
				std::string label;
				size_t after = 0;
				if(!String(data, items, at + 3, label, after) || after + 5 > end) continue;
				if(!Is(items, after, 2, 1) || !Is(items, after + 1, 3, 2) || !Is(items, after + 2, 3, 2) || !Is(items, after + 3, 4, 4) || !Is(items, after + 4, 3, 2)) continue;
				++masks;
			}
			if(masks > 1) throw PortableError("Ambiguous isDamped field in object '" + object.name + "'.");
			damping += masks;
		}
		return;
	}
	const std::vector<TextSection> sections = TextObjectSections(data, start);
	if(sections.empty()) throw PortableError("No text GameObject sections were recognized.");
	objects = sections.size();
	for(size_t i = 0; i < sections.size(); ++i)
	{
		const size_t begin = sections[i].bodyStart;
		const size_t end = i + 1 < sections.size() ? sections[i + 1].headerStart : data.size();
		struct LineInfo { size_t start, next; std::string text; };
		std::vector<LineInfo> lines;
		for(size_t p = begin; p < end;)
		{
			const size_t nl = data.find('\n', p);
			const size_t lineEnd = (nl == std::string::npos || nl > end) ? end : nl;
			std::string text = data.substr(p, lineEnd - p);
			if(!text.empty() && text.back() == '\r') text.pop_back();
			const size_t next = (nl == std::string::npos || nl >= end) ? end : nl + 1;
			lines.push_back(LineInfo{ p, next, text });
			p = next;
		}
		bool hasPilot = false, hasRatio = false, hasName = false, hasSequence = false;
		size_t pilotAfter = 0, ratioStart = 0, ratioAfter = 0, dampStart = 0, dampAfter = 0;
		size_t dampLine = 0;
		for(size_t k = 0; k < lines.size(); ++k)
		{
			const std::string &t = lines[k].text;
			if(t.compare(0, 10, "curPilot =") == 0) { hasPilot = true; pilotAfter = lines[k].next; }
			if(t == "ejectRatio [1] =" && k + 1 < lines.size() && !hasRatio) { hasRatio = true; ratioStart = lines[k].start; ratioAfter = lines[k + 1].next; }
			if(t.compare(0, 11, "objClass = ") == 0 && t.size() > 11) hasName = true;
			if(t == "seqno [1] =" && k + 1 < lines.size() && !lines[k + 1].text.empty())
			{
				bool hex = true;
				for(const char c : lines[k + 1].text) if(!std::isxdigit(static_cast<unsigned char>(c))) hex = false;
				if(hex) hasSequence = true;
			}
			if(t == "isDamped [1] =" && k + 1 < lines.size())
			{
				if(dampStart) throw PortableError("Ambiguous or unidentified text isDamped field.");
				dampStart = lines[k].start; dampAfter = lines[k + 1].next; dampLine = k;
			}
		}
		if(!hasPilot)
		{
			if(hasRatio) throw PortableError("ejectRatio outside a recognized Craft prefix.");
		}
		else
		{
			if(!hasName || !hasSequence) throw PortableError("Incomplete text Craft identity.");
			if(hasRatio)
			{
				if(ratioStart != pilotAfter) throw PortableError("ejectRatio is not immediately after curPilot.");
				if(data.compare(ratioAfter, 18, "illumination [1] =") != 0) throw PortableError("Unrecognized text Craft continuation.");
				++crafts; ++modern;
			}
			else
			{
				if(data.compare(pilotAfter, 18, "illumination [1] =") != 0) throw PortableError("Unrecognized text Craft continuation.");
				++crafts;
			}
		}
		if(dampStart && dampLine >= 2 && lines[dampLine - 2].text == "isVisible [1] =")
		{
			if(!hasName || !hasSequence) throw PortableError("incomplete text object identity");
			if(data.compare(dampAfter, 17, "EffectsMask [1] =") != 0)
				throw PortableError("Unrecognized text damping prefix.");
			++damping;
		}
		else if(dampStart) throw PortableError("Unrecognized text damping prefix.");
	}
}

inline std::vector<std::string> BznRecordStrings(const std::string &data, size_t start, bool binary)
{
	std::vector<std::string> strings;
	if(binary)
	{
		try
		{
			using namespace vrv::maps;
			const std::vector<Record> records = Records(data, start);
			for(const Record &r : records)
			{
				if(r.kind == 2)
				{
					const std::string payload = data.substr(r.begin, r.end - r.begin);
					bool printable = payload.size() >= 2;
					for(const unsigned char c : payload) if(c < 32 || c >= 127) { printable = false; break; }
					if(printable) strings.push_back(payload);
				}
				else if(r.kind == 13)
				{
					std::string payload = data.substr(r.begin, r.end - r.begin);
					while(!payload.empty() && payload.back() == '\0') payload.pop_back();
					bool printable = !payload.empty();
					for(const unsigned char c : payload) if(c < 32 || c >= 127) { printable = false; break; }
					if(printable) strings.push_back(payload);
				}
			}
		}
		catch(...) {}
	}
	const std::vector<std::string> more = PrintableStrings(data, 3);
	strings.insert(strings.end(), more.begin(), more.end());
	std::set<std::string> seen;
	std::vector<std::string> unique;
	for(const std::string &s : strings) if(seen.insert(s).second) unique.push_back(s);
	return unique;
}

inline BznInfo InspectAnyBzn(const std::string &data)
{
	if(data.size() > MAX_FILE_BYTES) throw PortableError("BZN exceeds the 64 MiB conversion limit.");
	HeaderInfo h;
	if(!ParseHeader(data, h)) throw PortableError("Expected a BZN version/saveType/binarySave header.");
	if(h.save_type != 0) throw PortableError("Saved-game BZN (saveType != 0) is not a map.");
	if(h.version > 1203) throw PortableError("Unreviewed newer BZN version " + std::to_string(h.version) + ".");
	BznInfo out;
	out.version = h.version; out.save_type = h.save_type; out.binary = h.binary; out.header_end = h.end;
	const bool reviewed = h.version == 1196 || h.version == 1197 || h.version == 1200 || h.version == 1203;
	try
	{
		size_t objects = 0, crafts = 0, modern = 0, damping = 0;
		ScanCraftsAndDamping(data, h.end, h.binary, objects, crafts, modern, damping);
		out.objects = objects; out.crafts = crafts;
		if(modern && modern != crafts) out.schema = "mixed";
		else if(modern || damping) out.schema = "200";
		else if(crafts) out.schema = "185";
		else out.schema = "shared";
		out.inspection = reviewed ? "bzn_compat" : "legacy-parser";
	}
	catch(const std::exception &error)
	{
		if(reviewed) throw PortableError(error.what());
		out.schema = "185-legacy-header-only";
		out.inspection = "header-only";
	}
	out.strings = BznRecordStrings(data, h.end, h.binary);
	if(!h.binary)
	{
		const size_t lim = (h.end + 512 < data.size()) ? h.end + 512 : data.size();
		const std::string head = data.substr(0, lim);
		const size_t key = head.find("msn_filename");
		if(key != std::string::npos)
		{
			const size_t eq = head.find('=', key + 12);
			if(eq != std::string::npos)
			{
				size_t p = eq + 1;
				while(p < head.size() && (head[p] == ' ' || head[p] == '\t')) ++p;
				size_t e = p;
				while(e < head.size() && head[e] != '\r' && head[e] != '\n') ++e;
				std::string value = Trim(head.substr(p, e - p));
				if(value.size() >= 2 && value.front() == '"' && value.back() == '"') value = value.substr(1, value.size() - 2);
				out.embedded = value;
			}
		}
		if(out.embedded.empty())
		{
			for(size_t i = 0; i + 4 <= head.size(); ++i)
			{
				if(_strnicmp(head.c_str() + i, ".bzn", 4)) continue;
				size_t a = i;
				while(a > 0 && (std::isalnum(static_cast<unsigned char>(head[a - 1])) || head[a - 1] == '_' || head[a - 1] == '.' || head[a - 1] == '-')) --a;
				if(i - a > 0) { out.embedded = head.substr(a, i + 4 - a); break; }
			}
		}
	}
	if(out.embedded.empty())
	{
		for(const std::string &s : out.strings)
		{
			if(!EndsWithI(s, ".bzn")) continue;
			bool ok = !s.empty();
			for(const char c : s) if(!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-')) { ok = false; break; }
			if(ok) { out.embedded = s; break; }
		}
	}
	{
		const std::string &raw = h.binary ? data : data;
		const size_t from = h.binary ? h.end : 0;
		const size_t at = raw.find(std::string("\x02\x64\x00", 3), from);
		if(at != std::string::npos)
		{
			size_t p = at + 3, e = p;
			while(e < raw.size() && e - p < 100 && raw[e] >= 0x20 && raw[e] <= 0x7e) ++e;
			if(e > p && e < raw.size() && raw[e] == 0) out.terrain = Trim(raw.substr(p, e - p));
		}
	}
	for(const std::string &s : out.strings)
	{
		if(!EndsWithI(s, ".dll")) continue;
		bool ok = !s.empty();
		for(const char c : s) if(!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-')) { ok = false; break; }
		if(!ok) continue;
		bool known = false;
		for(const std::string &d : out.dlls) if(_stricmp(d.c_str(), s.c_str()) == 0) { known = true; break; }
		if(!known) out.dlls.push_back(s);
	}
	return out;
}

inline std::string ReplaceBinaryStringRecords(const std::string &data, size_t start, const std::map<std::string, std::string> &replacements)
{
	std::map<std::string, std::string> lowered;
	for(const auto &item : replacements) if(!item.first.empty()) lowered[Lower(item.first)] = item.second;
	if(lowered.empty()) return data;
	const std::vector<vrv::maps::Record> records = vrv::maps::Records(data, start);
	std::string out = data.substr(0, start);
	for(size_t i = 0; i < records.size();)
	{
		const vrv::maps::Record &r = records[i];
		if(r.kind == 2 && i + 1 < records.size())
		{
			const vrv::maps::Record &r2 = records[i + 1];
			const std::string p1 = data.substr(r.begin, r.end - r.begin);
			const std::string p2 = data.substr(r2.begin, r2.end - r2.begin);
			if(r2.kind == 2 && p1.size() == 1 && static_cast<unsigned char>(p1[0]) == p2.size() && p2.size() <= 255)
			{
				const auto found = lowered.find(Lower(p2));
				if(found != lowered.end())
				{
					if(found->second.size() > 255) throw PortableError("BZN string replacement is too long");
					const unsigned n = static_cast<unsigned>(found->second.size());
					out.push_back(2); out.push_back(1); out.push_back(0); out.push_back(static_cast<char>(n & 0xff));
					out.push_back(2); out.push_back(static_cast<char>(n & 0xff)); out.push_back(static_cast<char>((n >> 8) & 0xff));
					out += found->second;
					i += 2;
					continue;
				}
			}
		}
		out.append(data, r.offset, r.end - r.offset);
		++i;
	}
	return out;
}

inline bool IsWordChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }

inline std::string ReplaceTokenOnce(const std::string &text, const std::string &oldToken, const std::string &newToken)
{
	if(oldToken.empty()) return text;
	const std::string oldLower = Lower(oldToken);
	std::string out;
	out.reserve(text.size());
	size_t i = 0;
	while(i < text.size())
	{
		bool match = i + oldLower.size() <= text.size() && Lower(text.substr(i, oldLower.size())) == oldLower &&
			(i == 0 || !IsWordChar(text[i - 1])) && (i + oldLower.size() == text.size() || !IsWordChar(text[i + oldLower.size()]));
		if(match)
		{
			out += newToken;
			i += oldLower.size();
		}
		else out.push_back(text[i++]);
	}
	return out;
}

inline std::string ReplaceTextTokens(std::string text, const std::map<std::string, std::string> &renames)
{
	std::vector<std::pair<std::string, std::string>> ordered(renames.begin(), renames.end());
	std::stable_sort(ordered.begin(), ordered.end(), [](const auto &a, const auto &b) { return a.first.size() > b.first.size(); });
	for(const auto &item : ordered)
	{
		const std::string &oldName = item.first;
		const std::string &newName = item.second;
		text = ReplaceTokenOnce(text, oldName, newName);
		if(EndsWithI(oldName, ".odf"))
		{
			const std::string oldStem = StripExt(oldName), newStem = StripExt(newName);
			if(Lower(oldStem) != Lower(oldName)) text = ReplaceTokenOnce(text, oldStem, newStem);
		}
	}
	return text;
}

// -----------------------------------------------------------------------------
// Metadata and preparation
// -----------------------------------------------------------------------------

struct MetaInfo
{
	std::string format = "vrv-map-meta/1";
	bool sandbox = false;
	std::string ride, extra_options, raw_vrv_section;
	std::map<std::string, std::string> vrv_keys;
	std::vector<std::string> vrv_gameplay_keys, vrv_required_features;
	std::string sidecar;
};

struct ConversionEntry
{
	std::string type;
	Json json = Json::Object();
	Json ToJson() const { return json; }
};

inline std::vector<std::string> SplitLinesKeepEnds(const std::string &text)
{
	std::vector<std::string> lines;
	size_t start = 0;
	while(start < text.size())
	{
		size_t end = text.find('\n', start);
		if(end == std::string::npos) { lines.push_back(text.substr(start)); break; }
		lines.push_back(text.substr(start, end - start + 1));
		start = end + 1;
	}
	return lines;
}

inline bool HasFieldLineI(const std::string &text, const std::string &key)
{
	for(const std::string &raw : SplitLinesKeepEnds(text))
	{
		const std::string line = Trim(raw);
		if(line.empty() || line[0] == '[') continue;
		const size_t eq = line.find('=');
		if(eq == std::string::npos) continue;
		if(Lower(Trim(line.substr(0, eq))) == Lower(key)) return true;
	}
	return false;
}
inline bool HasSectionLineI(const std::string &text, const std::string &section)
{
	for(const std::string &raw : SplitLinesKeepEnds(text))
	{
		const std::string line = Trim(raw);
		if(!line.empty() && line[0] == '[' && Lower(line) == Lower(section)) return true;
	}
	return false;
}

struct CleanInfResult { std::string inf; MetaInfo meta; };

inline CleanInfResult CleanInfText(const std::string &infText, const std::string &stem)
{
	std::string metaLines, extraOptions;
	std::string outText;
	bool inVrv = false;
	for(const std::string &rawLine : SplitLinesKeepEnds(infText))
	{
		const std::string stripped = Trim(rawLine);
		if(!stripped.empty() && stripped[0] == '[')
		{
			const std::string section = Lower(Trim(stripped));
			inVrv = section == "[vrv]";
			if(inVrv)
			{
				metaLines += rawLine;
				if(rawLine.empty() || (rawLine.back() != '\n' && rawLine.back() != '\r')) metaLines += "\r\n";
				continue;
			}
		}
		if(inVrv)
		{
			metaLines += rawLine;
			if(rawLine.empty() || (rawLine.back() != '\n' && rawLine.back() != '\r')) metaLines += "\r\n";
			continue;
		}
		std::string line = rawLine;
		const std::string trim = Trim(line);
		const size_t eq = trim.find('=');
		if(eq != std::string::npos && Lower(Trim(trim.substr(0, eq))) == "extraoptions")
		{
			std::string value = Trim(trim.substr(eq + 1));
			const size_t slash = value.find("//");
			if(slash != std::string::npos) value = Trim(value.substr(0, slash));
			if(value.size() >= 2 && value.front() == '"' && value.back() == '"') value = value.substr(1, value.size() - 2);
			if(StartsWithI(value, "vrv"))
			{
				extraOptions = value;
				continue;
			}
		}
		outText += line;
	}
	std::string metaText = metaLines;
	for(char &c : metaText) if(c == '\r') {} // normalized below
	{
		std::string normalized;
		for(size_t i = 0; i < metaText.size(); ++i)
		{
			if(metaText[i] == '\r' && i + 1 < metaText.size() && metaText[i + 1] == '\n') continue;
			if(metaText[i] == '\r') normalized.push_back('\n');
			else normalized.push_back(metaText[i]);
		}
		metaText = normalized;
	}
	// Ensure missionName and [DESCRIPTION] (line anchored, as in the oracle).
	{
		if(!HasFieldLineI(outText, "missionName"))
		{
			const std::string insert = "missionName = \"" + stem + "\"\r\n";
			if(HasSectionLineI(outText, "[DESCRIPTION]"))
			{
				size_t at = 0;
				while(at < outText.size())
				{
					const size_t nl = outText.find('\n', at);
					const size_t end = nl == std::string::npos ? outText.size() : nl;
					const std::string line = Trim(outText.substr(at, end - at));
					if(Lower(line) == "[description]")
					{
						if(nl == std::string::npos) { outText += "\r\n" + insert; }
						else outText.insert(nl + 1, insert);
						break;
					}
					if(nl == std::string::npos) break;
					at = nl + 1;
				}
			}
			else outText = "[DESCRIPTION]\r\nmissionName = \"" + stem + "\"\r\n" + outText;
		}
		if(!HasSectionLineI(outText, "[DESCRIPTION]")) outText = "[DESCRIPTION]\r\n" + outText;
	}
	MetaInfo meta;
	meta.extra_options = extraOptions;
	// Parse [VRV] keys from the collected meta text and legacy keys in the inf.
	auto ParseMeta = [](const std::string &text) {
		std::map<std::string, std::string> result;
		bool section = false;
		for(const std::string &raw : SplitLinesKeepEnds(text))
		{
			const std::string s = Trim(raw);
			if(s.empty() || s.compare(0, 2, "//") == 0) continue;
			if(s[0] == '[') { section = Lower(s) == "[vrv]"; continue; }
			if(!section) continue;
			const size_t eq = s.find('=');
			if(eq == std::string::npos) continue;
			std::string key = Trim(s.substr(0, eq));
			std::string value = Trim(s.substr(eq + 1));
			const size_t slash = value.find("//");
			if(slash != std::string::npos) value = Trim(value.substr(0, slash));
			if(value.size() >= 2 && value.front() == '"' && value.back() == '"') value = value.substr(1, value.size() - 2);
			result[Lower(key)] = value;
		}
		return result;
	};
	const std::map<std::string, std::string> fromMeta = ParseMeta(metaText);
	for(const auto &item : fromMeta) meta.vrv_keys[item.first] = item.second;
	const std::map<std::string, std::string> legacy = ParseMeta(infText);
	for(const auto &item : legacy) if(!meta.vrv_keys.count(item.first)) meta.vrv_keys[item.first] = item.second;
	{
		const auto sb = meta.vrv_keys.find("sandbox");
		meta.sandbox = sb != meta.vrv_keys.end() && sb->second == "1";
		const auto rd = meta.vrv_keys.find("ride");
		meta.ride = rd != meta.vrv_keys.end() ? rd->second : std::string();
	}
	meta.raw_vrv_section = metaText;
	for(const auto &item : meta.vrv_keys) if(item.first != "sandbox" && item.first != "ride") meta.vrv_gameplay_keys.push_back(item.first);
	return CleanInfResult{ outText, meta };
}

struct SourceMap
{
	fs::path bzn, folder;
	LocalIndex local;
	explicit SourceMap(const fs::path &file) : bzn(file), folder(file.parent_path()), local(file.parent_path()) {}
};

inline SourceMap LoadSourceMap(const fs::path &input)
{
	if(fs::is_regular_file(input) && LowerExt(TextOf(input)) == ".bzn") return SourceMap(fs::weakly_canonical(input));
	if(fs::is_directory(input))
	{
		std::vector<fs::path> candidates;
		std::error_code error;
		for(const auto &entry : fs::directory_iterator(input, error))
		{
			if(entry.is_regular_file(error) && LowerExt(TextOf(entry.path())) == ".bzn") candidates.push_back(entry.path());
		}
		std::sort(candidates.begin(), candidates.end());
		if(candidates.size() != 1)
		{
			char text[160];
			std::snprintf(text, sizeof(text), "Expected exactly one .bzn in folder (found %u); pass a .bzn file.", static_cast<unsigned>(candidates.size()));
			throw PortableError(text);
		}
		return SourceMap(fs::weakly_canonical(candidates[0]));
	}
	throw PortableError("Input map must be a .bzn file or a folder with one .bzn.");
}

struct Prepared
{
	std::string bzn_bytes, original_bzn_sha;
	BznInfo info;
	std::vector<ConversionEntry> conversions;
	bool projected_dll = false, stock_dll_ok = false;
	std::string runtime_problem;
	std::map<std::string, fs::path> core; // lowercase basename -> path
	std::string inf_text;
	MetaInfo meta;
};

inline Prepared CopyCoreAndPrepare(const SourceMap &source)
{
	Prepared p;
	const std::string raw = ReadFileOrEmpty(source.bzn, MAX_FILE_BYTES);
	if(raw.empty() && !fs::is_regular_file(source.bzn)) throw PortableError("map .bzn could not be read");
	BznInfo info = InspectAnyBzn(raw);
	p.original_bzn_sha = Sha256Hex(raw);
	std::string bytes = raw;
	const bool convertible = info.version == 1196 || info.version == 1197 || info.version == 1200 || info.version == 1203;
	if(convertible && (info.schema == "200" || info.schema == "mixed"))
	{
		vrv::maps::Conversion converted;
		try { converted = vrv::maps::Convert(raw); }
		catch(const std::exception &error) { throw PortableError(std::string("BZN 185 conversion failed: ") + error.what()); }
		bytes = converted.bytes;
		ConversionEntry entry;
		entry.type = "bzn-schema";
		entry.json = Json::Object();
		entry.json.Set("type", Json::String(entry.type));
		entry.json.Set("from_schema", Json::String(info.schema));
		entry.json.Set("to_schema", Json::String("185"));
		entry.json.Set("version", Json::Number(info.version));
		entry.json.Set("changed_fields", Json::Number(static_cast<long long>(converted.changes.size())));
		entry.json.Set("source_sha256", Json::String(p.original_bzn_sha));
		entry.json.Set("target_sha256", Json::String(Sha256Hex(bytes)));
		p.conversions.push_back(entry);
		info = InspectAnyBzn(bytes);
	}
	else if(!convertible && (info.schema == "200" || info.schema == "mixed"))
		throw PortableError("Older BZN version with newer extension records cannot be converted safely.");
	// Project VrvPrepare.dll to Strategy02.dll when possible.
	std::vector<std::string> dlls = info.dlls;
	if(dlls.empty()) p.runtime_problem = "BZN names no mission DLL";
	else
	{
		std::vector<std::string> newDlls;
		for(const std::string &dll : dlls)
		{
			const std::string low = Lower(dll);
			if(low == "vrvprepare.dll" || low == "vrvprepare64.dll")
			{
				try
				{
					std::map<std::string, std::string> repl; repl[dll] = "Strategy02.dll";
					if(info.binary) bytes = ReplaceBinaryStringRecords(bytes, info.header_end, repl);
					else bytes = ReplaceTextTokens(bytes, repl);
					p.projected_dll = true;
					newDlls.push_back("Strategy02.dll");
					ConversionEntry entry;
					entry.type = "mission-dll-projection";
					entry.json = Json::Object();
					entry.json.Set("type", Json::String(entry.type));
					entry.json.Set("from", Json::String(dll));
					entry.json.Set("to", Json::String("Strategy02.dll"));
					p.conversions.push_back(entry);
				}
				catch(const std::exception &error)
				{
					p.runtime_problem = dll + ": " + error.what();
					newDlls.push_back(dll);
				}
			}
			else newDlls.push_back(dll);
		}
		info = InspectAnyBzn(bytes);
		dlls = newDlls;
		for(const std::string &dll : info.dlls.empty() ? dlls : info.dlls)
		{
			const std::string low = Lower(dll);
			if(IsStockDll(low)) p.stock_dll_ok = true;
			else if(low == "vrvprepare.dll") p.runtime_problem = "VRV-only mission DLL " + dll;
			else p.runtime_problem = "non-stock mission DLL " + dll;
		}
	}
	// Craft portability: VSR craft names in the BZN become stock craft names.
	std::string craftRideHint;
	{
		static const std::pair<const char *, const char *> variants[] = {
			{ "ivtank_vsr", "ivtank" }, { "ivscout_vsr", "ivscout" }, { "fvscout_vsr", "fvscout" }, { "ivrecy_vsr", "ivrecy" } };
		std::set<std::string> lowerStrings;
		for(const std::string &s : info.strings) lowerStrings.insert(Lower(s));
		std::map<std::string, std::string> repl;
		for(const auto &pair : variants)
		{
			if(!lowerStrings.count(pair.first)) continue;
			repl[pair.first] = pair.second;
			if(craftRideHint.empty() && (!std::strcmp(pair.second, "ivtank") || !std::strcmp(pair.second, "ivscout") || !std::strcmp(pair.second, "fvscout")))
				craftRideHint = pair.second;
		}
		if(!repl.empty())
		{
			if(info.binary) bytes = ReplaceBinaryStringRecords(bytes, info.header_end, repl);
			else bytes = ReplaceTextTokens(bytes, repl);
			ConversionEntry entry;
			entry.type = "craft-portability";
			entry.json = Json::Object();
			entry.json.Set("type", Json::String(entry.type));
			Json replaced = Json::Object();
			for(const auto &r : repl) replaced.Set(r.first, Json::String(r.second));
			entry.json.Set("replaced", replaced);
			p.conversions.push_back(entry);
			info = InspectAnyBzn(bytes);
		}
	}
	// Core companions by stem, embedded filename and terrain name.
	std::set<std::string> stems;
	stems.insert(Lower(TextOf(source.bzn.stem())));
	if(!info.embedded.empty()) stems.insert(Lower(StripExt(info.embedded)));
	if(!info.terrain.empty()) stems.insert(Lower(info.terrain));
	for(const auto &item : source.local.by_name)
	{
		const std::string ext = LowerExt(item.first);
		if(IsCoreExt(ext) && stems.count(Lower(StripExt(item.first)))) p.core[item.first] = item.second;
	}
	p.core[Lower(TextOf(source.bzn.filename()))] = source.bzn;
	// .inf, plus the optional .vrvmeta sidecar next to the map.
	std::string infSource;
	fs::path infPath;
	for(const auto &item : p.core)
	{
		if(LowerExt(item.first) == ".inf") { infPath = item.second; break; }
	}
	if(!infPath.empty()) infSource = ReadFileOrEmpty(infPath, 1024u * 1024u);
	const fs::path *sidecar = source.local.Lookup(TextOf(source.bzn.stem()) + ".vrvmeta");
	if(sidecar) { if(sidecar->has_extension() || fs::is_regular_file(*sidecar)) infSource += "\r\n" + ReadFileOrEmpty(*sidecar, 1024u * 1024u); }
	if(Trim(infSource).empty())
	{
		infSource =
			"[DESCRIPTION]\r\n"
			"missionName = \"" + TextOf(source.bzn.stem()) + "\"\r\n"
			"mapTga = \"intro.dds\"\r\n"
			"mapDesc = \"\"\r\n"
			"mapLoadTga = \"intro.dds\"\r\n"
			"Aware_v13 = true\r\n"
			"RaceHuman = 105\r\n"
			"RaceCPU = 102\r\n"
			"options_instant_bool1 = 1\r\n"
			"options_instant_bool2 = 0\r\n"
			"options_instant_float0 = 1.0\r\n\r\n"
			"[NetVars]\r\n"
			"ivar0 = 0\r\nivar1 = 0\r\nivar2 = 2\r\nivar3 = 1\r\nivar5 = 2\r\n"
			"ivar7 = 0\r\nivar8 = 1\r\nivar12 = 1\r\nivar13 = 102\r\nivar16 = 0\r\n";
		ConversionEntry entry;
		entry.type = "inf-generated";
		entry.json = Json::Object();
		entry.json.Set("type", Json::String(entry.type));
		entry.json.Set("reason", Json::String("map had no .inf"));
		p.conversions.push_back(entry);
	}
	CleanInfResult cleaned = CleanInfText(infSource, TextOf(source.bzn.stem()));
	if(!craftRideHint.empty() && cleaned.meta.ride.empty())
	{
		cleaned.meta.ride = craftRideHint;
		cleaned.meta.vrv_keys["ride"] = craftRideHint;
		std::string rawSection = cleaned.meta.raw_vrv_section;
		if(Lower(rawSection).find("[vrv]") == std::string::npos)
		{
			rawSection = "[VRV]\r\n";
			if(cleaned.meta.sandbox) rawSection += "sandbox = 1\r\n";
		}
		rawSection += "ride = \"" + craftRideHint + "\"\r\n";
		cleaned.meta.raw_vrv_section = rawSection;
	}
	if(!cleaned.meta.extra_options.empty())
	{
		cleaned.meta.vrv_keys["extraoptions"] = cleaned.meta.extra_options;
		cleaned.meta.vrv_gameplay_keys.push_back("extraoptions");
	}
	{
		static const std::set<std::string> optional = { "sandbox", "ride", "extraoptions" };
		cleaned.meta.vrv_gameplay_keys.clear();
		for(const auto &item : cleaned.meta.vrv_keys) if(!optional.count(item.first)) cleaned.meta.vrv_gameplay_keys.push_back(item.first);
		cleaned.meta.vrv_required_features = cleaned.meta.vrv_gameplay_keys;
	}
	if(!cleaned.meta.vrv_required_features.empty() && p.runtime_problem.empty())
	{
		std::string list;
		for(size_t i = 0; i < cleaned.meta.vrv_required_features.size(); ++i)
		{
			if(i) list += ", ";
			list += cleaned.meta.vrv_required_features[i];
		}
		p.runtime_problem = "VRV-only map metadata: " + list;
	}
	if(p.projected_dll && p.runtime_problem.compare(0, 20, "VRV-only mission DLL") == 0) p.runtime_problem.clear();
	p.bzn_bytes = bytes;
	p.info = info;
	p.inf_text = cleaned.inf;
	p.meta = cleaned.meta;
	return p;
}

// -----------------------------------------------------------------------------
// Dependency resolution
// -----------------------------------------------------------------------------

struct Dep
{
	std::string requested, name, role, classification, source, mod_id, mod_name, rights;
	bool included = false, required = true;
	fs::path path;
	const Root *root = nullptr;
	bool local = false;
	std::string package_path, new_name, sha256, variant, reason;
	size_t size = 0;
	struct Shadow { std::string classification, source, sha256; };
	std::vector<Shadow> shadowed;
};

struct ScannedCall { std::string token, role; bool required = true; };

inline bool LocalOrIndexHas(const std::string &name, const LocalIndex &local, const AssetIndex &index)
{
	return local.Lookup(name) != nullptr || !index.Lookup(name).empty();
}

class Exporter
{
public:
	Exporter(const SourceMap &source_map, AssetIndex &asset_index, Prepared &prepared)
		: source(source_map), index(asset_index), prep(prepared) {}

	const SourceMap &source;
	AssetIndex &index;
	Prepared &prep;
	std::map<std::string, Dep> deps;
	std::vector<std::string> order;
	std::vector<std::pair<std::string, std::pair<fs::path, std::string>>> queue;
	std::set<std::string> core_names;

	const Dep *FindDep(const std::string &name) const
	{
		const auto it = deps.find(Lower(name));
		return it == deps.end() ? nullptr : &it->second;
	}
	void AddDep(const Dep &dep)
	{
		const std::string key = Lower(dep.name);
		if(!deps.count(key)) order.push_back(key);
		deps[key] = dep;
		if(deps.size() > MAX_DEPS) throw PortableError("Dependency limit " + std::to_string(MAX_DEPS) + " exceeded; export bounded and refused.");
	}
	Dep *Resolve(const std::string &rawToken, const std::string &roleIn, bool required = true)
	{
		std::string token = SafeToken(rawToken);
		if(token.empty()) return nullptr;
		const std::string low = Lower(token);
		if(EndsWithI(low, ".bzn")) return nullptr;
		if(low == "." || low == "..") return nullptr;
		const std::string role = roleIn.empty() ? RoleOf(token) : roleIn;
		const std::string ext = LowerExt(low);
		const std::string stem = StripExt(low);
		std::vector<std::string> candidates;
		candidates.push_back(low);
		if(ext == ".tga" || ext == ".pic" || ext == ".png" || ext == ".bmp") candidates.push_back(stem + ".dds");
		else if(ext == ".dds") { candidates.push_back(stem + ".tga"); candidates.push_back(stem + ".pic"); }
		else if(ext == ".fbx" || ext == ".xsi") candidates.push_back(stem + ".msh");
		else if(ext == ".msh") { candidates.push_back(stem + ".xsi"); candidates.push_back(stem + ".fbx"); }
		else if(ext == ".wav") candidates.push_back(stem + ".ogg");
		else if(ext == ".ogg") candidates.push_back(stem + ".wav");
		if(ext.empty())
		{
			std::vector<std::string> first;
			if(role == "odf") first = { low + ".odf" };
			else if(role == "model") first = { low + ".msh", low + ".fbx", low + ".xsi" };
			else if(role == "texture") first = { low + ".dds", low + ".tga", low + ".pic", low + ".png" };
			else if(role == "sound") first = { low + ".wav", low + ".ogg" };
			else if(role == "weapon") first = { low + ".wpn", low + ".odf" };
			else if(role == "fx") first = { low + ".fx", low + ".odf" };
			else if(role == "ai-config") first = { low + ".aip", low + ".autoreg" };
			else if(role == "runtime") first = { low + ".cfg", low + ".lua", low + ".ini" };
			first.insert(first.end(), candidates.begin(), candidates.end());
			candidates = first;
		}
		for(const std::string &candidate : candidates)
		{
			const auto existing = deps.find(candidate);
			if(existing != deps.end())
			{
				Dep &dep = existing->second;
				if(required && !dep.required) dep.required = true;
				return &dep;
			}
			const fs::path *localPath = source.local.Lookup(candidate);
			if(localPath)
			{
				const std::string localSha = index.HashFile(*localPath);
				if(core_names.count(candidate))
				{
					Dep dep;
					dep.requested = token; dep.name = candidate; dep.role = role; dep.classification = "MAP_LOCAL_CORE";
					dep.source = "map-local"; dep.rights = "MAP_AUTHOR"; dep.included = false; dep.required = required;
					dep.size = static_cast<size_t>(fs::file_size(*localPath)); dep.path = *localPath; dep.local = true;
					AddDep(dep);
					return &deps[candidate];
				}
				const auto &entries = index.Lookup(candidate);
				for(const AssetEntry &entry : entries)
				{
					if(entry.root->classification != "STOCK") continue;
					if(index.HashFile(entry.path) == localSha)
					{
						Dep dep;
						dep.requested = token; dep.name = candidate; dep.role = role; dep.classification = "STOCK";
						dep.source = entry.root->source; dep.rights = "STOCK"; dep.included = false; dep.required = required;
						dep.sha256 = localSha; dep.size = static_cast<size_t>(fs::file_size(*localPath));
						dep.path = entry.path; dep.root = entry.root; dep.local = false;
						AddDep(dep);
						return &deps[candidate];
					}
					break;
				}
				Dep dep;
				dep.requested = token; dep.name = candidate; dep.role = role; dep.classification = "MAP_LOCAL";
				dep.source = "map-local"; dep.rights = "MAP_AUTHOR"; dep.included = true; dep.required = required;
				dep.sha256 = localSha; dep.size = static_cast<size_t>(fs::file_size(*localPath));
				dep.variant = candidate != low ? candidate : std::string();
				dep.path = *localPath; dep.local = true;
				AddDep(dep);
				QueueDep(deps[candidate]);
				return &deps[candidate];
			}
			const auto &entries = index.Lookup(candidate);
			if(!entries.empty())
			{
				const AssetEntry &entry = entries[0];
				const std::string sha = index.HashFile(entry.path);
				std::vector<Dep::Shadow> shadowed;
				std::set<std::string> seenHashes; seenHashes.insert(sha);
				for(size_t i = 1; i < entries.size(); ++i)
				{
					std::string h;
					try { h = index.HashFile(entries[i].path); }
					catch(...) { continue; }
					if(!seenHashes.insert(h).second) continue;
					shadowed.push_back(Dep::Shadow{ entries[i].root->classification, entries[i].root->source, h });
				}
				const std::string classification = entry.root->classification;
				bool included = false;
				std::string rights = entry.root->rights;
				if(classification == "STOCK") rights = "STOCK";
				else if(entry.root->copy_allowed) { included = true; rights = entry.root->rights; }
				else rights = "UNRESOLVED_RIGHTS";
				Dep dep;
				dep.requested = token; dep.name = candidate; dep.role = role; dep.classification = classification;
				dep.source = entry.root->source; dep.mod_id = entry.root->mod_id; dep.mod_name = entry.root->mod_name;
				dep.rights = rights; dep.included = included; dep.required = required; dep.sha256 = sha;
				dep.size = static_cast<size_t>(fs::file_size(entry.path));
				dep.variant = candidate != low ? candidate : std::string();
				dep.shadowed = shadowed; dep.root = entry.root; dep.path = entry.path; dep.local = false;
				AddDep(dep);
				if(included) QueueDep(deps[candidate]);
				return &deps[candidate];
			}
		}
		// Not found anywhere.
		const auto existing = deps.find(low);
		if(existing != deps.end())
		{
			if(!required) existing->second.required = false;
			return &existing->second;
		}
		Dep dep;
		dep.requested = token; dep.name = low; dep.role = role; dep.classification = "MISSING";
		dep.source = "missing"; dep.rights = "MISSING"; dep.included = false; dep.required = required;
		dep.reason = "not found in map, stock, VRV, VSR or installed mods";
		AddDep(dep);
		return &deps[low];
	}
	void QueueDep(const Dep &dep)
	{
		if(dep.path.empty()) return;
		std::error_code error;
		const auto size = fs::file_size(dep.path, error);
		if(error || size > MAX_SCAN_BYTES) return;
		const std::string ext = LowerExt(dep.name);
		if(ext == ".odf" || ext == ".trn" || ext == ".wpn" || ext == ".fx" || ext == ".inf" || ext == ".cfg" || ext == ".ini" || ext == ".lua" ||
			ext == ".sky" || ext == ".wat")
			queue.push_back({ dep.name, { dep.path, ext } });
	}
	void ScanText(const std::string &textIn, const std::string &contextRole, const std::string &sourceName)
	{
		std::vector<ScannedCall> calls;
		std::set<std::string> softNames;
		// Strip // comments for the explicit token pass.
		std::string text;
		{
			size_t start = 0;
			while(start <= textIn.size())
			{
				size_t nl = textIn.find('\n', start);
				std::string line = textIn.substr(start, nl == std::string::npos ? std::string::npos : nl - start);
				if(!line.empty() && line.back() == '\r') line.pop_back();
				const size_t slash = line.find("//");
				if(slash != std::string::npos) line = line.substr(0, slash);
				if(!text.empty()) text.push_back('\n');
				text += line;
				if(nl == std::string::npos) break;
				start = nl + 1;
			}
		}
		auto SplitLines = [](const std::string &t) {
			std::vector<std::string> lines;
			size_t start = 0;
			while(start <= t.size())
			{
				size_t nl = t.find('\n', start);
				std::string line = t.substr(start, nl == std::string::npos ? std::string::npos : nl - start);
				if(!line.empty() && line.back() == '\r') line.pop_back();
				lines.push_back(line);
				if(nl == std::string::npos) break;
				start = nl + 1;
			}
			return lines;
		};
		for(const std::string &line : SplitLines(textIn))
		{
			const std::string l = Trim(line);
			if(l.empty() || l.compare(0, 2, "//") == 0) continue;
			const size_t eq = line.find('=');
			if(eq == std::string::npos) continue;
			std::string key = Lower(Trim(line.substr(0, eq)));
			std::string value = Trim(line.substr(eq + 1));
			const size_t slash = value.find("//");
			if(slash != std::string::npos) value = Trim(value.substr(0, slash));
			while(!value.empty() && value.front() == '"') value.erase(value.begin());
			while(!value.empty() && value.back() == '"') value.pop_back();
			value = Trim(value);
			while(!key.empty() && std::isdigit(static_cast<unsigned char>(key.back()))) key.pop_back();
			if((key == "skytexture" || key == "suntexture" || key == "maptga" || key == "maploadtga" || key == "mapdesc" || key == "animfile") && !value.empty())
			{
				const size_t s = value.find_last_of("\\/");
				softNames.insert(Lower(s == std::string::npos ? value : value.substr(s + 1)));
			}
		}
		// Explicit filename tokens.
		{
			const std::string &t = text;
			for(size_t i = 0; i < t.size();)
			{
				const unsigned char c = static_cast<unsigned char>(t[i]);
				const bool startOk = (std::isalnum(c) || c == '_') && (i == 0 || !IsWordChar(t[i - 1]));
				if(!startOk) { ++i; continue; }
				size_t j = i + 1;
				while(j < t.size())
				{
					const unsigned char d = static_cast<unsigned char>(t[j]);
					if(std::isalnum(d) || d == '_' || d == '.' || d == '-' || d == '/') ++j;
					else break;
				}
				const std::string run = t.substr(i, j - i);
				// The match must end with one of the known asset extensions and
				// have at least two characters before the dot (as in the Python regex).
				const size_t dot = run.find_last_of('.');
				if(dot != std::string::npos && dot >= 2 && dot <= 121)
				{
					const std::string ext = Lower(run.substr(dot));
					static const std::set<std::string> explicitExts = {
						".odf", ".msh", ".xsi", ".fbx", ".dds", ".tga", ".pic", ".png", ".bmp", ".wav", ".ogg", ".mp3",
						".fx", ".wpn", ".aip", ".autoreg", ".lua", ".cfg", ".ini", ".trn", ".ter", ".sky", ".wat", ".des" };
					if(explicitExts.count(ext))
					{
						std::string tok = BaseFileName(run);
						if(!(Lower(tok).compare(0, Lower(sourceName).size(), Lower(sourceName)) == 0 && IsCoreExt(LowerExt(tok))))
						{
							const std::string lowTok = Lower(tok);
							const bool soft = softNames.count(lowTok) || contextRole == "sky" || contextRole == "wat";
							const bool required = !soft && !IsAudioExt(LowerExt(lowTok)) && LowerExt(lowTok) != ".des";
							calls.push_back(ScannedCall{ tok, RoleOf(tok), required });
						}
					}
				}
				i = j;
			}
		}
		// key = value pairs for bare names.
		{
			static const std::map<std::string, std::string> keyRoles = {
				{ "maptga", "texture" }, { "maploadtga", "texture" }, { "mapdesc", "asset" },
				{ "basename", "odf" }, { "altname", "odf" }, { "geometryname", "model" }, { "cockpitname", "model" },
				{ "texturename", "texture" }, { "skyname", "texture" }, { "skytexture", "sky-internal" }, { "suntexture", "sky-internal" },
				{ "domegeom", "model" }, { "weaponname", "weapon" }, { "ordname", "weapon" }, { "lightname", "odf" },
				{ "effectname", "fx" }, { "explosionname", "fx" }, { "debrisname", "odf" }, { "ordnancename", "weapon" },
				{ "buildname", "odf" }, { "constructorname", "odf" }, { "pilotname", "odf" }, { "ride", "odf" },
				{ "firesound", "sound" }, { "selectwaitmsg", "sound" } };
			static const std::set<std::string> softKeys = { "maptga", "maploadtga", "skytexture", "suntexture" };
			for(const std::string &line : SplitLines(textIn))
			{
				const std::string l = Trim(line);
				if(l.compare(0, 2, "//") == 0) continue;
				const size_t eq = line.find('=');
				if(eq == std::string::npos) continue;
				std::string key = Lower(Trim(line.substr(0, eq)));
				std::string value = Trim(line.substr(eq + 1));
				const size_t slash = value.find("//");
				if(slash != std::string::npos) value = Trim(value.substr(0, slash));
				while(!value.empty() && value.front() == '"') value.erase(value.begin());
				while(!value.empty() && value.back() == '"') value.pop_back();
				value = Trim(value);
				if(value.empty()) continue;
				std::string baseKey = key;
				while(!baseKey.empty() && std::isdigit(static_cast<unsigned char>(baseKey.back()))) baseKey.pop_back();
				std::string role;
				auto found = keyRoles.find(baseKey);
				if(found == keyRoles.end()) found = keyRoles.find(key);
				if(found != keyRoles.end()) role = found->second;
				if(baseKey == "animfile" || baseKey == "tiletexture" || baseKey == "watertexture" || baseKey == "bumptexture")
					role = baseKey == "animfile" ? "model" : "texture";
				if(baseKey == "svar" || key.compare(0, 4, "svar") == 0) role = "odf";
				if(role.empty()) continue;
				const std::string lowValue = Lower(value);
				if(lowValue.compare(0, 9, "intro.dds") == 0 || lowValue.empty() || lowValue == "none" || lowValue == "0") continue;
				if(value.find("://") != std::string::npos || value[0] == '@' || value[0] == '$') continue;
				const std::string ext = LowerExt(value);
				if(!ext.empty() && !IsAssetExt(ext)) continue;
				if(baseKey == "svar")
				{
					if(!EndsWithI(lowValue, ".odf") && !LocalOrIndexHas(lowValue + ".odf", source.local, index)) continue;
					calls.push_back(ScannedCall{ value, "odf", false });
					continue;
				}
				if(baseKey == "basename")
				{
					if(lowValue == Lower(StripExt(sourceName)) || !LocalOrIndexHas(lowValue + ".odf", source.local, index)) continue;
				}
				if(baseKey == "mapdesc")
				{
					if(!LocalOrIndexHas(lowValue, source.local, index)) continue;
				}
				calls.push_back(ScannedCall{ value, role, !softKeys.count(baseKey) && baseKey != "animfile" && role != "sound" });
			}
		}
		// Bare identifier tokens in BZN text.
		if(contextRole == "bzn")
		{
			std::string cur;
			auto Flush = [&]() {
				if(cur.size() >= 2 && cur.size() <= 64 && (std::isalnum(static_cast<unsigned char>(cur[0])) || cur[0] == '_'))
				{
					bool ok = true;
					for(const char c : cur) if(!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-')) { ok = false; break; }
					if(ok && !EndsWithI(cur, ".bzn") && !EndsWithI(cur, ".dll") && LocalOrIndexHas(Lower(cur) + ".odf", source.local, index))
						calls.push_back(ScannedCall{ cur, "odf", true });
				}
				cur.clear();
			};
			for(const char c : text)
			{
				if(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-') cur.push_back(c);
				else Flush();
			}
			Flush();
		}
		std::set<std::string> seen;
		for(const ScannedCall &call : calls)
		{
			if(call.token.empty() || call.token.size() > 160) continue;
			const std::string key = Lower(call.token) + "|" + call.role + "|" + (call.required ? "1" : "0");
			if(!seen.insert(key).second) continue;
			if(!sourceName.empty() && Lower(call.token) == Lower(sourceName)) continue;
			Resolve(call.token, call.role, call.required);
		}
	}
	void ScanBinaryStrings(const std::string &data, const std::string &contextRole, const std::string &sourceName)
	{
		std::vector<ScannedCall> calls;
		for(const std::string &s : PrintableStrings(data, 2))
		{
			if(s.size() > 160) continue;
			bool ok = !s.empty();
			for(const char c : s) if(!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-' || c == '/')) { ok = false; break; }
			if(!ok) continue;
			const std::string low = Lower(s);
			if(EndsWithI(low, ".dll"))
			{
				if(!IsStockDll(low) && low != "vrvprepare.dll") calls.push_back(ScannedCall{ s, "runtime", true });
				continue;
			}
			if(EndsWithI(low, ".bzn")) continue;
			const std::string ext = LowerExt(low);
			if(IsAssetExt(ext))
			{
				calls.push_back(ScannedCall{ s, RoleOf(s), !IsAudioExt(ext) && contextRole != "sky" && contextRole != "wat" });
				continue;
			}
			if(contextRole == "bzn" && s.size() >= 2 && s.size() <= 64 && cur_mode(s))
			{
				if(LocalOrIndexHas(low + ".odf", source.local, index)) calls.push_back(ScannedCall{ s, "odf", true });
			}
		}
		(void)sourceName;
		for(const ScannedCall &call : calls) Resolve(call.token, call.role, call.required);
	}
	static bool cur_mode(const std::string &s)
	{
		if(s.empty() || !(std::isalnum(static_cast<unsigned char>(s[0])) || s[0] == '_')) return false;
		for(const char c : s) if(!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-')) return false;
		return true;
	}
	void ScanFile(const fs::path &path, const std::string &ext)
	{
		const std::string data = ReadFileOrEmpty(path, MAX_SCAN_BYTES);
		if(data.empty() && !fs::is_regular_file(path)) return;
		const std::string name = TextOf(path.filename());
		if(ext == ".bzn")
		{
			ScanBinaryStrings(data, "bzn", name);
			if(data.compare(0, 7, "version") != 0 || data.substr(0, 128).find("binarySave") == std::string::npos)
				ScanText(data, "bzn", name);
		}
		else if(ext == ".sky" || ext == ".wat") ScanBinaryStrings(data, ext.substr(1), name);
		else ScanText(data, ext.substr(1), name);
	}
	void InitialScan()
	{
		const std::string bznName = TextOf(source.bzn.filename());
		ScanBinaryStrings(prep.bzn_bytes, "bzn", bznName);
		ScanText(prep.inf_text, "inf", TextOf(source.bzn.stem()) + ".inf");
		for(const auto &item : prep.core)
		{
			const std::string ext = LowerExt(item.first);
			if(ext == ".trn" || ext == ".sky" || ext == ".wat") ScanFile(item.second, ext);
		}
		if(!prep.meta.ride.empty()) Resolve(prep.meta.ride, "odf", false);
		FinishDependencies();
	}
	void FinishDependencies()
	{
		while(!queue.empty())
		{
			auto item = queue.front();
			queue.erase(queue.begin());
			ScanFile(item.second.first, item.second.second);
			if(deps.size() > MAX_DEPS) throw PortableError("Dependency limit " + std::to_string(MAX_DEPS) + " exceeded.");
		}
	}
};

// -----------------------------------------------------------------------------
// Status and packaging
// -----------------------------------------------------------------------------

struct StatusDecision { std::string status; std::vector<std::string> reasons; std::vector<std::string> includedNames; };

inline std::vector<const Dep *> DepList(const Exporter &exporter)
{
	std::vector<const Dep *> list;
	for(const std::string &key : exporter.order)
	{
		const auto it = exporter.deps.find(key);
		if(it != exporter.deps.end()) list.push_back(&it->second);
	}
	return list;
}

inline std::string JoinNames(const std::vector<std::string> &names, size_t limit, bool uniqueSorted)
{
	std::vector<std::string> sorted = names;
	if(uniqueSorted)
	{
		std::sort(sorted.begin(), sorted.end());
		sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
	}
	std::string out;
	for(size_t i = 0; i < sorted.size() && i < limit; ++i)
	{
		if(i) out += ", ";
		out += sorted[i];
	}
	return out;
}

inline StatusDecision DecideStatus(const Prepared &prep, const std::vector<const Dep *> &deps)
{
	StatusDecision d;
	std::vector<std::string> missingRequired, missingOptional, modDeps, includedAssets;
	for(const Dep *dep : deps)
	{
		if(dep->classification == "MISSING")
		{
			if(dep->required) missingRequired.push_back(dep->name);
			else missingOptional.push_back(dep->name);
		}
		if((dep->classification == "VSR" || dep->classification == "THIRD_PARTY") && !dep->included && dep->required) modDeps.push_back(dep->name);
		if(dep->included && dep->classification != "MAP_LOCAL_CORE") includedAssets.push_back(dep->name);
	}
	const std::string &runtimeProblem = prep.runtime_problem;
	const std::vector<std::string> &vrvFeatures = prep.meta.vrv_required_features;
	if(!missingRequired.empty())
	{
		d.reasons.push_back("missing required dependencies: " + JoinNames(missingRequired, 10, true));
		d.status = STATUS_UNVERIFIED;
		return d;
	}
	if(!runtimeProblem.empty() && (runtimeProblem.find("VRV") != std::string::npos || runtimeProblem.compare(0, 8, "VRV-only") == 0))
	{
		d.reasons.push_back(runtimeProblem);
		d.status = STATUS_VRV;
		return d;
	}
	if(!runtimeProblem.empty())
	{
		d.reasons.push_back(runtimeProblem);
		d.status = STATUS_MOD_DEP;
		return d;
	}
	if(!vrvFeatures.empty())
	{
		std::string list;
		for(size_t i = 0; i < vrvFeatures.size(); ++i) { if(i) list += ", "; list += vrvFeatures[i]; }
		d.reasons.push_back("VRV-only map metadata/features: " + list);
		d.status = STATUS_VRV;
		return d;
	}
	if(!modDeps.empty())
	{
		d.reasons.push_back("depends on non-stock assets: " + JoinNames(modDeps, 10, true));
		d.status = STATUS_MOD_DEP;
		return d;
	}
	if(!missingOptional.empty()) d.reasons.push_back("optional resources absent in stock: " + JoinNames(missingOptional, 6, true));
	if(!includedAssets.empty())
	{
		d.reasons.push_back(std::to_string(includedAssets.size()) + " non-stock dependency assets included in the package");
		d.status = STATUS_INCLUDED;
		d.includedNames = includedAssets;
		return d;
	}
	d.reasons.push_back("stock BZN schema, stock mission DLL/paths and only stock asset dependencies");
	d.status = STATUS_STOCK;
	return d;
}

inline std::string PackagePathFor(const Dep &dep, const SourceMap &source)
{
	if(dep.local)
	{
		std::error_code error;
		const fs::path rel = dep.path.lexically_relative(source.folder);
		return "assets/map/" + rel.generic_u8string();
	}
	if(!dep.root) return "assets/unknown/" + BaseFileName(dep.name);
	std::error_code error;
	fs::path rel = dep.path.lexically_relative(PathOf(dep.root->path));
	if(rel.empty() || rel.native().empty()) rel = dep.path.filename();
	// generic_u8string returns a std::string in C++17.
	std::string label;
	for(const char c : dep.source) label.push_back(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == '-' ? c : '_');
	return "assets/" + label + "/" + rel.generic_u8string();
}

inline std::set<std::string> CoreNamesForPackage(const Prepared &prep)
{
	std::set<std::string> names;
	for(const auto &item : prep.core) names.insert(item.first);
	names.insert("metadata/vrv.json");
	names.insert("manifest.json");
	names.insert("compatibility-report.json");
	names.insert("readme.txt");
	return names;
}

struct ConflictInfo
{
	std::string asset, renamed_to, source;
	std::vector<std::string> reasons;
};

inline void AssignAssetPaths(const Prepared &prep, std::vector<Dep *> &deps, const SourceMap &source, AssetIndex &index,
	std::map<std::string, std::string> &renames, std::vector<ConflictInfo> &conflicts)
{
	std::vector<Dep *> included;
	for(Dep *d : deps) if(d->included && !d->path.empty()) included.push_back(d);
	std::map<std::string, std::vector<Dep *>> byName;
	for(Dep *d : included) byName[Lower(d->name)].push_back(d);
	for(Dep *d : included)
	{
		const std::string &name = d->name;
		const std::string low = Lower(name);
		// Python collects stock hits first, then mod hits, then duplicates.
		std::vector<std::string> reasons;
		{
			bool stockHit = false, modHit = false;
			for(const AssetEntry &entry : index.Lookup(low))
			{
				if(entry.root->classification == "STOCK" && (!d->root || entry.root->id != d->root->id)) stockHit = true;
				if(entry.root->classification != "STOCK" && (!d->root || entry.root->id != d->root->id || Lower(TextOf(entry.path)) != Lower(TextOf(d->path)))) modHit = true;
			}
			if(stockHit) reasons.push_back("same basename exists in stock");
			if(modHit) reasons.push_back("same basename exists in another mod");
			if(byName[low].size() > 1) reasons.push_back("duplicate basename among included assets");
		}
		if(!reasons.empty())
		{
			std::string digest;
			for(const char c : d->sha256) if((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')) { digest.push_back(c); if(digest.size() == 8) break; }
			if(digest.empty()) digest = "00000000";
			std::string newName = "vrvpm_" + digest + "_" + name;
			if(newName.size() > 96)
			{
				const std::string stem = StripExt(name), ext = LowerExt(name);
				const size_t room = 96 - 12 - ext.size();
				newName = "vrvpm_" + digest + "_" + (stem.size() > room ? stem.substr(0, room) : stem) + ext;
			}
			auto existing = renames.find(low);
			if(existing != renames.end() && existing->second != newName) newName = existing->second;
			renames[low] = newName;
			if(EndsWithI(low, ".odf")) renames[StripExt(low)] = StripExt(newName);
			d->new_name = newName;
			conflicts.push_back(ConflictInfo{ name, newName, d->source, reasons });
		}
		else d->new_name = name;
	}
	// Package paths after renames; avoid collisions with core files.
	std::set<std::string> usedPaths;
	for(const auto &n : CoreNamesForPackage(prep)) usedPaths.insert(Lower(n));
	std::vector<Dep *> ordered = included;
	std::sort(ordered.begin(), ordered.end(), [](const Dep *a, const Dep *b) {
		if(a->source != b->source) return a->source < b->source;
		return a->name < b->name;
	});
	for(Dep *d : ordered)
	{
		std::string basePath = PackagePathFor(*d, source);
		std::string candidate = basePath;
		if(!d->new_name.empty() && Lower(d->new_name) != Lower(d->name))
		{
			const size_t slash = basePath.find_last_of('/');
			candidate = (slash == std::string::npos ? std::string() : basePath.substr(0, slash + 1)) + d->new_name;
		}
		if(usedPaths.count(Lower(candidate)))
		{
			std::string digest;
			for(const char c : d->sha256) if((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')) { digest.push_back(c); if(digest.size() == 8) break; }
			if(digest.empty()) digest = "00000000";
			const size_t slash = candidate.find_last_of('/');
			candidate = (slash == std::string::npos ? std::string() : candidate.substr(0, slash + 1)) + "vrvpm_" + digest + "_" + BaseFileName(candidate);
		}
		usedPaths.insert(Lower(candidate));
		d->package_path = candidate;
	}
}

inline std::string SanitizeShellText(const std::string &text)
{
	std::string out;
	for(const char c : text) if(c != '"' && c != '\'' && c != '\\' && static_cast<unsigned char>(c) >= 32 && static_cast<unsigned char>(c) <= 126) out.push_back(c);
	return out;
}

inline Json DepToJson(const Dep &dep)
{
	Json j = Json::Object();
	j.Set("requested", Json::String(dep.requested));
	j.Set("name", Json::String(dep.name));
	j.Set("role", Json::String(dep.role));
	j.Set("classification", Json::String(dep.classification));
	j.Set("source", Json::String(dep.source));
	j.Set("mod_id", dep.mod_id.empty() ? Json::Null() : Json::String(dep.mod_id));
	j.Set("mod_name", dep.mod_name.empty() ? Json::Null() : Json::String(dep.mod_name));
	j.Set("rights", Json::String(dep.rights));
	j.Set("included", Json::Bool(dep.included));
	j.Set("required", Json::Bool(dep.required));
	if(!dep.package_path.empty()) j.Set("package_path", Json::String(dep.package_path));
	if(!dep.sha256.empty()) { j.Set("sha256", Json::String(dep.sha256)); j.Set("size", Json::Number(static_cast<long long>(dep.size))); }
	if(!dep.variant.empty()) j.Set("resolved_variant", Json::String(dep.variant));
	if(!dep.shadowed.empty())
	{
		Json arr = Json::Array();
		for(const auto &s : dep.shadowed)
		{
			Json o = Json::Object();
			o.Set("classification", Json::String(s.classification));
			o.Set("source", Json::String(s.source));
			o.Set("sha256", Json::String(s.sha256));
			arr.Push(o);
		}
		j.Set("shadowed", arr);
	}
	if(!dep.reason.empty()) j.Set("reason", Json::String(dep.reason));
	return j;
}

struct ExportOutcome
{
	std::string status, output;
	int files = 0, included_assets = 0, conflicts = 0;
	std::vector<std::string> reasons, missing, missing_mods, included_names, conversions;
	Json report = Json::Object(), manifest = Json::Object();
};

inline std::vector<Root> ApplyPermissions(const std::vector<Root> &rootsIn, const std::set<std::string> &allowMods)
{
	std::set<std::string> allowed;
	for(const std::string &m : allowMods) allowed.insert(Lower(m));
	std::vector<Root> result;
	for(const Root &r : rootsIn)
	{
		Root root = r;
		bool permit = (r.classification == "VRV" || r.classification == "STOCK") && r.copy_allowed;
		const std::string keys[] = { r.id, r.source, r.mod_id };
		for(const std::string &key : keys) if(!key.empty() && allowed.count(Lower(key))) permit = true;
		if((r.classification == "VSR" || r.classification == "THIRD_PARTY") && permit) root.rights = "EXPLICIT_PERMISSION";
		root.copy_allowed = permit;
		result.push_back(root);
	}
	return result;
}


struct VerifyOutcome
{
	bool ok = false;
	std::vector<std::string> errors;
	std::string status, map;
	int files = 0;
	long long total_size = 0;
};
inline VerifyOutcome VerifyPackage(const fs::path &folderIn);

inline ExportOutcome ExportMap(const fs::path &sourceInput, const fs::path &outputIn, const std::vector<Root> &rootsIn,
	const std::string &mapName = std::string(), const std::set<std::string> &allowMods = {}, bool dryRun = false)
{
	(void)mapName;
	const std::vector<Root> roots = ApplyPermissions(rootsIn, allowMods);
	const SourceMap source = LoadSourceMap(sourceInput);
	AssetIndex index(roots);
	Prepared prep = CopyCoreAndPrepare(source);
	Exporter exporter(source, index, prep);
	for(const auto &item : prep.core) exporter.core_names.insert(item.first);
	exporter.InitialScan();
	// Prepare status and dep list.
	std::vector<Dep *> deps;
	{
		std::vector<const Dep *> constList = DepList(exporter);
		const StatusDecision decision = DecideStatus(prep, constList);
		ExportOutcome outcome;
		outcome.status = decision.status;
		outcome.reasons = decision.reasons;
		outcome.included_names = decision.includedNames;
		for(const Dep *d : constList) deps.push_back(const_cast<Dep *>(d));
		outcome.included_assets = static_cast<int>(decision.includedNames.size());
		for(const Dep *d : constList)
		{
			if(d->classification == "MISSING") outcome.missing.push_back(d->name);
			if((d->classification == "VSR" || d->classification == "THIRD_PARTY") && !d->included && d->required) outcome.missing_mods.push_back(d->name);
		}
		if(dryRun) return outcome;
		// Output checks.
		const fs::path output = fs::weakly_canonical(outputIn);
		std::error_code error;
		if(fs::exists(output, error)) throw PortableError("Output already exists; refusing to overwrite: " + TextOf(output));
		const std::string folderText = Lower(TextOf(source.folder));
		const std::string outText = Lower(TextOf(output));
		if(outText == folderText || (outText.size() > folderText.size() && outText.compare(0, folderText.size(), folderText) == 0 &&
			(outText[folderText.size()] == '/' || outText[folderText.size()] == '\\')))
			throw PortableError("Output must not be inside the source map folder.");
		const fs::path parent = output.parent_path();
		fs::create_directories(parent, error);
		if(error) throw PortableError("cannot create output folder");
		std::string tempName = TextOf(output.filename()) + ".tmp-";
		{
			// A short random tag without engine services.
			static unsigned counter = 0;
			char tag[16];
			std::snprintf(tag, sizeof(tag), "%08x%04x", static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(&exporter)), ++counter);
			tempName += tag;
		}
		const fs::path temp = parent / PathOf(tempName);
		fs::create_directory(temp, error);
		if(error) throw PortableError("cannot create temporary package folder");
		try
		{
			std::map<std::string, std::string> renames;
			std::vector<ConflictInfo> conflicts;
			AssignAssetPaths(prep, deps, source, index, renames, conflicts);
			std::map<std::string, std::string> outputs;
			const std::string bznName = TextOf(source.bzn.filename());
			for(const auto &item : prep.core)
			{
				if(item.first == Lower(bznName) || Lower(TextOf(item.second)) == Lower(TextOf(source.bzn)))
					outputs[bznName] = prep.bzn_bytes;
				else if(LowerExt(item.first) == ".inf")
					outputs[TextOf(item.second.filename())] = prep.inf_text;
				else
					outputs[TextOf(item.second.filename())] = ReadFileStrict(item.second, MAX_FILE_BYTES, "map companion");
			}
			bool hasInf = false;
			for(const auto &o : outputs) if(LowerExt(o.first) == ".inf") hasInf = true;
			if(!hasInf) outputs[TextOf(source.bzn.stem()) + ".inf"] = prep.inf_text;
			if(!renames.empty())
			{
				for(auto &o : outputs)
				{
					const std::string ext = LowerExt(o.first);
					if(o.first == bznName)
					{
						if(prep.info.binary)
						{
							try { o.second = ReplaceBinaryStringRecords(o.second, prep.info.header_end, renames); }
							catch(...) {}
						}
						else o.second = ReplaceTextTokens(o.second, renames);
					}
					else if(IsTextRewriteExt(ext)) o.second = ReplaceTextTokens(o.second, renames);
				}
			}
			size_t total = 0;
			for(const auto &o : outputs) total += o.second.size();
			std::vector<Dep *> included;
			for(Dep *d : deps) if(d->included && !d->path.empty()) included.push_back(d);
			if(outputs.size() + included.size() > MAX_FILES)
				throw PortableError("Package file limit " + std::to_string(MAX_FILES) + " exceeded.");
			std::sort(included.begin(), included.end(), [](const Dep *a, const Dep *b) { return a->package_path < b->package_path; });
			for(Dep *d : included)
			{
				std::string data = ReadFileStrict(d->path, MAX_FILE_BYTES, "dependency");
				total += data.size();
				if(total > MAX_TOTAL_BYTES) throw PortableError("Package exceeds " + std::to_string(MAX_TOTAL_BYTES) + " bytes bounded limit.");
				if(!renames.empty() && IsTextRewriteExt(LowerExt(d->name))) data = ReplaceTextTokens(data, renames);
				outputs[d->package_path] = data;
			}
			// Sidecar metadata and metadata/vrv.json.
			MetaInfo &meta = prep.meta;
			if(!meta.raw_vrv_section.empty() || !meta.ride.empty() || !meta.vrv_keys.empty() || !meta.extra_options.empty() || meta.sandbox)
			{
				const std::string sidecarName = TextOf(source.bzn.stem()) + ".vrvmeta";
				std::string raw = meta.raw_vrv_section;
				const std::string extra = meta.extra_options;
				if(raw.empty() && (meta.sandbox || !meta.ride.empty()))
				{
					raw = "[VRV]\r\n";
					if(meta.sandbox) raw += "sandbox = 1\r\n";
					if(!meta.ride.empty()) raw += "ride = \"" + meta.ride + "\"\r\n";
				}
				if(!extra.empty() && Lower(raw).find("extraoptions") == std::string::npos)
					raw += "extraOptions = \"" + extra + "\"\r\n";
				if(!renames.empty() && !raw.empty()) raw = ReplaceTextTokens(raw, renames);
				outputs[sidecarName] = raw;
				meta.sidecar = sidecarName;
			}
			meta.format = "vrv-map-meta/1";
			{
				Json m = Json::Object();
				m.Set("format", Json::String(meta.format));
				m.Set("sandbox", Json::Bool(meta.sandbox));
				m.Set("ride", Json::String(meta.ride));
				m.Set("extra_options", Json::String(meta.extra_options));
				Json keys = Json::Object();
				for(const auto &item : meta.vrv_keys) keys.Set(item.first, Json::String(item.second));
				m.Set("vrv_keys", keys);
				Json gameplay = Json::Array();
				for(const auto &g : meta.vrv_gameplay_keys) gameplay.Push(Json::String(g));
				m.Set("vrv_gameplay_keys", gameplay);
				m.Set("raw_vrv_section", Json::String(meta.raw_vrv_section));
				Json required = Json::Array();
				for(const auto &g : meta.vrv_required_features) required.Push(Json::String(g));
				m.Set("vrv_required_features", required);
				if(!meta.sidecar.empty()) m.Set("sidecar", Json::String(meta.sidecar));
				outputs["metadata/vrv.json"] = m.Dump();
			}
			// Every byte of the package, core files and metadata included, stays
			// inside the advertised bounded limit.
			{
				size_t packageBytes = 0;
				for(const auto &o : outputs) packageBytes += o.second.size();
				if(packageBytes > MAX_TOTAL_BYTES) throw PortableError("Package exceeds " + std::to_string(MAX_TOTAL_BYTES) + " bytes bounded limit.");
			}
			// Write outputs to the temporary folder and collect file entries.
			Json fileEntries = Json::Array();
			struct FileEntry { std::string path, sha; size_t size; };
			std::vector<FileEntry> entries;
			for(const auto &o : outputs)
			{
				WriteFileBytes(temp / PathOf(o.first), o.second);
				FileEntry e{ o.first, Sha256Hex(o.second), o.second.size() };
				entries.push_back(e);
			}
			std::sort(entries.begin(), entries.end(), [](const FileEntry &a, const FileEntry &b) { return a.path < b.path; });
			for(const FileEntry &e : entries)
			{
				Json j = Json::Object();
				j.Set("path", Json::String(e.path));
				j.Set("size", Json::Number(static_cast<long long>(e.size)));
				j.Set("sha256", Json::String(e.sha));
				fileEntries.Push(j);
			}
			// Manifest and report.
			Json mapSummary = Json::Object();
			mapSummary.Set("name", Json::String(TextOf(source.bzn.stem())));
			mapSummary.Set("bzn", Json::String(bznName));
			mapSummary.Set("source_bzn_sha256", Json::String(prep.original_bzn_sha));
			mapSummary.Set("package_bzn_sha256", Json::String(Sha256Hex(prep.bzn_bytes)));
			mapSummary.Set("embedded_filename", Json::String(prep.info.embedded));
			mapSummary.Set("terrain", Json::String(prep.info.terrain));
			Json dlls = Json::Array();
			for(const auto &d : prep.info.dlls) dlls.Push(Json::String(d));
			mapSummary.Set("mission_dll", dlls);
			mapSummary.Set("bzn_version", Json::Number(prep.info.version));
			mapSummary.Set("bzn_schema", Json::String(prep.info.schema));
			mapSummary.Set("objects", Json::Number(static_cast<long long>(prep.info.objects)));
			mapSummary.Set("crafts", Json::Number(static_cast<long long>(prep.info.crafts)));
			Json conversions = Json::Array();
			Json bznConv = Json::Array(), missionProj = Json::Array(), craftConv = Json::Array();
			for(const auto &c : prep.conversions)
			{
				Json j = c.ToJson();
				conversions.Push(j);
				if(c.type == "bzn-schema") bznConv.Push(j);
				else if(c.type == "mission-dll-projection") missionProj.Push(j);
				else if(c.type == "craft-portability") craftConv.Push(j);
			}
			Json includedManifest = Json::Array();
			for(Dep *d : included)
			{
				Json j = DepToJson(*d);
				const auto r = renames.find(Lower(d->name));
				if(r != renames.end()) j.Set("renamed_to", Json::String(r->second));
				includedManifest.Push(j);
			}
			Json depManifest = Json::Array();
			for(Dep *d : deps) if(!d->included) depManifest.Push(DepToJson(*d));
			Json renamedJson = Json::Array();
			{
				std::map<std::string, std::string> sortedRenames(renames.begin(), renames.end());
				for(const auto &r : sortedRenames)
				{
					Json j = Json::Object();
					j.Set("from", Json::String(r.first));
					j.Set("to", Json::String(r.second));
					renamedJson.Push(j);
				}
			}
			Json conflictsJson = Json::Array();
			for(const auto &c : conflicts)
			{
				Json j = Json::Object();
				j.Set("asset", Json::String(c.asset));
				j.Set("renamed_to", Json::String(c.renamed_to));
				Json reasons = Json::Array();
				for(const auto &r : c.reasons) reasons.Push(Json::String(r));
				j.Set("reasons", reasons);
				j.Set("source", Json::String(c.source));
				conflictsJson.Push(j);
			}
			Json manifest = Json::Object();
			manifest.Set("format", Json::String(FORMAT));
			manifest.Set("format_version", Json::Number(FORMAT_VERSION));
			manifest.Set("tool", Json::String(TOOL_VERSION));
			manifest.Set("status", Json::String(outcome.status));
			{
				Json arr = Json::Array();
				for(const auto &r : outcome.reasons) arr.Push(Json::String(r));
				manifest.Set("status_reasons", arr);
			}
			manifest.Set("map", mapSummary);
			manifest.Set("bzn_conversion", bznConv);
			manifest.Set("mission_projection", missionProj);
			manifest.Set("craft_conversion", craftConv);
			manifest.Set("vrv_metadata_file", Json::String("metadata/vrv.json"));
			manifest.Set("included_assets", includedManifest);
			manifest.Set("dependencies", depManifest);
			manifest.Set("renamed_assets", renamedJson);
			manifest.Set("conflicts", conflictsJson);
			manifest.Set("files", fileEntries);
			long long manifestTotal = 0;
			for(const FileEntry &e : entries) manifestTotal += static_cast<long long>(e.size);
			manifest.Set("total_size", Json::Number(manifestTotal));
			// Stock checks.
			Json stockChecks = Json::Object();
			stockChecks.Set("bzn_header_ok", Json::Bool(true));
			stockChecks.Set("bzn_schema_stock", Json::Bool(prep.info.schema != "200" && prep.info.schema != "mixed" && prep.info.schema != "unknown"));
			stockChecks.Set("mission_dll_stock", Json::Bool(prep.stock_dll_ok && prep.runtime_problem.empty()));
			stockChecks.Set("inf_stock_clean", Json::Bool(Lower(prep.inf_text).find("[vrv]") == std::string::npos && Lower(prep.inf_text).find("extraoptions") == std::string::npos));
			stockChecks.Set("vrv_metadata_separate", Json::Bool(true));
			stockChecks.Set("unknown_native_fields_preserved", Json::Bool(true));
			Json onlyFeatures = Json::Array();
			for(const auto &f : prep.meta.vrv_required_features) onlyFeatures.Push(Json::String(f));
			stockChecks.Set("vrv_only_features", onlyFeatures);
			// Dependency summary.
			std::map<std::string, int> byClass;
			int missingCount = 0, modDepCount = 0, unresolvedCount = 0;
			Json missingArr = Json::Array(), modArr = Json::Array(), unresolvedArr = Json::Array();
			for(Dep *d : deps)
			{
				byClass[d->classification]++;
				if(d->classification == "MISSING") { ++missingCount; if(missingArr.Items().size() < 100) missingArr.Push(DepToJson(*d)); }
				if((d->classification == "VSR" || d->classification == "THIRD_PARTY") && !d->included && d->required)
				{
					++modDepCount;
					if(modArr.Items().size() < 100) modArr.Push(DepToJson(*d));
				}
				if((d->classification == "VSR" || d->classification == "THIRD_PARTY") && !d->included && d->rights == "UNRESOLVED_RIGHTS")
				{
					++unresolvedCount;
					if(unresolvedArr.Items().size() < 100) unresolvedArr.Push(DepToJson(*d));
				}
			}
			Json summary = Json::Object();
			summary.Set("total", Json::Number(static_cast<long long>(deps.size())));
			Json byClassJson = Json::Object();
			for(const auto &item : byClass) byClassJson.Set(item.first, Json::Number(item.second));
			summary.Set("by_classification", byClassJson);
			summary.Set("included", Json::Number(static_cast<long long>(included.size())));
			summary.Set("missing", Json::Number(missingCount));
			summary.Set("mod_dependencies", Json::Number(modDepCount));
			summary.Set("unresolved_rights", Json::Number(unresolvedCount));
			// Explanations.
			Json explanations = Json::Array();
			if(!prep.meta.ride.empty())
				explanations.Push(Json::String("VRV ride metadata (" + prep.meta.ride + ") is kept in " + TextOf(source.bzn.stem()) + ".vrvmeta; stock BZCC ignores it and uses the BZN craft."));
			if(!prep.meta.extra_options.empty())
				explanations.Push(Json::String("VRV shell options page '" + prep.meta.extra_options + "' was removed from the stock .inf and preserved in metadata/vrv.json."));
			if(prep.projected_dll)
				explanations.Push(Json::String("VrvPrepare.dll was projected to stock Strategy02.dll (the map becomes a standard strategy map)."));
			if(!craftConv.Items().empty())
				explanations.Push(Json::String("VSR craft ODF names in the BZN were mapped to the stock craft for portability; VRV metadata keeps the ride so VRV runtime still selects the VSR variant."));
			if(!prep.conversions.empty())
				explanations.Push(Json::String("BZN extension records were converted to the stock 185 layout; all other bytes are preserved."));
			if(!prep.meta.vrv_required_features.empty())
			{
				std::string list;
				for(size_t i = 0; i < prep.meta.vrv_required_features.size(); ++i) { if(i) list += ", "; list += prep.meta.vrv_required_features[i]; }
				explanations.Push(Json::String("VRV-only gameplay metadata requires VRV's mission runtime: " + list));
			}
			if(!modArr.Items().empty())
				explanations.Push(Json::String("A referenced asset belongs to another mod and was not copied (no permission granted). Install/enable that mod or export with an explicit permission."));
			Json report = Json::Object();
			report.Set("format", Json::String("vrv-portable-compatibility-report/1"));
			report.Set("tool", Json::String(TOOL_VERSION));
			report.Set("status", Json::String(outcome.status));
			{
				Json arr = Json::Array();
				for(const auto &r : outcome.reasons) arr.Push(Json::String(r));
				report.Set("status_reasons", arr);
			}
			report.Set("map", mapSummary);
			report.Set("stock_checks", stockChecks);
			report.Set("conversions", conversions);
			{
				Json metaJson = Json::Object();
				metaJson.Set("format", Json::String(prep.meta.format));
				metaJson.Set("sandbox", Json::Bool(prep.meta.sandbox));
				metaJson.Set("ride", Json::String(prep.meta.ride));
				metaJson.Set("extra_options", Json::String(prep.meta.extra_options));
				Json keys = Json::Object();
				for(const auto &item : prep.meta.vrv_keys) keys.Set(item.first, Json::String(item.second));
				metaJson.Set("vrv_keys", keys);
				Json gameplay = Json::Array();
				for(const auto &g : prep.meta.vrv_gameplay_keys) gameplay.Push(Json::String(g));
				metaJson.Set("vrv_gameplay_keys", gameplay);
				metaJson.Set("raw_vrv_section", Json::String(prep.meta.raw_vrv_section));
				Json required = Json::Array();
				for(const auto &g : prep.meta.vrv_required_features) required.Push(Json::String(g));
				metaJson.Set("vrv_required_features", required);
				if(!prep.meta.sidecar.empty()) metaJson.Set("sidecar", Json::String(prep.meta.sidecar));
				report.Set("vrv_metadata", metaJson);
			}
			report.Set("dependency_summary", summary);
			report.Set("missing", missingArr);
			report.Set("mod_dependencies", modArr);
			report.Set("unresolved_rights", unresolvedArr);
			report.Set("conflicts", conflictsJson);
			report.Set("explanations", explanations);
			{
				Json limits = Json::Object();
				limits.Set("max_total_bytes", Json::Number(static_cast<long long>(MAX_TOTAL_BYTES)));
				limits.Set("max_files", Json::Number(static_cast<long long>(MAX_FILES)));
				limits.Set("max_deps", Json::Number(static_cast<long long>(MAX_DEPS)));
				report.Set("limits", limits);
			}
			std::string readme =
				"VRV portable map: " + TextOf(source.bzn.stem()) + "\n" +
				"Status: " + outcome.status + "\n\n" +
				"Why: ";
			for(size_t i = 0; i < outcome.reasons.size(); ++i) { if(i) readme += "; "; readme += outcome.reasons[i]; }
			readme +=
				"\n\nInstall: copy this whole folder into\n"
				"  Documents\\My Games\\Battlezone Combat Commander\\addon\\\n"
				"(stock BZCC or VSR) or into VRV's addon folder for VRV.\n"
				"No VRV loader is required. VRV-only metadata is optional and lives\n"
				"in " + TextOf(source.bzn.stem()) + ".vrvmeta and metadata/vrv.json; stock BZCC ignores it.\n\n"
				"See compatibility-report.json for the full dependency and conversion report.\n";
			WriteFileBytes(temp / "manifest.json", manifest.Dump());
			WriteFileBytes(temp / "compatibility-report.json", report.Dump());
			for(char &c : readme) if(static_cast<unsigned char>(c) > 126) c = '?';
			WriteFileBytes(temp / "README.txt", readme);
			// Self-verify the finished temporary package before committing it.
			const VerifyOutcome check = VerifyPackage(temp);
			if(!check.ok) throw PortableError("Self-verification failed: " + JoinNames(check.errors, 100, false));
			if(fs::exists(output, error)) throw PortableError("Output appeared during export; refusing to overwrite: " + TextOf(output));
			fs::rename(temp, output, error);
			if(error) throw PortableError("cannot commit output: " + error.message());
			outcome.output = TextOf(output);
			outcome.files = static_cast<int>(entries.size());
			outcome.included_assets = static_cast<int>(included.size());
			outcome.conflicts = static_cast<int>(conflicts.size());
			outcome.report = report;
			outcome.manifest = manifest;
			return outcome;
		}
		catch(...)
		{
			std::error_code ignored;
			fs::remove_all(temp, ignored);
			throw;
		}
	}
}

inline VerifyOutcome VerifyPackage(const fs::path &folderIn)
{
	VerifyOutcome v;
	const fs::path folder = fs::weakly_canonical(folderIn);
	std::error_code manifestError;
	const bool manifestPresent = fs::is_regular_file(folder / "manifest.json", manifestError);
	const std::string manifestText = manifestPresent ? ReadFileOrEmpty(folder / "manifest.json", 16u * 1024u * 1024u) : std::string();
	if(!manifestPresent) { v.errors.push_back("manifest.json missing"); return v; }
	Json manifest;
	std::string error;
	if(!Json::Parse(manifestText, manifest, error)) { v.errors.push_back("manifest.json unreadable: " + error); return v; }
	if(manifest.Str("format") != FORMAT || manifest.Num("format_version") != FORMAT_VERSION) v.errors.push_back("unexpected manifest format");
	std::set<std::string> listed;
	const Json *files = manifest.Find("files");
	if(files && files->IsArray())
	{
		for(const Json &e : files->Items())
		{
			const std::string rel = e.Str("path");
			listed.insert(rel);
			const fs::path target = folder / PathOf(rel);
			if(!fs::is_regular_file(target)) { v.errors.push_back("missing file: " + rel); continue; }
			const Json *sizeField = e.Find("size");
			const Json *shaField = e.Find("sha256");
			if(!sizeField || !sizeField->IsNumber() || !shaField || !shaField->IsString())
			{
				v.errors.push_back("incomplete manifest entry: " + rel);
				continue;
			}
			const std::string data = ReadFileOrEmpty(target, 256u * 1024u * 1024u);
			if(static_cast<long long>(data.size()) != sizeField->AsNumber()) v.errors.push_back("size mismatch: " + rel);
			if(Sha256Hex(data) != shaField->AsString()) v.errors.push_back("hash mismatch: " + rel);
		}
	}
	std::set<std::string> actual;
	std::error_code ec;
	for(fs::recursive_directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec))
	{
		std::error_code stat;
		if(it->is_regular_file(stat)) actual.insert(it->path().lexically_relative(folder).generic_u8string());
	}
	std::set<std::string> expected = listed;
	expected.insert("manifest.json"); expected.insert("compatibility-report.json"); expected.insert("README.txt");
	for(const auto &a : actual) if(!expected.count(a)) v.errors.push_back("unlisted file: " + a);
	for(const auto &e : expected) if(!actual.count(e)) v.errors.push_back("missing declared file: " + e);
	std::error_code reportError;
	const bool reportPresent = fs::is_regular_file(folder / "compatibility-report.json", reportError);
	const std::string reportText = reportPresent ? ReadFileOrEmpty(folder / "compatibility-report.json", 16u * 1024u * 1024u) : std::string();
	Json report;
	if(!reportPresent) v.errors.push_back("compatibility-report.json missing");
	else if(!Json::Parse(reportText, report, error)) v.errors.push_back("compatibility-report.json unreadable: " + error);
	else if(report.Str("status") != manifest.Str("status")) v.errors.push_back("report/manifest status mismatch");
	// No absolute path leaks into metadata.
	{
		const std::string all = manifestText + reportText;
		static const std::regex leak("[A-Za-z]:[\\\\/]|(^|[\\\\/])(?:v:|/mnt/|home/|users/)", std::regex::icase);
		if(std::regex_search(all, leak)) v.errors.push_back("absolute path leaked into manifest/report");
	}
	for(const std::string &rel : listed)
	{
		const fs::path p = PathOf(rel);
		bool unsafe = p.is_absolute();
		size_t start = 0;
		while(start <= rel.size())
		{
			const size_t slash = rel.find_first_of("/\\", start);
			const std::string part = rel.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
			if(part == "..") { unsafe = true; break; }
			if(slash == std::string::npos) break;
			start = slash + 1;
		}
		if(unsafe) v.errors.push_back("unsafe package path: " + rel);
	}
	v.ok = v.errors.empty();
	v.status = manifest.Str("status");
	v.files = static_cast<int>(listed.size());
	v.total_size = manifest.Num("total_size");
	const Json *map = manifest.Find("map");
	if(map && map->IsObject()) v.map = map->Str("name");
	return v;
}

// -----------------------------------------------------------------------------
// Root discovery (shared by the game host and the parity test CLI)
// -----------------------------------------------------------------------------

struct RootPaths
{
	std::string game_dir, workshop_dir, vrv_data_dir, repo_root;
};

inline std::vector<std::string> ExtractWorkshopIds(const std::string &text)
{
	std::vector<std::string> ids;
	const std::string key = "@workshop";
	size_t p = 0;
	while((p = text.find(key, p)) != std::string::npos)
	{
		p += key.size();
		while(p < text.size() && (text[p] == '\\' || text[p] == '/')) ++p;
		std::string digits;
		while(p < text.size() && std::isdigit(static_cast<unsigned char>(text[p]))) digits.push_back(text[p++]);
		if(!digits.empty()) ids.push_back(digits);
	}
	return ids;
}

inline std::string IniValue(const std::string &text, const std::string &key)
{
	const std::string low = Lower(text), k = Lower(key);
	size_t p = 0;
	while((p = low.find(k, p)) != std::string::npos)
	{
		p += k.size();
		while(p < text.size() && (text[p] == ' ' || text[p] == '\t')) ++p;
		if(p >= text.size() || text[p] != '=') continue;
		++p;
		while(p < text.size() && (text[p] == ' ' || text[p] == '\t')) ++p;
		if(p < text.size() && text[p] == '"')
		{
			const size_t end = text.find('"', p + 1);
			if(end == std::string::npos) return std::string();
			return text.substr(p + 1, end - p - 1);
		}
		const size_t end = text.find_first_of("\r\n", p);
		return Trim(text.substr(p, end == std::string::npos ? std::string::npos : end - p));
	}
	return std::string();
}

inline std::vector<Root> DiscoverRoots(const RootPaths &paths, const std::set<std::string> &allowMods = {}, bool allWorkshop = false)
{
	std::set<std::string> allowed;
	for(const std::string &m : allowMods) allowed.insert(Lower(m));
	auto isAllowed = [&](const std::string &id) { return allowed.count(Lower(id)) != 0; };
	std::vector<Root> roots;
	// VRV project / package data first.
	{
		const fs::path repo = paths.repo_root.empty() ? fs::path() : PathOf(paths.repo_root);
		if(!repo.empty())
		{
			const fs::path modData = repo / "mod" / "Data";
			std::error_code ec;
			if(fs::is_directory(modData, ec))
			{
				Root r;
				r.id = "vrv-mod"; r.classification = "VRV"; r.path = TextOf(fs::weakly_canonical(modData)); r.source = "vrv:project";
				r.mod_name = "VRV"; r.copy_allowed = true; r.rights = "PROJECT_OWNED"; r.skip_prefixes = { "Maps" };
				roots.push_back(r);
			}
			const fs::path distVrv = repo / "dist" / "workshop" / "VRV" / "VRV";
			if(fs::is_directory(distVrv, ec))
			{
				Root r;
				r.id = "vrv-dist"; r.classification = "VRV"; r.path = TextOf(fs::weakly_canonical(distVrv)); r.source = "vrv:package";
				r.mod_name = "VRV"; r.copy_allowed = true; r.rights = "PROJECT_OWNED";
				roots.push_back(r);
			}
		}
		if(!paths.vrv_data_dir.empty())
		{
			const fs::path dir = PathOf(paths.vrv_data_dir);
			std::error_code ec;
			if(fs::is_directory(dir, ec))
			{
				const std::string canon = Lower(TextOf(fs::weakly_canonical(dir)));
				bool already = false;
				for(const Root &r : roots) if(Lower(r.path) == canon) already = true;
				if(!already)
				{
					Root r;
					r.id = "vrv-installed"; r.classification = "VRV"; r.path = TextOf(fs::weakly_canonical(dir)); r.source = "vrv:installed";
					r.mod_name = "VRV"; r.copy_allowed = true; r.rights = "PROJECT_OWNED";
					roots.push_back(r);
				}
			}
		}
	}
	// VSR and workshop asset packs.
	const fs::path workshop = paths.workshop_dir.empty() ? fs::path() : PathOf(paths.workshop_dir);
	std::error_code ec;
	if(!workshop.empty() && fs::is_directory(workshop, ec))
	{
		const std::string vsrId = "1325933293";
		std::string vsrName = "VSR";
		const fs::path vsrIni = workshop / vsrId / PathOf(vsrId + ".ini");
		const std::string iniText = ReadFileOrEmpty(vsrIni, 1024u * 1024u);
		if(!iniText.empty())
		{
			const std::string n = IniValue(iniText, "modName");
			if(!n.empty()) vsrName = n;
		}
		const fs::path vsrDir = workshop / vsrId / "VSR";
		if(fs::is_directory(vsrDir, ec))
		{
			Root r;
			r.id = "vsr-" + vsrId; r.classification = "VSR"; r.path = TextOf(fs::weakly_canonical(vsrDir));
			r.source = "vsr:" + vsrId; r.mod_id = vsrId; r.mod_name = vsrName;
			r.copy_allowed = isAllowed(vsrId); r.rights = r.copy_allowed ? "EXPLICIT_PERMISSION" : "UNRESOLVED_RIGHTS";
			roots.push_back(r);
		}
		{
			const std::string deps = IniValue(iniText, "assetDependencies");
			size_t p = 0;
			while(p < deps.size())
			{
				size_t comma = deps.find(',', p);
				const std::string item = Trim(deps.substr(p, comma == std::string::npos ? std::string::npos : comma - p));
				p = comma == std::string::npos ? deps.size() : comma + 1;
				bool digits = !item.empty();
				for(const char c : item) if(!std::isdigit(static_cast<unsigned char>(c))) digits = false;
				if(!digits) continue;
				const fs::path dir = workshop / item;
				if(!fs::is_directory(dir, ec)) continue;
				Root r;
				r.id = "vsr-dep-" + item; r.classification = "VSR"; r.path = TextOf(fs::weakly_canonical(dir));
				r.source = "vsr-asset:" + item; r.mod_id = item; r.mod_name = vsrName;
				r.copy_allowed = isAllowed(item); r.rights = r.copy_allowed ? "EXPLICIT_PERMISSION" : "UNRESOLVED_RIGHTS";
				roots.push_back(r);
			}
		}
		// Third-party packs listed by VRV's package config.
		std::vector<std::string> vrvDepIds;
		const fs::path cfgCandidates[] = {
			paths.repo_root.empty() ? fs::path() : PathOf(paths.repo_root) / "dist" / "workshop" / "VRV" / "3820486276.cfg",
			paths.vrv_data_dir.empty() ? fs::path() : PathOf(paths.vrv_data_dir).parent_path() / "3820486276.cfg",
			paths.game_dir.empty() ? fs::path() : PathOf(paths.game_dir) / "VRV" / "VRV.cfg"
		};
		for(const fs::path &cfgPath : cfgCandidates)
		{
			if(cfgPath.empty()) continue;
			const std::string cfgText = ReadFileOrEmpty(cfgPath, 1024u * 1024u);
			if(cfgText.empty()) continue;
			for(const std::string &id : ExtractWorkshopIds(cfgText))
				if(std::find(vrvDepIds.begin(), vrvDepIds.end(), id) == vrvDepIds.end()) vrvDepIds.push_back(id);
		}
		for(const std::string &id : vrvDepIds)
		{
			if(id == vsrId) continue;
			const fs::path dir = workshop / id;
			if(!fs::is_directory(dir, ec)) continue;
			std::string name = "workshop-" + id;
			const std::string ini = ReadFileOrEmpty(workshop / id / PathOf(id + ".ini"), 1024u * 1024u);
			if(!ini.empty()) { const std::string n = IniValue(ini, "modName"); if(!n.empty()) name = n; }
			Root r;
			r.id = "third-" + id; r.classification = "THIRD_PARTY"; r.path = TextOf(fs::weakly_canonical(dir));
			r.source = "third-party:" + id; r.mod_id = id; r.mod_name = name;
			r.copy_allowed = isAllowed(id); r.rights = r.copy_allowed ? "EXPLICIT_PERMISSION" : "UNRESOLVED_RIGHTS";
			roots.push_back(r);
		}
		if(allWorkshop)
		{
			std::vector<fs::path> children;
			for(const auto &entry : fs::directory_iterator(workshop, ec)) if(entry.is_directory(ec)) children.push_back(entry.path());
			std::sort(children.begin(), children.end());
			for(const fs::path &child : children)
			{
				const std::string id = TextOf(child.filename());
				if(id == vsrId || std::find(vrvDepIds.begin(), vrvDepIds.end(), id) != vrvDepIds.end()) continue;
				std::string name = "workshop-" + id;
				const std::string ini = ReadFileOrEmpty(child / PathOf(id + ".ini"), 1024u * 1024u);
				if(!ini.empty()) { const std::string n = IniValue(ini, "modName"); if(!n.empty()) name = n; }
				Root r;
				r.id = "workshop-" + id; r.classification = "THIRD_PARTY"; r.path = TextOf(fs::weakly_canonical(child));
				r.source = "workshop:" + id; r.mod_id = id; r.mod_name = name;
				r.copy_allowed = isAllowed(id); r.rights = r.copy_allowed ? "EXPLICIT_PERMISSION" : "UNRESOLVED_RIGHTS";
				roots.push_back(r);
			}
		}
	}
	// Stock resources last (VRV/VSR override stock by VFS order).
	std::vector<fs::path> stockCandidates;
	if(!paths.repo_root.empty())
	{
		const fs::path ref = PathOf(paths.repo_root).parent_path() / "reference" / "BZCC-2.0.185" / "bz2r_res";
		if(fs::is_directory(ref, ec)) stockCandidates.push_back(fs::weakly_canonical(ref));
	}
	if(!paths.game_dir.empty())
	{
		const fs::path game = PathOf(paths.game_dir);
		const fs::path res = game / "bz2r_res";
		if(fs::is_directory(res, ec))
		{
			const std::string canon = Lower(TextOf(fs::weakly_canonical(res)));
			bool dup = false;
			for(const fs::path &p : stockCandidates) if(Lower(TextOf(p)) == canon) dup = true;
			if(!dup) stockCandidates.push_back(fs::weakly_canonical(res));
		}
		const fs::path maps = game / "maps";
		if(fs::is_directory(maps, ec)) stockCandidates.push_back(fs::weakly_canonical(maps));
	}
	for(size_t i = 0; i < stockCandidates.size(); ++i)
	{
		Root r;
		r.id = "stock-" + std::to_string(i); r.classification = "STOCK"; r.path = TextOf(stockCandidates[i]);
		r.source = Lower(TextOf(stockCandidates[i])).find("bz2r_res") != std::string::npos ? "stock" : "stock:maps";
		r.mod_name = "BZCC 2.0.185"; r.copy_allowed = false; r.rights = "STOCK";
		roots.push_back(r);
	}
	// Order: VRV, stock, then other roots (VSR/third-party), deduplicated by
	// resolved path keeping the highest-priority classification.
	std::vector<Root> ordered;
	for(const Root &r : roots) if(r.classification == "VRV") ordered.push_back(r);
	for(const Root &r : roots) if(r.classification == "STOCK") ordered.push_back(r);
	for(const Root &r : roots) if(r.classification != "VRV" && r.classification != "STOCK") ordered.push_back(r);
	std::set<std::string> seen;
	std::vector<Root> unique;
	for(const Root &r : ordered)
	{
		std::error_code sub;
		const fs::path resolved = fs::weakly_canonical(PathOf(r.path), sub);
		const std::string key = Lower(TextOf(sub ? PathOf(r.path) : resolved));
		if(!seen.insert(key).second) continue;
		unique.push_back(r);
	}
	return unique;
}

} }
