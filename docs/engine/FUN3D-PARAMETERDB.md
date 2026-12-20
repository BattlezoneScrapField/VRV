# fun3d/parameterdb.cpp contracts: ODF opening, the parse cache and the label/block parser

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **7 / 4,404 bytes** of
them bound to `parameterdb.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| parameterdb.cpp | 7 | 4,404 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x126d8db` | 3 | `0x16929d`, `0x1693aa`, `0x16ace9` |
| `0xb65bd94` | 3 | `0x1690cf`, `0x16982c`, `0x16a8b3` |
| `0x1586d60` | 2 | `0x16a6c0`, `0x16a8b3` |

## Contracts

### parameterdb.cpp

#### `0x1690cf` — open_odf_file (390 bytes)

Inventory name `FUN_00f490cf`; body SHA-256 `aac03ae3acee0d2f9003f39729c195df144860f446c7b5487b98c409aa7c6119`;
114 decoded instructions over 390 bytes;
7 direct and 5 indirect call sites.

Direct callers: `0x1c5c75` (inside `0x1c5c35`).

Opens one ODF by name: it copies the filename into a `0x104`-byte buffer inside a `0x15c`
frame, refuses a blank name with `Requested opening of a blank ODF filename. Ignoring.`
(`0x11a2408`), and otherwise normalises the path through `0x110dd81` and `0xdfe17b`.
It checks the cache header at `0xb65bd94`, bumps the reference count at `[eax + 0x494]`, reads
the file through the import at `0x11336f8`, allocates the text buffer with `0xe52e9b` (capped
at `0x800000`), and hands the bytes to the parser `0xf4982c`.
Two stream bindings, `0x1133890` and `0x11338d4`, wrap the file, `0x1133880` releases it and
`0xe52ea4` frees the buffer. The cookie lives at `0x123c034`; one caller is recorded, inside
`0x1c5c35`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x169127` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169148` | `0x1e17b` | FUN_00dfe17b | [T-330-0x1e17b-FUN_00dfe17b.md](T-330-0x1e17b-FUN_00dfe17b.md) |
| `0x169199` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x1691e7` | `0x16982c` | FUN_00f4982c | — |
| `0x1691f7` | `0x72ea4` | free | — |
| `0x16923d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x16924e` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`
- `Requested opening of a blank ODF filename. Ignoring.` at `0x11a2408`

#### `0x16929d` — warn_prototype_mismatch (269 bytes)

Inventory name `FUN_00f4929d`; body SHA-256 `adba2f3b981489d8459f0e33c8c67a979ddd1e20c43cfb2dbf073d0332f3697a`;
80 decoded instructions over 269 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x1e4c8` (inside `0x1e460`), `0x1e545` (inside `0x1e4dd`), `0x1e5c2` (inside `0x1e55a`), `0x1e63f` (inside `0x1e5d7`), `0x1e6b6` (inside `0x1e654`), `0x1e72e` (inside `0x1e6c9`), `0x1e7a8` (inside `0x1e743`).

The prototype-mismatch warning: `WARNING: ODF %s, [%s]::%s tries to point to %s %s, but found a
prototype...` (`0x11a1fb0`), issued at warning level 2 with the source location written into
`0xb642058` through `0xb642069`.
It formats three `std::string` locals -- each carrying the 15-byte SSO buffer (`push 0xf`) --
through the shared formatter `0xf4a22a`, logs with `0x110d6a8`, and repeats the same text via
`0xff7b9b` when `0x126d8db` is set.
The temporaries are released with `0xdf20ed` and the frame closes in `0xe539d3`; seven call
sites reach it, all inside the `0x1e460` family of parameter blocks.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1692a4` | `0x73a29` | __EH_prolog3_GS | — |
| `0x1692e5` | `0x16a22a` | FUN_00f4a22a | [T-206-0x16a22a-FUN_00f4a22a.md](T-206-0x16a22a-FUN_00f4a22a.md) |
| `0x169349` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169384` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x16938f` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x169397` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16939f` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1693a4` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `WARNING: ODF %s, [%s]::%s tries to point to %s %s, but found a prototype class. Might want to check ODFs` at `0x11a1fb0`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`

