# fun3d/audiosys.cpp contracts: DirectSound and XAudio2 setup, voice creation and the 3D update

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **6 / 4,992 bytes** of
them bound to `audiosys.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| audiosys.cpp | 6 | 4,992 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 3 | `0xf0d9e`, `0xf2404`, `0xf2e21` |
| `0x14b4464` | 3 | `0xef38e`, `0xf0d9e`, `0xf2404` |
| `0x123ce43` | 2 | `0xef38e`, `0xf0b43` |
| `0x124699e` | 2 | `0xf0d9e`, `0xf2404` |
| `0x14b4610` | 2 | `0xf0d9e`, `0xf2404` |

## Contracts

### audiosys.cpp

#### `0xef38e` — play_failed_report (414 bytes)

Inventory name `FUN_00ecf38e`; body SHA-256 `a478671097385f565256199753ebef86229f57300af49fe7d386fb7ee7984a12`;
131 decoded instructions over 414 bytes;
6 direct and 6 indirect call sites.

Direct callers: `0xf381c` (inside `0xf3769`).

The failed-play reporter: it logs `Play '%s' failed with hResult %08X. Flags were`
(`0x1191350`) for a sound that could not start.
It reads the sound's flags and handle at `0x1c`, `0x10`, `0x18`, `0x30`, `0x34`, `0x4c`, `0xd4`
and `0xc`, plus the stream pointers at `0x1246afc` and `0x14b4464` and the shell state at
`0x123ce43`.
It calls the Ogg manager `0xed5931` twice and the cache helpers `0xece436` and `0xece4af` once
each; one caller is recorded, inside `0xf3769`, and it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xef3c3` | `0xf5931` | FUN_00ed5931 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0xef3d1` | `0xf1fe9` | FUN_00ed1fe9 | [T-331-0xf1fe9-FUN_00ed1fe9.md](T-331-0xf1fe9-FUN_00ed1fe9.md) |
| `0xef471` | `0xee436` | FUN_00ece436 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xef488` | `0xee4af` | FUN_00ece4af | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xef49c` | `0xf5931` | FUN_00ed5931 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0xef519` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`
- `Play '%s' failed with hResult %08X. Flags were ` at `0x1191350`

#### `0xf01a6` — sound_position_update (1,647 bytes)

Inventory name `FUN_00ed01a6`; body SHA-256 `4407f7fb3eebcd2a6547f716c29024a15d899b615736d8672203df274393c1f2`;
400 decoded instructions over 1,647 bytes;
4 direct and 9 indirect call sites.

Direct callers: `0xf16a6` (inside `0xf15bb`), `0xf1dbd` (inside `0xf1a4d`), `0xf3814` (inside `0xf3769`).

The 3D sound update: it derives a channel flag from `[esi + 0x1c]` (`mov ebx, dword ptr
[esi + 0x1c]`, `shr ebx, 0x1f`, `xor bl, 1`) and then sets pan and volume, reporting each
failure with `SetPan failed with hResult 0x%08X` (`0x1191278`) and `SetVolume failed`
(`0x119129c`).
Its position and velocity inputs come from the tables at `0x11fd04c`, `0x11fd0a0`, `0x11fd0d0`,
`0x11fd27c`, `0x11fd4a0`, `0x11fd588`, `0x11fd678` and `0x11fd67c`, with the listener pair
`0x1246530`/`0x1246538`.
The per-voice state it writes is at `0x10`, `0x14`, `0x18`, `0x1c`, `0x2e8`, `0x44`, `0x64`,
`0x70`, `0x74`, `0x78`, `0x7c`, `0x80`, `0x84`, `0x88`, `0xb8`, `0xc8` through `0xd4` and
`0xe8`, plus the mixers `0x14b4344` through `0x14b43a4` and `0x1246b0c` through `0x1246b1c`.
It calls `0xed2fc5` once and `0x110d6a8` three times; three call sites reach it, including
`0xf15bb` and `0xf1a4d`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf02af` | `0xf2fc5` | FUN_00ed2fc5 | [T-331-0xf2fc5-FUN_00ed2fc5.md](T-331-0xf2fc5-FUN_00ed2fc5.md) |
| `0xf05bb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf06e2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf07f8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`
- `SetPan failed with hResult 0x%08X` at `0x1191278`
- `SetVolume failed with hResult 0x%08X` at `0x119129c`

