# core/graphics/indexbuffer.cpp contracts: the D3D11 index-buffer lifecycle

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **19 / 16,471 bytes** of
them bound to `graphics/indexbuffer.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| graphics/indexbuffer.cpp | 19 | 16,471 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 17 | `0x27ab90`, `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc1c0`, `0x2cc2e0`, `0x2ccb60`, `0x2ccd80`, `0x2ccf50`, `0x2cd270`, `0x2cd3b0`, `0x2cd5c0`, `0x2cd7d0`, `0x2cd8d0`, `0x2cdaa0`, `0x2ed540`, `0x3023f0` |
| `0x13dc448` | 13 | `0x27ab90`, `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc1c0`, `0x2cc270`, `0x2cc2e0`, `0x2cd270`, `0x2cd5c0`, `0x2cd7d0`, `0x2cde60`, `0x2ed540`, `0x3023f0` |
| `0x13dc040` | 12 | `0x27ab90`, `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc1c0`, `0x2cc270`, `0x2cc2e0`, `0x2cd5c0`, `0x2cd7d0`, `0x2cde60`, `0x2ed540`, `0x3023f0` |
| `0x1258f50` | 7 | `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc2e0`, `0x2cd5c0`, `0x2cd7d0`, `0x3023f0` |
| `0x1258f58` | 7 | `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc2e0`, `0x2cd5c0`, `0x2cd7d0`, `0x3023f0` |
| `0x13dc3b0` | 7 | `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc2e0`, `0x2cd5c0`, `0x2cd7d0`, `0x3023f0` |
| `0x67801f0` | 6 | `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc2e0`, `0x2cd5c0`, `0x3023f0` |
| `0x6780204` | 6 | `0x27e370`, `0x2b1d10`, `0x2c4d80`, `0x2cc2e0`, `0x2cd5c0`, `0x3023f0` |
| `0x13dc3a0` | 3 | `0x2cc2e0`, `0x2cd5c0`, `0x2cdaa0` |
| `0x13dc3a4` | 3 | `0x2cc2e0`, `0x2ccd80`, `0x2cd5c0` |
| `0x13dc3a8` | 3 | `0x2cc2e0`, `0x2ccb60`, `0x2cd5c0` |
| `0x13dc3b4` | 3 | `0x2cc2e0`, `0x2cd3b0`, `0x2cd5c0` |
| `0x13dc3b8` | 3 | `0x2cc2e0`, `0x2ccf50`, `0x2cd5c0` |
| `0x13dc3bc` | 3 | `0x2cc2e0`, `0x2cd5c0`, `0x2cd8d0` |
| `0x13dc070` | 2 | `0x2c4d80`, `0x2cd270` |
| `0x13dc3ac` | 2 | `0x2c4d80`, `0x2cd5c0` |

## Contracts

### graphics/indexbuffer.cpp

#### `0x27ab90` — unlock_extruded_mesh (4,898 bytes)

Inventory name `FUN_0105ab90`; body SHA-256 `b1e79c0a85db18a9a3723dca29b5415003f822d2d14f8270b057fa23ad5130d8`;
1143 decoded instructions over 4,898 bytes;
50 direct and 4 indirect call sites.

Direct callers: `0x27e68a` (inside `0x27e370`).

The largest body in the file and the extruded-mesh unlock path: it releases through
`0x2b3f80`, rebuilds the shared mesh through `0x27bec0`, and writes the four stride words at
`0x5a4`, `0x5a8`, `0x5ac` and `0x5b0` before `ret 8`.
It also writes the counters at `0x144` and `0x148`. One caller is recorded, inside `0x27e68a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x27ad3b` | `0x2eec30` | FUN_010cec30 | — |
| `0x27adb9` | `0x27bec0` | FUN_0105bec0 | [CORE-RENDERER.md](CORE-RENDERER.md) |
| `0x27ae15` | `0x2c6c50` | FUN_010a6c50 | [T-221-0x2c6c50-FUN_010a6c50.md](T-221-0x2c6c50-FUN_010a6c50.md) |
| `0x27ae37` | `0x2c6730` | FUN_010a6730 | [T-168-0x2c6730-FUN_010a6730.md](T-168-0x2c6730-FUN_010a6730.md) |
| `0x27ae55` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x27ae85` | `0x74575` | memcpy | — |
| `0x27ae9d` | `0x74575` | memcpy | — |
| `0x27aec3` | `0x2cde60` | FUN_010ade60 | — |
| `0x27aefb` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27af5e` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27afb0` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27b002` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27b054` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27b075` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x27b086` | `0x2c8a30` | FUN_010a8a30 | [T-291-0x2c8a30-FUN_010a8a30.md](T-291-0x2c8a30-FUN_010a8a30.md) |
| `0x27b0a7` | `0x2c9440` | FUN_010a9440 | [T-467-0x2c9440-FUN_010a9440.md](T-467-0x2c9440-FUN_010a9440.md) |
| `0x27b184` | `0x335d60` | FUN_01115d60 | [T-148-0x335d60-FUN_01115d60.md](T-148-0x335d60-FUN_01115d60.md) |
| `0x27b1ca` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x27b257` | `0x2c6c50` | FUN_010a6c50 | [T-221-0x2c6c50-FUN_010a6c50.md](T-221-0x2c6c50-FUN_010a6c50.md) |
| `0x27b27a` | `0x2c6730` | FUN_010a6730 | [T-168-0x2c6730-FUN_010a6730.md](T-168-0x2c6730-FUN_010a6730.md) |
| `0x27b297` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x27b4d4` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x27b519` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x27b52e` | `0x2c8a30` | FUN_010a8a30 | [T-291-0x2c8a30-FUN_010a8a30.md](T-291-0x2c8a30-FUN_010a8a30.md) |
| `0x27b815` | `0x27bec0` | FUN_0105bec0 | [CORE-RENDERER.md](CORE-RENDERER.md) |
| `0x27b874` | `0x2c6c50` | FUN_010a6c50 | [T-221-0x2c6c50-FUN_010a6c50.md](T-221-0x2c6c50-FUN_010a6c50.md) |
| `0x27b894` | `0x2c6730` | FUN_010a6730 | [T-168-0x2c6730-FUN_010a6730.md](T-168-0x2c6730-FUN_010a6730.md) |
| `0x27b8b2` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x27b8e2` | `0x74575` | memcpy | — |
| `0x27b8fa` | `0x74575` | memcpy | — |
| `0x27b906` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x27b90f` | `0x2cde60` | FUN_010ade60 | — |
| `0x27b919` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x27b92c` | `0x2c8a30` | FUN_010a8a30 | [T-291-0x2c8a30-FUN_010a8a30.md](T-291-0x2c8a30-FUN_010a8a30.md) |
| `0x27b97f` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27b9eb` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27ba44` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27ba9d` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27baf6` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x27bb27` | `0x2c9440` | FUN_010a9440 | [T-467-0x2c9440-FUN_010a9440.md](T-467-0x2c9440-FUN_010a9440.md) |
| `0x27bc3c` | `0x1f7f8` | FUN_00dff7f8 | [T-626-0x1f7f8-FUN_00dff7f8.md](T-626-0x1f7f8-FUN_00dff7f8.md) |
| `0x27bc53` | `0x335d60` | FUN_01115d60 | [T-148-0x335d60-FUN_01115d60.md](T-148-0x335d60-FUN_01115d60.md) |
| `0x27bc7d` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x27bc82` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x27bcc8` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x27bcd8` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x27be2b` | `0x335d60` | FUN_01115d60 | [T-148-0x335d60-FUN_01115d60.md](T-148-0x335d60-FUN_01115d60.md) |
| `0x27be63` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x27be73` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x27bea7` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x27e370` — create_shared_extrude_buffer (1,150 bytes)

Inventory name `FUN_0105e370`; body SHA-256 `4b1c21393089fff80c72f9e350351499f64bef7fdaca5f0b6ef60323beac84bb`;
278 decoded instructions over 1,150 bytes;
23 direct and 3 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Creates the shared index buffer for the extruded mesh and names the failure:
`Uhoh. Could not create shared IndexBuffer for ExtrudeMesh`, created through `0x2cd270` and
unlocked through `0x2cc270`.
Its counters are `0x2010`, `0x2014`, `0x2018` and `0x201c`. No direct caller is recorded, so
the mesh renderer reaches it through a stored pointer.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x27e386` | `0x74530` | __alloca_probe | — |
| `0x27e40a` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x27e418` | `0x2cc270` | FUN_010ac270 | — |
| `0x27e435` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e46e` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e485` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e4bf` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x27e4ed` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x27e53b` | `0x2cd270` | FUN_010ad270 | — |
| `0x27e581` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x27e5d5` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x27e5e3` | `0x2cc270` | FUN_010ac270 | — |
| `0x27e600` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e644` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e68a` | `0x27ab90` | FUN_0105ab90 | — |
| `0x27e694` | `0x27c630` | FUN_0105c630 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x27e6d7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x27e72b` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x27e739` | `0x2cc270` | FUN_010ac270 | — |
| `0x27e756` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e78e` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e7a5` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x27e7e3` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `ExtrudeMesh` at `0x11928ac`
- `e:\bigboat\bz2\source\renderer\extrudemesh.cpp` at `0x11c5c34`
- `Uhoh. Could not create shared IndexBuffer for ExtrudeMesh` at `0x11c5c64`
- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2b1d10` — create_dynamic_buffer (798 bytes)

