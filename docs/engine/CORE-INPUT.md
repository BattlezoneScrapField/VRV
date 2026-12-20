# Input module contracts: the input-event name table and the gamekeys dispatcher

The [coverage ledger](COVERAGE.md) attributes a procedure to `input` when one of its instructions
references an `input` `__FILE__` string. The module has
**3 procedures / 2,900 bytes** and this page
contracts **all 3 / 2,900 bytes** of them, so the
module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| gamekeys.cpp | 1 | 2,646 |
| inputevent.cpp | 2 | 254 |

## `0x192e26` — the dispatch table

The dispatcher compares one argument against **37** constants and branches to
the case block listed beside each. Its frame is 2,472 bytes.

| compared constant | compare site | case block |
|---|---|---|
| `0x78dcea0c` | `0x192e52` | `0xf7323b` |
| `0x2ddd8652` | `0x192e65` | `0xf73078` |
| `0x12784f4a` | `0x192e78` | `0xf72f63` |
| `0x19782f0` | `0x192e83` | `0xf72f57` |
| `0x3456b5c` | `0x192e8e` | `0xf72ed1` |
| `0x6487230` | `0x192e95` | `0xf72eac` |
| `0x108a2f02` | `0x192eef` | `0xf73868` |
| `0x1438b189` | `0x192f6f` | `0xf7301d` |
| `0x15218c24` | `0x192f7a` | `0xf72fb6` |
| `0x1b5b0a92` | `0x192f83` | `0xf72f9a` |
| `0x2a047b3e` | `0x19300b` | `0xf73868` |
| `0x568502f3` | `0x193091` | `0xf73135` |
| `0x46943971` | `0x19309c` | `0xf7312b` |
| `0x4b3fa78b` | `0x1930a9` | `0xf73113` |
| `0x4cd80b04` | `0x1930b0` | `0xf730ea` |
| `0x53e87a11` | `0x1930d3` | `0xf73868` |
| `0x57e62aae` | `0x193195` | `0xf731e8` |
| `0x7338ade8` | `0x19319c` | `0xf731c4` |
| `0x77ec3ea0` | `0x1931d4` | `0xf73868` |
| `0xde653db9` | `0x19324f` | `0xf7363d` |
| `0xc7b79688` | `0x193262` | `0xf73336` |
| `0x80147e33` | `0x19326d` | `0xf7331b` |
| `0x8f78eb35` | `0x193278` | `0xf73302` |
| `0x93e9f4ef` | `0x193283` | `0xf732af` |
| `0xa0bb72a5` | `0x1932c9` | `0xf732da` |
| `0xd96cf832` | `0x193363` | `0xf735f7` |
| `0xd991ae39` | `0x19336e` | `0xf73547` |
| `0xdaa5320d` | `0x193379` | `0xf73437` |
| `0xdb3d7886` | `0x193396` | `0xf73868` |
| `0xe954518f` | `0x19367f` | `0xf73788` |
| `0xe00844b0` | `0x19368a` | `0xf736f4` |
| `0xe4acf7b3` | `0x193691` | `0xf736ca` |
| `0xe6650dd8` | `0x19369a` | `0xf736ae` |
| `0xe6ed4de5` | `0x193700` | `0xf73868` |
| `0xe987fcb3` | `0x1937e0` | `0xf73843` |
| `0xeb337dd7` | `0x1937e7` | `0xf73802` |
| `0xecd43e5c` | `0x19381c` | `0xf7382e` |

The constants are compile-time hashes of command names; the key function is not identified here. The
case purposes in the contract below are read from the literals each case prints.

## Contracts

### gamekeys.cpp

#### `0x192e26` — hashed_command_dispatcher (2,646 bytes)

