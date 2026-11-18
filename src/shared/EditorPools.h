#pragma once
// T-715: a pool object made from the tile the editor's Texture page has
// selected. The Texture page's tile slot (the stock editor.texture.index,
// 0..63) names a slot of the world's [Texture] section (TileTextureN =
// "x.tga"), and the pool is Pool_<texture> in the player's own VRV resources.
//
// T-837: what makes a stock pool look like its planet is the ground plate
// under it, not the swirl. The game's pools (baked\Worlds\Misc\Pools) are
// one model per planet: mepool01.msh draws its plate with
// mepool01_pluto.material, which is plain terrain texture (diffuse mire.dds,
// normal mire_n.dds, specular mire_s.dds), and mepool01.odf is only that
// model over tepool01.odf (classLabel "tepool01"). T-715 kept tepool01's
// model and put the terrain texture on the swirl, so the plate never changed.
// Now the pool is the stock one again with its own copy of the model, whose
// plate names a material of the same name length (the .msh holds the
// material name as u16 length + text, and the size of everything after its
// 52-byte header at byte 48: a same-length name leaves both as they are).
// Text and bytes only, no engine or file API, so all of it is testable.
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace editorpools {

// The file name without its folder and extension, lower case: the pool's
// name is built from it as "Pool_<texture>".
inline std::string Stem(const std::string &file)
{
	size_t at = file.find_last_of("/\\");
	std::string name = at == std::string::npos ? file : file.substr(at + 1);
	at = name.find_last_of('.');
	if(at != std::string::npos) name.erase(at);
	for(char &c : name)
	{
		if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
		else if(!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) c = '_';
	}
	return name;
}
inline std::string Name(const std::string &texture) { return "Pool_" + Stem(texture); }

inline std::string Lower(std::string s)
{
	for(char &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return s;
}
inline std::string Trim(const std::string &s)
{
	size_t a = 0, b = s.size();
	while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
	while(b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
	return s.substr(a, b - a);
}

// The world's texture for a Texture page slot: the [Texture] section's
// TileTextureN value ("igbgrass.tga"), or nothing when the map has no such
// slot (the page's tiles are the map's own list, so a new map has its own).
inline std::string TileTexture(const std::string &world, int slot)
{
	if(slot < 0) return std::string();
	const std::string wanted = "tiletexture" + std::to_string(slot);
	bool inTexture = false;
	for(size_t start = 0; start < world.size();)
	{
		size_t end = world.find('\n', start);
		if(end == std::string::npos) end = world.size();
		const std::string line = Trim(world.substr(start, end - start));
		start = end + 1;
		if(!line.empty() && line[0] == '[')
		{
			inTexture = Lower(line.substr(0, 9)) == "[texture]";
			continue;
		}
		if(!inTexture) continue;
		const size_t eq = line.find('=');
		if(eq == std::string::npos) continue;
		if(Lower(Trim(line.substr(0, eq))) != wanted) continue;
		const std::string value = Trim(line.substr(eq + 1));
		const size_t open = value.find('"'), close = open == std::string::npos ? open : value.find('"', open + 1);
		if(close == std::string::npos) continue;
		return value.substr(open + 1, close - open - 1);
	}
	return std::string();
}

// The stock pool the generated ones copy: its model, the material its plate
// uses (terrain texture only) and the ODF it is made of.
static const char *const kBASE_MESH = "mepool01.msh";
static const char *const kBASE_MATERIAL = "mepool01_pluto.material";
static const char *const kBASE_ODF = "tepool01";

// The plate's material for a texture: "vrvpool_" + 6 hex digits of the
// texture's stem + ".material", as long as the stock name.
inline std::string MaterialName(const std::string &texture)
{
	std::uint32_t hash = 2166136261u;
	for(char c : Stem(texture)) { hash ^= static_cast<unsigned char>(c); hash *= 16777619u; }
	char name[32];
	std::snprintf(name, sizeof(name), "vrvpool_%06x.material", static_cast<unsigned>(hash & 0xffffffu));
	return name;
}

// The game's texture file for a world's tile name: the file name without its
// folder, with .dds for the .tga/.pic the world names ("mire2.tga" ->
// "mire2.dds"); maps kept as baked DDS.
inline std::string DdsName(const std::string &texture)
{
	size_t at = texture.find_last_of("/\\");
	std::string name = at == std::string::npos ? texture : texture.substr(at + 1);
	at = name.find_last_of('.');
	if(at != std::string::npos) name.erase(at);
	return name.empty() ? name : name + ".dds";
}
// "mire2.dds" -> "mire2_n.dds" (n normal, s specular, e glow).
inline std::string MapName(const std::string &dds, char kind)
{
	const size_t dot = dds.find_last_of('.');
	return dot == std::string::npos ? std::string() : dds.substr(0, dot) + "_" + kind + dds.substr(dot);
}

// The stock pool's model with its plate on the new material, or nothing when
// the model is not the one this was made for (the magic, the size after the
// header, the plate material at least once with its length in front).
inline std::string Mesh(const std::string &base, const std::string &material)
{
	const size_t chars = std::strlen(kBASE_MATERIAL);
	if(material.size() != chars || base.size() < 64 || base.compare(0, 4, "DOCB") != 0) return std::string();
	std::uint32_t rest = 0;
	std::memcpy(&rest, base.data() + 48, 4);
	if(rest != base.size() - 52) return std::string();
	std::string old(2, '\0');
	old[0] = static_cast<char>(chars + 1);
	old += kBASE_MATERIAL;
	old += '\0';
	std::string replaced(2, '\0');
	replaced[0] = static_cast<char>(chars + 1);
	replaced += material;
	replaced += '\0';
	std::string mesh = base;
	int count = 0;
	for(size_t at = mesh.find(old); at != std::string::npos; at = mesh.find(old, at + old.size()))
	{
		mesh.replace(at, old.size(), replaced);
		++count;
	}
	return count ? mesh : std::string();
}

// The plate's material: the stock plate's colours with the tile's texture
// and whichever of its normal, specular and glow maps the game has.
inline std::string Material(const std::string &dds, bool normal, bool specular, bool glow)
{
	std::string text = "[solid]\r\n"
		"diffuse = 0.700000  0.700000  0.700000  1.000000\r\n"
		"specular = 0.040000  0.038401  0.038400  1.000000\r\n"
		"specularPower = 1024.000000\r\n"
		"emissive = 0.000000  0.000000  0.000000  1.000000\r\n"
		"ambient = 0.000000  0.000000  0.000000  1.000000\r\n"
		"\r\n"
		"[texture]\r\n"
		"diffuse = " + dds + "\r\n";
	if(normal) text += "normal = " + MapName(dds, 'n') + "\r\n";
	if(specular) text += "specular = " + MapName(dds, 's') + "\r\n";
	if(glow) text += "emissive = " + MapName(dds, 'e') + "\r\n";
	return text;
}

// The pool's ODF: the stock Biometal Pool (mepool01.odf, over tepool01) on
// its own model. Everything else - deposit, swirl, tunnels - is tepool01's.
inline std::string Odf(const std::string &texture, const std::string &map)
{
	const std::string name = Name(texture);
	return "// VRV Map Creator pool " + name + " from " + map + ": the stock Biometal Pool with the ground of " + texture + "\r\n"
		"[GameObjectClass]\r\n"
		"geometryName = \"" + name + ".fbx\"\r\n"
		"classLabel = \"" + kBASE_ODF + "\"\r\n"
		"unitName = \"Biometal Pool\"\r\n"
		"\r\n"
		"[BuildingClass]\r\n"
		"\r\n"
		"[DepositClass]\r\n";
}

} }
