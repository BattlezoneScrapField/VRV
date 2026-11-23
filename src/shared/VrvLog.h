#ifndef VRV_LOG_H__
#define VRV_LOG_H__

#include <sal.h>

// Appends one line to VRV.log in the VRV profile folder (ProfilePath.h:
// My Games\Battlezone Combat Commander\VRV). The file is started
// fresh the first time a DLL writes to it after loading, after archiving its
// previous contents. Nine timestamped archives plus VRV.log are retained.
// SRC-842: a session that would grow the file past four megabytes has it
// archived and restarted, so the log stays bounded without losing history.
//
// Local file output only: safe to call from lockstep code, but never let
// game state depend on it.
// The format is checked as printf's (cl /analyze).
void VrvLog(_Printf_format_string_ const char *format, ...);

#endif // VRV_LOG_H__
