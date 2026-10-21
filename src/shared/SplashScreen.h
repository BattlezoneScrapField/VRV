#ifndef VRV_SPLASH_SCREEN_H__
#define VRV_SPLASH_SCREEN_H__

// The splash screen of the next game start. While it loads, the game shows
// intro.dds, the first one its file system finds: the profile's addon folder
// comes before the Workshop item (Mod.cfg). Each mission start puts one of
// VRV's splash screens (vrv_splash01.dds and on, in the item's Splash folder)
// there as addon\VRV Splash\intro.dds, chosen at random and never the one
// shown last. A local file only: nothing of the mission depends on it.
void RotateSplashScreen(void);

#endif
