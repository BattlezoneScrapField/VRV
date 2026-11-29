#ifndef VRV_SPLASH_SCREEN_H__
#define VRV_SPLASH_SCREEN_H__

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
// Snapshot the JPEG on the game thread. A low-priority worker owns the
// snapshot and its module reference until it has atomically replaced the
// pictures. A quick next load can keep using the last completed picture.
void QueueSplashRotation();

#endif
