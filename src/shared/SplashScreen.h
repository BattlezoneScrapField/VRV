#ifndef VRV_SPLASH_SCREEN_H__
#define VRV_SPLASH_SCREEN_H__

// The splash screen of the next game start. While it loads, the game shows
// intro.dds, the first one its file system finds: the profile's addon folder
// comes before the Workshop item (Mod.cfg). Each mission start makes one of
// VRV's splash screens (vrv_splash01.jpg and on, in the item's Splash folder)
// the BC7 DDS addon\Splash\intro.dds and its copy in addon\VRV Splash\intro.dds,
// chosen at random and never the one shown last. Both are written because the
// engine searches the addon folder recursively and takes the plain Splash one:
// writing only VRV Splash hid every rotation (T-377). The item itself ships no
// intro.dds. A local file only: nothing of the mission depends on it.
void RotateSplashScreen(void);

#endif