#### `0xf0b43` — create_sound_from_memory (603 bytes)

Inventory name `FUN_00ed0b43`; body SHA-256 `91ad153487db44e7c565c5d78c72076c8c0086d740bcee638369c667e3b78010`;
185 decoded instructions over 603 bytes;
7 direct and 3 indirect call sites.

Direct callers: `0xf09b9` (inside `0xf0815`).

The DirectSound creation path: it refuses a null sound (`test ebx, ebx`, `je 0xed0d50`) and
reports `Could not CreateFromMemory DSound object for %s, flags=%d` (`0x1190dd0`).
It builds the voice through `0xece554` and `0xece4af`, uses the stream helpers `0xed56d3` and
`0xed564c`, and finishes by storing the created interface at `[ebx + 0xd4]` (`mov dword ptr
[ebx + 0xd4], eax`) before `mov al, 1` and `jmp 0xed0d52`.
On the success branch it calls `0xed0d9e` for the XAudio2 voice and `0xed4d2a` for the buffer;
the body reads `0x7c`, `0x80`, `0x94`, `0xa4`, `0xa8`, `0xac`, `0xc`, `0xe`, `0xf`, `0x10`,
`0x18`, `0x1c`, `0x24` and `0x34`, with the globals `0x126ac14`, `0x126ac67`, `0x126aec0`,
`0x123d474`, `0x123ce43`, `0x1133174` and `0x14b446c`.
One caller is recorded, inside `0xf0815`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf0c28` | `0xee554` | FUN_00ece554 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf0c6b` | `0xf56d3` | FUN_00ed56d3 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0xf0c7a` | `0xf564c` | FUN_00ed564c | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0xf0c9e` | `0xf0d9e` | FUN_00ed0d9e | — |
| `0xf0ce3` | `0xf4d2a` | FUN_00ed4d2a | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf0d48` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf0d7e` | `0xee4af` | FUN_00ece4af | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |

Referenced strings (exact):

