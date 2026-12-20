# fun3d/constructionrigt.cpp contracts: the template build-matrix bodies and their initialiser

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **4 / 4,824 bytes** of
them bound to `constructionrigt.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| constructionrigt.cpp | 4 | 4,824 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 2 | `0xb9690`, `0xba744` |

## Contracts

### constructionrigt.cpp

#### `0xb9690` — parse_build_matrix_t (1,869 bytes)

Inventory name `FUN_00e99690`; body SHA-256 `c14b240b03a22ace577edb873c77117d442ac5e4378d1c09746e58db37890c2f`;
417 decoded instructions over 1,869 bytes;
21 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The `t` variant of the build-matrix reader: same warning (`0x11883d0`) and same four row dumps
(`0x1188440` through `0x11884a0`), but its matrix state sits at `0xa04` and `0xa30` rather than
at the sibling file's offsets.
It works on the vectors at `0x24` through `0x90`, the counter at `0xa64`, and also touches
`0xa4`, `0x19c`, `0x478`, `0x2e8`, `0x528`, `0x674`, `0x98`, `0xa8`, `0xb8`, `0x123d72c`,
`0x126d8c8` and the slots `0x12572a0` through `0x12572d0`.
Its call graph matches the sibling except for the local delegate `0xe9a744`; it also calls
`0x3365b0` twice, `0xff7b9b` twice and `0x100605e` twice. No direct caller is recorded, and it
ends with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xb972a` | `0xba744` | FUN_00e9a744 | — |
| `0xb9760` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0xb9793` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0xb97ca` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xb984d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb98d5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb995d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb99e5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb9a0a` | `0x225407` | FUN_01005407 | [T-556-0x225407-FUN_01005407.md](T-556-0x225407-FUN_01005407.md) |
| `0xb9a4e` | `0x225c62` | FUN_01005c62 | [T-309-0x225c62-FUN_01005c62.md](T-309-0x225c62-FUN_01005c62.md) |
| `0xb9aa4` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0xb9adb` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xb9b5d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb9bde` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb9c5f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb9ce0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xb9d28` | `0x271ac0` | FUN_01051ac0 | [T-173-0x271ac0-FUN_01051ac0.md](T-173-0x271ac0-FUN_01051ac0.md) |
| `0xb9d5d` | `0x27191c` | FUN_0105191c | [T-146-0x27191c-FUN_0105191c.md](T-146-0x27191c-FUN_0105191c.md) |
| `0xb9d8d` | `0x22605e` | FUN_0100605e | [T-309-0x22605e-FUN_0100605e.md](T-309-0x22605e-FUN_0100605e.md) |
| `0xb9db8` | `0x22605e` | FUN_0100605e | [T-309-0x22605e-FUN_0100605e.md](T-309-0x22605e-FUN_0100605e.md) |
| `0xb9dd2` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\constructionrigt.cpp` at `0x1188368`
- `Thu May  2 23:47:20 2019` at `0x118839c`
- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`

#### `0xba2ca` — apply_build_matrix_t (709 bytes)

Inventory name `FUN_00e9a2ca`; body SHA-256 `37a5d37dedeb7ccf0db11b7e7bcc55cdaeb99eeaa3894df9da82d80fbfb9a2cc`;
164 decoded instructions over 709 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0xba261` (inside `0xba231`), `0xbd00e` (inside `0xbcf44`), `0xbd4b5` (inside `0xbd3a5`).

The apply pass in the `t` file: 709 bytes, `ret 0x10`, with the same warning and the same four
row literals.
Its matrix state is `0xa04` and `0xa30`, the vectors run `0x20` through `0x78`, and it touches
the object fields `0x19c`, `0x478` and `0x2e8`.
Four log calls carry the diagnostics, and `0x10514ca`, `0x3365b0` and `0xff7b9b` are called
once each. Three call sites reach it, including `0xba231`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xba321` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0xba34e` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0xba385` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xba408` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xba485` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xba502` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xba57f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\constructionrigt.cpp` at `0x1188368`
- `Thu May  2 23:47:20 2019` at `0x118839c`
- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`

#### `0xba744` — build_matrix_command_t (1,779 bytes)

Inventory name `FUN_00e9a744`; body SHA-256 `ed5212bef5b8459405e605939795b2ccb576d4e54ccb2f33b14a3cc95e2398d5`;
393 decoded instructions over 1,779 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0xb972a` (inside `0xb9690`), `0xba69e` (inside `0xba58f`), `0xbc2f6` (inside `0xbc24a`), `0x1a4739` (inside `0x1a4648`).

