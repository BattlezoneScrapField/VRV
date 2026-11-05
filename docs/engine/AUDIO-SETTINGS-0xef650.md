# Audio settings loader at `0xef650`

This body loads the engine's audio settings into a compact block of globals. It is
called once from `FUN_00ee3ee7`, the preference loader that also reads
`TeamColor*` and `LOD%d_*` keys, at `0x104e0d`. Its sample-rate table, 8/16-bit
selection, gain clamps, distance clamps and audio-memory budget are subsequently
consumed by the DirectSound8 code in `FUN_00ed2e21` and `FUN_00ed4599`
(`audiosys.cpp` and `dsutil.cpp` in the retained strings). The setting names were
not retained; the hashes below are the only stable identifiers for them.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xef650.txt` (445 lines), census at
`evidence/deep/coverage/scout-t88-0xef650.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-88 --rva 0xef650`.

<!-- procedure-contracts: 0xef650 -->

## Contract

#### RVA `0xef650` (VA `0xecf650`) — audio settings loader (1,676 bytes)

Inventory name `FUN_00ecf650`; body SHA-256
`8f3bcf051d3462804a1070ca9d16b7f4c096cc7de460480ba73123a30cf849af`;
445 decoded instructions over 1,676 bytes (every byte decodes, no undecoded
remainder); 33 direct `call` instructions over five distinct targets plus one
indirect call through `[0x11337dc]`; 27 conditional jumps, 15 direct jumps and one
bare `ret` at `0xefcdb`. No string operand. The only direct caller is the
`0x104e0d` call site in `FUN_00ee3ee7` (3,921-byte preference loader).

**Calling convention (pinned).** `ECX` is the settings object. It is copied to
`ESI` at `0xef664` and passed back in `ECX` to every accessor; no stack argument is
read, and the exit is a bare `ret` with no cleanup. `EDI` holds the constant
`0x6d60f847` and is copied to `EDX` before every accessor call, but the key itself
is the immediate pushed in the third stack slot; the role of the `EDX` constant is
not established. The body saves `EBX`, `ESI` and `EDI`, uses the `/GS` cookie at
`[0x123c034]`, and checks it at `0xefcd5`.

**The accessor shape.** Four small bodies are used as hashed setting readers. They
are named by address only:

- `FUN_00f4aad6` (55 bytes) receives `ECX` = this, `EDX` = `0x6d60f847`, and a
  stack triple `(key, out, default)`. Its call sites store an integer into
  `[out]`.
- `FUN_00f4b0a5` (59 bytes) has the same shape for a float; every call pushes the
  current global as the default.
- `FUN_00f4b037` (110 bytes) has the same shape for a byte.
- `FUN_00f4aa9f` (55 bytes) has the same shape for an integer and is used for the
  two later integer fields.

This is inferred from the call sites, not from symbol names. The first accessor
returns whether the key was present; each caller then clamps or stores the
returned value.

**Sample-rate selection (pinned).** The key `0xa494e616` is read at `0xef67a`
with default `2` into `[ebp-0x28]`. A negative result or a result greater than `4`
is replaced by `2` at `0xef68e`–`0xef697`. The index then selects a dword from
`0x1191380`:

| index | value | interpretation |
|---|---|---|
| 0 | 8,000 | 8 kHz |
| 1 | 11,025 | 11.025 kHz |
| 2 | 22,050 | 22.05 kHz |
| 3 | 44,100 | 44.1 kHz |
| 4 | `0x01283e20` | next code word, not established as a rate |

The four established entries are the classic DirectSound sample rates. The
index-4 case is a measured oddity: the clamp accepts it but the table has only
four rates before the next word. The selected value is written to
`[0x1246af4]` at `0xef6a1`. `FUN_00ed2e21`, whose retained strings include
`DirectSound 8` and `e:\bigboat\bz2\source\fun3d\audiosys.cpp`, reads that global
at `0xf2e55` and copies it to `[0x123d478]` before initializing the device.

**Bit depth (pinned).** The key `0xbd2394f` is read at `0xef6b9` with the current
`[0x1246af8]` as default. A result of `8` is kept; `16` is kept; any other value
is replaced by `16` (`cmp eax, 8`, `cmp eax, 16`, `cmovne eax, ebx` at
`0xef6c8`–`0xef6d5`). The result is stored at `0x1246af8`; its initial value is
`16`. `FUN_00ed4599` reads it at `0xf45ac` while constructing the DirectSound
buffer format; its retained strings include `DirectSoundCreate8` and
`e:\bigboat\bz2\source\audio\dsutil.cpp`.

**Seventeen float settings (pinned).** Seventeen calls to `FUN_00f4b0a5` load
floats, each with the current global as its default:

- Nine floats at `0x1246ab0`, `0x1246ab4`, `0x1246ab8`, `0x1246abc`, `0x1246ac0`,
  `0x1246ac4`, `0x1246ac8`, `0x1246acc`, `0x1246ad0` are clamped to `[0, 1]`
  at `0xef936`–`0xefa4a`. The audio code
  reads `0x1246ab0` at `0xed101c` and `0xed3901` as a gain-like value.
- Four min/max pairs at `(0x1246ad4, 0x1246ad8)`, `(0x1246adc, 0x1246ae0)`,
  `(0x1246ae4, 0x1246ae8)` and `(0x1246aec, 0x1246af0)` are clamped to `[2, 250]`
  at `0xefa66`–`0xefb16`. Their initial  values are `10` and `225`; the clamps use
  `2.0` (`0x40000000`) and `250.0` (`0x437a0000`).
- A separate float at `0x123d47c` is clamped to `[0, 1]` at `0xefa52`–`0xefa79`.
  Audio gain code multiplies by it at `0xed0feb` and
  `0xed38ed`.

The paired defaults are consistent with near/far or min/max distance parameters,
but the body does not name the units; the page records the clamp, not an audio
formula. The nine `[0,1]` fields are likewise gain-like by their use, not by a
recovered name.

**Additional fields (pinned).** After the floats, the body reads:

| output | accessor key | accessor |
|---|---|---|
| `0x1246b24` | `0x514d064` | float |
| `0x1246b28` | `0x84d01927` | float |
| `0x1246b2c` | `0xad0f1612` | integer |
| `0x1246b30` | `0x7a4c2c6c` | integer |
| `0x63692b4` | `0x4d019fb6` | float |
| `0x636933c` | `0x49c08201` | float |
| `0x1246b34` | `0x4483a4d8` | float |
| `0x636a14c` | `0x6dad73ba` | integer |
| byte `0x635524f` | `0xf8f948f3` | byte |
| byte `0x124699d` | `0xf6473374` | byte |
| byte `0x124699e` | `0x46b93dc8` | byte |

These fields are stored without a clamp in this body. The two integer reads use
`FUN_00f4aa9f`; the byte reads use `FUN_00f4b037`. The page does not assign names
to the keys.

**Audio-memory budget (pinned).** The key `0x7f5f94ec` is read at `0xefc6f`
with default `0` into `[ebp-0x28]`. When the accessor returns true and the value
is zero, the body calls `GlobalMemoryStatus` through `[0x113317c]` at
`0xefc85`, using the 32-byte `MEMORYSTATUS` at `[ebp-0x24]`. It reads
`dwTotalPhys` at `[ebp-0x1c]` (offset `+8`) and selects:

| total physical memory | budget |
|---|---|
| `<= 64 MiB` | 4 MiB |
| `<= 128 MiB` | 8 MiB |
| `<= 192 MiB` | 16 MiB |
| `> 192 MiB` | 32 MiB |

The result is clamped to `1..64` and shifted by 20 (MiB to bytes) at
`0xefca7`–`0xefcc8`, then stored at `[0x123d470]`. When the key is absent or
non-zero, this branch is skipped. `FUN_00ed4599` later logs the value as
`Prefsfile set audio mem purge at %d bytes` and takes the smaller of the prefs
value and the DirectSound caps value at `0xf4c08`–`0xf4c3f`.

**Side effects and identity (pinned).** The body writes `1` to byte
`[0x123d474]` at `0xef66d`; it does not read that byte, so it is a flag for later
audio code, not a re-entry guard. The same global is referenced by
`FUN_00ed0b43`, `FUN_00ed230a`, `FUN_00ed239a` and `FUN_00ed4599`. The audio
identity is established by the consumers, not by a symbol: `FUN_00ed2e21` is the
DirectSound8 setup (`audiosys.cpp`) and reads the sample rate; `FUN_00ed4599`
creates the device (`dsutil.cpp`) and reads the bit depth and memory budget;
`FUN_00ed0f4f` and `FUN_00ed382e` read the `0x1246ab0`/`0x123d47c` gains.
The caller reads `TeamColorFFA%d`, `TeamColorA%d`, `TeamColorB%d` and
`LOD%d_MRM`/`LOD%d_FarDist`/`LOD%d_SortTransparent`/`LOD%d_DoGlowTextures`
before calling this body, then calls `FUN_00ee37dd`, `FUN_00f4a9f8` and the
`gameprefs.*` loader `FUN_00ee336e`.

**What the bytes do not settle.** The hashed key names are absent, so the page
does not claim the user-facing names of the audio options. The index-4
sample-rate slot reads the next code word. The role of the constant in `EDX`
(`0x6d60f847`) is unresolved. The nine `[0,1]` floats and the four `[2,250]`
pairs are gain-like and distance-like by their consumers and defaults,
respectively; the exact mixing formula is not in this body. The byte
`[0x123d474]` is written but not read here. No procedure was executed and no
audio value was observed at runtime.

## Bound addresses

Entries below are RVAs for code and VAs for data.

| address | role |
|---|---|
| `0xef650` | entry; `ECX` = settings object |
| `0xef66d` | byte `[0x123d474] = 1` |
| `0xef67a`–`0xef6a1` | sample-rate key, table `0x1191380`, store `0x1246af4` |
| `0xef6b9`–`0xef6d5` | bit-depth key, 8/16 validation, store `0x1246af8` |
| `0xef6f6`–`0xef916` | seventeen float-key reads |
| `0xef936`–`0xefa4a` | nine `[0,1]` gain clamps |
| `0xefa52`–`0xefa79` | `0x123d47c` `[0,1]` clamp |
| `0xefa66`–`0xefb16` | four `[2,250]` distance-pair clamps |
| `0xefb32`–`0xefbed` | additional float and integer keys |
| `0xefbf2`–`0xefc57` | external float/integer/byte keys |
| `0xefc6f`–`0xefcc8` | auto memory key, `GlobalMemoryStatus`, budget at `0x123d470` |
| `0xefcd5` | `/GS` cookie check; `0xefcdb` bare `ret` |
| `0x1246ab0`–`0x1246ad0` | nine `[0,1]` gains |
| `0x1246ad4`–`0x1246af0` | four `[2,250]` min/max pairs |
| `0x1246af4` | selected sample rate |
| `0x1246af8` | selected bit depth |
| `0x1246b24`–`0x1246b34` | additional audio fields |
| `0x123d470` | auto audio-memory budget, bytes |
| `0x123d474` | audio settings flag |
| `0x1191380` | four-rate table, then adjacent code word |
| `0x113317c` | `GlobalMemoryStatus` import |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-88 --rva 0xef650
python tools/coverage_ledger.py
```
