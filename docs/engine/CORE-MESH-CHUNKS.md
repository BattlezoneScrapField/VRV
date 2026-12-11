# Mesh chunk contracts: the vertex, normal, colour, texture and triangle readers

This page contracts the five stream readers of `graphics/meshread.cpp`:
**5 procedures / 2,426 bytes**, leaving the
file at `29/29` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Every reader is decoded in full and hashed. The page records the limits their own guard literals state,
the strides and slot bases the instructions use, the two global axis bytes they test, and the argument
each passes to the triangle reader. The stream objects and helper bodies stay uncontracted.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2e9af5` — read_texcoords (431 bytes)

Inventory name `FUN_010c9af5`; body SHA-256 `4fe761940f502239eee1e99e41b83210126efa7a4e0f901b76f5d46a53f57329`;
144 decoded instructions over 431 bytes;
13 direct and 6 indirect call sites.

Direct callers: `0x2e9801`, `0x2e980c`.

The texture-coordinate stream reader. Its guard literal names it: `Too many vertices in: %s (have %d,
reading %d more, max = %d) in ReadTexCoords()`, raised when the running count plus the incoming count
passes 60,000 (`0xea60`).
It reads two floats per vertex into 8-byte slots based at `+0xafc9c`, tracks the maximum of the first
component across the batch with `maxss`, and on one path subtracts the slot's own value at `+0xafca0`
from a local before writing the result back.
It ends by calling `0x2ea0df` with 1 pushed.

| measured | value |
|---|---|
| constants | `0xea60` |
| structure offsets | `0x10`, `0x14`, `0x18`, `0xafc9c`, `0xafca0` |
| tail argument | `0x1` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadTexCoords()` at `0x11d0620`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9b14` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9b2a` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9b83` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9b96` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ba0` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c0a` | `0x2ea0df` | FUN_010ca0df | — |
| `0x2e9c37` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c4a` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c54` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c60` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9c6d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9c85` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9c9f` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e9ca5` — read_colors (341 bytes)

Inventory name `FUN_010c9ca5`; body SHA-256 `7089095a45830331dfef6d4d10ca04a71799904f83ba9e86784b869e76f977f9`;
111 decoded instructions over 341 bytes;
12 direct and 5 indirect call sites.

Direct callers: `0x2e97f6`.

The vertex-colour reader, named by `... in ReadColors()`. The same 60,000 guard bounds the running
count, and it reads four floats per vertex through `[0x1133370]` before packing them with a call to
`0x111823b` that receives the four components plus one stack argument.
The returned value is written into `+4` of the colour container loaded from `0xb6cdf20`, and the body
ends by calling `0x2ea0df` with 1 pushed.

| measured | value |
|---|---|
| constants | `0xea60` |
| structure offsets | `0xc`, `0x10`, `0x14`, `0x18`, `0x19`, `0x20` |
| tail argument | `0x1` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadColors()` at `0x11d0678`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9cc1` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9cd7` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d20` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d34` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d48` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d5b` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d65` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9d8d` | `0x33823b` | FUN_0111823b | [T-510-0x33823b-FUN_0111823b.md](T-510-0x33823b-FUN_0111823b.md) |
| `0x2e9db3` | `0x2ea0df` | FUN_010ca0df | — |
| `0x2e9dc1` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9dd9` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9df5` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e9dfb` — read_sinormals (371 bytes)

Inventory name `FUN_010c9dfb`; body SHA-256 `f8f2f944002635f9c6d8cd0d61edba3a0ead9d01beadc36003b4fd6c4966f115`;
117 decoded instructions over 371 bytes;
10 direct and 4 indirect call sites.

Direct callers: `0x2e97ed`.

The normal reader for the indexed stream, named by `... in ReadSINormals()`. It applies the same
60,000 guard, reads three floats per vertex into 12-byte slots at `+0xafc9c`, and then applies the two
axis flags: with `0x1258a25` set it reads the float at `+0xafca4`, negates it with `xorps` against
`0x11ff180` and stores it at slot `+8`; with `0x1258a24` set it negates the slot's first float.
It ends by calling `0x2ea0df` with 1 pushed.

