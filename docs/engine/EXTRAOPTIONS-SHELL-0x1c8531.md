# pzshell extra-options screen loader — format pair, FFA/teamplay selectors and window walks: `0x1c8531`

The [coverage ledger](COVERAGE.md) ranks this body in its gap: it carries no `__FILE__`
literal of its own and no module-binding string, so attribution does not place it and its
evidence is numeric. The role is fixed by the shell screen names it formats and the
window-name tables it walks: it is the pzshell multiplayer **extra-options shell-path UI
loader**. The body aborts unless the shell is in the extra-options context, formats the
`bzshell_multi_%s.cfg` / `bzshell_multi_client_%s.cfg` and `bzshell_multi_%s` /
`bzshell_multi_client_%s` literal pairs by the two client/serving-side gate bytes, loads the
screen through `multip_extra.tga`, resolves the `ExtraOptions` group by dotted settings name,
toggles the `OnlyInFFA` / `OnlyInTeamplay` selector windows by the mode byte, then walks four
style families and the vehicle-list table of `ExtraOptions1..8` and stores the resolved
records into the settings store.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x1c8531.txt` (540 lines),
census record at `evidence/deep/coverage/scout-t75-0x1c8531.json`.
Regenerate both with `python evidence/deep/coverage/scout-t75-capture.py`; the script
re-derives the dispatcher arm, the format literals, the group name, the 32 style slots, the
vehicle slots, the mode gates and every helper call quoted below, so a wrong identification
fails there rather than only in prose.

<!-- procedure-contracts: 0x1c8531 -->

## Contract

#### `0x1c8531` — extra-options shell-path UI loader (1,724 bytes)

Inventory name `FUN_00fa8531`; body SHA-256
`93eee57f596a8844e4faa28979fb3182e3fa4e51bc977a75c672dc4340f40f13`; 540 decoded instructions
over 1,724 bytes (every byte decodes — no undecoded remainder); 107 `call` instructions, 71 of
them direct over 15 distinct targets and 36 indirect; 68 conditional jumps, 2 direct jumps and
one bare `ret`. The frame is `push ebp; mov ebp, esp; and esp, 0xfffffff8; sub esp, 0x41c`,
with the stack cookie from `0x123c034` stored at `[esp+0x418]` and tested by
`__security_check_cookie` (`0x724c` → VA `0xe52e4c`) before `ret`. The body is not a vtable
slot: no dword in the image equals its VA, and the linear sweep finds one direct `call` to it
(reported by address only — the caller itself is not an inventoried procedure).

**Reachability (pinned).** The pzshell command-hash dispatcher compares `esi` against
`0x9e8a9950` at `0x1c7c4e` and jumps through `je 0x1c7d1b`; the site `0x1c7d1b` is
`call 0x1c8531` followed by `jmp 0x1c8085` (the dispatcher join). Over .text as raw bytes, that
`0x1c7c54 → 0x1c7d1b` edge is the *only* rel32 conditional branch that targets this body, and
the sweep's call-target map agrees (one caller). The same hash-switch block compares five
sibling hashes (`0x8aa811cf`, `0x8c9fe44b`, `0xa295e110`, `0xa67172f8`, `0xaeab25a9`) whose
arms call sibling screens or services, so `0x9e8a9950` is the extra-options arm of the hashed
pzshell command set; the literal that hashes to it is not recoverable from this capture.

**Context gate.** The body reads `[0x123da00]` (indexed slot) and the per-slot byte at
`[0x129aa54 + slice*0xf70 + 0xc]` against 1, then requires `byte [0x129a98c] != 0` and
`byte [0xb673b30] != 0`; any miss leaves through the shared exit `0x1c8bd8`. With the gate
passed it formats one literal of the pair at `0x11b08ec` (`bzshell_multi_%s.cfg`) or `0x11b0904`
(`bzshell_multi_client_%s.cfg`) — chosen by `byte [0x129aa0d] == 0` (`cmove` at `0x1c85a3`) —
together with the selector byte `0xb673b30` into a frame buffer via `FUN_00df0844`
(`0x1c85ad`), hands the buffer to the filesystem probe `FUN_00e4502c` (`0x1c85ba`) and aborts
through the exit when the probe returns 0 (`0x1c85c2`). It then formats the no-extension pair
(`0x11b0920` / `0x11b0934`, same `0x129aa0d` selector) at `0x1c85e3` and — after the
per-flight byte `0xb673b09` is tested clear at `0x1c85eb` — resets every window object behind
`0x129a908`, `0x129a90c`, `0x129a92c`, `0x129a920`, `0x129a924`, `0x129a980`, `0x129a918`,
`0x129a910`, `0x129a8f8`, `0x129a8fc`, `0x129a8f0`, `0x129a8f4`, `0x129a8e8` and `0x129a96c`
with a `push 1; call [eax+0x38]` pass (`0x1c85f8`–`0x1c86a3`).

**Screen load (pinned).** `FUN_00f02af4` at `0x1c86ad` receives `ecx = 0x11b094c`
(`multip_extra.tga`) and `edx = 0`; the window factory pair `FUN_00efded8` (`0x1c86bc`) /
`FUN_00e50dd8` (`0x1c86c2`) then pushes the `[esp+0x28]` buffer. The settings lookup
`FUN_01106e78` at `0x1c86d2` resolves dotted name `ExtraOptions` (`0x1198810`) and immediately
issues one `call [eax+0x34]` (`0x1c86dc`) on the resolved object.

**FFA / teamplay selectors.** Eight further `FUN_01106e78` lookups resolve the dotted names at
`0x11b0960`…`0x11b0a1c`: `ExtraOptions.OnlyInFFA`, `ExtraOptions.OnlyInTeamplay`,
`ExtraOptions2.OnlyInFFA`, … `ExtraOptions4.OnlyInTeamplay` (slot 1 is unnumbered —
`ExtraOptions`, not `ExtraOptions1`). The resolved pointers are kept on the frame and in
`ebx`/`edi`/`esi`. The mode byte `0x129aa29` (`cmp` at `0x1c874f`) selects which set receives
the show-style `call [eax+0x38]` and which the other-variant `call [eax+0x34]` — one mapping
for `0x1c875a`…`0x1c87cb`, the inverted mapping for `0x1c87d0`…`0x1c883f`. Both virtual slots
are read through the objects' own vtables, so these bytes pin the *selection*, not which slot
name means show or hide.

**Style walks.** Four families of eight dotted window names, resolved by the hash-keyed
window/class query `FUN_010f8e2d` (32 calls, `0x1c8842`…`0x1c8a35`): the first non-null match
of a family is pushed to the per-family applier `FUN_00fc9119` with the family's own slot —
`RecyListWindow.RecyList` (`0x11b0a3c`…`0x11b0b54`, slot `0x160c7ec`, extra `[0xb673b2c]`),
`AIPListWindow.AIPList` (`0x11b0b7c`…`0x11b0c78`, slot `0x160db68`, extra `0`),
`STCTFListWindow.STCTFList` (`0x11b0c9c`…`0x11b0db4`, slot `0x16adca8`, extra `0`),
`AnimalListWindow.AnimalList` (`0x11b0ddc`…`0x11b0f10`, slot `0x160db7c`, extra `0`); every
member carries the `ExtraOptions2..8` prefix except family slot 1, which is unnumbered.

**Vehicle list and settings writes.** The eight `ExtraOptions…VehicleList` names
(`0x11b05d4`, `0x11b05f0`, `0x11b060c`, `0x11b0628`, `0x11b0644`, `0x11b0660`, `0x11b0f3c`,
`0x11b0f58`) go through `FUN_01103fb4` (`0x1c8a3a`…`0x1c8acf`), first non-null kept in `edi`.
The tail then runs the client-gate branch (`byte [0x129aa0d]` at `0x1c8ae9`): on either side
it issues `push 1; call [eax+0x38]` and `call [eax+0x34]` on the retained vehicle object and
the `[0x129a980]`/`[0x129a91c]` window pair, resolves keyed records through `FUN_0111344a`
(`0x1c8b17`, `0x1c8b39`, `0x1c8b7d`, `0x1c8b96`) and writes them back with `FUN_01114225`
(three calls, including the `[0x129b32c]`/`[0x129b92c]` keyed pair with the `not eax`
complement argument at `0x1c8b06`), reads the same key back through `FUN_0111426b`
(`0x1c8b85`), and walks the `[esi*4 + 0x129a720]` key array with `edi` halving per step
(`0x1c8b71`…`0x1c8bac`) against the `[0x160d154]` length. `FUN_00fa64cb` (`0x1c8b2d`,
`0x1c8bbe`) applies the shell-window option on `[0x160d150]` twice. The tail passes through
the adjacent one-byte helper boundary `0x1c8bed` (`call 0x1c8bed` at `0x1c8bd3`), the cookie
check, and `ret`.

**What the bytes do not settle.** The dispatcher arm's literal (what command string hashes to
`0x9e8a9950`) is not recoverable; the arm is pinned by its compare/site bytes. Which of the
`[eax+0x38]` / `[eax+0x34]` slots means show or hide is not stated by the bytes, for either
the mode-byte selector or the tail; the mapping inversion is pinned. The four `FUN_00fc9119`
slot addresses (`0x160c7ec`, `0x160db68`, `0x16adca8`, `0x160db7c`) and the `[0xb673b2c]`
extra dword are consumed here, not defined. The settings-store write targets
(`[0x129b92c]`, `[0x129b32c]`, the `0x129a720` key array) are consumed as keyed records
through `FUN_0111344a`; nothing here checks their shape beyond the get/set pair.

## Bound addresses

| VA | role |
|---|---|
| `0xfa8531` | entry; reached only from the dispatcher `call` site `0x1c7d1b` |
| `0xfa8594`, `0x1c85a3` | `bzshell_multi(_client)_%s.cfg` pair select — `cmove eax, ecx` on `byte [0x129aa0d]` |
| `0xfa8587` | extra-options context gate — `byte [0xb673b30] != 0` or exit `0x1c8bd8` |
| `0xfa858d` | per-slice test `[0x129aa54 + slot*0xf70 + 0xc]` against 1 |
| `0xfa85ad` | `FUN_00df0844` — format the literal + `0xb673b30` into the frame buffer |
| `0xfa85ba`, `0xfa85c2` | `FUN_00e4502c` filesystem probe and its abort |
| `0xfa85e3` | `FUN_00df0844` — second format (no-extension pair) |
| `0xfa85eb` | per-flight gate — `byte [0xb673b09]` clear to continue |
| `0x1c85f8`–`0x1c86a3` | `push 1; call [eax+0x38]` reset pass over the 14 window globals |
| `0xfa86ad` | `FUN_00f02af4` — screen load with `0x11b094c` `multip_extra.tga` |
| `0xfa86bc`, `0xfa86c2` | `FUN_00efded8` / `FUN_00e50dd8` — window factory pair |
| `0xfa86d2`, `0x1c86dc` | `FUN_01106e78` `ExtraOptions` lookup and its `call [eax+0x34]` |
| `0x1c86e5`–`0x1c874a` | the eight `OnlyInFFA` / `OnlyInTeamplay` lookups |
| `0xfa874f` | `cmp byte [0x129aa29], 0` — FFA/teamplay selector |
| `0x1c875a`–`0x1c883f` | the two inverted show/hide variants over the resolved selectors |
| `0x1c8842`–`0x1c8a35` | four × `FUN_010f8e2d` style-family walks + `FUN_00fc9119` appliers |
| `0x160c7ec`, `0x160db68`, `0x16adca8`, `0x160db7c` | per-family applier slots (`RecyList`, `AIPList`, `STCTFList`, `AnimalList`) |
| `0x1c8a3a`–`0x1c8acf` | `FUN_01103fb4` vehicle-list resolver walk |
| `0xfa8ae9` | `cmp byte [0x129aa0d], 0` — client-gate branch of the tail |
| `0x1c8b06` | `[0x129b32c]` complement (`not eax`) and `[0x129b92c]` keyed pair |
| `0x1c8b17`, `0x1c8b39`, `0x1c8b7d`, `0x1c8b96` | `FUN_0111344a` keyed-record resolves |
| `0x1c8b1f`, `0x1c8b41`, `0x1c8b9e` | `FUN_01114225` settings writes |
| `0x1c8b85` | `FUN_0111426b` settings read |
| `0x1c8b71`–`0x1c8bac` | the `0x129a720` key-array walk (`[0x160d154]` length) |
| `0x1c8b2d`, `0x1c8bbe` | `FUN_00fa64cb` on `[0x160d150]` — shell-window option applier |
| `0x1c8bd3`, `0x1c8be4`, `0x1c8bec` | `call 0x1c8bed`, cookie check, `ret` |
| `0x1c7c4e`, `0x1c7c54`, `0x1c7d1b`, `0x1c8085` | dispatcher arm `cmp esi, 0x9e8a9950`, `je`, `call` site, join |
| `0x11b08ec`, `0x11b0904`, `0x11b0920`, `0x11b0934` | the four `bzshell_multi…` format literals |
| `0x1198810` | `ExtraOptions` group name |
| `0x11b0960`–`0x11b0a1c` | the eight `ExtraOptions…OnlyInFFA/OnlyInTeamplay` selectors |
| `0x11b094c` | `multip_extra.tga` |
| `0x11b0a3c`–`0x11b0b54`, `0x11b0b7c`–`0x11b0c78`, `0x11b0c9c`–`0x11b0db4`, `0x11b0ddc`–`0x11b0f10` | the 32 style-family slots |
| `0x11b05d4`–`0x11b0660`, `0x11b0f3c`, `0x11b0f58` | the eight `VehicleList` slots |
| `0x129aa29` | FFA/teamplay mode byte |
| `0x129aa0d`, `0xb673b30`, `0xb673b09` | client-slice / context / per-flight gate bytes |
| `0x129b32c`, `0x129b92c`, `0x129a720`, `0x160d154`, `0x160d150` | keyed-record write targets and option applier object |

## Regenerate

```
python evidence/deep/coverage/scout-t75-capture.py
python tools/coverage_ledger.py
```
