# Audio support contracts: DirectSound utilities, cache and streaming

The [coverage ledger](COVERAGE.md) attributes a procedure to `audio` when one of its instructions
references an audio `__FILE__` string. The module has
**29 procedures / 26,341 bytes**; this page
contracts the **18 procedures / 7,772 bytes** of
`dsutil.cpp`, `audiocache.cpp` and `streamoggsound.cpp`. The `oggmanager.cpp` bodies are contracted
separately in [OggManager contracts](AUDIO-OGGMANAGER.md) and [asset regeneration](AUDIO-REGEN.md);
`0` procedures / `0` bytes remain after all three pages.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. The page lists every printable string the body points at, every direct call edge with the
page that already documents the callee where one exists, the direct callers, and the branch budget.
Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| dsutil.cpp | 10 | 4,666 |
| audiocache.cpp | 5 | 2,042 |
| streamoggsound.cpp | 3 | 1,064 |

## Contracts

### dsutil.cpp

#### `0xf4599` — enumerate_and_report_caps (1,819 bytes)

Inventory name `FUN_00ed4599`; body SHA-256 `b31bf35b40eca2a87e2989ab52504ea78a693c6f3fbe96c2c4feaa3033ebdb50`;
397 decoded instructions over 1,819 bytes;
25 direct and 5 indirect call sites.

Direct callers: `0xf2e5f` (inside `0xf2e21`).

Walks the DirectSound caps and logs them field by field: max channels, 3D channels, `dwFreeHwMallocAllBuffers`,
the free hardware/software buffer counters, and the hardware-acceleration hint. When the caps say the card
cannot handle 3D audio it logs ` -- AUTO-DISABLING 3D Audio, as soundcard can't handle!` and caps the channel
count from the free-buffer figures. It calls the buffer-creation path at `0xf447c` once; the enumeration
calls themselves are indirect and are not resolved here.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf4669` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf46a7` | `0xf447c` | FUN_00ed447c | — |
| `0xf4713` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf475e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf47a1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf47d9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4811` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4849` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4881` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf48b9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf48f1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4929` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4961` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4999` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf49d1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4a09` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4a41` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4a83` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4b29` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4b64` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4bb0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4c00` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4c65` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4c9a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4cab` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `DirectSoundCreate8 failed with hResult %08X` at `0x1191588`
- `SetCooperativeLevel failed with hResult %08X` at `0x11915b4`
- `GetCaps failed with hResult %08X` at `0x11915e4`
- `DirectSound 8 System started. Noted capabilities:` at `0x1191608`
- ` dwPrimaryBuffers = %d` at `0x1191640`
- ` dwMaxHwMixingAllBuffers = %d` at `0x1191658`
- ` dwMaxHwMixingStaticBuffers = %d` at `0x1191678`
- ` dwMaxHwMixingStreamingBuffers = %d` at `0x119169c`
- ` dwFreeHwMixingAllBuffers = %d` at `0x11916c0`
- ` dwFreeHwMixingStaticBuffers = %d` at `0x11916e0`
- ` dwFreeHwMixingStreamingBuffers = %d` at `0x1191704`
- ` dwMaxHw3DAllBuffers = %d` at `0x119172c`
- ` dwMaxHw3DStaticBuffers = %d` at `0x1191748`
- ` dwMaxHw3DStreamingBuffers = %d` at `0x1191768`
- ` dwFreeHw3DAllBuffers = %d` at `0x1191788`
- ` dwFreeHw3DStaticBuffers = %d` at `0x11917a4`
- ` dwFreeHw3DStreamingBuffers = %d` at `0x11917c4`
- ` ** Try turning Hardware Acceleration for sound on, and more channels may be available` at `0x11917e8`
- ` -- SW buffers in use. Using %d channels max` at `0x1191840`
- ` -- Max # channels = %d` at `0x1191870`
- ` -- Max # 3D channels = %d` at `0x1191888`
- ` -- AUTO-DISABLING 3D Audio, as soundcard can't handle!` at `0x11918a4`
- `-- Caps set audio mem purge at %d bytes` at `0x11918dc`
- `-- Prefsfile set audio mem purge at %d bytes` at `0x1191904`
- `Done with audio caps log` at `0x1191934`

