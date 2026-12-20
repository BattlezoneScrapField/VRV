# FBX envelope contracts: skin meshes, link meshes and bone weights

This page contracts the five envelope and skinning bodies of `graphics/meshread.cpp`:
**5 procedures / 2,613 bytes**, leaving the
file at `29/29` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The cluster is one pipeline: a recursive skin-envelope walk, a skinning-type gate that accepts 0 and 1,
a link-mesh resolver, a weight diagnostic gated by a global count, and the builder that closes it by
calling the link resolver and the weight check.
Each body's own failure literal is quoted; the record layout behind the fields stays open.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2e6773` — read_skin_envelopes (453 bytes)

Inventory name `FUN_010c6773`; body SHA-256 `997d35591388b62153f5e8bd975b071d784350d9d4ae204dfbddb8a4b076d020`;
126 decoded instructions over 453 bytes.

Direct callers: `0x2e6740`, `0x2e6910`.

The skin-envelope entry. A first loop walks an indexed collection (`cmp edi, eax` and `jl` at the
bottom, count from `0x1133b68`, item from `0x1133b6c`) and keeps only items whose type is 4
(`cmp eax, 4` jumps to the loop bottom otherwise): it clears a `0x100`-byte stack buffer, copies the
name into it, cuts the name at the first `__` (`0x11d08d8`) and resolves it through `+0x10`.
A failed resolve logs `FBX ReadEnvelopes: can't find skin mesh %s in: %s` through the log helper
`0x32d6a8`; a resolved one indexes `0xb6cdf28`, scales by `0x64` and calls the type gate `0x2e6938`,
whose true result clears `+0x1c4` and sets the returned flag. A second loop then walks the child
collection (`0x1133b5c` count, `0x1133b60` item) and calls `0x2e6773` on every child of a positive
count, so the walk is recursive and `or bl, al` ORs each child's result into the same flag.

| measured | value |
|---|---|
| constants | `0x64` |
| recursive | yes — the body calls itself |
| contracted calls | `0x2e6938`, `0x2e6773` |
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX ReadEnvelopes: can't find skin mesh %s in: %s` at `0x11d09d8`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e67d9` | `0x7458d` | memset | — |
| `0x2e6870` | `0x2e6938` | FUN_010c6938 | — |
| `0x2e68d1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e6910` | `0x2e6773` | FUN_010c6773 | — |
| `0x2e6931` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

## `0x2e6938` — check_skinning_type (214 bytes)

Inventory name `FUN_010c6938`; body SHA-256 `caf3a9b3e863def00ba794e2d6625f936d6611211ac831214cf6d4aae4ff5c4c`;
64 decoded instructions over 214 bytes.

Direct callers: `0x2e6870`.

The skinning-type gate. It walks the rows of one collection (`cmp edi, dword ptr [ebp - 0xc]` bounds
the loop) and tests the row type through `0x1133abc`: `test eax, eax` and `cmp eax, 1` both branch to
the same continuation, so only a type outside {0, 1} logs
`FBX ReadEnvelopes: mesh "%s" has unsupported skinning type %d in: %s` first.
Accepted and unsupported rows both reach the same `0x2e6a0e` call, whose result is ORed into the
returned byte with `or bl, al`.

| measured | value |
|---|---|
| contracted calls | `0x2e6a0e` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX ReadEnvelopes: mesh "%s" has unsupported skinning type %d in: %s` at `0x11d0a10`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e69e2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e69f2` | `0x2e6a0e` | FUN_010c6a0e | — |

## `0x2e6a0e` — read_link_mesh (369 bytes)

Inventory name `FUN_010c6a0e`; body SHA-256 `630c0f4d1dfd8bdac70aa7a1a2b30a2afa8ab65a4773b46ecd05b4f6a776dd2f`;
97 decoded instructions over 369 bytes.

Direct callers: `0x2e69f2`.

The link-mesh resolver. Like the skin entry it clears a stack buffer with `0x7458d` (memset) and
resolves the rows through `0x2e6b7f`; both bodies close with the `__security_check_cookie` call at
`0x72e4c`.
When the link mesh is missing it logs `Fbx ReadEnvelopes: can't find link mesh %s in: %s`, with the
lower-case `Fbx` prefix that distinguishes this literal from the skin entry's.

