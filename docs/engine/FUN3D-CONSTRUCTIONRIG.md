# fun3d/constructionrig.cpp contracts: the build matrix, its rows and the rig initialiser

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **4 / 5,233 bytes** of
them bound to `constructionrig.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| constructionrig.cpp | 4 | 5,233 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 2 | `0x13920c`, `0x13aad8` |

## Contracts

### constructionrig.cpp

#### `0x13920c` — parse_build_matrix (1,869 bytes)

Inventory name `FUN_00f1920c`; body SHA-256 `d0fbb14f9d0c9060613138e948a8a3cc5aff4af7f0f413b1e60b0ebb984f40d9`;
417 decoded instructions over 1,869 bytes;
21 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The build-matrix reader: it parses the team's construction-rig matrix line by line and warns on a
malformed one with `WARN: buildmatrix invalid line %d for team %d's crig(%s) -` (`0x11883d0`).
On failure it dumps the four rows it was building -- `Mat r` (`0x1188440`), `Mat u`
(`0x1188460`), `Mat f` (`0x1188480`) and `Mat p` (`0x11884a0`) -- through eight calls to
`0x110d6a8`, so the diagnostic carries the matrix and not only a line number.
The matrix state lives at `0x934` and `0x960` with the vectors at `0x24` through `0x90` and the
counter at `0x994`; the body also touches `0xa4`, `0x19c`, `0x478`, `0x2e8`, `0x528`, `0x674`,
`0x98`, `0xa8`, `0xb8`, the join table `0x123d72c`, `0x126d8c8` and the slots `0x12572a0`
through `0x12572d0`.
It builds through `0x3365b0` twice, `0xff7b9b` twice and `0x100605e` twice, and delegates to
`0xf1aad8`, `0x10514ca`, `0x1005407`, `0x1005c62`, `0x1051ac0` and `0x105191c`. No direct
caller is recorded; it ends with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1392a6` | `0x13aad8` | FUN_00f1aad8 | — |
| `0x1392dc` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0x13930f` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x139346` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1393c9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x139451` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1394d9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x139561` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x139586` | `0x225407` | FUN_01005407 | [T-556-0x225407-FUN_01005407.md](T-556-0x225407-FUN_01005407.md) |
| `0x1395ca` | `0x225c62` | FUN_01005c62 | [T-309-0x225c62-FUN_01005c62.md](T-309-0x225c62-FUN_01005c62.md) |
| `0x139620` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x139657` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1396d9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13975a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1397db` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13985c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1398a4` | `0x271ac0` | FUN_01051ac0 | [T-173-0x271ac0-FUN_01051ac0.md](T-173-0x271ac0-FUN_01051ac0.md) |
| `0x1398d9` | `0x27191c` | FUN_0105191c | [T-146-0x27191c-FUN_0105191c.md](T-146-0x27191c-FUN_0105191c.md) |
| `0x139909` | `0x22605e` | FUN_0100605e | [T-309-0x22605e-FUN_0100605e.md](T-309-0x22605e-FUN_0100605e.md) |
| `0x139934` | `0x22605e` | FUN_0100605e | [T-309-0x22605e-FUN_0100605e.md](T-309-0x22605e-FUN_0100605e.md) |
| `0x13994e` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`
- `e:\bigboat\bz2\source\fun3d\constructionrig.cpp` at `0x119c628`
- `Sun Apr 28 19:58:20 2019` at `0x119c658`

#### `0x139ee0` — rig_locomotion_init (876 bytes)

Inventory name `FUN_00f19ee0`; body SHA-256 `1cf3f72bd3afb22333aba3ede13dda703477f3aca55ff35eeb41e62a4b6531c6`;
187 decoded instructions over 876 bytes;
17 direct and 0 indirect call sites.

Direct callers: `0x13b2e6`.