Inventory name `FUN_00f72e26`; body SHA-256 `b8fe384cea9890e50dfed63d221bf2372db4c7f4bd60e5a5d6b7111bb454231b`;
690 decoded instructions over 2,646 bytes;
72 direct and 6 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The gamekeys command dispatcher. One 32-bit argument (`[ebp+8]`) is compared against a tree of compile-time constants and each match branches to its own case block; the generated table below lists every compare-and-branch pair in address order. No string is compared at run time, so the keys are hashes of command names computed before the build, and the cases print and toggle engine state.
The frame is explicit: `sub esp, 0x9a8` reserves 2,472 bytes, the cookie global `0x123c034` is xored with the stack pointer and stored at `[esp + 0x9a4]`, and the epilogue re-xors it and calls the check routine at `0xe52e4c` before `ret`. The body has no direct caller inside the inventory; it is reached through a stored pointer, and its reach is not established here.
Console arguments are read through one small set of helpers. `0x1117f20` returns the argument count and a case refuses unless `cmp eax, 1` shows more than one; `0x11181fc`, `0x11181cb` and `0x1117f78` write a typed value into a stack slot and answer whether the read succeeded; `0x1118053` prints through the console at `0x111344a` / `0x111426b`. When an argument is absent the case either keeps a compiled default (`0x100` for the two bounded integers, `0x11fd778` for one float) or skips the work.
Two cases bound an integer argument rather than trusting it: `lea eax, [esi - 1]` and `lea eax, [edx - 1]` are each followed by `cmp eax, edi`, whose ceiling `mov edi, 0xfff` loads, and `ja` accepts only 1 through 1,000 hex; the second read is gated the same way before `0x128a0d4` is tested and `0xf8a662` is called with the first value.
Four cases carry state contracts a modder would otherwise have to guess. The threading case reads `[obj + 0x10]` and prints `Threading mode: main & background` for a negative value, while a non-negative value reaches the `Threading mode: main ONLY (slower)` and `Threading mode: background ONLY (slower)` pair selected by a conditional move -- which of the two non-negative values picks which literal is not established here. The multiworld case compares `[0x123d734]` with 3 and either disables to worldCount 1 or enables to worldCount 3 while printing `worldCount = %d, MWF = %d` and re-running `0xed21fb` and `0xf72704`. The quicksave case requires `[0x123d734] == 1` and `[0x129aa0e] == 0`, formats through `0x11336f4` into 260-byte (`0x104`) buffers, then rewrites every `\ * | / : < > " ?` byte and every byte outside 0x20..0x7e to `_` (0x5f) before composing a path from the separate literals `%`, `s`, `\\`, `.`, `a` and `v`.
One branch logs through the engine idiom that MODULES.md decoded in `parameterdb.cpp`, now at a second site: it writes line `0x157` or `0x15c` to `0xb64205c`, `0x11a8668` (`gamekeys.cpp`) to `0xb642058`, the build stamp `0x11a8694` to `0xb642060`, severity 2 to `0xb642064`, `1` to `0xb642069`, and calls `0x110d6a8`. The shader branch also writes `[0xb65c0a8] = 1` first, so that global marks the compile attempt.
Unresolved: the 37 keys are 32-bit constants whose derivation is not identified. FNV-1, FNV-1a, djb2, sdbm and CRC-32 over every printable 2..40-byte string in the image, with `cmd_`, `game.`, `input.` and `key_` prefixes and case variants, produce no match, so the key function is something else and the case purposes are named from the literals each case prints rather than from a recovered command name.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x192ea2` | `0xd315b` | SwapTeamStratColors | [T-604-0xd315b-SwapTeamStratColors.md](T-604-0xd315b-SwapTeamStratColors.md) |
| `0x192ed1` | `0x337f20` | FUN_01117f20 | [T-144-0x337f20-FUN_01117f20.md](T-144-0x337f20-FUN_01117f20.md) |
| `0x192ee6` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x192f11` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x192f17` | `0xd503e` | TeamplayTeamColors | [T-465-0xd503e-TeamplayTeamColors.md](T-465-0xd503e-TeamplayTeamColors.md) |
| `0x192f26` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x192f2c` | `0xd5023` | DefaultTeamColors | [T-465-0xd5023-DefaultTeamColors.md](T-465-0xd5023-DefaultTeamColors.md) |
| `0x192f3b` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x192f4a` | `0x7458d` | memset | — |
| `0x192f59` | `0xd313d` | SetTeamColors | [T-604-0xd313d-SetTeamColors.md](T-604-0xd313d-SetTeamColors.md) |
| `0x192f90` | `0xeeee3` | FUN_00eceee3 | [T-337-0xeeee3-FUN_00eceee3.md](T-337-0xeeee3-FUN_00eceee3.md) |
| `0x192f9b` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x192fa3` | `0x33426b` | FUN_0111426b | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x192fbd` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x192fe9` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193013` | `0x1aa662` | FUN_00f8a662 | [T-335-0x1aa662-FUN_00f8a662.md](T-335-0x1aa662-FUN_00f8a662.md) |
| `0x193024` | `0x3381cb` | FUN_011181cb | [T-144-0x3381cb-FUN_011181cb.md](T-144-0x3381cb-FUN_011181cb.md) |
| `0x19305b` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19306e` | `0xf1305` | FUN_00ed1305 | [T-158-0xf1305-FUN_00ed1305.md](T-158-0xf1305-FUN_00ed1305.md) |
| `0x1930c0` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x1930c8` | `0x33426b` | FUN_0111426b | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x193114` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x19311c` | `0x33426b` | FUN_0111426b | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x19312b` | `0x14fb83` | FUN_00f2fb83 | [T-332-0x14fb83-FUN_00f2fb83.md](T-332-0x14fb83-FUN_00f2fb83.md) |
| `0x193135` | `0x337f20` | FUN_01117f20 | [T-144-0x337f20-FUN_01117f20.md](T-144-0x337f20-FUN_01117f20.md) |
| `0x193146` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x1931ba` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x1931cb` | `0x3381cb` | FUN_011181cb | [T-144-0x3381cb-FUN_011181cb.md](T-144-0x3381cb-FUN_011181cb.md) |
| `0x1931de` | `0x192be8` | FUN_00f72be8 | [T-336-0x192be8-FUN_00f72be8.md](T-336-0x192be8-FUN_00f72be8.md) |
| `0x1931fc` | `0x337f78` | FUN_01117f78 | [T-144-0x337f78-FUN_01117f78.md](T-144-0x337f78-FUN_01117f78.md) |
| `0x1932af` | `0x337f20` | FUN_01117f20 | [T-144-0x337f20-FUN_01117f20.md](T-144-0x337f20-FUN_01117f20.md) |
| `0x1932c0` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193309` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x193311` | `0x334225` | FUN_01114225 | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x19332b` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x193343` | `0xf30a4` | FUN_00ed30a4 | [T-158-0xf30a4-FUN_00ed30a4.md](T-158-0xf30a4-FUN_00ed30a4.md) |
| `0x193348` | `0xedc21` | FUN_00ecdc21 | [T-319-0xedc21-FUN_00ecdc21.md](T-319-0xedc21-FUN_00ecdc21.md) |
| `0x19334d` | `0x2dc110` | FUN_010bc110 | [T-335-0x2dc110-FUN_010bc110.md](T-335-0x2dc110-FUN_010bc110.md) |
| `0x193354` | `0xed3eb` | FUN_00ecd3eb | [T-319-0xed3eb-FUN_00ecd3eb.md](T-319-0xed3eb-FUN_00ecd3eb.md) |
| `0x1933ba` | `0x3381cb` | FUN_011181cb | [T-144-0x3381cb-FUN_011181cb.md](T-144-0x3381cb-FUN_011181cb.md) |
| `0x1933f4` | `0x21cf5e` | FUN_00ffcf5e | [T-508-0x21cf5e-FUN_00ffcf5e.md](T-508-0x21cf5e-FUN_00ffcf5e.md) |
| `0x19340f` | `0x316630` | FUN_010f6630 | [T-511-0x316630-FUN_010f6630.md](T-511-0x316630-FUN_010f6630.md) |
| `0x193423` | `0xfb434` | FUN_00edb434 | [T-305-0xfb434-FUN_00edb434.md](T-305-0xfb434-FUN_00edb434.md) |
| `0x19342d` | `0x1938b5` | FUN_00f738b5 | [T-606-0x1938b5-FUN_00f738b5.md](T-606-0x1938b5-FUN_00f738b5.md) |
| `0x193522` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x193531` | `0x21cac2` | FUN_00ffcac2 | [T-296-0x21cac2-FUN_00ffcac2.md](T-296-0x21cac2-FUN_00ffcac2.md) |
| `0x19353d` | `0x21caef` | FUN_00ffcaef | [T-205-0x21caef-FUN_00ffcaef.md](T-205-0x21caef-FUN_00ffcaef.md) |
| `0x193560` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193574` | `0x2f48d0` | FUN_010d48d0 | [AUDIO-REGEN.md](AUDIO-REGEN.md) |
| `0x19357b` | `0x2f7050` | FUN_010d7050 | [AUDIO-REGEN.md](AUDIO-REGEN.md) |
| `0x193580` | `0xf30a4` | FUN_00ed30a4 | [T-158-0xf30a4-FUN_00ed30a4.md](T-158-0xf30a4-FUN_00ed30a4.md) |
| `0x193585` | `0xedc21` | FUN_00ecdc21 | [T-319-0xedc21-FUN_00ecdc21.md](T-319-0xedc21-FUN_00ecdc21.md) |
| `0x193593` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x1935eb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1935f7` | `0x337f20` | FUN_01117f20 | [T-144-0x337f20-FUN_01117f20.md](T-144-0x337f20-FUN_01117f20.md) |
| `0x193608` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193656` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193668` | `0x2f7050` | FUN_010d7050 | [AUDIO-REGEN.md](AUDIO-REGEN.md) |
| `0x1936af` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x1936b7` | `0x33426b` | FUN_0111426b | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x193724` | `0x3381cb` | FUN_011181cb | [T-144-0x3381cb-FUN_011181cb.md](T-144-0x3381cb-FUN_011181cb.md) |
| `0x19375e` | `0x21cf5e` | FUN_00ffcf5e | [T-508-0x21cf5e-FUN_00ffcf5e.md](T-508-0x21cf5e-FUN_00ffcf5e.md) |
| `0x193777` | `0x193890` | FUN_00f73890 | [T-568-0x193890-FUN_00f73890.md](T-568-0x193890-FUN_00f73890.md) |
| `0x19377e` | `0x64f9e` | FUN_00e44f9e | [T-178-0x64f9e-FUN_00e44f9e.md](T-178-0x64f9e-FUN_00e44f9e.md) |
| `0x1937ab` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x1937c3` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x1937cc` | `0xf21fb` | FUN_00ed21fb | [T-158-0xf21fb-FUN_00ed21fb.md](T-158-0xf21fb-FUN_00ed21fb.md) |
| `0x1937d1` | `0x192704` | FUN_00f72704 | [T-336-0x192704-FUN_00f72704.md](T-336-0x192704-FUN_00f72704.md) |
| `0x193802` | `0x337f20` | FUN_01117f20 | [T-144-0x337f20-FUN_01117f20.md](T-144-0x337f20-FUN_01117f20.md) |
| `0x193813` | `0x3381fc` | FUN_011181fc | [T-144-0x3381fc-FUN_011181fc.md](T-144-0x3381fc-FUN_011181fc.md) |
| `0x193862` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x193873` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Quicksave %c` at `0x11a8628`
- `dx11_default_psh.hlsl` at `0x11a8650`
- `e:\bigboat\bz2\source\input\gamekeys.cpp` at `0x11a8668`
- `Sun Apr 28 18:55:04 2019` at `0x11a8694`
- `Shaders were not recompiled, appeared to be missing sources` at `0x11a86b0`
- `Shaders were not recompiled, must include all directories to compile shaders` at `0x11a86f0`
- `Multiworld is now disabled (worldCount=1)` at `0x11a8740`
- `Multiworld is now enabled (worldCount=3), MWF = %d` at `0x11a876c`
- `Threading mode: main & background` at `0x11a87a0`
- `Threading mode: main ONLY (slower)` at `0x11a87c4`
- `Threading mode: background ONLY (slower)` at `0x11a87e8`
- `Thread timing: measured (slower)` at `0x11a8814`
- `Thread timing: NOT measured (faster)` at `0x11a8838`
- `TPS is: %d` at `0x11a88cc`
- `Time is: %f` at `0x11a88d8`

### inputevent.cpp

#### `0x1960d0` — fill_input_event_names (150 bytes)

Inventory name `FUN_00f760d0`; body SHA-256 `f6be461a66cb3e20f7f6ad644f1e19e073080587b4c26046307b4129eea0f47d`;
51 decoded instructions over 150 bytes;
3 direct and 1 indirect call sites.

Direct callers: `0x196413` (inside `0x1963b7`).

Fills the 256-slot name table. The loop counter starts at zero and the body writes the cursor to `[arena_table + index*4]` (the table pointer lives at `0x14f618c`) before asking `0x10f46d9` for the name of that index; that call takes the index in `ecx` and an out pointer in `edx`, and a false return skips the slot without consuming arena bytes.
A resolved name is copied with the import slot `0x1133958`, which receives destination, destination size, source and a 32-byte (`0x20`) count, so a name is truncated rather than allowed to run past its slot. The destination size is computed as `[*arena] - cursor + 0x2010`: the arena header's first dword holds the end pointer and 0x2010 adjusts the base, which keeps the copy inside the 8,192-byte block.
After the copy the cursor walks to the string's NUL, stores the advanced cursor, logs line 467 (`0x1d3`) with `inputevent.cpp` through `0x110e538`, writes a terminator byte and consumes it. Each slot therefore costs the name length plus one byte, and the log line is the overflow report rather than a per-name trace. After 256 slots the body calls `0xf7609b`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1960ec` | `0x3146d9` | FUN_010f46d9 | [T-566-0x3146d9-FUN_010f46d9.md](T-566-0x3146d9-FUN_010f46d9.md) |
| `0x19613f` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x19615d` | `0x19609b` | FUN_00f7609b | [T-268-0x19609b-FUN_00f7609b.md](T-268-0x19609b-FUN_00f7609b.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\input\inputevent.cpp` at `0x11a9198`