Inventory name `FUN_01091d10`; body SHA-256 `49a138bae218646a8a0c9b3f3fc87f5acd020abc06a2cbbc951c4355df95c3dc`;
227 decoded instructions over 798 bytes;
18 direct and 4 indirect call sites.

Direct callers: `0x2b1b8c` (inside `0x2b1b70`), `0x2b1c5c` (inside `0x2b1c40`), `0x2b3821` (inside `0x2b3720`).

Creates a dynamic buffer: it prepares through `0x2c7430`, locks with `0x2cd5c0`, creates with
and unlocks with `0x2cc270`, keeping the slot fields at `0x90` and `0x94`.
Three callers are recorded, inside `0x2b1b8c`, `0x2b1c5c` and `0x2b3821`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2b1d4e` | `0x2b3120` | FUN_01093120 | [T-337-0x2b3120-FUN_01093120.md](T-337-0x2b3120-FUN_01093120.md) |
| `0x2b1d53` | `0x2c5a30` | FUN_010a5a30 | [T-333-0x2c5a30-FUN_010a5a30.md](T-333-0x2c5a30-FUN_010a5a30.md) |
| `0x2b1e12` | `0x4d4c0` | FUN_00e2d4c0 | [T-507-0x4d4c0-FUN_00e2d4c0.md](T-507-0x4d4c0-FUN_00e2d4c0.md) |
| `0x2b1e7c` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2b1e8a` | `0x2cc270` | FUN_010ac270 | — |
| `0x2b1ea1` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1ed0` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1ee1` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1f60` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2b1f6e` | `0x2cc270` | FUN_010ac270 | — |
| `0x2b1f85` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1fb8` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1fc9` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2b1ffc` | `0x2c7430` | FUN_010a7430 | [T-336-0x2c7430-FUN_010a7430.md](T-336-0x2c7430-FUN_010a7430.md) |
| `0x2b2001` | `0x2cd5c0` | FUN_010ad5c0 | — |
| `0x2b2006` | `0x2daf70` | FUN_010baf70 | [T-335-0x2daf70-FUN_010baf70.md](T-335-0x2daf70-FUN_010baf70.md) |
| `0x2b200b` | `0x2dc220` | FUN_010bc220 | [T-335-0x2dc220-FUN_010bc220.md](T-335-0x2dc220-FUN_010bc220.md) |
| `0x2b2022` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2c4d80` — render_cycle_timing (2,038 bytes)