The rig's own initialiser: it resolves `hp_special` (`0x11883b8`), `hp_com` (`0x11883c4`) and
the four limb records `rfoot` (`0x119c674`), `rf_cntrl` (`0x119c67c`), `lfoot` (`0x119c688`)
and `lf_cntrl` (`0x119c690`).
It shares the entity-size refusal (`0x11879b4`) with the object constructor, so an oversized
entity is caught here too.
The limb blocks it fills sit at `0x930` through `0x960` and `0x96c` through `0x9bc`, with the
four 16-byte slots `0x12592b0` through `0x12592e0`, the control words at `0x94c`, `0x94d`,
`0x950`, `0x954`, `0x9a0` and `0x9a4`, and the gait tables at `0x3190` and `0x5724`.
It calls `0xfd3296` twice, `0x1099ba0` twice, `0x110c613` twice and `0xff1b18` twice, with
`memset` twice and `0xf26ab1`, `0xff1acd` and `0xdfa306` once each; it ends by masking
`[esi + 0x2e8]` with `0x8000` and returning `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x139ee7` | `0x739f5` | __EH_prolog3 | — |
| `0x139ef5` | `0x146ab1` | FUN_00f26ab1 | [T-326-0x146ab1-FUN_00f26ab1.md](T-326-0x146ab1-FUN_00f26ab1.md) |
| `0x139f3f` | `0x211acd` | FUN_00ff1acd | [T-521-0x211acd-FUN_00ff1acd.md](T-521-0x211acd-FUN_00ff1acd.md) |
| `0x139f9d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x139faa` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x139fc8` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x139fe1` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x13a0b5` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x13a0c7` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13a0e1` | `0x7458d` | memset | — |
| `0x13a0f3` | `0x211b18` | FUN_00ff1b18 | [T-493-0x211b18-FUN_00ff1b18.md](T-493-0x211b18-FUN_00ff1b18.md) |
| `0x13a15e` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x13a170` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13a188` | `0x7458d` | memset | — |
| `0x13a19b` | `0x211b18` | FUN_00ff1b18 | [T-493-0x211b18-FUN_00ff1b18.md](T-493-0x211b18-FUN_00ff1b18.md) |
| `0x13a212` | `0x1a306` | FUN_00dfa306 | [T-553-0x1a306-FUN_00dfa306.md](T-553-0x1a306-FUN_00dfa306.md) |
| `0x13a244` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `hp_special` at `0x11883b8`
- `hp_com` at `0x11883c4`
- `e:\bigboat\bz2\source\fun3d\constructionrig.cpp` at `0x119c628`
- `Sun Apr 28 19:58:20 2019` at `0x119c658`
- `rfoot` at `0x119c674`
- `rf_cntrl` at `0x119c67c`
- `lfoot` at `0x119c688`
- `lf_cntrl` at `0x119c690`

#### `0x13a3ff` — apply_build_matrix (709 bytes)

Inventory name `FUN_00f1a3ff`; body SHA-256 `ed391175cf65cfbe0850e5f74150880c74c037a2554f59871b0a9f3bfe11ecde`;
164 decoded instructions over 709 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0xb783e` (inside `0xb7774`), `0xb7ce5` (inside `0xb7bd5`), `0x13a396` (inside `0x13a366`).

A second build-matrix body, 709 bytes, sharing the same four row literals and the same warning
(`0x11883d0`).
It takes its arguments on the stack (`ret 0x10`) and reads the matrix at `0x934` and `0x960`
with the vectors at `0x20` through `0x78` and the object state at `0x19c`, `0x478` and `0x2e8`.
Four calls to `0x110d6a8` carry the diagnostics; otherwise it calls `0x10514ca`, `0x3365b0` and
`0xff7b9b` once each. Three call sites reach it, including `0x13a366`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x13a456` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0x13a483` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x13a4ba` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x13a53d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13a5ba` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13a637` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13a6b4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`
- `e:\bigboat\bz2\source\fun3d\constructionrig.cpp` at `0x119c628`
- `Sun Apr 28 19:58:20 2019` at `0x119c658`

#### `0x13aad8` — build_matrix_command (1,779 bytes)

Inventory name `FUN_00f1aad8`; body SHA-256 `adca5a5408d611ec7a96e35188e20ca8a77890db81fd54e7fc51bd59c5ef49d8`;
393 decoded instructions over 1,779 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0xb6b3f` (inside `0xb6a97`), `0x1392a6` (inside `0x13920c`), `0x13a35b` (inside `0x13a24c`), `0x1a4762` (inside `0x1a4648`).

The largest of the four matrix bodies (1,779 bytes, `ret 0x14`), with the same warning and the
same four row dumps.
It reaches further than its siblings: `0xffe843` twice, `0x3365b0` twice, `0xff7b9b` twice, then
`0xffe7a7`, `0x1050a63`, `0x10514ca` and `0x1051661` once each, plus eight log calls.
The state it writes is wider -- `0xa4`, `0x934`, `0x960`, `0x990` through `0x998`, `0x49c`,
`0x19c`, `0x478`, `0x2e8`, the table `0x11fd344` and the pair `0x16d4`/`0x1710` with the
vectors at `0x20` through `0x90`.
Four call sites reach it, including `0x1392a6`, `0x13a35b` and `0x1a4648`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x13ab39` | `0x21e843` | FUN_00ffe843 | [T-607-0x21e843-FUN_00ffe843.md](T-607-0x21e843-FUN_00ffe843.md) |
| `0x13ab8d` | `0x21e7a7` | FUN_00ffe7a7 | [T-335-0x21e7a7-FUN_00ffe7a7.md](T-335-0x21e7a7-FUN_00ffe7a7.md) |
| `0x13abe5` | `0x21e843` | FUN_00ffe843 | [T-607-0x21e843-FUN_00ffe843.md](T-607-0x21e843-FUN_00ffe843.md) |
| `0x13ac34` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x13ac6b` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x13acee` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13ad73` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13adf8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13ae7d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13aeaa` | `0x270a63` | FUN_01050a63 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x13aee1` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0x13af1f` | `0x271661` | FUN_01051661 | [T-335-0x271661-FUN_01051661.md](T-335-0x271661-FUN_01051661.md) |
| `0x13af7a` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x13afb1` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x13b036` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13b0b3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13b130` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13b1ad` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13b1c0` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`
- `e:\bigboat\bz2\source\fun3d\constructionrig.cpp` at `0x119c628`
- `Sun Apr 28 19:58:20 2019` at `0x119c658`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The shared warning proves the four bodies work on one matrix format; which caller writes versus reads a given row is not fully established.
- The row dumps are format strings, not a proven field order of the matrix record.
- No body was executed; the parse and apply split is a static reading.

<!-- procedure-contracts:0x13920c 0x139ee0 0x13a3ff 0x13aad8 -->
