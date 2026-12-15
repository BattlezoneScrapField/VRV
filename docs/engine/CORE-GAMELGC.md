# gamelgc module contracts: run state, mission handler, options and shell

The [coverage ledger](COVERAGE.md) attributes a procedure to `gamelgc` when one of its instructions
references a `gamelgc` `__FILE__` string. The module has
**29 procedures / 15,036 bytes**.
This page contracts **all 29 / 15,036 bytes** of
them, so the module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| exceptionhandler.cpp | 1 | 267 |
| i76win.cpp | 2 | 1,721 |
| mcimovie.cpp | 3 | 1,302 |
| options.cpp | 3 | 542 |
| splashscreens.cpp | 2 | 718 |
| editcolor.cpp | 1 | 1,398 |
| editheight.cpp | 1 | 1,390 |
| edittexture.cpp | 1 | 1,445 |
| inithandler.cpp | 1 | 119 |
| missionhandler.cpp | 12 | 5,523 |
| shellhandler.cpp | 2 | 611 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 7 | `0xf9694`, `0xfc76a`, `0xfd4be`, `0x104ef4`, `0x11b57d`, `0x11c556`, `0x1228e0` |
| `0x11fd0bc` | 3 | `0x10557e`, `0x109158`, `0x10d716` |
| `0x11fd15c` | 3 | `0x10557e`, `0x109158`, `0x10d716` |
| `0x12461c4` | 3 | `0x10557e`, `0x109158`, `0x10d716` |
| `0x126c9a4` | 3 | `0x11d776`, `0x11d92d`, `0x11d9b4` |
| `0x12a2ec0` | 3 | `0xfdb07`, `0x11d9b4`, `0x11e1f8` |
| `0x12a8e18` | 3 | `0x104ef4`, `0x11b57d`, `0x11d776` |
| `0x12facd4` | 3 | `0x10557e`, `0x109158`, `0x10d716` |
| `0x13dc304` | 3 | `0x10557e`, `0x109158`, `0x10d716` |
| `0x14b8530` | 3 | `0x11d776`, `0x11d92d`, `0x11d9b4` |
| `0x11336f4` | 2 | `0xfd055`, `0x11c556` |
| `0x11336f8` | 2 | `0xfd055`, `0x11d283` |
| `0x11338f4` | 2 | `0xfbc34`, `0x11d283` |
| `0x1133cbc` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133cc0` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133cc4` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133cc8` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133cd0` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133cd4` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x1133d0c` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x123d730` | 2 | `0x11b57d`, `0x11d776` |
| `0x126c330` | 2 | `0x11951f`, `0x11c360` |
| `0x126c37a` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x126c384` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x129aa0e` | 2 | `0x11d776`, `0x11d92d` |
| `0x13dc448` | 2 | `0xfd055`, `0xfd4be` |
| `0x65ee494` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x65ee498` | 2 | `0x11ded8`, `0x11e1f8` |
| `0x65ff444` | 2 | `0xfd055`, `0xfd4be` |
| `0x65ff494` | 2 | `0xfd055`, `0xfd4be` |
| `0x65ff4e4` | 2 | `0xfd055`, `0xfd4be` |
| `0x65ffc6c` | 2 | `0xfd055`, `0xfd4be` |
| `0x67801c4` | 2 | `0xfd055`, `0xfd4be` |

## Contracts

### exceptionhandler.cpp

#### `0xf9694` — exception_filter (267 bytes)

Inventory name `FUN_00ed9694`; body SHA-256 `cf218c589ca157c4c70e418f644f8dbaa16f6e8c43e2af4c7e37bf3572aeb274`;
74 decoded instructions over 267 bytes;
4 direct and 5 indirect call sites.

Direct callers: `0xf8ec2` (inside `0xf8e57`), `0xf8ed2` (inside `0xf8e57`), `0xf8ee7` (inside `0xf8e57`), `0xf8f01` (inside `0xf8e57`), `0xf8f21` (inside `0xf8e57`), `0xf8f31` (inside `0xf8e57`), `0xf8f4b` (inside `0xf8e57`), `0xf8f6c` (inside `0xf8e57`), `0xf8fae` (inside `0xf8e57`), `0xf8fcd` (inside `0xf8e57`), `0xf8fea` (inside `0xf8e57`), `0xf9035` (inside `0xf8e57`), `0xf905e` (inside `0xf8e57`), `0xf9092` (inside `0xf8e57`), `0xf90ae` (inside `0xf8e57`), `0xf90d0` (inside `0xf8e57`), `0xf90fb` (inside `0xf8e57`), `0xf9111` (inside `0xf8e57`), `0xf9121` (inside `0xf8e57`), `0xf9131` (inside `0xf8e57`), `0xf9183` (inside `0xf8e57`), `0xf9422` (inside `0xf93d2`), `0xf949a` (inside `0xf93d2`), `0xf94b1` (inside `0xf93d2`), `0xf94de` (inside `0xf93d2`), `0xf94f3` (inside `0xf93d2`), `0xf953e` (inside `0xf93d2`), `0xf956b` (inside `0xf93d2`), `0xf9598` (inside `0xf93d2`), `0xf95dd` (inside `0xf93d2`), `0x222403` (inside `0x2223f2`).

The unhandled-exception entry. It reserves a 2,016-byte (`0x7e0`) frame and a `0x7d0`
(2,000-byte) payload, and passes the `0x10000` flag to `0xc819` and `0xac2f`, the pair that
describe and report a fault. Three sites inside `0xf8e57` reach it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf96c1` | `0xc819` | FUN_00dec819 | [T-160-0xc819-FUN_00dec819.md](T-160-0xc819-FUN_00dec819.md) |
| `0xf96ea` | `0xac2f` | FUN_00deac2f | [T-379-0xac2f-FUN_00deac2f.md](T-379-0xac2f-FUN_00deac2f.md) |
| `0xf9789` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf9798` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\exceptionhandler.cpp` at `0x11920d8`
- `Thu May  2 23:28:20 2019` at `0x119210c`

### i76win.cpp

#### `0xfbc34` — select_bzone_cfg (1,040 bytes)

Inventory name `FUN_00edbc34`; body SHA-256 `6a6354b444c4786fe89cc084c114f114e1fee4a5364b35e6a08f4ab6833e45ec`;
252 decoded instructions over 1,040 bytes;
39 direct and 14 indirect call sites.

Direct callers: `0x72b8d` (inside `0x729fb`).

Chooses which `bzone.cfg` the session loads. It recognises the `.cfg` suffix, logs
`Global config mod being setup : ` when a mod supplies the file and
`No global config mod active, using stock bzone.cfg : ` otherwise, and honours
`Command line /config`. The 280-byte (`0x118`) frame holds the resolved path, written through
`0x126b05e`. Its single recorded caller is a site inside `0x729fb`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfbc3e` | `0x73a29` | __EH_prolog3_GS | — |
| `0xfbc43` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0xfbc5d` | `0x15eed` | FUN_00df5eed | [T-165-0x15eed-FUN_00df5eed.md](T-165-0x15eed-FUN_00df5eed.md) |
| `0xfbc65` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfbc97` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0xfbca8` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfbcbe` | `0x643d2` | FUN_00e443d2 | [T-162-0x643d2-FUN_00e443d2.md](T-162-0x643d2-FUN_00e443d2.md) |
| `0xfbcd2` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0xfbcd9` | `0x20b577` | FUN_00feb577 | [T-336-0x20b577-FUN_00feb577.md](T-336-0x20b577-FUN_00feb577.md) |
| `0xfbce6` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0xfbd19` | `0x15f85` | FUN_00df5f85 | [T-540-0x15f85-FUN_00df5f85.md](T-540-0x15f85-FUN_00df5f85.md) |
| `0xfbd45` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0xfbd56` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfbd72` | `0x64594` | FUN_00e44594 | [T-162-0x64594-FUN_00e44594.md](T-162-0x64594-FUN_00e44594.md) |
| `0xfbd7a` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0xfbd8c` | `0x1204d` | FUN_00df204d | [T-335-0x1204d-FUN_00df204d.md](T-335-0x1204d-FUN_00df204d.md) |
| `0xfbda7` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0xfbdd5` | `0x7458d` | memset | — |
| `0xfbde3` | `0x15779` | FUN_00df5779 | [T-165-0x15779-FUN_00df5779.md](T-165-0x15779-FUN_00df5779.md) |
| `0xfbdf7` | `0x15d77` | FUN_00df5d77 | — |
| `0xfbe11` | `0x15fc1` | FUN_00df5fc1 | [T-335-0x15fc1-FUN_00df5fc1.md](T-335-0x15fc1-FUN_00df5fc1.md) |
| `0xfbe5b` | `0x15ccc` | FUN_00df5ccc | [T-165-0x15ccc-FUN_00df5ccc.md](T-165-0x15ccc-FUN_00df5ccc.md) |
| `0xfbe7e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xfbe8b` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfbe96` | `0x15749` | FUN_00df5749 | [T-273-0x15749-FUN_00df5749.md](T-273-0x15749-FUN_00df5749.md) |
| `0xfbeaa` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfbec1` | `0x7458d` | memset | — |
| `0xfbecd` | `0x15779` | FUN_00df5779 | [T-165-0x15779-FUN_00df5779.md](T-165-0x15779-FUN_00df5779.md) |
| `0xfbefe` | `0x15d77` | FUN_00df5d77 | — |
| `0xfbf47` | `0x15ccc` | FUN_00df5ccc | [T-165-0x15ccc-FUN_00df5ccc.md](T-165-0x15ccc-FUN_00df5ccc.md) |
| `0xfbf62` | `0x7458d` | memset | — |
| `0xfbf6e` | `0x15779` | FUN_00df5779 | [T-165-0x15779-FUN_00df5779.md](T-165-0x15779-FUN_00df5779.md) |
| `0xfbf98` | `0x15d77` | FUN_00df5d77 | — |
| `0xfbfe1` | `0x15ccc` | FUN_00df5ccc | [T-165-0x15ccc-FUN_00df5ccc.md](T-165-0x15ccc-FUN_00df5ccc.md) |
| `0xfc004` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xfc011` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfc01c` | `0x15749` | FUN_00df5749 | [T-273-0x15749-FUN_00df5749.md](T-273-0x15749-FUN_00df5749.md) |
| `0xfc030` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0xfc03e` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\i76win.cpp` at `0x1192778`
- `Sun May  5 18:19:55 2019` at `0x11927a4`
- `.cfg` at `0x1192cb8`
- `Global config mod being setup : ` at `0x1192cc0`
- `bzone.cfg` at `0x1192ce4`
- `No global config mod active, using stock bzone.cfg : ` at `0x1192cf0`
- `Command line /config used, skipping global config mod setup : ` at `0x1192d28`
- `bzone.cfg` at `0x123d480`