Inventory name `FUN_010a4d80`; body SHA-256 `9d3a61174b3ea5f7bb9b16af44279528c9ad5e235e28e775afe03ec134a7cfd0`;
489 decoded instructions over 2,038 bytes;
32 direct and 16 indirect call sites.

Direct callers: `0xfcd31` (inside `0xfccfb`), `0x105023` (inside `0x104ef4`), `0x11ddf9` (inside `0x11ddd1`), `0x123531`, `0x1a5dd3` (inside `0x1a5cc6`).

A render-cycle wrapper carrying the `vidrend.cpp` timing literal
`Program took %dms for 1.0f render cycle`: it brackets the cycle with `0xfc418` and draws
through `0x2d6710` and `0x2d6e40`.
Five callers are recorded, inside `0xfcd31`, `0x105023`, `0x11ddf9`, `0x123531` and
`0x1a5dd3`. The body ends with `jmp 0x10a4e3f`, a target inside its own span rather than a
return.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2c4e96` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2c4eee` | `0x2d6e40` | FUN_010b6e40 | [T-170-0x2d6e40-FUN_010b6e40.md](T-170-0x2d6e40-FUN_010b6e40.md) |
| `0x2c4ef3` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c4f2c` | `0x6b30d` | FUN_00e4b30d | [T-481-0x6b30d-FUN_00e4b30d.md](T-481-0x6b30d-FUN_00e4b30d.md) |
| `0x2c4f34` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c4f6f` | `0xfc418` | FUN_00edc418 | [T-335-0xfc418-FUN_00edc418.md](T-335-0xfc418-FUN_00edc418.md) |
| `0x2c4f76` | `0x2c37c0` | FUN_010a37c0 | [T-336-0x2c37c0-FUN_010a37c0.md](T-336-0x2c37c0-FUN_010a37c0.md) |
| `0x2c4f93` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c4fcd` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c5018` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c515b` | `0x2b5f70` | FUN_01095f70 | [T-183-0x2b5f70-FUN_01095f70.md](T-183-0x2b5f70-FUN_01095f70.md) |
| `0x2c5262` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2c5270` | `0x2cc270` | FUN_010ac270 | — |
| `0x2c5287` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c52b4` | `0x2d6710` | FUN_010b6710 | [T-321-0x2d6710-FUN_010b6710.md](T-321-0x2d6710-FUN_010b6710.md) |
| `0x2c52e5` | `0x2c34a0` | FUN_010a34a0 | [T-336-0x2c34a0-FUN_010a34a0.md](T-336-0x2c34a0-FUN_010a34a0.md) |
| `0x2c530c` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c531d` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c5419` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c5438` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c5449` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2c548a` | `0x2ca720` | FUN_010aa720 | [T-291-0x2ca720-FUN_010aa720.md](T-291-0x2ca720-FUN_010aa720.md) |
| `0x2c54ad` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c54bc` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c54cd` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c54dc` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c54eb` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c5505` | `0x2c3db0` | FUN_010a3db0 | [T-335-0x2c3db0-FUN_010a3db0.md](T-335-0x2c3db0-FUN_010a3db0.md) |
| `0x2c550f` | `0x2c3cf0` | FUN_010a3cf0 | [T-538-0x2c3cf0-FUN_010a3cf0.md](T-538-0x2c3cf0-FUN_010a3cf0.md) |
| `0x2c5522` | `0x2cb5e0` | FUN_010ab5e0 | [T-168-0x2cb5e0-FUN_010ab5e0.md](T-168-0x2cb5e0-FUN_010ab5e0.md) |
| `0x2c5542` | `0x73069` | FUN_00e53069 | [T-480-0x73069-FUN_00e53069.md](T-480-0x73069-FUN_00e53069.md) |
| `0x2c5569` | `0x7301f` | FUN_00e5301f | [T-486-0x7301f-FUN_00e5301f.md](T-486-0x7301f-FUN_00e5301f.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\core\graphics\vidrend.cpp` at `0x11cca7c`
- `Program took %dms for 1.0f render cycle` at `0x11ccb20`
- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2cc1c0` — lock_buffer (175 bytes)

Inventory name `FUN_010ac1c0`; body SHA-256 `b386d2c2729ec439822930de2ddff6236341ce51dc7b9e1d0764f0f35b756205`;
68 decoded instructions over 175 bytes;
3 direct and 1 indirect call sites.

Direct callers: `0x2cc63f` (inside `0x2cc4b0`), `0x2cde3e` (inside `0x2cdcc0`).

Locks the buffer: it tags the record `IndexBuffer::Lock`, checks the fields at `0x14`, `0x18`
and `0x1c`, and returns the mapped pointer with `ret 8`.
Two callers are recorded, inside `0x2cc63f` and `0x2cde3e`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cc230` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2cc24f` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2cc264` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Lock` at `0x11ccee4`

#### `0x2cc270` — unlock_release (105 bytes)

Inventory name `FUN_010ac270`; body SHA-256 `feaa5d6d00b4437e7c0c8b3e08989c91bbd3e6df3ca8d5f836a538b6220f7a33`;
31 decoded instructions over 105 bytes;
1 direct and 2 indirect call sites.

Direct callers: `0x27e418` (inside `0x27e370`), `0x27e5e3` (inside `0x27e370`), `0x27e739` (inside `0x27e370`), `0x2b1e8a` (inside `0x2b1d10`), `0x2b1f6e` (inside `0x2b1d10`), `0x2c5270` (inside `0x2c4d80`), `0x2cc38e` (inside `0x2cc2e0`), `0x2ccaa0`, `0x2cd620` (inside `0x2cd5c0`), `0x2cd679` (inside `0x2cd5c0`), `0x2cd84f` (inside `0x2cd7d0`), `0x3024f3` (inside `0x3023f0`).

The small release path: it tags `IndexBuffer::Unlock`, calls `0x2b3f80`, and clears the fields
at `0x1c` and `0x10` before `ret`.
Twelve callers are recorded, more than any other body in the file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cc2a0` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2cc2e0` — unlock_typed (450 bytes)

Inventory name `FUN_010ac2e0`; body SHA-256 `251a886c27bac7266864de50045e56d3603440eff9404e6246c1c39cdf0a5ba1`;
125 decoded instructions over 450 bytes;
5 direct and 1 indirect call sites.

Direct callers: `0x2cd5fb` (inside `0x2cd5c0`), `0x2d8a48`, `0x2d8cd0` (inside `0x2d8c90`).

A typed unlock: it calls the shared release `0x2cc270`, checks the stride at `0x18`, and clears
three fields through `0x4dcd0`.
Three callers are recorded, inside `0x2cd5fb`, `0x2d8a48` and `0x2d8cd0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cc380` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2cc38e` | `0x2cc270` | FUN_010ac270 | — |
| `0x2cc3a5` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cc3d8` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cc3e9` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2ccb60` — create_2drect_a (535 bytes)

Inventory name `FUN_010acb60`; body SHA-256 `c99f494e836813cbc967996e0f2fb6b49bdbdaef9ef81852135d01d0945159c6`;
133 decoded instructions over 535 bytes;
11 direct and 0 indirect call sites.

Direct callers: `0x23464e` (inside `0x234533`).

A 2DRect factory: it reports `Could not create shared indexbuffer for 2DRect :(` with tags
`0x335` and `0x336`, sizes the buffer from `0x3fc0` and creates it through `0x2cd270`.
`IBCommon` is the record name it logs. One caller is recorded, inside `0x23464e`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ccbb2` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2ccbbe` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2ccc23` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2ccc3a` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2ccc8d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2ccc9f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2ccca9` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2cccfc` | `0x2cd270` | FUN_010ad270 | — |
| `0x2ccd3e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2ccd50` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2ccd56` | `0x72ea4` | free | — |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2ccd80` — create_2drect_b (451 bytes)

Inventory name `FUN_010acd80`; body SHA-256 `c0f8d4a065805c8afac0a6788a2e8b75650be64e4de0990fc2ad0af86999c740`;
107 decoded instructions over 451 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0x231564` (inside `0x230ff5`).

The second 2DRect factory, 451 bytes without the string copy: same literal and `IBCommon`
tag, with record tags `0x368`, `0x369`, `0x370` and `0x371`.
One caller is recorded, inside `0x231564`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ccdd1` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2ccddd` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2cce42` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cce59` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cceac` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2ccebe` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cced2` | `0x2cd270` | FUN_010ad270 | — |
| `0x2ccf14` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2ccf26` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2ccf50` — create_2drect_c (535 bytes)

Inventory name `FUN_010acf50`; body SHA-256 `600ec39e01b7775a06f55a747ee243bbb8dc9c51f8d6fb9d6c725040cb2a16e5`;
133 decoded instructions over 535 bytes;
11 direct and 0 indirect call sites.

Direct callers: `0x218a7e` (inside `0x2182d6`), `0x2280e6` (inside `0x227dd4`).

The third 2DRect factory: it adds the `0x72e9b` string copy that the second body omits, so it
logs a named buffer, with tags `0x3e0`, `0x3e1`, `0x3f5` and `0x3f6`.
Two callers are recorded, inside `0x218a7e` and `0x2280e6`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ccfa2` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2ccfae` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2cd013` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd02a` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd07d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cd08f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cd099` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2cd0ec` | `0x2cd270` | FUN_010ad270 | — |
| `0x2cd12e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cd140` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cd146` | `0x72ea4` | free | — |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2cd270` — create_d3d11_buffer (297 bytes)

Inventory name `FUN_010ad270`; body SHA-256 `24d3821f29dcadb27704c80795ace8ea18565e3533e71660b47d5d9928249d79`;
80 decoded instructions over 297 bytes;
3 direct and 1 indirect call sites.

Direct callers: `0x1b38c6` (inside `0x1b370c`), `0x1b973c` (inside `0x1b9336`), `0x226fe2` (inside `0x226d9e`), `0x2270b9` (inside `0x226d9e`), `0x227b0c` (inside `0x22789b`), `0x229579`, `0x22beab` (inside `0x22bd45`), `0x22d403`, `0x230f20` (inside `0x230720`), `0x2321b2` (inside `0x2320b7`), `0x232b87` (inside `0x232a91`), `0x23381c` (inside `0x2336b6`), `0x2365da` (inside `0x2364a0`), `0x237cdf` (inside `0x2377fd`), `0x261b3a` (inside `0x2615f0`), `0x261c31` (inside `0x2615f0`), `0x261d1f` (inside `0x2615f0`), `0x264f73` (inside `0x264ea0`), `0x267c83` (inside `0x2679ef`), `0x27e53b` (inside `0x27e370`), `0x2cc607` (inside `0x2cc4b0`), `0x2cc7d0`, `0x2cc965`, `0x2cccfc` (inside `0x2ccb60`), `0x2cced2` (inside `0x2ccd80`), `0x2cd0ec` (inside `0x2ccf50`), `0x2cd502` (inside `0x2cd3b0`), `0x2cda22` (inside `0x2cd8d0`), `0x2cdc3c` (inside `0x2cdaa0`), `0x2cde0c` (inside `0x2cdcc0`), `0x302693` (inside `0x3023f0`), `0x319b9b` (inside `0x319a44`), `0x3254fc` (inside `0x32543b`).

The creation hub of the file: `ID3D11Device::CreateBuffer(0x%08X (%d * %d), 0x%08X,
D3DFMT_INDEX16` names the call and fixes the format at 16-bit indices, with the size words at
`0x230` and `0x234`.
Thirty-three callers are recorded -- every factory in this file and the render paths outside
it. The body ends with `jmp 0x10ad2d6` inside its own span.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cd32b` | `0x117a5` | FUN_00df17a5 | [T-160-0x117a5-FUN_00df17a5.md](T-160-0x117a5-FUN_00df17a5.md) |
| `0x2cd34a` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2cd368` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `ID3D11Device::CreateBuffer(0x%08X (%d * %d), 0x%08X, D3DFMT_INDEX16` at `0x11ccb80`
- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`

#### `0x2cd3b0` — create_2drect_d (451 bytes)

Inventory name `FUN_010ad3b0`; body SHA-256 `bb0873404849e190fd46ed2ab974cc85e1bcf6f76b86df2735ed7ed8b1a1b352`;
107 decoded instructions over 451 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0xfcfb4` (inside `0xfccfb`), `0x1b1750` (inside `0x1b0eb8`), `0x2684a7` (inside `0x268428`), `0x28046b` (inside `0x280429`), `0x281b12` (inside `0x28182f`), `0x2c321b` (inside `0x2c2fb0`), `0x2c4849` (inside `0x2c4740`), `0x2c4982` (inside `0x2c4930`), `0x2c55c7` (inside `0x2c5580`), `0x2c58fd` (inside `0x2c5720`), `0x2fcbd0` (inside `0x2fc9f0`), `0x31e585` (inside `0x31de03`), `0x326b31` (inside `0x326aae`).

A 451-byte 2DRect factory with tags `0x2bb`, `0x2bc`, `0x2c2` and `0x2c3`, creating through
`0x2cd270` after the `0x2cd170` reset.
Thirteen callers are recorded, the second-largest fan-in in the file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cd401` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2cd40d` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2cd472` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd489` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd4dc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cd4ee` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cd502` | `0x2cd270` | FUN_010ad270 | — |
| `0x2cd544` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cd556` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2cd5c0` — relock_and_unlock (526 bytes)

Inventory name `FUN_010ad5c0`; body SHA-256 `077902f176f91fd56db41284a7a90f2c3e1063bf7d091da3f43ab9f6a9654ea9`;
143 decoded instructions over 526 bytes;
8 direct and 2 indirect call sites.

Direct callers: `0xfc31b` (inside `0xfc20e`), `0x2b2001` (inside `0x2b1d10`).

Relocks then releases: it calls the typed unlock `0x2cc2e0`, then `0x2cc270` twice, and
clears through `0x4dc00`, with the fields at `0x18`, `0x1c` and `0x3c`.
Two callers are recorded, inside `0xfc31b` and `0x2b2001`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cd5fb` | `0x2cc2e0` | FUN_010ac2e0 | — |
| `0x2cd620` | `0x2cc270` | FUN_010ac270 | — |
| `0x2cd66b` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2cd679` | `0x2cc270` | FUN_010ac270 | — |
| `0x2cd690` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cd6bf` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cd6d0` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cd7b5` | `0x4dc00` | FUN_00e2dc00 | [T-333-0x4dc00-FUN_00e2dc00.md](T-333-0x4dc00-FUN_00e2dc00.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2cd7d0` — unlock_and_clear (245 bytes)

Inventory name `FUN_010ad7d0`; body SHA-256 `573ba22d0ebc333b68ad8456ca25f6bd28ccdc63de42762eba24dae14fd31240`;
80 decoded instructions over 245 bytes;
5 direct and 1 indirect call sites.

Direct callers: `0x16221` (inside `0x1621b`).

A 245-byte unlock: it tags `IndexBuffer::Unlock` at `0x29f`, calls `0x2b3f80` and clears the
fields at `0x18`, `0x1c` and `0x3c` through `0x4dcd0`.
One caller is recorded, inside `0x16221`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cd841` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2cd84f` | `0x2cc270` | FUN_010ac270 | — |
| `0x2cd866` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cd898` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x2cd8a9` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2cd8d0` — create_2drect_e (451 bytes)

Inventory name `FUN_010ad8d0`; body SHA-256 `ba2e870cc39081750468b43b1af312deb8d1d59d927d940068d983ec39c9fd9a`;
107 decoded instructions over 451 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0xfaa3e` (inside `0xfa78b`), `0x105d00` (inside `0x105af4`), `0x1098d2` (inside `0x1096c6`), `0x10dec7` (inside `0x10dcbb`), `0x1a7da9` (inside `0x1a7bb9`), `0x1a7f64` (inside `0x1a7bb9`), `0x25da8f` (inside `0x25d8aa`), `0x28179a` (inside `0x281570`), `0x281eaa` (inside `0x281c50`), `0x2c6628` (inside `0x2c6190`).

A 451-byte 2DRect factory with tags `0x2df`, `0x2e0`, `0x2e7` and `0x2e8`, creating through
`0x2cd270`. Ten callers are recorded, inside `0xfaa3e`, `0x105d00`, `0x1098d2`,
`0x10dec7`, `0x1a7da9`, `0x1a7f64`, `0x25da8f`, `0x28179a`, `0x281eaa` and `0x2c6628`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cd921` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2cd92d` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2cd992` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd9a9` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cd9fc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cda0e` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cda22` | `0x2cd270` | FUN_010ad270 | — |
| `0x2cda64` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cda76` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2cdaa0` — create_2drect_f (535 bytes)

Inventory name `FUN_010adaa0`; body SHA-256 `cb92b89bdee80728ec9c76662cae6b9e3c027096b38497677ca8f66c48c9cf99`;
133 decoded instructions over 535 bytes;
11 direct and 0 indirect call sites.

Direct callers: `0xfa63a` (inside `0xf9f53`), `0x105560` (inside `0x105205`), `0x10913a` (inside `0x108de2`), `0x10d6f8` (inside `0x10d383`), `0x1aec89` (inside `0x1ae9c7`), `0x1af074` (inside `0x1aecce`), `0x1af36b` (inside `0x1af0b3`), `0x1af62d` (inside `0x1af3ab`), `0x210c1f` (inside `0x2109ce`), `0x254876` (inside `0x254597`), `0x25b192` (inside `0x25b042`), `0x267567` (inside `0x26735e`), `0x268837` (inside `0x2685e9`), `0x268bf9` (inside `0x26885e`).

A 535-byte 2DRect factory with tags `0x303`, `0x304`, `0x318` and `0x319`, sizing from
`0x3fc0` and copying the name through `0x72e9b`.
Fourteen callers are recorded, the widest spread of any 2DRect factory in the file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cdaf2` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x2cdafe` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2cdb63` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cdb7a` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x2cdbcd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cdbdf` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cdbe9` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2cdc3c` | `0x2cd270` | FUN_010ad270 | — |
| `0x2cdc7e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2cdc90` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2cdc96` | `0x72ea4` | free | — |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `Thu Oct 19 11:55:02 2017` at `0x11ccef8`
- `IBCommon` at `0x11ccf14`
- `Could not create shared indexbuffer for 2DRect :(` at `0x11ccf20`

#### `0x2cde60` — unlock_only (62 bytes)

Inventory name `FUN_010ade60`; body SHA-256 `7c3009311308365293d32cc3c89c31fb1095553cf9a908c3b3430da23de598dd`;
20 decoded instructions over 62 bytes;
1 direct and 1 indirect call sites.

Direct callers: `0x1c35a` (inside `0x1c1df`), `0x105a32` (inside `0x10557e`), `0x10791b` (inside `0x107776`), `0x109601` (inside `0x109158`), `0x10af43` (inside `0x10ae9e`), `0x10b471` (inside `0x10b0b1`), `0x10dbf9` (inside `0x10d716`), `0x11072a` (inside `0x1105aa`), `0x16f880` (inside `0x16f1d0`), `0x170171` (inside `0x16fc81`), `0x170c6f` (inside `0x170475`), `0x199636` (inside `0x199102`), `0x199b4c` (inside `0x199729`), `0x1a8f1c` (inside `0x1a8e08`), `0x1b368a` (inside `0x1b33e5`), `0x1b47bf` (inside `0x1b4481`), `0x1b4b6e` (inside `0x1b4829`), `0x1b7ba5` (inside `0x1b7386`), `0x20ceea` (inside `0x20c610`), `0x2232f8` (inside `0x22302d`), `0x223b38` (inside `0x22380e`), `0x2258e8` (inside `0x225728`), `0x225a85` (inside `0x225728`), `0x22f702` (inside `0x22f64a`), `0x22fee4` (inside `0x22f7b2`), `0x25f10b` (inside `0x25e9e4`), `0x279a23` (inside `0x279541`), `0x279fca` (inside `0x279541`), `0x27aec3` (inside `0x27ab90`), `0x27b90f` (inside `0x27ab90`), `0x27ccf6` (inside `0x27c630`), `0x27d971` (inside `0x27c630`), `0x2811cc` (inside `0x280de4`), `0x2814f6` (inside `0x281416`), `0x2eff2d` (inside `0x2ef960`), `0x2f0156` (inside `0x2ef960`), `0x32aba8` (inside `0x32a4ea`), `0x32c368` (inside `0x32bb70`).

The smallest body in the file, 62 bytes: it tags `IndexBuffer::Unlock` at `0x29f`, calls
`0x2b3f80`, and touches only `0x1c` and `0x3c` before `ret`.
Thirty-eight callers are recorded, so this is the file's most-used entry point and the one
every caller reaches when it only needs the release.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2cde90` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`

#### `0x2ed540` — meshrend_buffer_setup (1,972 bytes)

Inventory name `FUN_010cd540`; body SHA-256 `37d1c54993d2a70257a18cf7e658d2759607cb6a983fc9a1703d1327d4dbee2b`;
582 decoded instructions over 1,972 bytes;
14 direct and 3 indirect call sites.

Direct callers: `0x2ec015`.

The mesh-render setup: it carries the `meshrend.cpp` string `MeshRend`, resets through
`0x2c70c0`, unlocks with `0x2cc4b0`, sets the slots at `0x300`, `0x304`, `0x308`, `0x30c` and
`0x390`, and finishes through `0x32e538`.
One caller is recorded, inside `0x2ec015`; the body ends with `jmp 0x10cdc66` inside its own
span.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ed59c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2ed5bf` | `0x735f8` | `eh_vector_constructor_iterator' | [T-375-0x735f8-_eh_vector_constructor_iterator_.md](T-375-0x735f8-_eh_vector_constructor_iterator_.md) |
| `0x2ed669` | `0x53f60` | FUN_00e33f60 | [T-333-0x53f60-FUN_00e33f60.md](T-333-0x53f60-FUN_00e33f60.md) |
| `0x2ed6dc` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2ed722` | `0x2c70c0` | FUN_010a70c0 | [T-221-0x2c70c0-FUN_010a70c0.md](T-221-0x2c70c0-FUN_010a70c0.md) |
| `0x2ed771` | `0x2cc4b0` | FUN_010ac4b0 | [T-175-0x2cc4b0-FUN_010ac4b0.md](T-175-0x2cc4b0-FUN_010ac4b0.md) |
| `0x2ed7ac` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2ed9d5` | `0x2c7150` | FUN_010a7150 | [T-335-0x2c7150-FUN_010a7150.md](T-335-0x2c7150-FUN_010a7150.md) |
| `0x2eda1e` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2eda3c` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2edbb2` | `0x2c7150` | FUN_010a7150 | [T-335-0x2c7150-FUN_010a7150.md](T-335-0x2c7150-FUN_010a7150.md) |
| `0x2edc23` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2edcb8` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x2edce8` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`
- `e:\bigboat\bz2\source\core\graphics\meshrend.cpp` at `0x11d1138`
- `MeshRend` at `0x11d116c`

#### `0x3023f0` — create_lightrend_buffer (797 bytes)

Inventory name `FUN_010e23f0`; body SHA-256 `25fb054584b480ff7f00cceb0f89a64daef5ae356150abc66d0f953ebb6703fb`;
199 decoded instructions over 797 bytes;
16 direct and 1 indirect call sites.

Direct callers: `0x302a1b` (inside `0x302720`).

Creates the light-render buffer and names both failures: `LIGHTREND` is the record name and
`Could not create shared indexbuffer for LightRend :(` the refusal, created through
`0x2cd270` and unlocked through `0x2cc270`.
One caller is recorded, inside `0x302a1b`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x302433` | `0x73ae0` | __alloca_probe_16 | — |
| `0x3024e5` | `0x2b3f80` | FUN_01093f80 | [T-322-0x2b3f80-FUN_01093f80.md](T-322-0x2b3f80-FUN_01093f80.md) |
| `0x3024f3` | `0x2cc270` | FUN_010ac270 | — |
| `0x30250a` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x302539` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x30254a` | `0x4dcd0` | FUN_00e2dcd0 | [T-469-0x4dcd0-FUN_00e2dcd0.md](T-469-0x4dcd0-FUN_00e2dcd0.md) |
| `0x302584` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x3025c9` | `0x4de00` | FUN_00e2de00 | [T-520-0x4de00-FUN_00e2de00.md](T-520-0x4de00-FUN_00e2de00.md) |
| `0x302606` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x30261d` | `0x4dd30` | FUN_00e2dd30 | [T-236-0x4dd30-FUN_00e2dd30.md](T-236-0x4dd30-FUN_00e2dd30.md) |
| `0x302670` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x302680` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x302693` | `0x2cd270` | FUN_010ad270 | — |
| `0x3026d5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x3026e7` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x302701` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\core\graphics\indexbuffer.cpp` at `0x11cce88`
- `IndexBuffer::Unlock` at `0x11cced0`
- `e:\bigboat\bz2\source\core\graphics\lightrend.cpp` at `0x11d2dc8`
- `LIGHTREND` at `0x11d2dfc`
- `Could not create shared indexbuffer for LightRend :(` at `0x11d2e08`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- The ledger binds a procedure by the module its __FILE__ references name most often; four bodies here also carry another file's string and are reported under the binding that was measured.
- The cluster closes all nineteen bodies bound to graphics/indexbuffer.cpp; the buffer struct layout is described only where a body's offsets establish it.
- No body was executed; the D3D11 format, sizes and stride words are static readings.

<!-- procedure-contracts:0x27ab90 0x27e370 0x2b1d10 0x2c4d80 0x2cc1c0 0x2cc270 0x2cc2e0 0x2ccb60 0x2ccd80 0x2ccf50 0x2cd270 0x2cd3b0 0x2cd5c0 0x2cd7d0 0x2cd8d0 0x2cdaa0 0x2cde60 0x2ed540 0x3023f0 -->