#### `0xf3c02` — mmio_read_advance (476 bytes)

Inventory name `FUN_00ed3c02`; body SHA-256 `95a6b0e13fe9a38b0ca8251c1ac25c54b9f4f36bf9b6cfa763a687d85e47af01`;
141 decoded instructions over 476 bytes;
3 direct and 3 indirect call sites.

Direct callers: `0xf4252` (inside `0xf4174`).

The mmio read-advance helper. It copies through `0x74575` and reports each failure with its own literal:
`mmioAdvance failed with hResult %08X`, `mmioGetInfo failed with hResult %08X`, `mmioSetInfo failed with hResult %08X`
and the `mmioinfoIn.pchNext` case. `ret 0xc` shows three stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf3c69` | `0x74575` | memcpy | — |
| `0xf3cf2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf3dd5` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `mmioGetInfo failed with hResult %08X` at `0x1191b74`
- `mmioAdvance failed with hResult %08X` at `0x1191b9c`
- `mmioinfoIn.pchNext failed with hResult %08X` at `0x1191bc4`
- `mmioSetInfo failed with hResult %08X` at `0x1191bf0`

#### `0xf4d2a` — create_sound_buffer_failure_report (420 bytes)

Inventory name `FUN_00ed4d2a`; body SHA-256 `06392d149e5f900d8359baa72b5ede9ee1d076a9377c70491cbef1723016bfa2`;
127 decoded instructions over 420 bytes;
12 direct and 2 indirect call sites.

Direct callers: `0xee63c` (inside `0xee554`), `0xf0ce3` (inside `0xf0b43`).

Formats the CreateSoundBuffer failure: `CreateSoundBuffer(%s) failed! %d channels in use, max = %d. Flags = %08X Stereo sound? Overflow?`,
appends the DirectSound result text through `0xf43fe`, and returns `0x80070057`. `ret 0x2c` cleans 44 bytes of
stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf4d31` | `0x73a29` | __EH_prolog3_GS | — |
| `0xf4d74` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0xf4d8f` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0xf4da2` | `0x7458d` | memset | — |
| `0xf4dc4` | `0xf3f0d` | FUN_00ed3f0d | — |
| `0xf4e6f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4e79` | `0xf43fe` | FUN_00ed43fe | — |
| `0xf4e7f` | `0x72ea4` | free | — |
| `0xf4e8b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0xf4eac` | `0xf437e` | FUN_00ed437e | [T-337-0xf437e-FUN_00ed437e.md](T-337-0xf437e-FUN_00ed437e.md) |
| `0xf4eb7` | `0x72ea4` | free | — |
| `0xf4ec6` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `CreateSoundBuffer(%s) failed! %d channels in use, max = %d. Flags = %08X Stereo sound? Overflow?` at `0x1191990`

#### `0xf3a60` — mmio_ascend_descend (418 bytes)

Inventory name `FUN_00ed3a60`; body SHA-256 `e443503c62eb71f7f592e348526fa64c77a33691c9b687bbab51906074a501f1`;
128 decoded instructions over 418 bytes;
2 direct and 10 indirect call sites.

Direct callers: `0xf3f5f` (inside `0xf3f3a`).