#### `0xfc76a` — startup_init (681 bytes)

Inventory name `FUN_00edc76a`; body SHA-256 `4cd54d3f23b83b3e004f94f2ee33521e76c35b6d3feeb941b7d8f3f6ece65ffe`;
168 decoded instructions over 681 bytes;
20 direct and 12 indirect call sites.

Direct callers: `0xf8e2f` (inside `0xf8dfc`).

The startup body. It installs the FPU control word through `_controlfp_s` and refuses with
`Could not set startup FPU control word, _controlfp_s returned %d 0x%08X`; the two masks it
passes are `0xfff8` and `0xff0` with `0x10000` as a flag.
It stamps the build identity into the banner: `BZCC 2.0.185`, `May  9 2019`, `01:34:43` and the
format `%s %s %s`, then parses the command line through `0x2175f6` and returns with `ret 8`
(two arguments). The single recorded caller is a site inside `0xf8dfc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfc7a9` | `0x32e409` | FUN_0110e409 | [T-336-0x32e409-FUN_0110e409.md](T-336-0x32e409-FUN_0110e409.md) |
| `0xfc7bc` | `0x73ae0` | __alloca_probe_16 | — |
| `0xfc814` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xfc823` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0xfc82a` | `0x32dba4` | FUN_0110dba4 | — |
| `0xfc82f` | `0x32dbba` | FUN_0110dbba | [T-287-0x32dbba-FUN_0110dbba.md](T-287-0x32dbba-FUN_0110dbba.md) |
| `0xfc8eb` | `0xfc636` | FUN_00edc636 | [T-544-0xfc636-FUN_00edc636.md](T-544-0xfc636-FUN_00edc636.md) |
| `0xfc917` | `0x32c5dc` | FUN_0110c5dc | [T-522-0x32c5dc-FUN_0110c5dc.md](T-522-0x32c5dc-FUN_0110c5dc.md) |
| `0xfc951` | `0x2175f6` | FUN_00ff75f6 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0xfc956` | `0x2b4080` | FUN_01094080 | [T-335-0x2b4080-FUN_01094080.md](T-335-0x2b4080-FUN_01094080.md) |
| `0xfc974` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0xfc97c` | `0x2d7380` | FUN_010b7380 | [T-200-0x2d7380-FUN_010b7380.md](T-200-0x2d7380-FUN_010b7380.md) |
| `0xfc994` | `0x7113d` | FUN_00e5113d | [T-321-0x7113d-FUN_00e5113d.md](T-321-0x7113d-FUN_00e5113d.md) |
| `0xfc9a8` | `0x21cf5e` | FUN_00ffcf5e | [T-508-0x21cf5e-FUN_00ffcf5e.md](T-508-0x21cf5e-FUN_00ffcf5e.md) |
| `0xfc9ad` | `0xfc20e` | FUN_00edc20e | [T-199-0xfc20e-FUN_00edc20e.md](T-199-0xfc20e-FUN_00edc20e.md) |
| `0xfc9b8` | `0x225383` | FUN_01005383 | [T-337-0x225383-FUN_01005383.md](T-337-0x225383-FUN_01005383.md) |
| `0xfc9bd` | `0x711a8` | FUN_00e511a8 | [T-338-0x711a8-FUN_00e511a8.md](T-338-0x711a8-FUN_00e511a8.md) |
| `0xfc9cc` | `0xfc5ee` | FUN_00edc5ee | [T-547-0xfc5ee-FUN_00edc5ee.md](T-547-0xfc5ee-FUN_00edc5ee.md) |
| `0xfc9f8` | `0x33250b` | FUN_0111250b | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0xfca0a` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\i76win.cpp` at `0x1192778`
- `Sun May  5 18:19:55 2019` at `0x11927a4`
- `Could not set startup FPU control word, _controlfp_s returned %d 0x%08X` at `0x1192b88`
- `01:34:43` at `0x1192bf4`
- `May  9 2019` at `0x1192c00`
- `BZCC 2.0.185` at `0x1192c0c`
- `%s %s %s` at `0x1192c1c`

### mcimovie.cpp

#### `0xfd055` — movie_open (724 bytes)

Inventory name `FUN_00edd055`; body SHA-256 `3bf623d5a9668756bcbd9b194dd42b6ee3b40958e405e45bd404779daa55abb0`;
167 decoded instructions over 724 bytes;
15 direct and 9 indirect call sites.

Direct callers: `0xfc1e1` (inside `0xfc0d4`), `0x119a00`, `0x119ad9`, `0x1208e8`, `0x120958`, `0x320931` (inside `0x32091a`).

