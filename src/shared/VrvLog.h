#ifndef VRV_LOG_H__
#define VRV_LOG_H__

// Appends one line to VRV.log in the game's output folder
// (My Games\Battlezone Combat Commander[\<profile>]). The file is started
// fresh the first time a DLL writes to it after loading.
//
// Local file output only: safe to call from lockstep code, but never let
// game state depend on it.
void VrvLog(const char *format, ...);

#endif // VRV_LOG_H__
