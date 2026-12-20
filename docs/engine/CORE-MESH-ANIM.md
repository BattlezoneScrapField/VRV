# Mesh animation contracts: the two entry bodies, two parsers and three key readers

This page contracts the animation cluster of `graphics/meshread.cpp`:
**7 procedures / 3,312 bytes**, leaving the
file at `29/29` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The three key readers agree on a 512-key (`0x200`) cap and a 48-byte (`0x30`) key, and their own guard
literals say so. The two parsers are contracted at their call order and messages. The key record
layout beyond its stride, the token grammar and the redundancy pass stay uncontracted.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2e3ced` — read_mesh_animation_file (297 bytes)

Inventory name `FUN_010c3ced`; body SHA-256 `3be1d46b40b61e686667953bb745459a55cb7a0e69ba6bff00ee914af1b2239a`;
82 decoded instructions over 297 bytes.

Direct callers: `0x2df70b`, `0x2e3819`.

The animation-file entry for the mesh reader. It reserves `0x88` (136) bytes through `0x72e5d`, clears
them with `0x7458d`, reads through `0x5138a`, and reports `MeshMan::ReadAnim: out of memory reading %s`
when that reservation returns null.
Two further literals name its guards: `MeshMan::ReadFBX: no animations in animation file %s` and
`MeshMan::ReadFBX: no frames in animation file %s`. On the accepted path it calls `0x2e3e16` and then
`0x513c3` to finish the file.

| measured | value |
|---|---|
| contracted calls in order | `0x2e3e16` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadAnim: out of memory reading %s` at `0x11d0860`
- `MeshMan::ReadFBX: no animations in animation file %s` at `0x11d0c64`
- `MeshMan::ReadFBX: no frames in animation file %s` at `0x11d0cf4`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e3cfd` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2e3d10` | `0x7458d` | memset | — |
| `0x2e3d1a` | `0x5138a` | FUN_00e3138a | [T-619-0x5138a-FUN_00e3138a.md](T-619-0x5138a-FUN_00e3138a.md) |
| `0x2e3d62` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3d7b` | `0x404e8` | FUN_00e204e8 | [T-331-0x404e8-FUN_00e204e8.md](T-331-0x404e8-FUN_00e204e8.md) |
| `0x2e3d85` | `0x2e3e16` | FUN_010c3e16 | — |
| `0x2e3daa` | `0x513c3` | FUN_00e313c3 | [T-337-0x513c3-FUN_00e313c3.md](T-337-0x513c3-FUN_00e313c3.md) |
| `0x2e3dfe` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

## `0x2e3e16` — parse_mesh_animation (471 bytes)

Inventory name `FUN_010c3e16`; body SHA-256 `23cf100630388b320546ab83395bfcbfd2851872aab62fa2da11913cfba0bd7c`;
115 decoded instructions over 471 bytes.

Direct callers: `0x2e3d85`.

The mesh-path animation parser. Its literals state what it reports: `FBX Import: %s contains more than
one animation`, and it calls the per-animation body `0x2e3fed`.
Three further literals name the timing conditions it reports on:
`Animation %s has animation data after animation end time, ignoring extra data`,
`Animation %s has animation data before animation start time, adjusted start time` and
`Animation %s discarded redundant animation data; please check result`.
It owns no key-table constants of its own; the numeric limits live in the key readers.

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX Import: %s contains more than one animation` at `0x11d0b60`
- `Animation %s has animation data after animation end time, ignoring extra data` at `0x11d0bc0`
- `Animation %s has animation data before animation start time, adjusted start time` at `0x11d0c10`
- `Animation %s discarded redundant animation data; please check result` at `0x11d0ca0`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e3e1d` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2e3e9d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3f0e` | `0x2e3fed` | FUN_010c3fed | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e3f5d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3f9e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3fdf` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3fe7` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

## `0x2e72c3` — read_fbx_animation_file (260 bytes)

Inventory name `FUN_010c72c3`; body SHA-256 `81e20d3ce10e370619095ec449e0a0d514bf9ef865b599a15826b0778b7fe892`;
86 decoded instructions over 260 bytes.

Direct callers: `0x2df5ef`, `0x2e3113`.

The FBX animation-file entry. Like its mesh counterpart it reports
`MeshMan::ReadAnim: out of memory reading %s` when its reservation returns null, then reads tokens
through `0x525d9` after comparing the incoming type against `0x1a` and `0xc`, and calls the parser
`0x2e73c7`.
It ends through `0x513c3`, the same finishing call the mesh-path entry uses.

| measured | value |
|---|---|
| constants | `0x1a`, `0x88` |
| contracted calls in order | `0x2e73c7` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadAnim: out of memory reading %s` at `0x11d0860`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e72dd` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e72fe` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2e730d` | `0x7458d` | memset | — |
| `0x2e7317` | `0x5138a` | FUN_00e3138a | [T-619-0x5138a-FUN_00e3138a.md](T-619-0x5138a-FUN_00e3138a.md) |
| `0x2e7361` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e7378` | `0x404e8` | FUN_00e204e8 | [T-331-0x404e8-FUN_00e204e8.md](T-331-0x404e8-FUN_00e204e8.md) |
| `0x2e7380` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e738d` | `0x2e73c7` | FUN_010c73c7 | — |
| `0x2e739f` | `0x513c3` | FUN_00e313c3 | [T-337-0x513c3-FUN_00e313c3.md](T-337-0x513c3-FUN_00e313c3.md) |

## `0x2e73c7` — parse_fbx_animation (690 bytes)

Inventory name `FUN_010c73c7`; body SHA-256 `75084d8a8566ee94a52ce25d93ea68ac6b73bf9c3a1bc6f7439831864e0eba3b`;
190 decoded instructions over 690 bytes.