| measured | value |
|---|---|
| contracted calls | `0x2e6b7f` |
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Fbx ReadEnvelopes: can't find link mesh %s in: %s` at `0x11d092c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e6a7b` | `0x7458d` | memset | — |
| `0x2e6afb` | `0x2e6b7f` | FUN_010c6b7f | [T-638-0x2e6b7f-FUN_010c6b7f.md](T-638-0x2e6b7f-FUN_010c6b7f.md) |
| `0x2e6b51` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e6b78` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

## `0x2e6c05` — check_bone_weights (643 bytes)

Inventory name `FUN_010c6c05`; body SHA-256 `ceb09c32dc48759d495978110b04288ac1b6ac57b9601dc34de75e273a499f15`;
192 decoded instructions over 643 bytes.

Direct callers: `0x2e6759`, `0x2e7184`.

The bone-weight diagnostic. It is gated by the dword at `0x13dc450`: a zero there skips the pass
(`cmp dword ptr [0x13dc450], 0`), and the same value bounds the loop (`cmp ecx, dword ptr [0x13dc450]`).
It advances its cursor by `0x64` (100) per record, compares indices against the row count and the
record bound, and computes the reported ratio with `divss` after two calls to `0x7457b`.
Its literal is `Processing FBX %s vertex %d of %d used too many bone weights, max is %d, used %d,
%.1f%% weight not in first %d bones`, so the percentage is reported, not enforced.

| measured | value |
|---|---|
| weight gate | `0x13dc450` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Processing FBX %s vertex %d of %d used too many bone weights, max is %d, used %d, %.1f%% weight not in first %d bones` at `0x11d0960`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e6cff` | `0x7457b` | memmove | — |
| `0x2e6d13` | `0x7457b` | memmove | — |
| `0x2e6e13` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

## `0x2e6e88` — build_envelopes (934 bytes)

Inventory name `FUN_010c6e88`; body SHA-256 `82151ef188bb35f2f8aaea9f83b2f2075bd65f47f44a3a8e6b293567b2493606`;
235 decoded instructions over 934 bytes.

Direct callers: `0x2e312f`.

The envelope builder that ties the cluster together. It calls `0x72e9b` (inventory `FUN_00e52e9b`)
before its first reads, tests the `0x18`, `0x1a` and `0x19` values and the `0x5f` byte, and calls the
link resolver `0x2e722f` and the weight check `0x2e6c05`.
Three literals state its failures: `Missing envelope in: %s`, `Can't find node %s in: %s` and
`Can't find mesh %s in: %s`. The `frm-` literal (`0x11d070c`) is tested as four bytes against a name
buffer, `__` (`0x11d08d8`) cuts names, and the assert helpers `0x32f78a`/`0x32f7af` appear in its edges.
The envelope record layout beyond the fields it reads is not established.

| measured | value |
|---|---|
| constants | `0x18`, `0x19`, `0x1a`, `0x5f`, `0x64` |
| contracted calls | `0x2e722f`, `0x2e6c05` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `frm-` at `0x11d070c`
- `Missing envelope in: %s` at `0x11d08dc`
- `Can't find node %s in: %s` at `0x11d08f4`
- `Can't find mesh %s in: %s` at `0x11d0910`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e6e92` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2e6eae` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e6ee0` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e6ef3` | `0x2e722f` | FUN_010c722f | [T-313-0x2e722f-FUN_010c722f.md](T-313-0x2e722f-FUN_010c722f.md) |
| `0x2e6efa` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e6f1e` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e6f31` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e6f48` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e6f5d` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2e6fb4` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e6fc1` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2e7011` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7088` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e70b9` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e70cf` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e70dc` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7168` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7184` | `0x2e6c05` | FUN_010c6c05 | — |
| `0x2e718a` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e719c` | `0x72ea4` | free | — |
| `0x2e71a4` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |
| `0x2e71bb` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e71e7` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e71fa` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |
| `0x2e7210` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e7229` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## Limits

- The envelope pipeline is contracted at its gates, bounds, literals and calls; the envelope record layout is not established.
- `0x2e6b7f` and `0x2e722f` are recorded as call targets only.
- The two collection accessors of the skin walk (`0x1133b68`/`0x1133b6c` and `0x1133b5c`/`0x1133b60`) carry no recovered names; the page states their call sites, not that either list is the child list.
- The percentage in the bone-weight message is computed with `divss` from values the page does not reconstruct.

<!-- procedure-contracts:0x2e6773 0x2e6938 0x2e6a0e 0x2e6c05 0x2e6e88 -->