The wide matrix body of the `t` file: 1,779 bytes, `ret 0x14`, eight log calls, `0xffe843`
twice, `0x3365b0` twice and `0xff7b9b` twice, then `0xffe7a7`, `0x1050a63`, `0x10514ca` and
`0x1051661` once each.
Its state is at `0xa04`, `0xa30`, `0xa60` through `0xa68` and the table `0x11fd344`, with the
vectors at `0x20` through `0x90` and the pair `0x16d4`/`0x1710`.
Four call sites reach it, including `0xb972a`, `0xba58f` and `0x1a4648`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xba7a5` | `0x21e843` | FUN_00ffe843 | [T-607-0x21e843-FUN_00ffe843.md](T-607-0x21e843-FUN_00ffe843.md) |
| `0xba7f9` | `0x21e7a7` | FUN_00ffe7a7 | [T-335-0x21e7a7-FUN_00ffe7a7.md](T-335-0x21e7a7-FUN_00ffe7a7.md) |
| `0xba851` | `0x21e843` | FUN_00ffe843 | [T-607-0x21e843-FUN_00ffe843.md](T-607-0x21e843-FUN_00ffe843.md) |
| `0xba8a0` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0xba8d7` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xba95a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xba9df` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbaa64` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbaae9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbab16` | `0x270a63` | FUN_01050a63 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0xbab4d` | `0x2714ca` | FUN_010514ca | [T-444-0x2714ca-FUN_010514ca.md](T-444-0x2714ca-FUN_010514ca.md) |
| `0xbab8b` | `0x271661` | FUN_01051661 | [T-335-0x271661-FUN_01051661.md](T-335-0x271661-FUN_01051661.md) |
| `0xbabe6` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0xbac1d` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0xbaca2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbad1f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbad9c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbae19` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbae2c` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\constructionrigt.cpp` at `0x1188368`
- `Thu May  2 23:47:20 2019` at `0x118839c`
- `WARN: buildmatrix invalid line %d for team %d's crig(%s) -> buildClass '%s'. Non-compressable matrix in XSI?` at `0x11883d0`
- ` Mat r = %.2f %.2f %.2f %.2f` at `0x1188440`
- ` Mat u = %.2f %.2f %.2f %.2f` at `0x1188460`
- ` Mat f = %.2f %.2f %.2f %.2f` at `0x1188480`
- ` Mat p = %.2f %.2f %.2f %.2f` at `0x11884a0`

#### `0xbaf66` — rig_init_t (467 bytes)

Inventory name `FUN_00e9af66`; body SHA-256 `e051be33a0940df87fb6e2f52296c33b73e8879cf9c55eec1679104a5b10d1a9`;
96 decoded instructions over 467 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0xbb254`.

The `t` file's initialiser: it resolves `hp_special` (`0x11883b8`) and `hp_com` (`0x11883c4`),
shares the entity-size refusal (`0x11879b4`), and fills the limb blocks at `0xa00` through
`0xa60` and `0xa3c` through `0xa5c`.
It uses the four slots `0x12592b0` through `0x12592e0`, the control words at `0xa1a`,
`0xa1b`, `0xa20` and `0xa24`, and the gait table `0x3190`; it ends by masking `[esi + 0x2e8]`
with `0x8000`.
It calls `0xfd3296` twice and `0xf631a7` once, with the log pair once; one caller is recorded,
inside `0xbb254`, and it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xbaf6d` | `0x739f5` | __EH_prolog3 | — |
| `0xbaf7a` | `0x1831a7` | FUN_00f631a7 | [T-327-0x1831a7-FUN_00f631a7.md](T-327-0x1831a7-FUN_00f631a7.md) |
| `0xbb012` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xbb01f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0xbb03a` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0xbb053` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0xbb131` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\constructionrigt.cpp` at `0x1188368`
- `Thu May  2 23:47:20 2019` at `0x118839c`
- `hp_special` at `0x11883b8`
- `hp_com` at `0x11883c4`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The `t` file's bodies mirror the sibling's shape at different offsets; shared purpose is an inference from the literals, not proof.
- The row dumps constrain the matrix format but do not prove its field order.
- No body was executed; the sibling comparison is a static reading of two images.

<!-- procedure-contracts:0xb9690 0xba2ca 0xba744 0xbaf66 -->