Movie open. It creates the texture and the shader resource view, naming each failure:
`Movie open failed %s`, `Movie CreateTexture2D failed` and
`Movie CreateShaderResourceView failed`.
It logs the texture description as
`initdata usage %d access %lu format %d, height %d, width %d, mipLevels %d`, fills the movie
object at `0x117e8b0`, and works from a 1,932-byte (`0x78c`) frame with offsets `0x764` and
`0x104`. Three callers are recorded, inside `0xfc0d4` and two sites with no named owner.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfd05f` | `0x73a29` | __EH_prolog3_GS | — |
| `0xfd09a` | `0xfd37e` | FUN_00edd37e | [T-332-0xfd37e-FUN_00edd37e.md](T-332-0xfd37e-FUN_00edd37e.md) |
| `0xfd0ab` | `0xfd6ae` | FUN_00edd6ae | [T-500-0xfd6ae-FUN_00edd6ae.md](T-500-0xfd6ae-FUN_00edd6ae.md) |
| `0xfd0d1` | `0x21dba5` | FUN_00ffdba5 | [T-538-0x21dba5-FUN_00ffdba5.md](T-538-0x21dba5-FUN_00ffdba5.md) |
| `0xfd0e3` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0xfd109` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfd110` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0xfd131` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0xfd17e` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0xfd1cc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xfd1d4` | `0xfd6ae` | FUN_00edd6ae | [T-500-0xfd6ae-FUN_00edd6ae.md](T-500-0xfd6ae-FUN_00edd6ae.md) |
| `0xfd28a` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0xfd2da` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xfd316` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0xfd323` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `Movie CreateShaderResourceView failed` at `0x11933dc`
- `e:\bigboat\bz2\source\gamelgc\mcimovie.cpp` at `0x1193440`
- `Movie open failed %s` at `0x119347c`
- `Movie CreateTexture2D failed` at `0x1193494`
- `initdata usage %d access %lu format %d, height %d, width %d, mipLevels %d` at `0x11934b8`

#### `0xfd46c` — movie_asset_name (82 bytes)

Inventory name `FUN_00edd46c`; body SHA-256 `d613970a3d8d2dbf963234e52bb77212501617a9c05a639b233a73379b5f00a2`;
18 decoded instructions over 82 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Names the movie asset and returns: the literal `ogg_video: %s` is the whole body's visible
work, so the movie container is an Ogg video stream. It takes its argument from `[ebp + 8]`
and ends in `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfd4b4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\gamelgc\mcimovie.cpp` at `0x1193440`
- `ogg_video: %s` at `0x119346c`

#### `0xfd4be` — movie_draw (496 bytes)

Inventory name `FUN_00edd4be`; body SHA-256 `2d464ca8404de0983e63f8272fe08790f8e8c928848fe604e653aef8edac572c`;
148 decoded instructions over 496 bytes;
8 direct and 9 indirect call sites.

Direct callers: `0xfc382` (inside `0xfc370`), `0xfd775` (inside `0xfd74d`), `0x31e33f` (inside `0x31de03`).

Draws the movie quad. It maps the movie texture (`Movie Texture Map failed` when that fails),
sets `0x3e99999a` (0.3) as the quad's scalar, and reads the movie state at `0xb6d9c8c` and
`0xb6d9c90` plus `0x13dc448` with offsets `0x12c` and `0x138`.
The draw itself goes through `0x2c59d0` and `0x2b3f80`, and the body ends with `jmp 0xedd500`,
which lands inside its own span rather than in another procedure. Three callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfd572` | `0x2c59d0` | FUN_010a59d0 | [T-536-0x2c59d0-FUN_010a59d0.md](T-536-0x2c59d0-FUN_010a59d0.md) |
| `0xfd5ab` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0xfd5b1` | `0xfd6ae` | FUN_00edd6ae | [T-500-0xfd6ae-FUN_00edd6ae.md](T-500-0xfd6ae-FUN_00edd6ae.md) |
| `0xfd5fe` | `0x74575` | memcpy | — |
| `0xfd628` | `0x74575` | memcpy | — |
| `0xfd67b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0xfd688` | `0x73069` | FUN_00e53069 | [T-480-0x73069-FUN_00e53069.md](T-480-0x73069-FUN_00e53069.md) |
| `0xfd6a3` | `0x7301f` | FUN_00e5301f | [T-486-0x7301f-FUN_00e5301f.md](T-486-0x7301f-FUN_00e5301f.md) |

Referenced strings (exact):

- `Movie Texture Map failed` at `0x1193404`
- `e:\bigboat\bz2\source\gamelgc\mcimovie.cpp` at `0x1193440`

### options.cpp

#### `0xfdb07` — register_graphics_options (258 bytes)

Inventory name `FUN_00eddb07`; body SHA-256 `ea1eec5cd7c42adbd3e01dc0934a1609f63f601dc4d244c4a35db7b046366a97`;
60 decoded instructions over 258 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0x10122f`, `0x11779a`, `0x119bf1`, `0x12382f` (inside `0x12368d`), `0x1cdfd9` (inside `0x1cdf3a`).

Registers the graphics options. Six option keys are pushed against the config at `0x185d43c`
and the settings object `0x12a2ec0`: `EscapeGraphic.LeftGraphicOptionsPanel.Aniso`,
`.Fog`, `.ReflectParticles`, `.Specular`, `.EMBM` and the panel's remaining key, each
registered through `0xfe0aa`. Line `0xcbf` and `0xcbc` tag the records.
It does not return: the last instruction is `jmp 0xeddc09`, a tail jump into shared code.

Final instruction `jmp 0xeddc09` is a tail jump.

1 jump(s) leave the body's span to reach shared code.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfdb1b` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdb30` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdb57` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdb70` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdb89` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdba2` | `0xfe0aa` | FUN_00ede0aa | — |
| `0xfdbe4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\options.cpp` at `0x1193504`
- `EscapeGraphic.LeftGraphicOptionsPanel.Specular` at `0x11943c0`
- `EscapeGraphic.LeftGraphicOptionsPanel.EMBM` at `0x11943f0`
- `EscapeGraphic.RightGraphicOptionsPanel.Shadow` at `0x119441c`
- `EscapeGraphic.LeftGraphicOptionsPanel.ReflectParticles` at `0x119444c`
- `EscapeGraphic.LeftGraphicOptionsPanel.Aniso` at `0x11948e4`
- `EscapeGraphic.LeftGraphicOptionsPanel.Fog` at `0x1194910`
- `Enumeration of DX9 Devices/Device Modes not created. Options will not be interesting.` at `0x1194940`
- `Enumeration of DX9 Devices/Device Modes not finished. Options will not be interesting.` at `0x1194998`

#### `0xfe0aa` — find_cfg_element (142 bytes)

Inventory name `FUN_00ede0aa`; body SHA-256 `d269bbe93bbaf6194c8e52b9f1206c6da50b6e39885275dbe1f4f95e3944bad2`;
39 decoded instructions over 142 bytes;
2 direct and 2 indirect call sites.

Direct callers: `0xfdb1b` (inside `0xfdb07`), `0xfdb30` (inside `0xfdb07`), `0xfdb57` (inside `0xfdb07`), `0xfdb70` (inside `0xfdb07`), `0xfdb89` (inside `0xfdb07`), `0xfdba2` (inside `0xfdb07`), `0xfe2e8` (inside `0xfe2a0`), `0xfe2f9` (inside `0xfe2a0`), `0xfe30a` (inside `0xfe2a0`), `0xfe31b` (inside `0xfe2a0`), `0xfe32c` (inside `0xfe2a0`), `0xfe33d` (inside `0xfe2a0`), `0x10054a`, `0x10056a`, `0x10058a`.

Looks up one `.cfg` element for the options UI. It reads the gate byte `0x148c206` first and
refuses with `Could not find .cfg element '%s'. Reminder: mods do *NOT* own the UI` at line
`0xa58`, so the UI definition stays with the stock configuration. Three sites inside `0xfdb07`
call it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xfe0bd` | `0x326e78` | FUN_01106e78 | [T-155-0x326e78-FUN_01106e78.md](T-155-0x326e78-FUN_01106e78.md) |
| `0xfe102` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\options.cpp` at `0x1193504`
- `Could not find .cfg element '%s'. Reminder: mods do *NOT* own the UI` at `0x11947f8`

#### `0x10268a` — directx_adapter_probe (142 bytes)

Inventory name `FUN_00ee268a`; body SHA-256 `5aa570c9f3a1069f85db65523e53bdb723205cc279a10d880724dddb23c0a5e5`;
33 decoded instructions over 142 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0xfe180` (inside `0xfe138`), `0xfe3c3` (inside `0xfe354`), `0xfe805` (inside `0xfe7ba`).

The DirectX adapter probe. When the requested adapter is missing it warns with
`Warning, DirectX can't find adapter %d. Resetting to defaults and trying again.`, resets the
device through `0x2de9c0` and `0x2deaf0`, and retries the enumeration at `0x2b3f10`.
Three callers are recorded, inside `0xfe138`, `0xfe354` and `0xfe7ba`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x102691` | `0x2de9c0` | FUN_010be9c0 | [T-469-0x2de9c0-FUN_010be9c0.md](T-469-0x2de9c0-FUN_010be9c0.md) |
| `0x1026a0` | `0x2deaf0` | FUN_010beaf0 | [T-519-0x2deaf0-FUN_010beaf0.md](T-519-0x2deaf0-FUN_010beaf0.md) |
| `0x1026e8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1026f0` | `0x2b3f10` | FUN_01093f10 | [T-337-0x2b3f10-FUN_01093f10.md](T-337-0x2b3f10-FUN_01093f10.md) |
| `0x102711` | `0x2deaf0` | FUN_010beaf0 | [T-519-0x2deaf0-FUN_010beaf0.md](T-519-0x2deaf0-FUN_010beaf0.md) |

Referenced strings (exact):

- `SVWj` at `0x1093f10`
- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\options.cpp` at `0x1193504`
- `Warning, DirectX can't find adapter %d. Resetting to defaults and trying again.` at `0x1193530`