- `Could not CreateFromMemory DSound object for %s, flags=%d` at `0x1190dd0`
- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`

#### `0xf0d9e` — create_xaudio2_voice (433 bytes)

Inventory name `FUN_00ed0d9e`; body SHA-256 `89da37cb8d8acabf3199ce7ff15414876fc54f465b08bc04fb298d52d84aa9c3`;
131 decoded instructions over 433 bytes;
2 direct and 4 indirect call sites.

Direct callers: `0xf0c9e` (inside `0xf0b43`).

The XAudio2 voice and buffer submission: it creates the source voice and submits the buffer,
reporting `Failed to create XAudio2 SourceVoice` (`0x1191214`) and `Failed to submit XAudio2
SourceBuffer` (`0x1191244`).
It works on the voice record at `0x14b4464`, `0x14b4468`, `0x14b446c`, `0x14b44a8`, `0x14b44e4`
and `0x14b4610`, with the local fields at `0x20`, `0x48`, `0x50`, `0x54`, `0xa8` and `0xac`.
It runs under the cookie at `0x123c034` checked through `0xe52e4c`, logs through `0x110d6a8`
and reads `0x124699e`; one caller is recorded, inside `0xf0b43`, and it returns with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf0eb4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf0f43` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`
- `Failed to create XAudio2 SourceVoice, hr=0x%08X` at `0x1191214`
- `Failed to submit XAudio2 SourceBuffer, hr=0x%08X` at `0x1191244`

#### `0xf2404` — init_xaudio2 (1,475 bytes)

Inventory name `FUN_00ed2404`; body SHA-256 `cb0a553dc639f58fea04abf787de85609d1f2b8dd07ea1942dd5afdf58f2e53f`;
362 decoded instructions over 1,475 bytes;
8 direct and 17 indirect call sites.

Direct callers: `0xf2336` (inside `0xf230a`), `0xf23e9` (inside `0xf239a`).

The engine initialiser: it creates XAudio2, its mastering voice, the submix voice and the
reverb, and names each failure -- `Failed to create XAudio2` (`0x11910d8`), `Failed to create
XAudio2 mastering voice` (`0x11910fc`), `Failed to get XAudio2 device details` (`0x1191130`),
`Failed to get XAudio2 reverb` (`0x11911bc`) and `Failed to get XAudio2 submix voice`
(`0x11911e4`).
One refusal is a channel cap: `Too many XAudio2 channels, details.OutputFormat.Format.nCh`
(`0x1191160`), so an output format wider than the engine expects aborts initialisation instead
of truncating.
It fills the mixer records at `0x14b4464`, `0x14b4610` through `0x14b4638`, `0x14b469c` through
`0x14b4742` and `0x14b4704` through `0x14b4720`, with the globals `0x126aec8` and `0x1133178`,
`0x1133d20`/`0x1133d24`, `0x11336e4`, `0x123d468` and the two constants
`0x63ad89c` and `0x635524f`.
It calls `0x110d6a8` five times and `0xdf23a5` once, with `memset` once; two call sites reach
it (`0xf230a`, `0xf239a`).

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf2438` | `0x7458d` | memset | — |
| `0xf2532` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf25ae` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2627` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2725` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2770` | `0x123a5` | FUN_00df23a5 | [T-438-0x123a5-FUN_00df23a5.md](T-438-0x123a5-FUN_00df23a5.md) |
| `0xf29a3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf29bb` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`
- `Failed to create XAudio2, hr=0x%08X` at `0x11910d8`
- `Failed to create XAudio2 mastering voice, hr=0x%08X` at `0x11910fc`
- `Failed to get XAudio2 device details, hr=0x%08X` at `0x1191130`
- `Too many XAudio2 channels, details.OutputFormat.Format.nChannels (%d) > OUTPUTCHANNELS (%d)` at `0x1191160`
- `Failed to get XAudio2 reverb, hr=0x%08X` at `0x11911bc`
- `Failed to get XAudio2 submix voice, hr=0x%08X` at `0x11911e4`

#### `0xf2e21` — init_directsound8 (420 bytes)

Inventory name `FUN_00ed2e21`; body SHA-256 `a9733c9a736671838700a9349f38fa66dc818b295b821609dbc4b36a1de32bae`;
108 decoded instructions over 420 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0xf232d` (inside `0xf230a`).

The DirectSound 8 setup: it fails soft -- `Couldn't initialize DirectSound 8! Enjoy the
silence...` (`0x1191008`) -- and reports the other steps with `Initialize failed`
(`0x1190fe4`), `CreateSoundBuffer failed` (`0x1191040`) and `DX8Audio couldn't create Primary
Buffer!` (`0x119106c`).
Success is logged as `Audio: DirectSound8 setup complete` (`0x1191098`), so the log
distinguishes a muted engine from a failed one.
It reads the device records at `0x126ac6c`, `0x1246af4` and `0x123d478` and runs under the
cookie at `0x123c034`; it calls `0xe52e5d`, `0xed4599` and `0xed5599` once each, with four log
calls. One caller is recorded, inside `0xf230a`, and it ends with `leave` and `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf2e41` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0xf2e5f` | `0xf4599` | FUN_00ed4599 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf2ea2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2ed6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2f54` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2f70` | `0xf5599` | FUN_00ed5599 | [T-639-0xf5599-FUN_00ed5599.md](T-639-0xf5599-FUN_00ed5599.md) |
| `0xf2fad` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf2fbe` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\audiosys.cpp` at `0x1190f9c`
- `Sun Apr 28 18:25:38 2019` at `0x1190fc8`
- `Initialize failed with hResult %08X` at `0x1190fe4`
- `Couldn't initialize DirectSound 8! Enjoy the silence...` at `0x1191008`
- `CreateSoundBuffer failed with hResult %08X` at `0x1191040`
- `DX8Audio couldn't create Primary Buffer!` at `0x119106c`
- `Audio: DirectSound8 setup complete` at `0x1191098`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The DirectSound and XAudio2 branches are described as the bytes route them; which one the shipped build takes at run time is not established.
- The sound flags are read, not decoded: no flag value is asserted here.
- No body was executed; the muted-versus-failed distinction is what the literal strings state, not an observed run.

<!-- procedure-contracts:0xef38e 0xf01a6 0xf0b43 0xf0d9e 0xf2404 0xf2e21 -->
