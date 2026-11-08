#pragma once
// T-715: a pool object made from the tile the editor's Texture page has
// selected. The game's own pools are deposit objects (bz2r_res\worlds\
// eepool01.odf, baked\Worlds\Misc\Pools\*pool01.odf): classLabel "deposit",
// a pool mesh, and a [Render] block whose texture is the swirl drawn over
// the pool. This makes such an ODF for a terrain texture of the running map:
// the Texture page's tile slot (the stock editor.texture.index, 0..63) names
// a slot of the world's [Texture] section (TileTextureN = "x.tga"), and the
// file is Pool_<texture>.odf in the player's own VRV resources. Text only,
// no engine or file API, so the names and the ODF are testable.
#include <cctype>
#include <cstdio>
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

// A pool as the game's own: a deposit with the pool mesh, its swirl drawn
// with the chosen terrain texture. The costs and health are the stock pool's
// (a pool is scenery a scavenger deploys on, not a target worth shooting).
inline std::string Odf(const std::string &texture, const std::string &map)
{
	const std::string name = Name(texture);
	return "// VRV Map Creator pool " + name + " from " + map + "\r\n"
		"[GameObjectClass]\r\n"
		"geometryName = \"tepool01.fbx\"\r\n"
		"classLabel = \"deposit\"\r\n"
		"scrapCost = 0\r\n"
		"scrapValue = 0\r\n"
		"maxHealth = 20\r\n"
		"maxAmmo = 0\r\n"
		"unitName = \"Biometal Pool\"\r\n"
		"heatSignature = 0.0\r\n"
		"imageSignature = 0.0\r\n"
		"radarSignature = 0.0\r\n"
		"collisionRadius = 1.0\r\n"
		"AllowUndergroundSpawn = true\r\n"
		"hitType = \"G\"\r\n"
		"\r\n"
		"provideCount = 1\r\n"
		"provideName1 = \"biometal\"\r\n"
		"\r\n"
		"effectHard1 = \"hp_emit_1\"\r\n"
		"effectName1 = \"" + name + ".render\"\r\n"
		"\r\n"
		"[BuildingClass]\r\n"
		"tunnelCount = 1\r\n"
		"\r\n"
		"tunnel01X0 = 1\r\n"
		"tunnel01Z0 = 1\r\n"
		"tunnel01DX = 2\r\n"
		"tunnel01DZ = 2\r\n"
		"tunnel01Edge = \"tttt\"\r\n"
		"\r\n"
		"[DepositClass]\r\n"
		"\r\n"
		"[Render]\r\n"
		"renderBase = \"draw_twirl_trail\"\r\n"
		"textureName = \"" + texture + "\"\r\n"
		"textureBlend = \"one one modulate\"\r\n"
		"startColor = \"153 153 153 150\"\r\n"
		"finishColor = \"76 76 76 0\"\r\n"
		"startRadius = 5.5\r\n"
		"finishRadius = 8.0\r\n"
		"animateTime = 1.0\r\n"
		"emitDelay = 0.1\r\n"
		"emitVelocity = \"0.5 10.0 0.5\"\r\n"
		"emitVariance = \"10.0 1.0 10.0\"\r\n"
		"emitLife = 1.0\r\n";
}

} }