| measured | value |
|---|---|
| constants | `0xc`, `0xea60` |
| axis flags read | `0x1258a25`, `0x1258a24` |
| structure offsets | `0x10`, `0x14`, `0x18`, `0xafc9c`, `0xafca4` |
| tail argument | `0x1` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadSINormals()` at `0x11d0578`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9e2b` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9e41` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9e92` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ea6` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9eb9` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ec3` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9f23` | `0x2ea0df` | FUN_010ca0df | — |
| `0x2e9f30` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9f4d` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9f69` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e9f6f` — read_vertices (367 bytes)

Inventory name `FUN_010c9f6f`; body SHA-256 `66de7845f2147083fcb4ed740a3d94a6ad50a4cd20d239b0f5196fc3983069ee`;
117 decoded instructions over 367 bytes;
10 direct and 4 indirect call sites.

Direct callers: `0x2e97be`, `0x2e9843`.

The plain vertex reader, named by `... in ReadVertices()`. It applies the 60,000 guard, adds the
incoming count to `+4` of its stream object, and reads three floats per vertex into 12-byte slots at
`+0xafc9c`.
The same two axis flags as `0x2e9dfb` do their work here: `0x1258a25` gates reading `+0xafca4`,
negating it and storing at slot `+8`; `0x1258a24` gates negating the slot's first float.
It ends by calling `0x2ea0df` with 0 pushed, which is the only one of the four readers that passes 0.

| measured | value |
|---|---|
| constants | `0xc`, `0xea60` |
| axis flags read | `0x1258a25`, `0x1258a24` |
| structure offsets | `0x10`, `0x14`, `0x18`, `0xafc9c`, `0xafca4` |
| tail argument | `0x0` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadVertices()` at `0x11d05d0`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9f9b` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9fb1` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea002` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea016` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea029` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea033` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea093` | `0x2ea0df` | FUN_010ca0df | — |
| `0x2ea0a0` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2ea0bd` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2ea0d9` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2ea0df` — read_triangles (916 bytes)

Inventory name `FUN_010ca0df`; body SHA-256 `8d3db6fbdcb46bd550b889542c2d5036bfb6ee8226d6f1d1d5769f3f8f761578`;
219 decoded instructions over 916 bytes;
12 direct and 5 indirect call sites.

Direct callers: `0x2e9c0a`, `0x2e9db3`, `0x2e9f23`, `0x2ea093`.

The triangle reader and the stream terminator the other four call. It keeps a stack window of
integers at `-0x410` and works in three measured limits: `ebx + edi` against 60,000 (`0xea60`) at entry
with the format at `0x11d0480`, `3 * (n - 2)` against `0x100` with the format at `0x11d0530`
(`MAX_FACE_INDEX`), and `edi` against 60,000 again inside the slot loop with the format at `0x11d04f4`.
The two axis flags are xor-ed here (`mov al, byte ptr [0x1258a24]` then `xor al, byte ptr [0x1258a25]`)
to pick between two
index-writing paths. The body writes 16-bit indices into `[esi + eax*2 + 0x57e5c]` and
`[esi + eax*2 + 0x7531c]`, and the triangle slots are 6-byte records based at `+0x927dc`.
It finishes by adding the incoming count into `+0xc` and into the running total at `+0x57e54`.
The three guard formats and their line numbers are recorded in the page; the caller-side meaning of
the `0`/`1` argument the other readers push is not established here.

| measured | value |
|---|---|
| constants | `0x3`, `0x6`, `0x100`, `0xea60` |
| axis flags read | `0x1258a24`, `0x1258a25` |
| structure offsets | `0xc`, `0x16`, `0x404`, `0x408`, `0x40c`, `0x410`, `0x414`, `0x415`, `0x41c`, `0x420`, `0x424`, `0x428`, `0x42c`, `0x430`, `0x434`, `0x57e54`, `0x57e5c`, `0x7531c`, `0x927dc` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many triangles in: %s (have %d, chunk has %d more, max = %d)` at `0x11d0480`
- `Too many triangles in: %s (triangles = %d, max = %d)` at `0x11d04f4`
- `Too many vertices in a tri in: %s (count = %d, MAX_FACE_INDEX = %d)` at `0x11d0530`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ea116` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea172` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea18e` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea1f2` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea238` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea398` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea3d9` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2ea3f1` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2ea423` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2ea43f` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |
| `0x2ea455` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2ea46e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## Limits

- The readers own surface is contracted: guards, strides, slot bases, axis flags and tail arguments. The stream objects they write into and the helper `0x2ea0df` receives are not reconstructed.
- `0x111823b` (the colour packing call) and the four `[0x1133370]`/`[0x113336c]` reader pointers are recorded as call sites, not as semantics.
- The `0`/`1` argument passed to `0x2ea0df` is measured per caller but its meaning is not claimed.

<!-- procedure-contracts:0x2e9af5 0x2e9ca5 0x2e9dfb 0x2e9f6f 0x2ea0df -->