### splashscreens.cpp

#### `0x104e58` — splash_missing_file (156 bytes)

Inventory name `FUN_00ee4e58`; body SHA-256 `af734f7fc7252a67839f0617241f5c2286a9953a9fefd8072e494d26e4cf0b20`;
52 decoded instructions over 156 bytes;
6 direct and 2 indirect call sites.

Direct callers: `0x104f46` (inside `0x104ef4`).

The missing-splash reporter. Its only literal is
`FIXME: can't find file '%s' referred to from code`, so it exists to name a splash asset the
build expects; the single recorded caller is a site inside `0x104ef4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x104e5e` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x104e77` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x104e8d` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x104e98` | `0x32dd2c` | FUN_0110dd2c | [NETWORK-STATE.md](NETWORK-STATE.md) |
| `0x104ea0` | `0x72ea4` | free | — |
| `0x104ee6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\splashscreens.cpp` at `0x119526c`
- `FIXME: can't find file '%s' referred to from code` at `0x119529c`

#### `0x104ef4` — load_splash_screens (562 bytes)

Inventory name `FUN_00ee4ef4`; body SHA-256 `5f7a01aaca70af18a53616f1d30a382314b02128a75c645bb5e707b78686f2fb`;
168 decoded instructions over 562 bytes;
22 direct and 4 indirect call sites.

Direct callers: `0xfc1c2` (inside `0xfc0d4`).

Loads the splash sequence: textures named `splash%d.dds` driven by `splash%d.odf`, with
`splash` and `color` as the resource keys. Mods cannot replace them --
`Splash screens may not be removed or updated by mods` -- and the 124-byte (`0x7c`) frame
holds the loop state at `0x13dc250` and `0x13dc298`.
Its single recorded caller is a site inside `0xfc0d4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x104f12` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x104f24` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x104f36` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x104f46` | `0x104e58` | FUN_00ee4e58 | — |
| `0x104f6d` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x104f7d` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x104f96` | `0x2c5f50` | FUN_010a5f50 | [T-335-0x2c5f50-FUN_010a5f50.md](T-335-0x2c5f50-FUN_010a5f50.md) |
| `0x104fb3` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x104fc2` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x104fd1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x104fe5` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x104ffd` | `0x16af97` | FUN_00f4af97 | [ODF-BYTE4-0x16af97.md](ODF-BYTE4-0x16af97.md) |
| `0x105008` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x105023` | `0x2c4d80` | FUN_010a4d80 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x105034` | `0x163b5` | FUN_00df63b5 | [T-524-0x163b5-FUN_00df63b5.md](T-524-0x163b5-FUN_00df63b5.md) |
| `0x10503f` | `0x2c4bf0` | FUN_010a4bf0 | [T-538-0x2c4bf0-FUN_010a4bf0.md](T-538-0x2c4bf0-FUN_010a4bf0.md) |
| `0x105049` | `0x2c5f50` | FUN_010a5f50 | [T-335-0x2c5f50-FUN_010a5f50.md](T-335-0x2c5f50-FUN_010a5f50.md) |
| `0x105093` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x1050aa` | `0x2c2280` | FUN_010a2280 | [T-337-0x2c2280-FUN_010a2280.md](T-337-0x2c2280-FUN_010a2280.md) |
| `0x1050c4` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x105104` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x10511f` | `0x2c2280` | FUN_010a2280 | [T-337-0x2c2280-FUN_010a2280.md](T-337-0x2c2280-FUN_010a2280.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\splashscreens.cpp` at `0x119526c`
- `splash%d.dds` at `0x11952d0`
- `splash%d.odf` at `0x11952e0`
- `Splash screens may not be removed or updated by mods` at `0x11952f0`
- `splash` at `0x1195328`
- `color` at `0x1195330`

### editcolor.cpp

#### `0x10557e` — edit_color_draw_solid (1,398 bytes)

