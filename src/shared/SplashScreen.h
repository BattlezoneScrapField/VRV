#ifndef VRV_SPLASH_SCREEN_H__
#define VRV_SPLASH_SCREEN_H__

#include <memory>
#include <string>
#include <thread>

// The picture of the next load. While a mission loads, the game shows
// intro.dds, the first one its file system finds: the profile's addon folder
// comes before the Workshop item (Mod.cfg). It reads that file again at every
// load (a startup load showed the old picture, the next load the one written
// during the startup), so VRV puts a new one there at the game's startup
// (MapPreparation.cpp) and at every game start (WorkshopBootstrap.cpp): one
// of VRV's splash screens (vrv_splash01.jpg and on, in the item's Splash
// folder) as the BC7 DDS addon\Splash\intro.dds and its copy in
// addon\VRV Splash\intro.dds, chosen at random and never the one shown last.
// Both are written because the engine searches the addon folder recursively
// and takes the plain Splash one: writing only VRV Splash hid every rotation
// (T-377). The menu's short trips keep the picture: the game a trip starts
// loads under the trip's own. The item itself ships no intro.dds. A local
// file only: nothing of the mission depends on it.
//
// The JPEG is read at once (the game's file system belongs to the mission's
// thread); decoding, encoding and writing run on a thread of their own, behind
// the caller's work, until Finish() or the destructor, which log its line:
// the DLL never unloads under that thread.
class SplashRotation
{
public:
	SplashRotation();
	~SplashRotation();
	void Finish();
	SplashRotation(const SplashRotation &) = delete;
	SplashRotation &operator=(const SplashRotation &) = delete;

private:
	std::thread m_Worker;
	std::shared_ptr<std::string> m_Note;
};

#endif
