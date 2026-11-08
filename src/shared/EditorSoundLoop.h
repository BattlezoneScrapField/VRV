#pragma once
// T-716: an invisible sound-loop spawner for the editor. The game's
// ObjectSpawn class (classLabel "objectspawn", datapak\spawn.odf) is hidden
// outside the editor's own view, can be walked through, and plays spawnSound
// each time it spawns spawnName after spawnDelay: a positional sound on a
// timer. This makes its ODF for a map and a sound file, with the numbers as
// keys: map_name and sound name the pair, interval (seconds), volume (0..100)
// and range (metres) keep the owner's settings. A second, short-lived object
// is the thing it spawns, so the interval repeats and nothing builds up in
// the world (maxHealth 1, lifeSpan 1: gone before the next one).
#include <cctype>
#include <cstdio>
#include <string>

namespace vrv { namespace editorsoundloop {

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
	return name.empty() ? std::string("loop") : name;
}
// "SoundLoop_<map>_<sound>": the map and the sound are in the name, so one
// map may carry several loops and two maps never share one.
inline std::string Name(const std::string &map, const std::string &sound)
{
	return "SoundLoop_" + Stem(map) + "_" + Stem(sound);
}
// The range the engine's ambient distance takes: a ratio of its 225 m.
inline std::string RangeRatio(int metres)
{
	if(metres < 1) metres = 1;
	if(metres > 225) metres = 225;
	char line[16];
	std::snprintf(line, sizeof(line), "%.2f", (float)metres / 225.0f);
	return line;
}
inline int Clamp(int value, int low, int high) { return value < low ? low : (value > high ? high : value); }

inline std::string Odf(const std::string &map, const std::string &sound, int interval, int volume, int range)
{
	interval = Clamp(interval, 1, 600);
	volume = Clamp(volume, 0, 100);
	range = Clamp(range, 1, 2000);
	const std::string name = Stem(sound);
	char nums[96];
	std::snprintf(nums, sizeof(nums), "spawnDelay = %d.0f\r\n", interval);
	return "// VRV sound loop for " + map + ": " + sound + "\r\n"
		"[GameObjectClass]\r\n"
		"geometryName = \"spawn01.xsi\"\r\n"
		"classLabel = \"objectspawn\"\r\n"
		"unitName = \"Sound loop: " + name + "\"\r\n"
		"scrapCost = 0\r\n"
		"scrapValue = 0\r\n"
		"maxHealth = 0\r\n"
		"maxAmmo = 0\r\n"
		"heatSignature = 0.0\r\n"
		"imageSignature = 0.0\r\n"
		"radarSignature = 0.0\r\n"
		"collisionRadius = 0.0\r\n"
		"canCollide = false\r\n"
		"canInteract = false\r\n"
		"canSelect = false\r\n"
		"canDetect = false\r\n"
		"soundAmbient = \"" + sound + "\"\r\n"
		"soundAmbientDist = " + RangeRatio(range) + "\r\n"
		"\r\n"
		"[ObjectSpawnClass]\r\n"
		"spawnName = \"vrv_sndpulse\"\r\n" + std::string(nums) +
		"spawnSound = \"" + sound + "\"\r\n"
		"\r\n"
		"[VRV]\r\n"
		"map_name = \"" + map + "\"\r\n"
		"sound = \"" + sound + "\"\r\n"
		"interval = " + std::to_string(interval) + "\r\n"
		"volume = " + std::to_string(volume) + "\r\n"
		"range = " + std::to_string(range) + "\r\n";
}

// What the spawner makes: invisible, dies in a second, so the interval
// repeats indefinitely without filling the world (T-683's 4096 objects).
inline std::string PulseOdf()
{
	return "// VRV sound loop pulse (made by the editor, T-716)\r\n"
		"[GameObjectClass]\r\n"
		"classLabel = \"spawn\"\r\n"
		"unitName = \"Sound loop pulse\"\r\n"
		"maxHealth = 1\r\n"
		"maxAmmo = 0\r\n"
		"heatSignature = 0.0\r\n"
		"imageSignature = 0.0\r\n"
		"radarSignature = 0.0\r\n"
		"collisionRadius = 0.0\r\n"
		"canCollide = false\r\n"
		"canInteract = false\r\n"
		"canSelect = false\r\n"
		"canDetect = false\r\n"
		"lifeSpan = 1.0\r\n";
}

} }