Inventory name `FUN_00ee557e`; body SHA-256 `4d1c9aac48221e6126c654a65ddf02640e4a804e0191a37f0c79994b9ab48e31`;
381 decoded instructions over 1,398 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0x105d1e`.

The edit-mode colour overlay draw. Two guards bound the vertex and index buffers:
`EditColor::DrawSolid underestimated verts/indices (calc %d/%d, used %d/%d). Trashed memory :(`
when the buffer was overrun, and
`EditColor::DrawSolid wants too many verts/indices (%d/%d). Skipping.` when the request is
refused.
The four counters live at `0x126b384`, `0x126b388`, `0x126b38c` and `0x126b390`, the draw
follow-up runs through `0x27254d` five times, and `0x3f800000` (1.0) is full alpha.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1055bc` | `0x2c7410` | FUN_010a7410 | [T-486-0x2c7410-FUN_010a7410.md](T-486-0x2c7410-FUN_010a7410.md) |
| `0x1055cb` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x1055eb` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x105617` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x105697` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10572f` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x105797` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x105810` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x1058ad` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x105a11` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x105a23` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x105a2a` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x105a32` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x105a3c` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x105a4a` | `0x2c93c0` | FUN_010a93c0 | [T-291-0x2c93c0-FUN_010a93c0.md](T-291-0x2c93c0-FUN_010a93c0.md) |
| `0x105a97` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x105a9c` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x105aa5` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x105ae7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\editcolor.cpp` at `0x11955c4`
- `EditColor::DrawSolid wants too many verts/indices (%d/%d). Skipping.` at `0x11955f0`
- `EditColor::DrawSolid underestimated verts/indices (calc %d/%d, used %d/%d). Trashed memory :(` at `0x1195638`

### editheight.cpp

#### `0x109158` — edit_height_draw_solid (1,390 bytes)

Inventory name `FUN_00ee9158`; body SHA-256 `c04a8c582231aebbf72911ec0b1695ccc0ecb913abf902a7d683a89322df711d`;
384 decoded instructions over 1,390 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0x1098f0`.

The height-editing twin of the colour overlay: the same two guard literals with
`EditHeight::DrawSolid` as the prefix, the counter quadruple at `0x126b478`, `0x126b47c`,
`0x126b480` and `0x126b484`, and the same five follow-up draws through `0x27254d`.
It works from a 60-byte (`0x3c`) frame with `0x433` (1,075) as its tag and `0x3f800000` (1.0)
as full alpha. One caller is recorded, inside `0x1098f0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x109196` | `0x2c7410` | FUN_010a7410 | [T-486-0x2c7410-FUN_010a7410.md](T-486-0x2c7410-FUN_010a7410.md) |
| `0x1091a5` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x1091c5` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x1091ed` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x109276` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x109301` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10937a` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x1093f6` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10948d` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x1095e2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1095f1` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1095f9` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x109601` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x10960b` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x109619` | `0x2c93c0` | FUN_010a93c0 | [T-291-0x2c93c0-FUN_010a93c0.md](T-291-0x2c93c0-FUN_010a93c0.md) |
| `0x109668` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x10966d` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x109677` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x1096b9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\editheight.cpp` at `0x1195b0c`
- `EditHeight::DrawSolid wants too many verts/indices (%d/%d). Skipping.` at `0x1195b40`
- `EditHeight::DrawSolid underestimated verts/indices (calc %d/%d, used %d/%d). Trashed memory :(` at `0x1195b88`

### edittexture.cpp

#### `0x10d716` — edit_texture_draw_solid (1,445 bytes)

Inventory name `FUN_00eed716`; body SHA-256 `b83c18faa226d7330ee13c4dba7aed8d15bd77110a56932affeb0faa7dfb3705`;
395 decoded instructions over 1,445 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0x10dee5`.

The texture-editing twin: `EditTexture::DrawSolid` guards its buffers with the same two
literals, keeps its counters at `0x126c0dc`, `0x126c0e0`, `0x126c0e4` and `0x126c0e8`, and
issues the five `0x27254d` draws.
The frame is 68 bytes (`0x44`), the tag is `0x4e7` (1,255) and `0x126c0f8` is the last state
slot it touches. One caller is recorded, inside `0x10dee5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x10d754` | `0x2c7410` | FUN_010a7410 | [T-486-0x2c7410-FUN_010a7410.md](T-486-0x2c7410-FUN_010a7410.md) |
| `0x10d763` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x10d783` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x10d7af` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x10d834` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10d8cc` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10d94a` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10d9d7` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10da74` | `0x27254d` | FUN_0105254d | [T-173-0x27254d-FUN_0105254d.md](T-173-0x27254d-FUN_0105254d.md) |
| `0x10dbd8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x10dbea` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x10dbf1` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x10dbf9` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x10dc03` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x10dc11` | `0x2c93c0` | FUN_010a93c0 | [T-291-0x2c93c0-FUN_010a93c0.md](T-291-0x2c93c0-FUN_010a93c0.md) |
| `0x10dc5e` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x10dc63` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x10dc6c` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x10dcae` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\gamelgc\edittexture.cpp` at `0x1195ff8`
- `EditTexture::DrawSolid wants too many verts/indices (%d/%d). Skipping.` at `0x1196028`
- `EditTexture::DrawSolid underestimated verts/indices (calc %d/%d, used %d/%d). Trashed memory :(` at `0x1196070`

### inithandler.cpp

#### `0x11951f` — load_error_cleanup (119 bytes)

Inventory name `FUN_00ef951f`; body SHA-256 `82ce2c430138a0292c39037e5f7eb71f083c6f6d7d47eb4916b277727c75d179`;
24 decoded instructions over 119 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x11921e`.

The load-failure handler. It writes the run state `CLEANUP` into `0x126c330` and logs
`Switching to CLEANUP, error during load seen`, so a failed load never leaves the shell in a
half-initialised state. Its single recorded caller is a site with no named owner at `0x11921e`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x119561` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x119572` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `CLEANUP` at `0x1196854`
- `e:\bigboat\bz2\source\gamelgc\inithandler.cpp` at `0x1196b00`
- `Thu May  2 23:28:28 2019` at `0x1196b30`
- `Switching to CLEANUP, error during load seen` at `0x1196b4c`

### missionhandler.cpp

#### `0x11b57d` — save_visual_world_hierarchy (1,841 bytes)

Inventory name `FUN_00efb57d`; body SHA-256 `a02c7cf1d7d038775e887a8b64127d7f031e295649e76b0b55ae15edd657d75a`;
465 decoded instructions over 1,841 bytes;
27 direct and 19 indirect call sites.

Direct callers: `0x11bcae` (inside `0x11bcae`).

Writes the mission's visual world hierarchy. It bounds the byte count and reports
`Error! VisualWorldSaveHierarchy saved too much: %d > %d, craft cfg='%s'` at line `0x7e9`,
naming the craft configuration that overflowed.
The hierarchy is written through `0x1f06f6` and `0x1f0753`, the world state lives at
`0xb6d8ddc` and `0xb6d8de0`, and the frame is 16-byte aligned (`and esp, 0xfffffff0`). The
recorded caller is a site inside itself at `0x11bcae`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11b62c` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x11b65c` | `0x2debe0` | FUN_010bebe0 | [T-507-0x2debe0-FUN_010bebe0.md](T-507-0x2debe0-FUN_010bebe0.md) |
| `0x11b6bb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11b6cd` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x11b6d4` | `0xe868` | FUN_00dee868 | [T-486-0xe868-FUN_00dee868.md](T-486-0xe868-FUN_00dee868.md) |
| `0x11b71f` | `0x1f06f6` | FUN_00fd06f6 | [T-336-0x1f06f6-FUN_00fd06f6.md](T-336-0x1f06f6-FUN_00fd06f6.md) |
| `0x11b863` | `0x1f0753` | FUN_00fd0753 | [T-309-0x1f0753-FUN_00fd0753.md](T-309-0x1f0753-FUN_00fd0753.md) |
| `0x11b8db` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11b8ed` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x11b903` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x11b936` | `0x11bcd2` | FUN_00efbcd2 | [T-584-0x11bcd2-FUN_00efbcd2.md](T-584-0x11bcd2-FUN_00efbcd2.md) |
| `0x11b96b` | `0x22298e` | FUN_0100298e | [T-523-0x22298e-FUN_0100298e.md](T-523-0x22298e-FUN_0100298e.md) |
| `0x11b995` | `0x22298e` | FUN_0100298e | [T-523-0x22298e-FUN_0100298e.md](T-523-0x22298e-FUN_0100298e.md) |
| `0x11ba2a` | `0x1d44df` | FUN_00fb44df | [T-307-0x1d44df-FUN_00fb44df.md](T-307-0x1d44df-FUN_00fb44df.md) |
| `0x11ba66` | `0xe868` | FUN_00dee868 | [T-486-0xe868-FUN_00dee868.md](T-486-0xe868-FUN_00dee868.md) |
| `0x11baac` | `0x11bcd2` | FUN_00efbcd2 | [T-584-0x11bcd2-FUN_00efbcd2.md](T-584-0x11bcd2-FUN_00efbcd2.md) |
| `0x11bb1b` | `0x22298e` | FUN_0100298e | [T-523-0x22298e-FUN_0100298e.md](T-523-0x22298e-FUN_0100298e.md) |
| `0x11bb27` | `0x2dec60` | FUN_010bec60 | [T-505-0x2dec60-FUN_010bec60.md](T-505-0x2dec60-FUN_010bec60.md) |
| `0x11bb6d` | `0x2b7900` | FUN_01097900 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x11bb78` | `0x2b7890` | FUN_01097890 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x11bb89` | `0x1f0753` | FUN_00fd0753 | [T-309-0x1f0753-FUN_00fd0753.md](T-309-0x1f0753-FUN_00fd0753.md) |
| `0x11bbfc` | `0x2b7130` | FUN_01097130 | [T-336-0x2b7130-FUN_01097130.md](T-336-0x2b7130-FUN_01097130.md) |
| `0x11bc0c` | `0x219695` | FUN_00ff9695 | [T-335-0x219695-FUN_00ff9695.md](T-335-0x219695-FUN_00ff9695.md) |
| `0x11bc35` | `0x11bcd2` | FUN_00efbcd2 | [T-584-0x11bcd2-FUN_00efbcd2.md](T-584-0x11bcd2-FUN_00efbcd2.md) |
| `0x11bc45` | `0x219695` | FUN_00ff9695 | [T-335-0x219695-FUN_00ff9695.md](T-335-0x219695-FUN_00ff9695.md) |
| `0x11bc86` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x11bca5` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Error! VisualWorldSaveHierarchy saved too much: %d > %d, craft cfg='%s'` at `0x1197348`

#### `0x11c360` — request_exit_simulator (120 bytes)

Inventory name `FUN_00efc360`; body SHA-256 `1f59fafa2dd501946bb660070023100267151a7b24e242514c2be7d78dc95a31`;
24 decoded instructions over 120 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x11c911` (inside `0x11c72a`).

Requests simulator exit: it sets the exit byte `0x129aa1c` to 1, writes run state `2` into
`0x126c330`, and logs `Switching to CLEANUP, Exit Simulator Requested` with the `CLEANUP`
state name. Two callers are recorded, inside `0x11c72a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11c3c1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11c3d2` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `CLEANUP` at `0x1196854`
- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Switching to CLEANUP, Exit Simulator Requested` at `0x11970a4`

#### `0x11c425` — abort_simulator (106 bytes)

Inventory name `FUN_00efc425`; body SHA-256 `b15e0efbe9e3c8a21b0d7407e024b55f3e301b84fb68147aeaf17b612141bbd1`;
19 decoded instructions over 106 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x11cbf8` (inside `0x11ca18`), `0x11dbcf`, `0x1a5c1e` (inside `0x1a5ba4`), `0x1d0506` (inside `0x1d04d6`), `0x1e9f8b` (inside `0x1e9e6a`), `0x2073c0` (inside `0x207370`).

Aborts the simulator and names the reason: `ABORTING simulator: %s` with `ABORT` as the
logged state. Three callers are recorded, inside `0x11ca18`, `0x1a5ba4` and one unnamed site
at `0x11dbcf`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11c460` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11c479` | `0x1e93e1` | FUN_00fc93e1 | [T-293-0x1e93e1-FUN_00fc93e1.md](T-293-0x1e93e1-FUN_00fc93e1.md) |
| `0x11c488` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `ABORTING simulator: %s` at `0x1197084`
- `ABORT` at `0x119709c`

#### `0x11c556` — mission_load_ok (213 bytes)

Inventory name `FUN_00efc556`; body SHA-256 `6455b633cda3ce049965d1b889a60b8a8e53820f870e0daeb7e8982783691f4b`;
51 decoded instructions over 213 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0x11ce59` (inside `0x11cde4`).

The successful-load path: it logs `Switching to CLEANUP, Load Mission OKed`, keeps the
mission record at `0x12629e0`, and works from a 1,056-byte (`0x420`) frame.
`0x333a35`, `0x21cf5e` and `0x2b3bf0` are the shell, asset and mission steps it runs before
the state change; the single recorded caller is a site inside `0x11cde4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11c571` | `0x333a35` | FUN_01113a35 | [VARITEM-STRING-PEEK-TWIN-0x333a35.md](VARITEM-STRING-PEEK-TWIN-0x333a35.md) |
| `0x11c5ac` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x11c5b7` | `0x21cf5e` | FUN_00ffcf5e | [T-508-0x21cf5e-FUN_00ffcf5e.md](T-508-0x21cf5e-FUN_00ffcf5e.md) |
| `0x11c5bc` | `0x1189a9` | FUN_00ef89a9 | [T-556-0x1189a9-FUN_00ef89a9.md](T-556-0x1189a9-FUN_00ef89a9.md) |
| `0x11c5c9` | `0x2b3bf0` | FUN_01093bf0 | [T-336-0x2b3bf0-FUN_01093bf0.md](T-336-0x2b3bf0-FUN_01093bf0.md) |
| `0x11c609` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11c61a` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |
| `0x11c624` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `CLEANUP` at `0x1196854`
- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Switching to CLEANUP, Load Mission OKed` at `0x1197034`

#### `0x11d283` — prepare_saves_directory (1,100 bytes)

Inventory name `FUN_00efd283`; body SHA-256 `333f5a9a6036869f139e58034a88630d53cf7068d89d61b3ce22cfd6b8094742`;
298 decoded instructions over 1,100 bytes;
36 direct and 11 indirect call sites.

Direct callers: `0x11d158` (inside `0x11d0e7`), `0x11dcba` (inside `0x11dc49`).

Prepares the save directory. It creates the path and refuses with
`Unable to create saves directory \"%s\"`, falling back to the name `Unknown` when the mission
has none.
The 1,264-byte (`0x4f0`) frame holds four offsets -- `0x4ac`, `0x4b0`, `0x4c0` and the mission
record `0x12629e0` -- and the directory work runs through `0x318e53`, `0x32f453`, `0x32f46b`,
`0x32f4af`, `0x32f55c` and `0x32e891`. Two callers are recorded, inside `0x11d0e7` and
`0x11dc49`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11d28d` | `0x73a29` | __EH_prolog3_GS | — |
| `0x11d2ca` | `0x318e53` | FUN_010f8e53 | [T-185-0x318e53-FUN_010f8e53.md](T-185-0x318e53-FUN_010f8e53.md) |
| `0x11d2d1` | `0x318e53` | FUN_010f8e53 | [T-185-0x318e53-FUN_010f8e53.md](T-185-0x318e53-FUN_010f8e53.md) |
| `0x11d2dc` | `0x32f453` | FUN_0110f453 | [T-506-0x32f453-FUN_0110f453.md](T-506-0x32f453-FUN_0110f453.md) |
| `0x11d2e7` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x11d32b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11d347` | `0x32f46b` | FUN_0110f46b | [T-539-0x32f46b-FUN_0110f46b.md](T-539-0x32f46b-FUN_0110f46b.md) |
| `0x11d35b` | `0x32f4af` | FUN_0110f4af | [T-532-0x32f4af-FUN_0110f4af.md](T-532-0x32f4af-FUN_0110f4af.md) |
| `0x11d38e` | `0x32f55c` | FUN_0110f55c | [T-513-0x32f55c-FUN_0110f55c.md](T-513-0x32f55c-FUN_0110f55c.md) |
| `0x11d3a1` | `0x32e891` | FUN_0110e891 | [T-337-0x32e891-FUN_0110e891.md](T-337-0x32e891-FUN_0110e891.md) |
| `0x11d3bf` | `0x32f55c` | FUN_0110f55c | [T-513-0x32f55c-FUN_0110f55c.md](T-513-0x32f55c-FUN_0110f55c.md) |
| `0x11d3dd` | `0x21c6de` | FUN_00ffc6de | [FUN3D-LOADSAVEGAME.md](FUN3D-LOADSAVEGAME.md) |
| `0x11d402` | `0x21db72` | FUN_00ffdb72 | [T-335-0x21db72-FUN_00ffdb72.md](T-335-0x21db72-FUN_00ffdb72.md) |
| `0x11d416` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x11d426` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x11d45e` | `0x17bde` | FUN_00df7bde | [T-331-0x17bde-FUN_00df7bde.md](T-331-0x17bde-FUN_00df7bde.md) |
| `0x11d472` | `0x17a77` | FUN_00df7a77 | [T-331-0x17a77-FUN_00df7a77.md](T-331-0x17a77-FUN_00df7a77.md) |
| `0x11d481` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x11d48c` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x11d49d` | `0x32f57a` | FUN_0110f57a | [T-337-0x32f57a-FUN_0110f57a.md](T-337-0x32f57a-FUN_0110f57a.md) |
| `0x11d4c9` | `0x17c0e` | FUN_00df7c0e | [T-335-0x17c0e-FUN_00df7c0e.md](T-335-0x17c0e-FUN_00df7c0e.md) |
| `0x11d556` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x11d579` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x11d5a3` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x11d5b9` | `0x32db91` | FUN_0110db91 | [T-260-0x32db91-FUN_0110db91.md](T-260-0x32db91-FUN_0110db91.md) |
| `0x11d5c8` | `0x318e7e` | FUN_010f8e7e | [T-145-0x318e7e-FUN_010f8e7e.md](T-145-0x318e7e-FUN_010f8e7e.md) |
| `0x11d5e7` | `0x32db91` | FUN_0110db91 | [T-260-0x32db91-FUN_0110db91.md](T-260-0x32db91-FUN_0110db91.md) |
| `0x11d5fc` | `0x318e7e` | FUN_010f8e7e | [T-145-0x318e7e-FUN_010f8e7e.md](T-145-0x318e7e-FUN_010f8e7e.md) |
| `0x11d614` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x11d666` | `0x31868b` | FUN_010f868b | [T-145-0x31868b-FUN_010f868b.md](T-145-0x31868b-FUN_010f868b.md) |
| `0x11d670` | `0x318847` | FUN_010f8847 | [T-172-0x318847-FUN_010f8847.md](T-172-0x318847-FUN_010f8847.md) |
| `0x11d678` | `0x318847` | FUN_010f8847 | [T-172-0x318847-FUN_010f8847.md](T-172-0x318847-FUN_010f8847.md) |
| `0x11d694` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x11d69b` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x11d6c2` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x11d6c9` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Unknown` at `0x118d924`
- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Unable to create saves directory "%s"` at `0x1196e78`

#### `0x11d776` — close_mission_escape (439 bytes)

Inventory name `FUN_00efd776`; body SHA-256 `c30d3558646255881f58907b463ae204ae99d1f0f4d2d7c008713d66302ba91b`;
103 decoded instructions over 439 bytes;
15 direct and 0 indirect call sites.

Direct callers: `0x11c0a8`.

Closes a mission on Escape: it sets the run state to `ESCAPE` and logs
`Setting run state to %s closing mission escape`, reading the world count `0x123d730` and the
flags at `0xb6cdf64` and `0xb6cdf65`.
The mission handler reaches it from a site with no named owner at `0x11c0a8`, so the key
handler is outside the contracted set.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11d77e` | `0x1876a` | FUN_00df876a | [T-509-0x1876a-FUN_00df876a.md](T-509-0x1876a-FUN_00df876a.md) |
| `0x11d7aa` | `0x117541` | FUN_00ef7541 | [CORE-VIEWMODE.md](CORE-VIEWMODE.md) |
| `0x11d7b8` | `0x117541` | FUN_00ef7541 | [CORE-VIEWMODE.md](CORE-VIEWMODE.md) |
| `0x11d7d6` | `0x314428` | FUN_010f4428 | [T-323-0x314428-FUN_010f4428.md](T-323-0x314428-FUN_010f4428.md) |
| `0x11d816` | `0x314428` | FUN_010f4428 | [T-323-0x314428-FUN_010f4428.md](T-323-0x314428-FUN_010f4428.md) |
| `0x11d822` | `0x1962c8` | FUN_00f762c8 | [T-481-0x1962c8-FUN_00f762c8.md](T-481-0x1962c8-FUN_00f762c8.md) |
| `0x11d827` | `0x19609b` | FUN_00f7609b | [T-268-0x19609b-FUN_00f7609b.md](T-268-0x19609b-FUN_00f7609b.md) |
| `0x11d82c` | `0x195f80` | FUN_00f75f80 | [T-268-0x195f80-FUN_00f75f80.md](T-268-0x195f80-FUN_00f75f80.md) |
| `0x11d879` | `0x314428` | FUN_010f4428 | [T-323-0x314428-FUN_010f4428.md](T-323-0x314428-FUN_010f4428.md) |
| `0x11d888` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |
| `0x11d8ab` | `0x314428` | FUN_010f4428 | [T-323-0x314428-FUN_010f4428.md](T-323-0x314428-FUN_010f4428.md) |
| `0x11d8b8` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x11d8c5` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x11d909` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11d91c` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Setting run state to %s closing mission escape` at `0x1196ddc`
- `ESCAPE` at `0x1196e0c`

#### `0x11d92d` — close_mission_pause (135 bytes)

Inventory name `FUN_00efd92d`; body SHA-256 `90c7135b604ecbb59dcffcc74326bb1b8b1ddb1aeec71bb19ed66309a04baa73`;
29 decoded instructions over 135 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x11bf86`.

Closes a mission on pause: run state `PAUSE`, log line
`Setting run state to %s closing mission pause`, and the same `0x126c9a4` state slot the
Escape path uses. `0x14b8530` is the input state it reads and `0x37345010` its only float
constant. One caller is recorded, at `0x11bf86`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11d92d` | `0x1876a` | FUN_00df876a | [T-509-0x1876a-FUN_00df876a.md](T-509-0x1876a-FUN_00df876a.md) |
| `0x11d994` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11d9ae` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Setting run state to %s closing mission pause` at `0x1196da4`
- `PAUSE` at `0x1196dd4`

#### `0x11d9b4` — close_mission_edit (154 bytes)

Inventory name `FUN_00efd9b4`; body SHA-256 `7d6e4b1b4cf2d966b5b4c7ea3f05008d1996e38531373a91ceca597cfec33a00`;
33 decoded instructions over 154 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x11c094`.

Closes a mission from the editor: run state `EDIT`, log line
`Setting run state to %s closing mission edit`, with `0x12a2ec0` as the settings object and
`0x4b8` (1,208) as the record tag.
Like its pause sibling it calls `0x1876a` first and tests the result, then writes the state.
One caller is recorded, at `0x11c094`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11d9b4` | `0x1876a` | FUN_00df876a | [T-509-0x1876a-FUN_00df876a.md](T-509-0x1876a-FUN_00df876a.md) |
| `0x11d9cf` | `0x116e5a` | FUN_00ef6e5a | [CORE-VIEWMODE.md](CORE-VIEWMODE.md) |
| `0x11da2e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11da48` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `EDIT` at `0x1192714`
- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Setting run state to %s closing mission edit` at `0x1196d74`

#### `0x11ded8` — determine_shell_cfg_file (598 bytes)

Inventory name `FUN_00efded8`; body SHA-256 `507c3aa306faa36d48326f94a1dd38b5c6c02dccee78916e0bf711486cdc6cad`;
178 decoded instructions over 598 bytes;
9 direct and 9 indirect call sites.

Direct callers: `0xafb46` (inside `0xaf9dc`), `0xafb57` (inside `0xaf9dc`), `0xafb68` (inside `0xaf9dc`), `0xb1381` (inside `0xb129b`), `0x122947` (inside `0x1228e0`), `0x1237c8` (inside `0x12368d`), `0x1c84d9` (inside `0x1c835c`), `0x1c86bc` (inside `0x1c8531`).

Asks the UI rescaler for the shell configuration file. It runs the Lua function
`DetermineShellCfgFile` from `uirescaler.lua`, reports a failure as
`Error running lua function 'DetermineShellCfgFile': %s`, and chooses between the
resolution-specific `%s_%dx%d.cfg` and plain `%s.cfg`.
The result is written to `0xb6d9c98` through the Lua bridge `0x21dfa2` / `0x21e08b` and the
file helpers `0xe692` and `0x6502c`. Three callers are recorded, inside `0xaf9dc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11def2` | `0x21dfa2` | FUN_00ffdfa2 | [T-335-0x21dfa2-FUN_00ffdfa2.md](T-335-0x21dfa2-FUN_00ffdfa2.md) |
| `0x11df03` | `0x21e08b` | FUN_00ffe08b | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x11e004` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11e091` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e09a` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x11e0ab` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e0be` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e0cf` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x11e11d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `uirescaler.lua` at `0x11970d4`
- `DetermineShellCfgFile` at `0x11970e4`
- `Error running lua function 'DetermineShellCfgFile': %s` at `0x11970fc`
- `%s.cfg` at `0x1197134`
- `%s_%dx%d.cfg` at `0x119713c`
- `Using expanded shell UI file of '%s'` at `0x119714c`

#### `0x11e146` — mission_failed (89 bytes)

Inventory name `FUN_00efe146`; body SHA-256 `5c5f68a8b2bb6e4ee7d79dba771422fde26919b1f0a6892ed99d29316959948f`;
17 decoded instructions over 89 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0xa01ca` (inside `0xa018c`), `0x192d81` (inside `0x192be8`).

Ends the mission as failed: it sets the run state to `FAILURE` and logs
`Mission Failed, ending with FAILURE`. Two callers are recorded, inside `0xa018c` and
`0x192be8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11e146` | `0x1876a` | FUN_00df876a | [T-509-0x1876a-FUN_00df876a.md](T-509-0x1876a-FUN_00df876a.md) |
| `0x11e188` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11e199` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Mission Failed, ending with FAILURE` at `0x1196e44`
- `FAILURE` at `0x1196e68`

#### `0x11e19f` — mission_succeeded (89 bytes)

Inventory name `FUN_00efe19f`; body SHA-256 `3a474dcd4825067ea1c8c5b4738a825c10292a66612e45955abd3eb3bfa05b10`;
17 decoded instructions over 89 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0xa01d4` (inside `0xa018c`), `0x192ce5` (inside `0x192be8`).

Ends the mission as succeeded: run state `SUCCESS`, log line
`Mission Succeeded, ending with SUCCESS`. It has the same two callers as the failure path,
inside `0xa018c` and `0x192be8`, so both outcomes share their trigger sites.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11e19f` | `0x1876a` | FUN_00df876a | [T-509-0x1876a-FUN_00df876a.md](T-509-0x1876a-FUN_00df876a.md) |
| `0x11e1e1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11e1f2` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `Mission Succeeded, ending with SUCCESS` at `0x1196e14`
- `SUCCESS` at `0x1196e3c`

#### `0x11e1f8` — determine_game_cfg_file (639 bytes)

Inventory name `FUN_00efe1f8`; body SHA-256 `3f516730416563e878fb2d2d2af1bf0814fd05a7a7114e4f11946cff5cbc99bb`;
188 decoded instructions over 639 bytes;
10 direct and 10 indirect call sites.

Direct callers: `0x9fae3` (inside `0x9fa75`), `0x9fb12` (inside `0x9fa75`), `0x9fb9c` (inside `0x9fb51`), `0x107739`, `0x1087fc`, `0x1088c2` (inside `0x10884f`), `0x108a3c` (inside `0x108a01`), `0x108a89` (inside `0x108a56`), `0x108aad` (inside `0x108a56`), `0x108b08` (inside `0x108ae4`), `0x108c7f` (inside `0x108ae4`), `0x10ac28`, `0x10ce2c` (inside `0x10ce12`), `0x10d249`, `0x10f708`, `0x110c1b`, `0x117665`, `0x1177bc`, `0x11780b` (inside `0x1177cb`), `0x117ad7`, `0x117b1d`, `0x117b6c` (inside `0x117b2c`), `0x119097`, `0x119169`, `0x196f86` (inside `0x196f4b`), `0x19f495` (inside `0x19f340`), `0x1a1561` (inside `0x1a145e`), `0x1a4122` (inside `0x1a40e7`), `0x1a5484`, `0x1b264a` (inside `0x1b261f`), `0x1b2ce8` (inside `0x1b2c91`), `0x1b9925`, `0x1bb9d5` (inside `0x1bb99a`), `0x1eb04e` (inside `0x1eaff5`), `0x1eb08a` (inside `0x1eaff5`).

The game-side twin of the shell resolver: it asks `uirescaler.lua` for `DetermineGameCfgFile`,
reports failure as `Error running lua function 'DetermineGameCfgFile': %s`, and picks
`%s_%dx%d.cfg` or `%s.cfg` the same way.
The destination is `0xb6d9d98`; three callers are recorded, inside `0x9fa75` and `0x9fb51`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x11e212` | `0x21dfa2` | FUN_00ffdfa2 | [T-335-0x21dfa2-FUN_00ffdfa2.md](T-335-0x21dfa2-FUN_00ffdfa2.md) |
| `0x11e223` | `0x21e08b` | FUN_00ffe08b | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x11e2c2` | `0x21f83f` | FUN_00fff83f | [MENU-VIDEO-CONFIG-GET-0x21f83f.md](MENU-VIDEO-CONFIG-GET-0x21f83f.md) |
| `0x11e34d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x11e3da` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e3e3` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x11e3f4` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e407` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x11e418` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x11e466` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\missionhandler.cpp` at `0x1196d24`
- `Wed May  8 23:04:37 2019` at `0x1196d58`
- `uirescaler.lua` at `0x11970d4`
- `%s.cfg` at `0x1197134`
- `%s_%dx%d.cfg` at `0x119713c`
- `DetermineGameCfgFile` at `0x1197174`
- `Error running lua function 'DetermineGameCfgFile': %s` at `0x119718c`
- `Using expanded game UI file of '%s'` at `0x11971c4`

### shellhandler.cpp

#### `0x1228e0` — build_shell_instant (532 bytes)

Inventory name `FUN_00f028e0`; body SHA-256 `5db2e34dda3728430f9db930ff969b3eaadebd1bd4bbef6aa88cc9a9f5c2a542`;
157 decoded instructions over 532 bytes;
26 direct and 3 indirect call sites.

Direct callers: `0x120cf0`.

Builds the instant-action shell page. It resolves the `|ShellInstant` control, attaches an
`ExtraOptions` page and refuses a missing one with `Extra options page for '%s' not found!`.
The AIP list windows it wires are `ExtraOptions.Instant.AIPListWindow.AIPList` and the
`ExtraOptions2` sibling, with page state at `0x126d470` and the shell hooks `0x3169d6`,
`0x318e2d` and `0x1e8d82`. One caller is recorded, at `0x120cf0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x12290f` | `0x3169d6` | FUN_010f69d6 | [T-172-0x3169d6-FUN_010f69d6.md](T-172-0x3169d6-FUN_010f69d6.md) |
| `0x122947` | `0x11ded8` | FUN_00efded8 | — |
| `0x12295a` | `0x70dd8` | FUN_00e50dd8 | [T-321-0x70dd8-FUN_00e50dd8.md](T-321-0x70dd8-FUN_00e50dd8.md) |
| `0x122969` | `0x326e78` | FUN_01106e78 | [T-155-0x326e78-FUN_01106e78.md](T-155-0x326e78-FUN_01106e78.md) |
| `0x1229a9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1229c1` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x1229d1` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x1229e1` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x1229f1` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a08` | `0x1e8d82` | FUN_00fc8d82 | [T-235-0x1e8d82-FUN_00fc8d82.md](T-235-0x1e8d82-FUN_00fc8d82.md) |
| `0x122a12` | `0x1e9119` | FUN_00fc9119 | [T-235-0x1e9119-FUN_00fc9119.md](T-235-0x1e9119-FUN_00fc9119.md) |
| `0x122a1c` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a2c` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a3c` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a4c` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a63` | `0x1e8d82` | FUN_00fc8d82 | [T-235-0x1e8d82-FUN_00fc8d82.md](T-235-0x1e8d82-FUN_00fc8d82.md) |
| `0x122a6d` | `0x333966` | FUN_01113966 | [VARITEM-INTEGER-VALUE-RESOLVE-0x333966.md](VARITEM-INTEGER-VALUE-RESOLVE-0x333966.md) |
| `0x122a76` | `0x1e9119` | FUN_00fc9119 | [T-235-0x1e9119-FUN_00fc9119.md](T-235-0x1e9119-FUN_00fc9119.md) |
| `0x122a80` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122a90` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122aa0` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122ab0` | `0x318e2d` | FUN_010f8e2d | [T-172-0x318e2d-FUN_010f8e2d.md](T-172-0x318e2d-FUN_010f8e2d.md) |
| `0x122ac7` | `0x1e8d82` | FUN_00fc8d82 | [T-235-0x1e8d82-FUN_00fc8d82.md](T-235-0x1e8d82-FUN_00fc8d82.md) |
| `0x122ad1` | `0x333966` | FUN_01113966 | [VARITEM-INTEGER-VALUE-RESOLVE-0x333966.md](VARITEM-INTEGER-VALUE-RESOLVE-0x333966.md) |
| `0x122ada` | `0x1e9119` | FUN_00fc9119 | [T-235-0x1e9119-FUN_00fc9119.md](T-235-0x1e9119-FUN_00fc9119.md) |
| `0x122aeb` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\shellhandler.cpp` at `0x119750c`
- `Thu May  2 23:28:34 2019` at `0x119753c`
- `|ShellInstant` at `0x1197b64`
- `ExtraOptions` at `0x1198810`
- `Extra options page for '%s' not found!` at `0x1198820`
- `ExtraOptions.Instant.AIPListWindow.AIPList` at `0x1198848`
- `ExtraOptions2.Instant.AIPListWindow.AIPList` at `0x1198874`
- `ExtraOptions3.Instant.AIPListWindow.AIPList` at `0x11988a0`
- `ExtraOptions4.Instant.AIPListWindow.AIPList` at `0x11988cc`
- `ExtraOptions.Instant.HumanRecyListWindow.RecyList` at `0x11988f8`
- `ExtraOptions2.Instant.HumanRecyListWindow.RecyList` at `0x119892c`
- `ExtraOptions3.Instant.HumanRecyListWindow.RecyList` at `0x1198960`
- `ExtraOptions4.Instant.HumanRecyListWindow.RecyList` at `0x1198994`
- `ExtraOptions.Instant.CPURecyListWindow.RecyList` at `0x11989c8`
- `ExtraOptions2.Instant.CPURecyListWindow.RecyList` at `0x11989f8`
- `ExtraOptions3.Instant.CPURecyListWindow.RecyList` at `0x1198a2c`
- `ExtraOptions4.Instant.CPURecyListWindow.RecyList` at `0x1198a60`

#### `0x1244f7` — shell_handler_done (79 bytes)

Inventory name `FUN_00f044f7`; body SHA-256 `298dc937b0ccec696282861df11cc429d0045ab43140b27e82f16f601e6e4312`;
13 decoded instructions over 79 bytes;
1 direct and 0 indirect call sites.

Direct callers: `0xfc089` (inside `0xfc06f`).

The `ShellHandler::Done()` marker: it writes the build stamp and the literal
`ShellHandler::Done()` into the log record at `0xb642060`, so the shell's completion is
visible in the log. Its single recorded caller is a site inside `0xfc06f`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x124530` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\gamelgc\shellhandler.cpp` at `0x119750c`
- `Thu May  2 23:28:34 2019` at `0x119753c`
- `ShellHandler::Done()` at `0x1197558`

## Limits

- Module binding is a lower bound: gamelgc code without a gamelgc __FILE__ reference is outside this scope.
- The module closes at twenty-nine procedures; run-state values are reported as the literals the bodies write.
- The three edit-mode overlays share their guard shape but are separate bodies with separate counters.
- No body was executed; the FPU masks, Lua resolution choice and save-directory name are static readings.

<!-- procedure-contracts:0xf9694 0xfbc34 0xfc76a 0xfd055 0xfd46c 0xfd4be 0xfdb07 0xfe0aa 0x10268a 0x104e58 0x104ef4 0x10557e 0x109158 0x10d716 0x11951f 0x11b57d 0x11c360 0x11c425 0x11c556 0x11d283 0x11d776 0x11d92d 0x11d9b4 0x11ded8 0x11e146 0x11e19f 0x11e1f8 0x1228e0 0x1244f7 -->
