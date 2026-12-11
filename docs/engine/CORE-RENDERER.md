# Renderer module contracts: extruded meshes and sprite banks

The [coverage ledger](COVERAGE.md) attributes a procedure to `renderer` when one of its instructions
references a `renderer` `__FILE__` string. The module has
**3 procedures / 4,148 bytes**.
This page contracts **all 3 / 4,148 bytes** of
them, so the module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| extrudemesh.cpp | 2 | 3,032 |
| sprites.cpp | 1 | 1,116 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 2 | `0x27bec0`, `0x27e7f0` |

## Contracts

### extrudemesh.cpp

#### `0x27bec0` — build_extruded_mesh_a (1,532 bytes)

Inventory name `FUN_0105bec0`; body SHA-256 `5da2df1ea091afe77aee80e4696fce4cbbb21fdd20c07ed86682a138db8fadff`;
450 decoded instructions over 1,532 bytes;
12 direct and 0 indirect call sites.

Direct callers: `0x27adb9` (inside `0x27ab90`), `0x27b815` (inside `0x27ab90`).

The extruded-mesh builder. It takes a 60-byte (`0x3c`) frame with the cookie `0x123c034`,
returns with `ret 0x20` -- eight stack arguments -- and refuses an oversized result with
`ERROR: ExtrudeMesh generated too many verts/indices: %d >= %d || %d >= %d`, comparing both
counts against their buffers.
Its buffers start at `0x6ab7b20`, `0x6ab7b24`, `0x6ab7b28` and `0x6ab7b34` with strides
`0x6c8` and `0x6cc`, and the six fills go through `0x27c540`. The two recorded callers are
sites inside `0x27ab90`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x27bee2` | `0x73ae0` | __alloca_probe_16 | — |
| `0x27c0c3` | `0x74575` | memcpy | — |
| `0x27c0d4` | `0x7458d` | memset | — |
| `0x27c25d` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c28a` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c2d9` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c303` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c355` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c382` | `0x27c540` | FUN_0105c540 | [T-335-0x27c540-FUN_0105c540.md](T-335-0x27c540-FUN_0105c540.md) |
| `0x27c47f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x27c491` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x27c4b1` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\renderer\extrudemesh.cpp` at `0x11c5c34`
- `ERROR: ExtrudeMesh generated too many verts/indices: %d >= %d || %d >= %d` at `0x11c5ca0`

#### `0x27e7f0` — build_extruded_mesh_b (1,500 bytes)

Inventory name `FUN_0105e7f0`; body SHA-256 `c8f1503075bd5fded12edc76aa595cbd2840c9d6658b789e3ce3832517e70fe6`;
445 decoded instructions over 1,500 bytes;
12 direct and 0 indirect call sites.

Direct callers: `0x27cae9` (inside `0x27c630`), `0x27d778` (inside `0x27c630`).

The second extruded-mesh builder, 32 bytes shorter, with its own prologue (`push ebp`,
`mov ebp, esp`, `sub esp, 0x3c`, then the cookie load). It carries the same overflow literal
and the same eight-argument `ret 0x20`.
`0xaaaaaaab` is the reciprocal multiplier used for the divide-by-three the body performs on
its way from vertices to triangles, and the six fills go through `0x27ee50`. The two recorded
callers are sites inside `0x27c630`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x27e812` | `0x73ae0` | __alloca_probe_16 | — |
| `0x27e9d6` | `0x74575` | memcpy | — |
| `0x27e9e7` | `0x7458d` | memset | — |
| `0x27eb75` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27eb9e` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27ebed` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27ec17` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27ec69` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27ec96` | `0x27ee50` | FUN_0105ee50 | [T-335-0x27ee50-FUN_0105ee50.md](T-335-0x27ee50-FUN_0105ee50.md) |
| `0x27ed8f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x27eda1` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x27edc1` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\renderer\extrudemesh.cpp` at `0x11c5c34`
- `ERROR: ExtrudeMesh generated too many verts/indices: %d >= %d || %d >= %d` at `0x11c5ca0`

### sprites.cpp

#### `0x281fee` — load_sprite_bank (1,116 bytes)

Inventory name `FUN_01061fee`; body SHA-256 `f16e391ad5f7e4350ca8cd89322aa1a0af304d2875742b19c00b8d548cf74df8`;
302 decoded instructions over 1,116 bytes;
22 direct and 2 indirect call sites.

Direct callers: `0xfc134` (inside `0xfc0d4`), `0x118ec7`.

The sprite-bank loader. It opens `sprite.stb`, allocates a 48-byte (`0x30`) object
(`push 8`, `push 0x30`), and derives each texture name with the format `%.8s.TGA` -- an
eight-character sprite id -- reporting a miss as `Sprite texture file \"%.8s\" not found`.
Two buffers are reserved: `0xb6a1ed0` with `0x8000` bytes and `0xb695ed0` with `0xc000`, and
the bank state lives at `0xb692ecc` and `0x13cb598`. `0x3c23d70a` (0.01) is the body's only
non-integer constant.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x281ff7` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x282012` | `0x7458d` | memset | — |
| `0x282026` | `0x7458d` | memset | — |
| `0x28203e` | `0xdd4d` | FUN_00dedd4d | [T-248-0xdd4d-FUN_00dedd4d.md](T-248-0xdd4d-FUN_00dedd4d.md) |
| `0x28204a` | `0xb4bb` | FUN_00deb4bb | [T-209-0xb4bb-FUN_00deb4bb.md](T-209-0xb4bb-FUN_00deb4bb.md) |
| `0x2820ca` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x2820ff` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x28216a` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x282186` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x28230b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x28233d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x282353` | `0x40941` | FUN_00e20941 | [T-337-0x40941-FUN_00e20941.md](T-337-0x40941-FUN_00e20941.md) |
| `0x28237b` | `0x19aea` | FUN_00df9aea | [T-336-0x19aea-FUN_00df9aea.md](T-336-0x19aea-FUN_00df9aea.md) |
| `0x282388` | `0xe038` | FUN_00dee038 | [T-498-0xe038-FUN_00dee038.md](T-498-0xe038-FUN_00dee038.md) |
| `0x2823aa` | `0xb814` | FUN_00deb814 | [T-248-0xb814-FUN_00deb814.md](T-248-0xb814-FUN_00deb814.md) |
| `0x2823ed` | `0x72ea4` | free | — |
| `0x2823f4` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2823fd` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |
| `0x282414` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x282421` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |
| `0x282437` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x282445` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\renderer\sprites.cpp` at `0x11c5d74`
- `sprite.stb` at `0x11c5da0`
- `Sprite texture file "%.8s" not found` at `0x11c5de0`
- `%.8s.TGA` at `0x11c5e08`

## Limits

- Module binding is a lower bound: renderer code without a renderer __FILE__ reference is outside this scope.
- The module closes at three procedures; the vertex format and the sprite index encoding are not established here.
- No body was executed; the buffer bounds, strides and texture naming are static readings.

<!-- procedure-contracts:0x27bec0 0x27e7f0 0x281fee -->
