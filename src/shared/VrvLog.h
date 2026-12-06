#ifndef VRV_LOG_H__
#define VRV_LOG_H__

#include <sal.h>
#include <cstdint>

// Appends one line to VRV.log in the VRV profile folder (ProfilePath.h:
// My Games\Battlezone Combat Commander\VRV). The file is started
// fresh the first time a DLL writes to it after loading, after archiving its
// previous contents. Nine timestamped archives plus VRV.log are retained.
// SRC-842: a session that would grow the file past four megabytes has it
// archived and restarted, so the log stays bounded without losing history.
//
// P1-07: Supports bounded asynchronous logging (enabled during active missions
// via VrvLogSetAsync(true)) with background batched WriteFile, off-thread
// rotation/archiving/pruning, explicit dropped-message accounting, and
// crash-safe synchronous critical-event writes (VrvLogCritical / VrvLogFlush).
//
// Local file output only: safe to call from lockstep code, but never let
// game state depend on it.
// The format is checked as printf's (cl /analyze).
void VrvLog(_Printf_format_string_ const char *format, ...);

// Crash-safe critical event log: flushes pending async messages, writes
// synchronously, and flushes OS buffers so fatal diagnostics are never lost.
void VrvLogCritical(_Printf_format_string_ const char *format, ...);

// Enable/disable bounded asynchronous background writer (flushes when disabling).
void VrvLogSetAsync(bool enabled);

// Wait until all currently queued async messages have been written to disk.
void VrvLogFlush();

struct VrvLogStats {
    std::uint64_t enqueued       = 0;
    std::uint64_t written        = 0;
    std::uint64_t dropped        = 0;
    std::uint64_t criticalWrites = 0;
    std::uint64_t writeBatches   = 0;
    std::uint64_t rotations      = 0;
    std::uint64_t formatTotalUs  = 0;
    std::uint64_t mutexWaitUs    = 0;
    std::uint64_t writeFileUs    = 0;
    std::uint64_t archivePruneUs = 0;
};

VrvLogStats VrvLogGetStats();
void VrvLogResetStats();

#endif // VRV_LOG_H__
