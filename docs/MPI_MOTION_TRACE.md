# MPI Hunt and formation diagnostics

The local T306 motion test observes the delay before Hunt starts and the small
movement corrections reported while units form Group formations. It does not
change the controller, command frequency, formation spacing or network input.

The marker `addon/vrv_motion_trace.enable.txt` in the VRV profile enables the
observer at the next mission initialization. Without it the observer does not
sample units or write diagnostics. The local test profile has this marker;
ordinary Workshop packages do not contain it. Remove it before a subsequent
mission to disable capture. Existing running sessions are left untouched.

Use the local `vrv_latest_start_mpi.bat`, select several combat units, choose
Group and give Hunt. Allow the formation and the small jumps to occur for
roughly a minute, then close the game. The lines are in the profile's
`VRV.log`. Read/copy that file only after the game is closed. The local MPI
launcher preserves the prior motion capture and its JSON report in
`dist/diagnostics` before starting another session. It does not publish them.
You can also run `tools/Save-MotionTrace.ps1` after closing the game.

`tools/Read-MotionTrace.ps1 -LogPath <closed log> -AsJson` produces a summary:

* `Requests`: capture-to-application queue time, total application time and
  time to the first issued order. Nonzero request IDs follow the local
  sole-host queue from a visual callback into world zero. Native synchronized
  Hunt adoption has its own `native_adopt` record. Missing stages remain
  unknown. `ui_key` is the DLL's receipt of its script event, not the physical
  keyboard timestamp; mouse/native routes need not produce it.
* `UnitOrders`: issued orders and their changed destinations for each stable
  unit sequence. Mode 1 is Group. A one-second Go To cadence by itself does
  not establish overload. The log distinguishes the actual controller-issued
  order from the command and destination observed in native state.
* `world_delta`: positions, velocities, commands, targets and destinations
  from the same native turn in authority world 0 and visual world 1 or 2.
  This is a disagreement signal, not proof of its cause. No worlds are
  switched to obtain samples; the existing native world boundary is reused.
* `display_delta`: displacement at a display-world change, allowing for the
  old velocity and at most two turns of elapsed simulation. Acceleration,
  collisions and incomplete observations can also contribute to this value.
* `PhaseTiming`: local elapsed time in mission, orders, Hunt start, Hunt
  update and native world features. Phases overlap; do not add their totals.
  Diagnostic file-write time is reported separately.
* `ui_gap`: a delay of more than 150 ms between active gameplay UI timer
  callbacks, whose requested interval is 30 ms. This is not a direct FPS or
  frame-time measurement. Menu/inactive intervals reset the baseline.

Every record has local monotonic milliseconds from the UTC-stamped capture
header. Controller turns and native simulation turns are separate clocks.
Compare native samples only by matching native turn and unit sequence.
Different world-local handles are expected for the same unit.

The observer tracks at most 16 accepted Hunt units, retains 64 turns per world
and unit, buffers 128 events, and writes at most 4096 event records plus 900
two-second batches (about 30 minutes). World disagreement events are limited
to one per unit/world per second. It then disables itself until a new capture.
Dropped/over-cap observations are counted; their absence proves nothing.
Simulation/UI producers never wait for the collector lock, allocate a new
buffer or perform diagnostic file I/O. One batch append occurs after the
mission callback; the cost of that append is measured too.

`Test-MotionTrace.ps1` executes the collector and SDK adapter with fixed clocks
and world handles. `Test-Hunt.ps1` compares the complete native order sequence
and saved Hunt bytes with diagnostics enabled/disabled. These tests and a
sole-host engine observation do not prove two-client behavior or fix the
reported delay and movement jitter.
