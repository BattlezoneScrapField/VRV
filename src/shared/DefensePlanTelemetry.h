#pragma once
// Audit XI P1-05: bounded telemetry from the defense planning cache. The
// flight recorder reads the most recent top-level decision durations without
// pulling the whole UnitDefense class into the UI translation unit.

// Copies up to `capacity` recent top-level defense plan durations in
// microseconds, newest first. Returns the number copied (0..capacity).
// A global name on purpose: the defense differential fixture includes
// UnitDefense.cpp inside an anonymous namespace, where a qualified
// vrv::defense definition would be illegal.
int VrvRecentPlanDurations(unsigned long long *outUs, int capacity);
