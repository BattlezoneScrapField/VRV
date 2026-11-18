# Native production progress in public185

The command-row indicator reads simulation-owned production state. It does
not estimate elapsed wall-clock time or write to a native build queue.

Carrier: the recorded decrypted public **2.0.185** capture described in
[binary carriers](BINARY-CARRIERS.md), SHA256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
All addresses below are RVAs. The observations are static instruction and
data evidence; they do not establish current gameplay acceptance.

## Producer state

The native `GetBuildClass` export at `0xd221d` resolves its object and reads
its class tag at `object->class(+0x478)->tag(+0x20)`. It recognizes these
production types:

| Tag | Producer | Current recipe | Active byte | Elapsed float |
| --- | --- | --- | --- | --- |
| `FACT`, `RCYC` | Factory, Recycler | deque `+0x86c`, count `+0x87c` | `+0x888` | `+0x880` |
| `ARMR` | Armory | deque `+0x860`, count `+0x870` | `+0x878` | `+0x874` |
| `CNST` | hover Constructor | class pointer `+0x934` | `+0x949` | `+0x954` |
| `CNTT` | tracked Constructor | class pointer `+0xa04` | `+0xa19` | `+0xa24` |

The duration is float `+0x670` on the current recipe class. Factory update
`0x14c97f` increments elapsed by simulation dt, compares it with duration,
and divides the two at `0x14ca27` before publishing group-panel progress
through `0x1a4e4f`. Constructor `0x138a2e` and tracked Constructor `0xb8b39`
use the same quotient at `0x138abf` and `0xb8bca`.

Armory update `0x12b13d` increments `+0x874` by simulation dt and compares it
with the deque-front recipe's duration. Its serializer calls this field
`buildDoneTime`; the incrementing instructions show that it is elapsed time.
Its native start and cancellation paths set/clear active `+0x878`, and
cancellation clears both the queue and elapsed time.

The deque front routine at `0x107fc` reads the proxy at deque `+0`, its
owner pointer at proxy `+0`, the block-map pointer at owner `+4`, and the
block-map size at owner `+8`. Deque `+0xc` is the first element offset. Map
index is `(offset >> 2) & (mapSize - 1)`; the element in that block is
`offset & 3`. Each element is a recipe-class pointer.

`EngineBuildProgress.h` verifies the supported native instruction bytes,
requires an active build and a readable valid recipe, rejects nonfinite or
invalid times, and clamps the quotient to the displayed range.

## Item-row identity

The class-build menu updater at `0x19bd7e` writes eleven records at image
`+0x827770`, with stride `0x84`. Record `+0x6c` is the actual recipe pointer;
values below `0x37` represent ordinary commands instead. Class-build records
set `+0x70` to zero. Their `+0x74` producer-handle field is also explicitly
zero, so the selected producer must be supplied independently.

The initializer at `0x19e38f..0x19e51c` formats row names with bytes at image
`+0x39a250`: `~1234567890`. Numeric key K uses record K; key zero uses
record ten. Matching the actual recipe pointer, or the same native class tag
and source ODF, avoids localized-name collisions and gives Service Pod
construction the same path as other items.

Read-only observation of the owner's running public185 match on 2026-11-08
found an automatic Service Pod build using `apserv_vsr`, while the native
menu held `apserv_vsr:1`. These were different class pointers with the same
tag and the same source filename, `apserv_vsr.odf`, in the 64-byte buffer at
class `+0x60`; `ivscav_vsr:1` was also present in the menu. Pointer-only
matching therefore hid automatic production. The reader accepts a bounded,
nonempty, terminated `.odf` filename match with the same class tag, and keeps
the actual queued recipe's elapsed time and duration. It never estimates
production from the menu copy's duration.

The sixth label also has the tactical-caption render guard. The progress
renderer attaches to its inner render table, and the caption guard admits
only the explicitly registered progress renderer as a delegate. Both retain
native rendering when refreshed or removed in either installation order.

The native class-build updater hides the original per-row hull and ammo
controls at `0x19bdfe..0x19be0c`. Those variables are not build progress.

## Tests and limits

`tools/Test-EngineBuildProgress.ps1` executes the reader in Debug and
production Release against a relocated isolated engine image. The actual
native `GetObjectBySeqNo` body runs with its object-registry boundary isolated.
Tests cover all five tags, deque wrap, all ten numeric rows, exact recipe
matching, inactive/cancelled production, stable paused progress, invalid times,
unreadable pointers and changed native signatures. Object bytes must remain
unchanged after observation.

Regression cases cover native class copies for all five producer tags and
all ten numeric rows, case-insensitive ODF identity, invalid/different source
names and class tags, and the caption/progress guard installation orders.

Rendering fixtures, compiled mission DLLs and an actual in-game visual verdict
are separate checks. A stable value in an isolated fixture does not prove how
a live no-power pause or a third-party HUD appears in the game.