The mmio ascend/descend helper: `mmioAscend failed with hResult %08X`, `mmioDescend failed with hResult %08X`
and `mmioSetInfo failed with hResult %08X` each have their own branch, and every path ends in the shared
diagnostic jump at `0xed3b27` (inside this span).

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf3a95` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0xf3afd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `mmioDescend failed with hResult %08X` at `0x1191ad8`
- `mmioAscend failed with hResult %08X` at `0x1191b00`
- `mmioSetInfo failed with hResult %08X` at `0x1191bf0`

#### `0xf4174` — read_from_sound_buffer (377 bytes)

Inventory name `FUN_00ed4174`; body SHA-256 `20fb0e0eb3484ea510a23837c25624375183fcaeb389a24b63dbb624f97feca4`;
119 decoded instructions over 377 bytes;
6 direct and 2 indirect call sites.

Direct callers: `0xf40b7` (inside `0xf3fe0`), `0xf43d7` (inside `0xf437e`).

Reads from a sound buffer: `Lock`, the read, then `RestoreBuffer`. Each failure logs its own literal
(`Lock failed with hResult %08X`, `Read failed with hResult %08X`, `RestoreBuffer failed with hResult %08X`) and the
body cleans 8 bytes of stack arguments on the way out.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf41af` | `0xf4ece` | FUN_00ed4ece | — |
| `0xf41f2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf423d` | `0xf3dde` | FUN_00ed3dde | — |
| `0xf4252` | `0xf3c02` | FUN_00ed3c02 | — |
| `0xf42be` | `0x7458d` | memset | — |
| `0xf42e2` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `RestoreBuffer failed with hResult %08X` at `0x11919f4`
- `Lock failed with hResult %08X` at `0x1191a1c`
- `Read failed with hResult %08X` at `0x1191a3c`

#### `0xf3dde` — mmio_create_chunk (303 bytes)

Inventory name `FUN_00ed3dde`; body SHA-256 `a20b89d9f6b0445c911b3caf1e229bc49219cde1d12f7ff476679460b11101a9`;
81 decoded instructions over 303 bytes;
1 direct and 4 indirect call sites.

Direct callers: `0xf423d` (inside `0xf4174`).

Builds an mmio chunk: `mmioCreateChunk`, `mmioDescend`, `mmioGetInfo` and `mmioSeek`, each with its own
hResult literal. Every failure path ends in the shared diagnostic jump at `0xed3e40` (inside this span).

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf3e65` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `mmioDescend failed with hResult %08X` at `0x1191ad8`
- `mmioSeek failed with hResult %08X` at `0x1191b24`
- `mmioCreateChunk failed with hResult %08X` at `0x1191b48`
- `mmioGetInfo failed with hResult %08X` at `0x1191b74`

#### `0xf447c` — create_sound_buffer_and_format (279 bytes)

Inventory name `FUN_00ed447c`; body SHA-256 `8a2192d99acfbb76937982b0f66b58b22dcb0f3ca8267c95ae86f8d65efbea01`;
87 decoded instructions over 279 bytes;
2 direct and 3 indirect call sites.

Direct callers: `0xf46a7` (inside `0xf4599`).

The CreateSoundBuffer and SetFormat pair: a failure in either call logs its own hResult literal and the
body returns through the shared epilogue. `ret 0xc` shows three stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf450d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf458a` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `CreateSoundBuffer failed with hResult %08X` at `0x1191040`
- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `SetFormat failed with hResult %08X` at `0x1191950`

#### `0xf3fe0` — fill_and_free_buffer (266 bytes)

Inventory name `FUN_00ed3fe0`; body SHA-256 `b4aad57b992c18e36fdaa55e69c860f0509714374a054aff576214c344e36a75`;
73 decoded instructions over 266 bytes;
6 direct and 1 indirect call sites.

Direct callers: `0xf59ee` (inside `0xf5931`).