#### `0x1963b7` — create_input_event_registry (104 bytes)

Inventory name `FUN_00f763b7`; body SHA-256 `6a06b47621af29652a721870eedc112c3fd9118144df3a6d77a141a1990f7f30`;
30 decoded instructions over 104 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x195a63` (inside `0x195a5d`).

Creates the registry the fill loop consumes. It returns early when `0xb65c2c4` is already non-null, so the body is once-only. Otherwise it allocates 8 bytes through `0xe52e5d`, stores the pointer at `0xb65c2c4`, zeroes both dwords, and constructs an 8,192-byte (`0x2000`) arena by putting the size on the stack and calling `0x110e4da`.
It then logs line 251 (`0xfb`) with `inputevent.cpp` through `0x110e538`, sets the shared name cursor `0x126d9ac` to `[*registry + 0x10]` -- the arena's first 16 bytes are header, not name space -- and calls `0x196304`, `0x1960d0` and `0x195fda` in that order. The middle call is the fill loop in this page; the other two are not contracted here.
The registry is reachable: `0x1963b7` is called from `0x195a5d` at site `0x195a63`, and `0x195a5d` is inside the inventory, so the chain from a key event to a named slot is at least three calls deep. What the two surrounding bodies do with the table after it is filled remains open.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1963c8` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x1963e5` | `0x32e4da` | FUN_0110e4da | [NETWORK-STATE.md](NETWORK-STATE.md) |
| `0x1963fa` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x19640e` | `0x196304` | FUN_00f76304 | [T-337-0x196304-FUN_00f76304.md](T-337-0x196304-FUN_00f76304.md) |
| `0x196413` | `0x1960d0` | FUN_00f760d0 | — |
| `0x196418` | `0x195fda` | FUN_00f75fda | [T-337-0x195fda-FUN_00f75fda.md](T-337-0x195fda-FUN_00f75fda.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\input\inputevent.cpp` at `0x11a9198`

## Limits

- Module binding is a lower bound: input code whose bytes never name an `input` __FILE__ string is outside this scope.
- The module binding closes here at three procedures; the dispatcher's 37 case purposes are read from its literals, not from recovered command names.
- The hash function behind the dispatch keys is not identified, and no reconstructed name is claimed for any case.
- No body was executed; the arena, cursor and table values are static readings.

<!-- procedure-contracts:0x192e26 0x1960d0 0x1963b7 -->
