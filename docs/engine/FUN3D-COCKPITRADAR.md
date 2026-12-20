# fun3d/cockpitradar.cpp contracts: radar geometry, submission and the contact loop

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **3 / 7,037 bytes** of
them bound to `cockpitradar.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| cockpitradar.cpp | 3 | 7,037 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x1246530` | 3 | `0x199102`, `0x199729`, `0x199d44` |
| `0x1246538` | 3 | `0x199102`, `0x199729`, `0x199d44` |
| `0x126ed44` | 3 | `0x199102`, `0x199729`, `0x199d44` |
| `0x11fd04c` | 2 | `0x199729`, `0x199d44` |
| `0x11fd1d4` | 2 | `0x199102`, `0x199729` |
| `0x11fd27c` | 2 | `0x199729`, `0x199d44` |
| `0x11fd688` | 2 | `0x199729`, `0x199d44` |
| `0x11ff180` | 2 | `0x199102`, `0x199729` |
| `0x123c034` | 2 | `0x199729`, `0x199d44` |
| `0x123d594` | 2 | `0x199729`, `0x199d44` |
| `0x12461c4` | 2 | `0x199102`, `0x199729` |
| `0x126d8c8` | 2 | `0x199729`, `0x199d44` |
| `0x126d9df` | 2 | `0x199102`, `0x199d44` |
| `0x126e40c` | 2 | `0x199729`, `0x199d44` |
| `0x126e838` | 2 | `0x199729`, `0x199d44` |
| `0x126ed4c` | 2 | `0x199102`, `0x199d44` |
| `0x126ed50` | 2 | `0x199102`, `0x199d44` |
| `0x126ed54` | 2 | `0x199102`, `0x199d44` |
| `0x12a8e18` | 2 | `0x199729`, `0x199d44` |
| `0x13dc09c` | 2 | `0x199102`, `0x199729` |
| `0x13dc304` | 2 | `0x199102`, `0x199729` |
| `0x1605dd4` | 2 | `0x199102`, `0x199d44` |
| `0x1605dd8` | 2 | `0x199102`, `0x199d44` |
| `0x1605ddc` | 2 | `0x199102`, `0x199d44` |

## Contracts

### cockpitradar.cpp

#### `0x199102` — radar_geometry_build (1,575 bytes)

Inventory name `FUN_00f79102`; body SHA-256 `150403fa27269bdaa464bc9d90aa9299862b3ca24cdbc9459924dd016820a293`;
381 decoded instructions over 1,575 bytes;
14 direct and 1 indirect call sites.

Direct callers: `0x199964` (inside `0x199729`).