The buffer fill cycle: `FillBufferWithSound`, `GetFreeBuffer` and `RestoreBuffer`, each with a failure literal.
It calls `0xf4100`, the status probe `0xf4ece` and the lock/read helper `0xf4174`, and cleans 8 bytes of
stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf3ffd` | `0xf4100` | FUN_00ed4100 | [T-274-0xf4100-FUN_00ed4100.md](T-274-0xf4100-FUN_00ed4100.md) |
| `0xf4047` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf405c` | `0xf4ece` | FUN_00ed4ece | — |
| `0xf409f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf40b7` | `0xf4174` | FUN_00ed4174 | — |
| `0xf40d4` | `0xf3fa9` | FUN_00ed3fa9 | [T-660-0xf3fa9-FUN_00ed3fa9.md](T-660-0xf3fa9-FUN_00ed3fa9.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `RestoreBuffer failed with hResult %08X` at `0x11919f4`
- `GetFreeBuffer failed with hResult %08X` at `0x1191a80`
- `FillBufferWithSound failed with hResult %08X` at `0x1191aa8`

#### `0xf4ece` — get_status (182 bytes)

Inventory name `FUN_00ed4ece`; body SHA-256 `4cdd214919258edfeeb3e53bd8508eef56cffc173088c8b3ca6ed1d3ac97cdac`;
61 decoded instructions over 182 bytes;
2 direct and 3 indirect call sites.

Direct callers: `0xee456` (inside `0xee436`), `0xf405c` (inside `0xf3fe0`), `0xf41af` (inside `0xf4174`), `0xf5f22` (inside `0xf5ee3`), `0xf61ee` (inside `0xf6148`), `0xf62ce` (inside `0xf62ab`).

The status probe: calls the object's `GetStatus` slot and logs `GetStatus failed with hResult %08X` when it
fails. `ret 4` shows one stack argument; the vtable slot index is not interpreted here.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf4f33` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4f7b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- `GetStatus failed with hResult %08X` at `0x1191a5c`

#### `0xf43fe` — format_result_message (126 bytes)

Inventory name `FUN_00ed43fe`; body SHA-256 `edc50a7ce2c872761495ae8d7d439eab284569073b57a92e8300131f60b3a3f9`;
36 decoded instructions over 126 bytes;
2 direct and 1 indirect call sites.

Direct callers: `0xf4e79` (inside `0xf4d2a`).

Formats the generic DirectSound diagnostic ` hRESULT was %d = '%s'` from a result code and its text table.
It is called by the buffer-creation failure report at `0xf4d2a`, not by the page's other bodies.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf4467` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf4475` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\dsutil.cpp` at `0x1191544`
- `Mon Nov  6 23:33:11 2017` at `0x119156c`
- ` hRESULT was %d = '%s'` at `0x1191974`

### audiocache.cpp

#### `0xee085` — cache_file_load (945 bytes)

Inventory name `FUN_00ece085`; body SHA-256 `64782c55a3b7bfe190debd3d5151ec7a2e379c82c06273a450fc3ae32642a914`;
235 decoded instructions over 945 bytes;
19 direct and 14 indirect call sites.

Direct callers: `0xedee5` (inside `0xede66`).

The audio-cache file load. It tries the `.ogg` and `.wav` suffixes, reports `mmioOpen for %s failed with
error %d`, and logs `AudioCache: file '%s' not found. Fix ODFs!` when neither resolves; a stream that opens
but fails its chunk walk calls the descend guard at `0xee75e`. It calls `0xee030` and `0xedfc6` but their
contracts are not established here.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xee0c9` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0xee0fc` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0xee143` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0xee1ba` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee1c2` | `0x16a6c0` | FUN_00f4a6c0 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0xee200` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0xee216` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xee22f` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0xee25f` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0xee279` | `0x7458d` | memset | — |
| `0xee2ef` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee2fb` | `0xee030` | FUN_00ece030 | [T-529-0xee030-FUN_00ece030.md](T-529-0xee030-FUN_00ece030.md) |
| `0xee300` | `0xedfc6` | FUN_00ecdfc6 | [T-336-0xedfc6-FUN_00ecdfc6.md](T-336-0xedfc6-FUN_00ecdfc6.md) |
| `0xee314` | `0xee75e` | FUN_00ece75e | — |
| `0xee357` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee363` | `0xee030` | FUN_00ece030 | [T-529-0xee030-FUN_00ece030.md](T-529-0xee030-FUN_00ece030.md) |
| `0xee368` | `0xedfc6` | FUN_00ecdfc6 | [T-336-0xedfc6-FUN_00ecdfc6.md](T-336-0xedfc6-FUN_00ecdfc6.md) |
| `0xee420` | `0xee030` | FUN_00ece030 | [T-529-0xee030-FUN_00ece030.md](T-529-0xee030-FUN_00ece030.md) |
| `0xee42d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\audiocache.cpp` at `0x1190d18`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `.ogg` at `0x1190e9c`
- `.wav` at `0x1190ea4`
- `AudioCache: file '%s' not found. Fix ODFs!.` at `0x1190eac`
- `AudioCache: file '%s' not found. Fix ODFs!` at `0x1190ed8`
- `mmioOpen for %s failed with error %d` at `0x1190f08`
- `Audio file %s corrupt?` at `0x1190f30`

#### `0xee75e` — mmio_descend_guard (441 bytes)

Inventory name `FUN_00ece75e`; body SHA-256 `f65a915b8f95bfbde02fe6843f58467179246e5c73770b45e8bce3423c818e05`;
123 decoded instructions over 441 bytes;
2 direct and 6 indirect call sites.

Direct callers: `0xee314` (inside `0xee085`).

The mmio descend guard: logs `mmioDescend failed. Audio file corrupt?` and returns through the shared
epilogue. The shorter literal `Audio file corrupt?` is stored separately in the same body's string set.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xee8fc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee910` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\audiocache.cpp` at `0x1190d18`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `mmioDescend failed. Audio file corrupt?` at `0x1190d60`
- `Audio file corrupt?` at `0x1190d88`

#### `0xee554` — create_from_memory (370 bytes)

Inventory name `FUN_00ece554`; body SHA-256 `fbeb63b3a7ec97afb16876e55c8c7650af9adf67df3b588a4dbf156a5180f8ec`;
105 decoded instructions over 370 bytes;
4 direct and 2 indirect call sites.

Direct callers: `0xf0c28` (inside `0xf0b43`).

Creates a DirectSound buffer from memory. It logs the flag transition as
`CreateFlags for %s from %06X to %06X internal=%d`, and on failure `Could not CreateFromMemory DSound object for %s, flags=%d`,
then calls the detailed channel report at `0xf4d2a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xee5f3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee63c` | `0xf4d2a` | FUN_00ed4d2a | — |
| `0xee69e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xee6ab` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\audiocache.cpp` at `0x1190d18`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `CreateFlags for %s from %06X to %06X internal=%d` at `0x1190d9c`
- `Could not CreateFromMemory DSound object for %s, flags=%d` at `0x1190dd0`

#### `0xee4af` — duplicate_buffer_failure (165 bytes)

Inventory name `FUN_00ece4af`; body SHA-256 `86be26a55e6b800e0a6b2166124f2ead57d8485f7470e350397df9443b8316c9`;
47 decoded instructions over 165 bytes;
1 direct and 1 indirect call sites.

Direct callers: `0xef488` (inside `0xef38e`), `0xf0d7e` (inside `0xf0b43`).

The DuplicateBuffer failure path: logs `DirectSound could not DuplicateBuffer for %s` and cleans 0xc bytes of
stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xee543` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\audiocache.cpp` at `0x1190d18`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `DirectSound could not DuplicateBuffer for %s` at `0x1190e40`

#### `0xee436` — restore_buffer_failure (121 bytes)

Inventory name `FUN_00ece436`; body SHA-256 `eb8836e02b16d954fd828ac1cb3512992c3018404da3029bd30ba9ba9249fc5b`;
33 decoded instructions over 121 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0xef471` (inside `0xef38e`).

The RestoreBuffer failure path: probes the status through `0xf4ece` and logs
`DirectSound could not RestoreBuffer for %s`; it cleans 4 bytes of stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xee456` | `0xf4ece` | FUN_00ed4ece | — |
| `0xee4a0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\audio\audiocache.cpp` at `0x1190d18`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `DirectSound could not RestoreBuffer for %s` at `0x1190e70`

### streamoggsound.cpp

#### `0xf5ee3` — stream_fill_cycle (507 bytes)

Inventory name `FUN_00ed5ee3`; body SHA-256 `a455ba9514e47b28195b531c60d16d10231dfead9e8381d2d60859a0ab0df788`;
162 decoded instructions over 507 bytes;
6 direct and 4 indirect call sites.

Direct callers: `0xf53d6` (inside `0xf526a`).

The streaming fill cycle: `Lock`, `GetCurrentPosition`, `FillBufferWithSound`, `RestoreBuffer`, each with its
own literal. It calls `0xf4ece` and `0xf5df1` and cleans 4 bytes of stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf5f22` | `0xf4ece` | FUN_00ed4ece | — |
| `0xf5f5a` | `0xf62ab` | FUN_00ed62ab | — |
| `0xf5fa3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf600b` | `0xf5df1` | FUN_00ed5df1 | [T-245-0xf5df1-FUN_00ed5df1.md](T-245-0xf5df1-FUN_00ed5df1.md) |
| `0xf6073` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf60d5` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\streamoggsound.cpp` at `0x1191fe0`
- `RestoreBuffer` at `0x1192010`
- `FillBufferWithSound` at `0x1192020`
- `Lock` at `0x1192034`
- `GetCurrentPosition` at `0x119203c`

#### `0xf6148` — stream_seek_and_fill (355 bytes)

Inventory name `FUN_00ed6148`; body SHA-256 `bac838f47ad8372d7db0d86b037b20fee3e7769b68cea78f8309881482f3087b`;
98 decoded instructions over 355 bytes;
5 direct and 2 indirect call sites.

Direct callers: `0xf59a4` (inside `0xf5931`), `0xf5b28` (inside `0xf5a61`).

Seeks the OGG stream and refills it: an error logs `ov_raw_seek() returned an error: %d`. It calls the status
probe `0xf4ece` and the lock helper `0xf62ab`; its `ret` cleans no argument bytes.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf61be` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf61ee` | `0xf4ece` | FUN_00ed4ece | — |
| `0xf6231` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf6249` | `0xf62ab` | FUN_00ed62ab | — |
| `0xf628e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\streamoggsound.cpp` at `0x1191fe0`
- `RestoreBuffer` at `0x1192010`
- `FillBufferWithSound` at `0x1192020`
- `ov_raw_seek() returned an error: %d` at `0x1192050`

#### `0xf62ab` — stream_lock (202 bytes)

Inventory name `FUN_00ed62ab`; body SHA-256 `894fcba850d3a56da10b84eaa73d908b7b77e28333b18089712a2bebd6339bfa`;
69 decoded instructions over 202 bytes;
4 direct and 2 indirect call sites.

Direct callers: `0xf59dd` (inside `0xf5931`), `0xf5f5a` (inside `0xf5ee3`), `0xf6139` (inside `0xf60de`), `0xf6249` (inside `0xf6148`).

Locks the streaming buffer and restores it; the literals `Lock` and `RestoreBuffer` name the two operations.
It calls `0xf4ece` and `0xf5df1` and cleans 4 bytes of stack arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf62ce` | `0xf4ece` | FUN_00ed4ece | — |
| `0xf6311` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf634f` | `0xf5df1` | FUN_00ed5df1 | [T-245-0xf5df1-FUN_00ed5df1.md](T-245-0xf5df1-FUN_00ed5df1.md) |
| `0xf636c` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\streamoggsound.cpp` at `0x1191fe0`
- `RestoreBuffer` at `0x1192010`
- `Lock` at `0x1192034`

## Limits

- Module binding is a lower bound: an audio procedure whose bytes never name an audio __FILE__ string is not in this scope.
- The 11 oggmanager.cpp bodies, including the 10,108-byte asset driver, are left for a later pass.
- Readings keep the literals and helpers the body touches; recovered C++ names and runtime behaviour are not claimed.
- The DirectSound, mmio and Ogg calls are indirect or external and are named only where a literal or a direct edge supports them.

<!-- procedure-contracts:0xf4599 0xf3c02 0xf4d2a 0xf3a60 0xf4174 0xf3dde 0xf447c 0xf3fe0 0xf4ece 0xf43fe 0xee085 0xee75e 0xee554 0xee4af 0xee436 0xf5ee3 0xf6148 0xf62ab -->
