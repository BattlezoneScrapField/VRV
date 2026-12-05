# FBX animation loading: the entry and the `Scene` opener

This page contracts the two animation entries of `graphics/meshread.cpp` that open the animation file:
**2 procedures / 479 bytes**, of which
`0` (0 bytes) were not cited before.

The file stands at `29/29` bound procedures
cited, `0` uncited. Counting rule: a procedure counts as cited once an engine page contracts it.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The entry opens the animation file, records the LOD float into `0xb6cdf14`, opens the `Scene` node and
hands its result to `0x2e3ced`, which [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) already contracts; this page
stops at that boundary and links it rather than citing it twice.

## Contracts

## `0x2df625` — read_fbx_animation (250 bytes)

Inventory name `FUN_010bf625`; body SHA-256 `40f93f9f86637d3d48f8a09aad0fa9f2a95caf1002ba53f420bd213ddfc37d0a`;
64 decoded instructions over 250 bytes.

Direct callers: `0x2eb1b3`.

The animation entry. It keeps the caller's name in `esi`, calls `dword ptr [0x1133bd0]` and holds the
returned `eax` as the open file in `edi`; the name goes to `0xe4502c`, and a false result reports
`MeshMan::ReadFBX: can't open animation file %s` through `0x32d6a8` at line `0x1613` and returns zero.
On success it calls `0x2e38ca` with the file in `ecx` and the manager in `edx`; a zero scene reports
`MeshMan::ReadFBX: can't read animation file %s` at line `0x161a` and also returns zero.
Otherwise it copies the float at `+0x324` of the manager into `0xb6cdf14`, calls `0x11139d5`, hands the
scene and the manager to `0x2e3ced`, then calls `dword ptr [edx]` on the file and returns the chunk
reader's result.

| measured | value |
|---|---|
| contracted calls | `0x2e38ca` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadFBX: can't open animation file %s` at `0x11d0ef4`
- `MeshMan::ReadFBX: can't read animation file %s` at `0x11d0f44`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2df63a` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x2df67e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2df691` | `0x2e38ca` | FUN_010c38ca | — |
| `0x2df6d6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2df702` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x2df70b` | `0x2e3ced` | FUN_010c3ced | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |

## `0x2e38ca` — open_scene (229 bytes)

Inventory name `FUN_010c38ca`; body SHA-256 `ddc97b1ebf46a1e7bd8703295c5216674b41787f84f58fe36a4f598c826b1913`;
69 decoded instructions over 229 bytes.

Direct callers: `0x2df691`, `0x2e32bd`.

The scene opener. It pushes `0x1185e00` and the object into `dword ptr [0x1133a80]` and keeps the
result in `ebx`, then clears a `0x54`-byte local with `0xe5458d` (memset) and passes that local in
`ecx` with two stack arguments to `0xe3208f`.
`ebx`'s first dword is loaded into `esi` and the object's first dword into `eax`; the body then calls
`dword ptr [eax + 4]` and `dword ptr [esi + 0x64]`.
When the second call returns false it reports line `0xefd` with the literal at `0x11d0e44`, releases
the object through `dword ptr [0x1133b28]` and falls through to `mov eax, edi` with `edi` still zero.
On success it resolves the literal `Scene` (`0x11d0e3c`) through `0x1133be0`, attaches the node with
`0x1133a84`, releases the object the same way and returns the node after `0xe539d3`.

| measured | value |
|---|---|
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Scene` at `0x11d0e3c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e38d1` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2e38f5` | `0x7458d` | memset | — |
| `0x2e3904` | `0x5208f` | FUN_00e3208f | [T-336-0x5208f-FUN_00e3208f.md](T-336-0x5208f-FUN_00e3208f.md) |
| `0x2e396d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e39a9` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

## Limits

- The two entries are contracted at their calls, failure literals and the fields they read; the animation record layout is not established.
- `0x1133bd0`, `0xe4502c`, `0xe3208f` and the other thunks are recorded as call sites only.
- The literal at `0x11d0e44` and the argument at `0x1185e00` are left unnamed: neither resolves to a printable string in the capture.
- The manager field `+0x324` and the global `0xb6cdf14` are named by their measured offsets only.

<!-- procedure-contracts:0x2df625 0x2e38ca -->
