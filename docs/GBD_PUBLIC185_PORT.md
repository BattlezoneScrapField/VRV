# Public185 map serialization compatibility report

Some maps saved by a later executable cannot be loaded by public BZCC
2.0.185, even when both files report BZN version 1196. The observed failure
occurs while loading objects, before the mission DLL is loaded. Rebuilding
the DLL or resolving its engine imports cannot repair that earlier failure.

## Reproduction and first mismatch

The target is Steam **Default Public Version**, executable 2.0.185, PE timestamp `5cd3ca32`,
image size `0a997000`. An unmodified owned `braveliltoaster.bzn` loads terrain
at 2048 by 2048 metres, origin (-1024,-1024), then reports
`SAVEGAME CORRUPT AT OFFSET 411` and `Unable to load braveliltoaster.bzn`.
Its header is version 1196, saveType 0, binarySave true.

The newer Craft map prefix is:

```text
abandoned, curAmmo, maxAmmo, addAmmo, curPilot,
ejectRatio, illumination, euler, name, ...
```

The measured public185 reader consumes `illumination` immediately after
`curPilot`; it does not consume `ejectRatio`. Binary float records occupy
seven bytes: type 5, little-endian payload size 4, four payload bytes. The
extra record shifts subsequent reads until the reader expects a vector and
finds a float. The first reported error is therefore later than the extra
field's location. Changing the numeric version header alone does not fix it.

Removing only that named record from an isolated binary copy makes all ten
owned maps load in public185. The same edit works in an ASCII copy. The
converter verifies the object identity, Craft prefix, seven/eight float
records and following three vector records before changing anything.

## A second, independent extension

The dependency maps `admemvolcvsr.bzn` and `vsrterrace2.bzn` report version
1197. `STBolt.bzn` reports version 1200 and is ASCII. They contain a common
object field between the following records:

```text
saveFlags, isVisible, isDamped, EffectsMask, isSeen, groupNumber, ...
```

Public185 reads `EffectsMask` immediately after `isVisible`. Removing just
`ejectRatio` moves the first binary errors to offsets 468/469; removing the
reviewed `isDamped` record as well lets the loader finish object loading.
The binary mask record occupies five bytes: type 3, payload size 2, two mask
bytes. The inspected files include both zero and `ffff` masks. Those values
are retained in restoration metadata; removing a record is not equivalent
to implementing later engine damping behavior.

## Conversion and preservation

`tools/bzn_compat.py` is an independent, standard-library-only converter.
It changes reviewed fields and leaves terrain, transforms, paths, object
identifiers, mission DLL names and every unrelated byte untouched. Every
conversion records input/output SHA-256, sizes, field positions, identities
and removed bytes in a JSON sidecar. Restoration requires the matching output
hash and reconstructs the exact original bytes, including float bit patterns
and original ASCII spelling/newlines. Unknown shapes and save-game files are
rejected instead of patched by byte-pattern guesses.

The native Workshop builder converts the ten owned maps at build time and
packages the matching restoration proofs. Source maps and subscribed files
remain unchanged. All clients must use identical converted map bytes.

Third-party maps remain in their installed dependencies. A compatible local
override can be generated for testing; it is not redistributed as VRV-owned
geometry. General first-load conversion still needs an entry before the
engine's object reader, or compatible upstream map files. A mission callback
installed after the object-read failure cannot provide that entry.

For an engine-side fix, each serialized extension needs an unambiguous format
boundary and a matching read path. A new field under a previously used version
number makes that boundary ambiguous. Optional named-field handling in ASCII
and explicit version/layout gating in binary would avoid consuming the wrong
record type. This recommendation follows the observed read sequence, without
asserting when or why the upstream source changed.

## DLL port is a separate boundary

VRV provides its own public185 adapters for missing SDK calls and event hooks.
They are gated by the measured image identity and reviewed instruction bytes.
Damage, bullet, pickup and chat observers preserve registers, flags and FP
state; callback subscriptions are restored on saved-game/network Load. Native
input bool results are consumed in AL and tested under production optimization.
The public chat packet has no send-turn field; enabled VRV diagnostic probes
carry that turn in their own message envelope. Ordinary remote chat reports an
unknown sender turn rather than inventing one from local receipt time.

Successful DLL builds/import audits, synthetic ABI fixtures, map loads and
two-client gameplay are recorded as different verdicts.

## Preparing dependency maps before their first load

The normal mission DLL is opened after map objects, so its InitialSetup cannot
repair an incompatible map's first load. VRV now starts an independently
generated zero-object preparation mission. Its small `VrvPrepare.dll` reads
the installed maps through the engine VFS, converts reviewed extension records
into a private leased overlay and returns to the native menu. The item contains
the empty mission and converter code; dependency geometry remains installed
locally and is never bundled into the item.

A separate ready stream precedes the fallback initializer, preventing a failed
conversion from creating a repeated startup loop. Missing embedded filename and
terrain companions are aliased only when absent, using unchanged source bytes.
The `vsrIX7Forts` failure required terrain companions as well as its BZN alias.

All 190 catalogue entries reached the actual 185 engine's MISSION state.
The three newer dependency maps and the renamed IX7Forts map also passed
startup-to-first-map tests in one process, with corruption errors treated as
failures. The native converter matches the Python converter byte for byte on
the newer dependency inputs. These facts do not establish full IA/MPI gameplay
or implementation of a newer engine's damping behavior.