Direct callers: `0x2e738d`.

The FBX-path animation parser. Its call order is measured: `0x2e7c3f` (position keys), `0x2e7abe`
(scale keys), `0x2e7e44` (rotation keys), then `0x2e7679` for the redundancy pass.
Its token checks are exact: the first read must equal `0xd` or the body returns false, a byte is
compared with `0x5f`, then `0xe` appears twice, `0x15` once and `0xd` again before the key readers run.
The `frm-` literal names the frame labels it handles, and it logs
`Animation %s: discarded redundant animation data; please check result` after the readers, closing
through `0x739d3`.

| measured | value |
|---|---|
| constants | `0xd`, `0xe`, `0x15`, `0x5f` |
| contracted calls in order | `0x2e7c3f` → `0x2e7abe` → `0x2e7e44` → `0x2e7679` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `frm-` at `0x11d070c`
- `Animation %s: discarded redundant animation data; please check result` at `0x11d0890`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e73d1` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2e73e8` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e740c` | `0x52408` | FUN_00e32408 | [T-523-0x52408-FUN_00e32408.md](T-523-0x52408-FUN_00e32408.md) |
| `0x2e7428` | `0x52408` | FUN_00e32408 | [T-523-0x52408-FUN_00e32408.md](T-523-0x52408-FUN_00e32408.md) |
| `0x2e7440` | `0x52408` | FUN_00e32408 | [T-523-0x52408-FUN_00e32408.md](T-523-0x52408-FUN_00e32408.md) |
| `0x2e7467` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e746d` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e747a` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2e74c3` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e74c9` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e74d8` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e74f4` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7516` | `0x2e7c3f` | FUN_010c7c3f | — |
| `0x2e7525` | `0x2e7abe` | FUN_010c7abe | — |
| `0x2e7534` | `0x2e7e44` | FUN_010c7e44 | — |
| `0x2e753a` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7540` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7553` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7559` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7566` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2e756c` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7572` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7578` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e75ad` | `0x2e7679` | FUN_010c7679 | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e75e0` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e7631` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e764a` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e765b` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e766c` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e7673` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

## `0x2e7abe` — read_scale_keys (384 bytes)

Inventory name `FUN_010c7abe`; body SHA-256 `0a9949be67227be08d2c62ee1e993f79ca95a1d89329ae52532797ee409eed9f`;
123 decoded instructions over 384 bytes.

Direct callers: `0x2e7525`.

The scale-key reader. Its guard literal is `Too many scale keys in anim: %s (count=%d, max=%d)` and the
cap it compares against is `0x200` (512 keys).
It reserves the key array through `0x72e4c`, clears it with `0x7458d`, and reads each key with the
`0x30`-byte (`48`) stride. Unlike the position and rotation readers it does not test either axis flag.

| measured | value |
|---|---|
| constants | `0x200` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many scale keys in anim: %s (count=%d, max=%d)` at `0x11d07f4`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e7aea` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7b1e` | `0x7458d` | memset | — |
| `0x2e7b54` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7b69` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7b7e` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7b93` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7ba7` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7bb2` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7bbd` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7c06` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e7c20` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e7c39` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e7c3f` — read_position_keys (516 bytes)

Inventory name `FUN_010c7c3f`; body SHA-256 `233bac7b8f4c8a67fcd4215bcaf85dec7969c9da855f877e0bae4b520d11e713`;
146 decoded instructions over 516 bytes.

Direct callers: `0x2e7516`.

The position-key reader, named by `Too many position keys in anim: %s (count=%d, max = %d)`; the cap is
`0x200` (512 keys) and the key stride is `0x30` (`48` bytes).
After the token reads it tests both axis bytes, `0x1258a25` and `0x1258a24`, so position keys go
through the same axis conversion the vertex readers use.

| measured | value |
|---|---|
| constants | `0x200` |
| axis flags read | `0x1258a25`, `0x1258a24` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many position keys in anim: %s (count=%d, max = %d)` at `0x11d074c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e7c74` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7ca6` | `0x7458d` | memset | — |
| `0x2e7cde` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7cf3` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7d08` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7d1d` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7d31` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7d3c` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7d47` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7e0b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e7e25` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e7e3e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e7e44` — read_rotation_keys (694 bytes)

Inventory name `FUN_010c7e44`; body SHA-256 `18f10f8525bfebea747619f8a86e5c8f3dd281413db7d6919f604e4f861ff5d1`;
189 decoded instructions over 694 bytes.

Direct callers: `0x2e7534`.

The rotation-key reader, named by `Too many rotation keys in anim: %s (read %d, max = %d)`; the cap is
`0x200` (512 keys) and the key stride is `0x30` (`48` bytes).
It tests both axis bytes `0x1258a25` and `0x1258a24` after the token reads, and it reads one more token
than the position reader before its flag tests.

| measured | value |
|---|---|
| constants | `0x200` |
| axis flags read | `0x1258a25`, `0x1258a24` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many rotation keys in anim: %s (read %d, max = %d)` at `0x11d0784`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e7e79` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7eab` | `0x7458d` | memset | — |
| `0x2e7ee2` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7ef7` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f0c` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f21` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f36` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f4a` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f55` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e7f60` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e80c2` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e80dc` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e80f5` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## Limits

- The key readers' caps, strides and flag tests are contracted; the key record layout beyond the 48-byte stride is not.
- The two entry bodies are contracted at their allocation, message and call surface; the token grammar they read stays unreconstructed.
- `0x2e3fed` (per-animation parse) and `0x2e7679` (redundancy pass) are recorded as call targets only.

<!-- procedure-contracts:0x2e3ced 0x2e3e16 0x2e72c3 0x2e73c7 0x2e7abe 0x2e7c3f 0x2e7e44 -->