#### `0x1693aa` — warn_missing_parameter (269 bytes)

Inventory name `FUN_00f493aa`; body SHA-256 `2c12129590e54c4c25813a47f1cb12f37757019b5457ca24222ffb35fb513b4a`;
80 decoded instructions over 269 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x1e4aa` (inside `0x1e460`), `0x1e527` (inside `0x1e4dd`), `0x1e5a4` (inside `0x1e55a`), `0x1e621` (inside `0x1e5d7`), `0x1e697` (inside `0x1e654`), `0x1e713` (inside `0x1e6c9`), `0x1e78d` (inside `0x1e743`).

The missing-parameter warning, twin of the prototype one: `WARNING: ODF %s, [%s]::%s tries to
point to %s %s, but couldn't find it` (`0x11a1ee0`), also at warning level 2.
The shape is the same: three `std::string` locals with the 15-byte SSO buffer (`push 0xf`), the
`0xf4a22a` formatter, `0x110d6a8` for the log and `0xff7b9b` for the verbose repeat gated on
`0x126d8db`.
The temporaries are released with `0xdf20ed` and the frame closes in `0xe539d3`; seven call
sites reach it, in the same `0x1e460` family.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1693b1` | `0x73a29` | __EH_prolog3_GS | — |
| `0x1693f2` | `0x16a22a` | FUN_00f4a22a | [T-206-0x16a22a-FUN_00f4a22a.md](T-206-0x16a22a-FUN_00f4a22a.md) |
| `0x169456` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169491` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x16949c` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1694a4` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1694ac` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1694b1` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `WARNING: ODF %s, [%s]::%s tries to point to %s %s, but couldn't find it. Might want to check ODFs` at `0x11a1ee0`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`

#### `0x16982c` — parse_odf_text (2,411 bytes)

Inventory name `FUN_00f4982c`; body SHA-256 `65240ea91b127da72c2e47b2dcf39e54919263e8b694e21c481e2e9563d0c82a`;
622 decoded instructions over 2,411 bytes;
46 direct and 3 indirect call sites.

Direct callers: `0x1691e7` (inside `0x1690cf`), `0x16a999` (inside `0x16a8b3`).

The ODF text parser proper: a `0xc88`-byte frame that splits the block stream into label/value
pairs and reports `Uhoh - malformed ODF '%s'. Recently opened ODFs:` (`0x11a24b8`) when a block
does not parse.
Its duplicate diagnostics are `Duplicate block ['%s'] in file '%s'` (`0x11a2468`), `Duplicate
label '%s' in file '%s' block ['%s']` (`0x11a24ec`), `Couldn't insert block for '%s' into list`
(`0x11a248c`) and `Could not add to filelist :(` (`0x11a2440`), plus the container guard
`list<T> too long` (`0x1185d8c`) and the literal `NULL` (`0x119f2c0`).
It walks the file cache at `0xb65bd94`/`0xb65bd98` and the recently-opened ring at
`0x1608f98`/`0x1608fa4`, with the object fields `0x498`, `0x49c` and `0x4a0`, and uses the
imports at `0x1133360`, `0x1133904` and `0x1133958`.
It calls the path helper `0x110dd81` seven times, the log `0x110d6a8` five times, `0xdedb5b`
four times and `memset` three times; two callers are recorded, inside `0x1690cf` and
`0x16a8b3`, and the body ends by jumping to `0xf49db5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x169838` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x169868` | `0x1bf4ad` | FUN_00f9f4ad | [T-335-0x1bf4ad-FUN_00f9f4ad.md](T-335-0x1bf4ad-FUN_00f9f4ad.md) |
| `0x16988e` | `0x7458d` | memset | — |
| `0x1698bc` | `0x1df14` | FUN_00dfdf14 | [T-330-0x1df14-FUN_00dfdf14.md](T-330-0x1df14-FUN_00dfdf14.md) |
| `0x1698d8` | `0x1dfae` | FUN_00dfdfae | [T-330-0x1dfae-FUN_00dfdfae.md](T-330-0x1dfae-FUN_00dfdfae.md) |
| `0x1698f4` | `0x1f299` | FUN_00dff299 | [T-330-0x1f299-FUN_00dff299.md](T-330-0x1f299-FUN_00dff299.md) |
| `0x16993c` | `0x1ebf1` | FUN_00dfebf1 | [T-330-0x1ebf1-FUN_00dfebf1.md](T-330-0x1ebf1-FUN_00dfebf1.md) |
| `0x16994b` | `0x1e068` | FUN_00dfe068 | [T-330-0x1e068-FUN_00dfe068.md](T-330-0x1e068-FUN_00dfe068.md) |
| `0x169965` | `0x1e17b` | FUN_00dfe17b | [T-330-0x1e17b-FUN_00dfe17b.md](T-330-0x1e17b-FUN_00dfe17b.md) |
| `0x1699bb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169a04` | `0x7458d` | memset | — |
| `0x169a13` | `0x7458d` | memset | — |
| `0x169b14` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169b21` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169b2c` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169b40` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169b6e` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x169b9f` | `0x16a3a7` | FUN_00f4a3a7 | [T-328-0x16a3a7-FUN_00f4a3a7.md](T-328-0x16a3a7-FUN_00f4a3a7.md) |
| `0x169bbf` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x169c1a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169c30` | `0x1e2f9` | FUN_00dfe2f9 | [T-330-0x1e2f9-FUN_00dfe2f9.md](T-330-0x1e2f9-FUN_00dfe2f9.md) |
| `0x169c4e` | `0x1eaf4` | FUN_00dfeaf4 | [T-330-0x1eaf4-FUN_00dfeaf4.md](T-330-0x1eaf4-FUN_00dfeaf4.md) |
| `0x169c6d` | `0x1f2ea` | FUN_00dff2ea | [T-330-0x1f2ea-FUN_00dff2ea.md](T-330-0x1f2ea-FUN_00dff2ea.md) |
| `0x169c7e` | `0x1f034` | FUN_00dff034 | [T-573-0x1f034-FUN_00dff034.md](T-573-0x1f034-FUN_00dff034.md) |
| `0x169ca9` | `0x1ed23` | FUN_00dfed23 | [T-330-0x1ed23-FUN_00dfed23.md](T-330-0x1ed23-FUN_00dfed23.md) |
| `0x169cb8` | `0x1e10f` | FUN_00dfe10f | [T-330-0x1e10f-FUN_00dfe10f.md](T-330-0x1e10f-FUN_00dfe10f.md) |
| `0x169ccd` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x169d1e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169d30` | `0x1e10f` | FUN_00dfe10f | [T-330-0x1e10f-FUN_00dfe10f.md](T-330-0x1e10f-FUN_00dfe10f.md) |
| `0x169d88` | `0x1bf5e0` | FUN_00f9f5e0 | [T-335-0x1bf5e0-FUN_00f9f5e0.md](T-335-0x1bf5e0-FUN_00f9f5e0.md) |
| `0x169da9` | `0x1bf52b` | FUN_00f9f52b | [T-501-0x1bf52b-FUN_00f9f52b.md](T-501-0x1bf52b-FUN_00f9f52b.md) |
| `0x169dbb` | `0x1e068` | FUN_00dfe068 | [T-330-0x1e068-FUN_00dfe068.md](T-330-0x1e068-FUN_00dfe068.md) |
| `0x169dc9` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |
| `0x169eda` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x169ef5` | `0x16a43b` | FUN_00f4a43b | [T-656-0x16a43b-FUN_00f4a43b.md](T-656-0x16a43b-FUN_00f4a43b.md) |
| `0x169f1f` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x169f82` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x169f94` | `0x1e36c` | FUN_00dfe36c | [T-330-0x1e36c-FUN_00dfe36c.md](T-330-0x1e36c-FUN_00dfe36c.md) |
| `0x169fd3` | `0x1f34e` | FUN_00dff34e | [T-332-0x1f34e-FUN_00dff34e.md](T-332-0x1f34e-FUN_00dff34e.md) |
| `0x169fe4` | `0x1f0e7` | FUN_00dff0e7 | [T-573-0x1f0e7-FUN_00dff0e7.md](T-573-0x1f0e7-FUN_00dff0e7.md) |
| `0x16a00b` | `0x1ee55` | FUN_00dfee55 | [T-330-0x1ee55-FUN_00dfee55.md](T-330-0x1ee55-FUN_00dfee55.md) |
| `0x16a071` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x16a07d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x16a17a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x16a182` | `0x16a6c0` | FUN_00f4a6c0 | — |
| `0x16a18d` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |

Referenced strings (exact):

- `list<T> too long` at `0x1185d8c`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `NULL` at `0x119f2c0`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`
- `Could not add to filelist :(` at `0x11a2440`
- `Duplicate block ['%s'] in file '%s'` at `0x11a2468`
- `Couldn't insert block for '%s' into list` at `0x11a248c`
- `Uhoh - malformed ODF '%s'. Recently opened ODFs:` at `0x11a24b8`
- `Duplicate label '%s' in file '%s' block ['%s']` at `0x11a24ec`

#### `0x16a6c0` — dump_recent_odfs (191 bytes)

Inventory name `FUN_00f4a6c0`; body SHA-256 `734457a158c22f7682063a67403cca2ddeba635a95010bc1174362d917b2d025`;
45 decoded instructions over 191 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0xee1c2` (inside `0xee085`), `0x16a182` (inside `0x16982c`), `0x217afc` (inside `0x217a5b`), `0x217c9c` (inside `0x217b9b`), `0x22f60e` (inside `0x22f3a2`), `0x2bf078` (inside `0x2beaa0`).

The diagnostic dump: it prints `Last few opened ODFs:` (`0x11a23dc`) and then, walking the ring
at `0x1586d5c`/`0x1586d60`, up to three entries as ` %d : %s` (`0x11a23f4`).
Each entry is a `0x18`-byte node whose string sits at offset `0x14`; the loop stops after the
third line (`cmp edi, 2`, `jg`), so a deep recursion prints only the most recent few.
Two log calls at level 3; six callers are recorded, including `0x16982c`, `0x217b9b` and
`0x2beaa0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x16a6fb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x16a75e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`
- `Last few opened ODFs:` at `0x11a23dc`
- ` %d : %s` at `0x11a23f4`

#### `0x16a8b3` — open_odf_by_name (325 bytes)

Inventory name `FUN_00f4a8b3`; body SHA-256 `fcda7db06d749ef9cf0697e89a510400671d13d990117d2279fdb8312a275cdd`;
95 decoded instructions over 325 bytes;
15 direct and 2 indirect call sites.

Direct callers: `0x3e27a`, `0xfcaa0`, `0x103f07` (inside `0x103ee7`), `0x104fe5` (inside `0x104ef4`), `0x11e51b`, `0x11e6fb` (inside `0x11e65c`), `0x11fb2b` (inside `0x11f8fc`), `0x121879`, `0x121f01` (inside `0x121dde`), `0x12383d` (inside `0x12368d`), `0x164d4b` (inside `0x164c72`), `0x168410` (inside `0x1683f1`), `0x1973cd` (inside `0x197375`), `0x1a060f` (inside `0x1a05c7`), `0x1a08ba` (inside `0x1a086c`), `0x1a19d0` (inside `0x1a1966`), `0x1a53f8`, `0x1ab5fb` (inside `0x1ab552`), `0x1bf8ad` (inside `0x1bf74c`), `0x1c0466` (inside `0x1c0426`), `0x1c272d` (inside `0x1c26a5`), `0x1c6822` (inside `0x1c679a`), `0x1ca893` (inside `0x1ca792`), `0x1ce2df` (inside `0x1ce188`), `0x1d643e` (inside `0x1d6408`), `0x1e8744` (inside `0x1e8706`), `0x1f1b69` (inside `0x1f1b34`), `0x1f2a38` (inside `0x1f2733`), `0x2290eb`, `0x22ab6f` (inside `0x22aa34`), `0x22f4ee` (inside `0x22f3a2`), `0x238b33` (inside `0x238ab1`), `0x26bf2f` (inside `0x26bedf`), `0x28d8bc` (inside `0x28d836`), `0x2f377e` (inside `0x2f2c30`), `0x2f623f` (inside `0x2f48d0`), `0x2f65f7` (inside `0x2f48d0`), `0x2f6b91` (inside `0x2f48d0`), `0x318b43` (inside `0x3189c8`).

The open-by-name entry point: it rejects a blank filename with the same `Requested opening of a
blank ODF filename. Ignoring.` (`0x11a2408`), then looks the name up in the cache at
`0xb65bd94`.
On a cache hit it increments the reference count at `[esi + 0x494]` and returns through
`0xf9f4ad`, `0xf9f4f8` and `0xf9f52b`; on a miss it creates the reader with `0xe45126`, records
the name in the ring at `0x1586d60`/`0x1586d64` (`0x18`-byte nodes), and calls the parser
`0xf4982c`.
The reader is driven through its vtable slots `[eax + 4]` and `[edx + 0x18]`, several name
strings are built with `0xdf6406`, and the object is released with `0xe451f3`; twelve call
sites are recorded, including `0x3e27a`, `0xfcaa0`, `0x103ee7` and `0x11e51b`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x16a8ba` | `0x73a29` | __EH_prolog3_GS | — |
| `0x16a8d8` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x16a8ee` | `0x1e17b` | FUN_00dfe17b | [T-330-0x1e17b-FUN_00dfe17b.md](T-330-0x1e17b-FUN_00dfe17b.md) |
| `0x16a909` | `0x1bf4ad` | FUN_00f9f4ad | [T-335-0x1bf4ad-FUN_00f9f4ad.md](T-335-0x1bf4ad-FUN_00f9f4ad.md) |
| `0x16a915` | `0x1bf4f8` | FUN_00f9f4f8 | [T-532-0x1bf4f8-FUN_00f9f4f8.md](T-532-0x1bf4f8-FUN_00f9f4f8.md) |
| `0x16a91a` | `0x1bf52b` | FUN_00f9f52b | [T-501-0x1bf52b-FUN_00f9f52b.md](T-501-0x1bf52b-FUN_00f9f52b.md) |
| `0x16a927` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x16a93e` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x16a95a` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x16a96e` | `0x1e7bd` | FUN_00dfe7bd | [T-332-0x1e7bd-FUN_00dfe7bd.md](T-332-0x1e7bd-FUN_00dfe7bd.md) |
| `0x16a97a` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16a999` | `0x16982c` | FUN_00f4982c | — |
| `0x16a9a6` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x16a9e9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x16a9f2` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`
- `Requested opening of a blank ODF filename. Ignoring.` at `0x11a2408`

#### `0x16ace9` — typed_lookup (549 bytes)

Inventory name `FUN_00f4ace9`; body SHA-256 `0aba106fbd8258bb4be034475f28d841e91bdee7b2e0a185c82a12752013748d`;
166 decoded instructions over 549 bytes;
15 direct and 3 indirect call sites.

Direct callers: `0x4279d` (inside `0x42782`), `0x432cc` (inside `0x43278`), `0x43439` (inside `0x43278`), `0x4423d` (inside `0x441ed`), `0x44252` (inside `0x441ed`), `0x44c15`, `0x4537c` (inside `0x451f6`), `0xbb44e` (inside `0xbb2ce`), `0xbb4c0` (inside `0xbb2ce`), `0xbf14c` (inside `0xbf0f7`), `0x12a435` (inside `0x12a1d9`), `0x12a4e3` (inside `0x12a1d9`), `0x12bf88` (inside `0x12bd53`), `0x12bfff` (inside `0x12bd53`), `0x12eeb3` (inside `0x12ee60`), `0x1308f0` (inside `0x13089c`), `0x130c79` (inside `0x130aaa`), `0x130d61` (inside `0x130aaa`), `0x13b4e0` (inside `0x13b360`), `0x13b552` (inside `0x13b360`), `0x1494ac` (inside `0x149457`), `0x14def8` (inside `0x14dd64`), `0x14dfc8` (inside `0x14dd64`), `0x159c5b` (inside `0x157a45`), `0x159c80` (inside `0x157a45`), `0x159ca5` (inside `0x157a45`), `0x159cca` (inside `0x157a45`), `0x168f46` (inside `0x168ef2`), `0x17973b` (inside `0x179687`), `0x17b760` (inside `0x17b6ac`), `0x181adf` (inside `0x181a61`), `0x181b93` (inside `0x181a61`), `0x1a0688` (inside `0x1a05c7`), `0x1a0982` (inside `0x1a086c`), `0x1a1a66` (inside `0x1a1966`), `0x1f932d` (inside `0x1f92cb`), `0x200b5e` (inside `0x200b0a`), `0x203795` (inside `0x203751`), `0x239722`, `0x239746`, `0x239765`, `0x247694` (inside `0x247640`), `0x24a2f6` (inside `0x24a24c`), `0x28386a` (inside `0x2836d1`), `0x28392c` (inside `0x2836d1`), `0x283972` (inside `0x2836d1`), `0x285905` (inside `0x2858bb`), `0x28595c` (inside `0x2858bb`), `0x286bca` (inside `0x286b29`), `0x287b62` (inside `0x287abb`), `0x287bc9` (inside `0x287abb`), `0x288985` (inside `0x2888eb`), `0x2889f3` (inside `0x2888eb`), `0x28de00` (inside `0x28d836`), `0x28de33` (inside `0x28d836`), `0x28efbf` (inside `0x28d836`), `0x28fdc5` (inside `0x28fcd8`), `0x28ff82` (inside `0x28fcd8`).

The typed lookup: it resolves a name with `0xf4979a`, fetches the object with `0xdfe460`, and
rejects a wrong class with `ERROR: ODF %s, [%s]::%s is supposed to be an GameObjectClass, but
isn't` (`0x11a20a0`), appending ` .. looks like WeaponClass instead` (`0x11a20fc`) or ` .. looks
like OrdnanceClass instead` (`0x11a2120`) after probing the vtable slots `[edx + 0x10]`,
`[eax + 0xc]` and `[eax + 8]`.
A miss is reported at info level as `INFO: Tried to find %s, [%s]::%s, but it's missing. Most of
the time t...` (`0x11a2148`), except for four sentinel ids (`0xc66ac`, `0x98e5dc2`, `0xd4f4075`,
`0xd73f3702`) and when `0x126d8db` is set.
Three strings are formatted with `0xf4a22a` and released with `0xdf20ed` six times; twelve call
sites are recorded, including `0x42782`, `0x441ed`, `0x451f6` and `0xbb2ce`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x16acf0` | `0x73a29` | __EH_prolog3_GS | — |
| `0x16ad03` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x16ad21` | `0x1e460` | FUN_00dfe460 | [T-304-0x1e460-FUN_00dfe460.md](T-304-0x1e460-FUN_00dfe460.md) |
| `0x16ad7b` | `0x16a22a` | FUN_00f4a22a | [T-206-0x16a22a-FUN_00f4a22a.md](T-206-0x16a22a-FUN_00f4a22a.md) |
| `0x16adab` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x16add7` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x16ade1` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16ade9` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16adf1` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16ae88` | `0x16a22a` | FUN_00f4a22a | [T-206-0x16a22a-FUN_00f4a22a.md](T-206-0x16a22a-FUN_00f4a22a.md) |
| `0x16aee6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x16aef1` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16aef9` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16af01` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x16af08` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `ERROR: ODF %s, [%s]::%s is supposed to be an GameObjectClass, but isn't. Please check ODFs` at `0x11a20a0`
- ` .. looks like WeaponClass instead` at `0x11a20fc`
- ` .. looks like OrdnanceClass instead` at `0x11a2120`
- `INFO: Tried to find %s, [%s]::%s, but it's missing. Most of the time this is intentional.` at `0x11a2148`
- `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` at `0x11a23b0`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The ODF grammar is reconstructed from the parser's own literals; the full key table is not enumerated.
- The cache node stride and string offset are read from the loop, not proven by a layout declaration.
- No body was executed; the cache hit and miss paths are a static reading.

<!-- procedure-contracts:0x1690cf 0x16929d 0x1693aa 0x16982c 0x16a6c0 0x16a8b3 0x16ace9 -->