The radar geometry builder: it turns the radar's cached contacts into an index set and refuses
an oversized frame -- `CockpitRadar too complex (pcount %d icount %d). Will not` (`0x11a95a0`)
-- so too many contacts cost the radar, not the buffer.
It reads the radar tables at `0x11ff180`, `0x11fd640`, `0x12facd4`, `0x12a8e10` and
`0x1246530`/`0x1246538`, plus the per-contact records at `0x126ed44`.
The build goes through the index-buffer path: the documented release entry `0x2cde60`,
`0x2c76c0` twice, `0x2c73f0`, `0x2c7680`, `0x2cd580`, `0x2cdcc0`, the terrain height read
`0x27254d`, and `0x2c9290`, `0x2c93e0` and `0x2c9500` for the segments.
One caller is recorded, inside `0x199729`; it returns with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x199236` | `0xe881` | FUN_00dee881 | [T-335-0xe881-FUN_00dee881.md](T-335-0xe881-FUN_00dee881.md) |
| `0x199375` | `0x2c73f0` | FUN_010a73f0 | — |
| `0x199384` | `0x2cd580` | FUN_010ad580 | [T-615-0x2cd580-FUN_010ad580.md](T-615-0x2cd580-FUN_010ad580.md) |
| `0x1993a4` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x1993cb` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x199528` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x19962e` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x199636` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x199640` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x19964e` | `0x2c9290` | FUN_010a9290 | [T-221-0x2c9290-FUN_010a9290.md](T-221-0x2c9290-FUN_010a9290.md) |
| `0x1996c8` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x1996cd` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x1996d6` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x199718` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\cockpitradar.cpp` at `0x11a9558`
- `CockpitRadar too complex (pcount %d icount %d). Will not render` at `0x11a95a0`

#### `0x199729` — radar_render_setup (1,563 bytes)

Inventory name `FUN_00f79729`; body SHA-256 `3d24ec3230655a8e1563ff844cd42f5eb460ea5c17443e82344b4df869c22739`;
357 decoded instructions over 1,563 bytes;
24 direct and 5 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The radar submission body: it runs under a stack cookie (`mov eax, dword ptr [0x123c034]`,
checked through `0xe52e4c`) and prepares the frame through `0x32e538` twice, `0x2c5bd0` twice
and `0x2c76c0` twice.
It reads the shared radar state at `0x126d8c8`, `0x126ed40`, `0x126ed44`, `0x126ed58` and
`0x126b344`, the geometry tables at `0x11fd0a0`, `0x11fd860`, `0x11ff180`, `0x16061ac` and
`0x15f619c`, and the per-radar fields at `0xb0`, `0xb4`, `0xb8`, `0x154`, `0x25c` and `0x3a0`.
The contact geometry is delegated to `0x199102`; the remaining work is buffer setup through
`0x2c4740`, `0x2be5b0`, `0x2bcc50`, `0x2b75b0`, `0x2c7680`, `0x2cdcc0` and `0x336aa0`.
No direct caller is recorded, so the renderer reaches it through a stored pointer; it returns
with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x199755` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x199765` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x199770` | `0x222cc5` | FUN_01002cc5 | [T-480-0x222cc5-FUN_01002cc5.md](T-480-0x222cc5-FUN_01002cc5.md) |
| `0x1998c5` | `0x2c4740` | FUN_010a4740 | [T-221-0x2c4740-FUN_010a4740.md](T-221-0x2c4740-FUN_010a4740.md) |
| `0x1998d2` | `0x2c5bd0` | FUN_010a5bd0 | [T-159-0x2c5bd0-FUN_010a5bd0.md](T-159-0x2c5bd0-FUN_010a5bd0.md) |
| `0x1998e2` | `0x2be5b0` | FUN_0109e5b0 | [T-608-0x2be5b0-FUN_0109e5b0.md](T-608-0x2be5b0-FUN_0109e5b0.md) |
| `0x1998ed` | `0x2bcc50` | FUN_0109cc50 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x19990b` | `0x2b75b0` | FUN_010975b0 | [T-502-0x2b75b0-FUN_010975b0.md](T-502-0x2b75b0-FUN_010975b0.md) |
| `0x199964` | `0x199102` | FUN_00f79102 | — |
| `0x19997e` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x1999aa` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x199b11` | `0x336aa0` | FUN_01116aa0 | [T-148-0x336aa0-FUN_01116aa0.md](T-148-0x336aa0-FUN_01116aa0.md) |
| `0x199b23` | `0x2bc8f0` | FUN_0109c8f0 | [T-626-0x2bc8f0-FUN_0109c8f0.md](T-626-0x2bc8f0-FUN_0109c8f0.md) |
| `0x199b43` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x199b4c` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x199b56` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x199b65` | `0x2c9290` | FUN_010a9290 | [T-221-0x2c9290-FUN_010a9290.md](T-221-0x2c9290-FUN_010a9290.md) |
| `0x199baa` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x199baf` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x199bb6` | `0x2c8fa0` | FUN_010a8fa0 | [T-168-0x2c8fa0-FUN_010a8fa0.md](T-168-0x2c8fa0-FUN_010a8fa0.md) |
| `0x199c86` | `0x2806ef` | FUN_010606ef | [T-161-0x2806ef-FUN_010606ef.md](T-161-0x2806ef-FUN_010606ef.md) |
| `0x199ca1` | `0x2c5bd0` | FUN_010a5bd0 | [T-159-0x2c5bd0-FUN_010a5bd0.md](T-159-0x2c5bd0-FUN_010a5bd0.md) |
| `0x199d2b` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x199d3b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\cockpitradar.cpp` at `0x11a9558`

#### `0x199d44` — radar_contact_update (3,899 bytes)

Inventory name `FUN_00f79d44`; body SHA-256 `f57dbbbdb2465483f5c05fbba1ef3de2ad686c6186b15616cc2429b7ccc334f1`;
1017 decoded instructions over 3,899 bytes;
84 direct and 1 indirect call sites.

Direct callers: `0x1a973e` (inside `0x1a96fc`).

The contact update loop: it walks the contact list calling `0x197c49` 27 times, the
position helpers `0xabb1` and `0x227b1` eight times each, and `0x197d4d` and `0x197d85` seven
times each.
Two sounds are driven from contact state: `blip01.wav` (`0x11a9588`) and `warn01b.wav`
(`0x11a9594`), so a contact change is audible and not only drawn.
It reads the radar and team tables at `0x11fd04c`, `0x11fd688`, `0x126ed4c`, `0x126ed54`,
`0x126d8c8`, `0x1246530` and `0x1246538`, the per-contact fields at `0x126e838`, `0x126e408`
and `0x470`, and calls the mission-state helper `0x156c88` six times.
It runs on a `0x40a4` frame (`mov eax, 0x40a4`, `call 0xe54530`) with the cookie check at
`0xe52e4c`; one caller is recorded, inside `0x1a96fc`, and it returns with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x199d4f` | `0x74530` | __alloca_probe | — |
| `0x199d75` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x199d85` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x199d93` | `0x19aeae` | FUN_00f7aeae | [T-516-0x19aeae-FUN_00f7aeae.md](T-516-0x19aeae-FUN_00f7aeae.md) |
| `0x199da5` | `0x1a9692` | FUN_00f89692 | [T-532-0x1a9692-FUN_00f89692.md](T-532-0x1a9692-FUN_00f89692.md) |
| `0x199daf` | `0x1a96fc` | FUN_00f896fc | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x199dda` | `0x11749` | FUN_00df1749 | [T-404-0x11749-FUN_00df1749.md](T-404-0x11749-FUN_00df1749.md) |
| `0x199e10` | `0xf3013` | FUN_00ed3013 | [T-158-0xf3013-FUN_00ed3013.md](T-158-0xf3013-FUN_00ed3013.md) |
| `0x199e23` | `0xf314a` | FUN_00ed314a | [T-158-0xf314a-FUN_00ed314a.md](T-158-0xf314a-FUN_00ed314a.md) |
| `0x199e73` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x199e7e` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x199f00` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x199f18` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x199f5e` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x199f69` | `0x1bbc10` | FUN_00f9bc10 | [T-508-0x1bbc10-FUN_00f9bc10.md](T-508-0x1bbc10-FUN_00f9bc10.md) |
| `0x199f7c` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x199f8d` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x199fac` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x199fb8` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a033` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a090` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a0ba` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a0cc` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a101` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a140` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x19a151` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x19a170` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19a17c` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a187` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x19a20a` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a261` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a27e` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a296` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a2cb` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a330` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x19a341` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x19a360` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19a36c` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a3e7` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a444` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a46e` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a483` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a4b8` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a553` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x19a572` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19a57e` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a5f0` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a652` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a679` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a6af` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x19a6c0` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x19a6cf` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x19a6de` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19a6ed` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a73b` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a75e` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a798` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a7be` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a7d2` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a81d` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a848` | `0x1ab3bb` | FUN_00f8b3bb | [T-559-0x1ab3bb-FUN_00f8b3bb.md](T-559-0x1ab3bb-FUN_00f8b3bb.md) |
| `0x19a85d` | `0x1ab3d5` | FUN_00f8b3d5 | [T-548-0x1ab3d5-FUN_00f8b3d5.md](T-548-0x1ab3d5-FUN_00f8b3d5.md) |
| `0x19a864` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x19a875` | `0x197d4d` | FUN_00f77d4d | [T-517-0x197d4d-FUN_00f77d4d.md](T-517-0x197d4d-FUN_00f77d4d.md) |
| `0x19a894` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19a8a0` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19a8ab` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x19a92e` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19a9c2` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a9d5` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19a9ed` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19aa03` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19aa48` | `0xa614c` | FUN_00e8614c | [T-288-0xa614c-FUN_00e8614c.md](T-288-0xa614c-FUN_00e8614c.md) |
| `0x19aa75` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x19aa84` | `0x197d85` | FUN_00f77d85 | [T-503-0x197d85-FUN_00f77d85.md](T-503-0x197d85-FUN_00f77d85.md) |
| `0x19aa8d` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x19ab12` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x19abaa` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19abc1` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19abe3` | `0x197c49` | FUN_00f77c49 | [T-480-0x197c49-FUN_00f77c49.md](T-480-0x197c49-FUN_00f77c49.md) |
| `0x19abfa` | `0xa611e` | FUN_00e8611e | [T-476-0xa611e-FUN_00e8611e.md](T-476-0xa611e-FUN_00e8611e.md) |
| `0x19ac07` | `0x197d22` | FUN_00f77d22 | — |
| `0x19ac4c` | `0xf314a` | FUN_00ed314a | [T-158-0xf314a-FUN_00ed314a.md](T-158-0xf314a-FUN_00ed314a.md) |
| `0x19ac76` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\cockpitradar.cpp` at `0x11a9558`
- `blip01.wav` at `0x11a9588`
- `warn01b.wav` at `0x11a9594`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The sound names prove which waves the contact loop requests, not the condition that fires each one.
- The buffer calls are shared renderer entries; their contracts are not restated here.
- No body was executed; contact lifetime and the draw order are static readings.

<!-- procedure-contracts:0x199102 0x199729 0x199d44 -->
