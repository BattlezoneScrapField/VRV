# Independent Killfeed row width, 2026-11-14

The owner's screenshots show large black areas beside short kill entries,
especially when one row has a long killer name and another has a long victim
name. With AutoFit enabled, Render combined the maximum killer length over
all visible entries with the maximum victim length over those entries. That
synthetic pair could be wider than every actual row; its background and name
allocation were then used by all rows.

Each AutoFit entry now uses its own killer/victim text, including its combo
prefix and result suffix, to select an existing background/outline width.
Its row leaf moves to the chosen screen anchor. The native configuration,
icons and text controls are reused; appearing/expiring entries do not execute
new configuration files. Reduced-motion entries also receive the correct leaf
position. Own-kill outlines and unary bailout/death rows use that entry's fit.

The production host regression recreates mirrored long/short actor names and
a short Tank/Pilot row, at HUD scales 1 and 2, feed scale 150%, both screen
anchors and reduced motion. It checks each selected background, physical
position, independent width and absence of additional configuration execution.
The test's SetPosition stand-in now accepts the actual adapter's signed
-32768..32768 pixel range instead of incorrectly refusing negative positions.

Evidence is `.temp/killfeed-spacing-20261114` in the parent workspace:
the original screenshots, source preimages, `host-final.log` (26934 host
checks per configuration) and `host-preimage.log`. The same host fixture fails
the old source on the per-entry background assertion. The full Killfeed suite
and the combined seven-script suite passed in Debug/Release. Native rendering
in a newly loaded gameplay DLL awaits the owner's next launch.
