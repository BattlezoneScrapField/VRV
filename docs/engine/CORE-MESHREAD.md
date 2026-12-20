# core/graphics/meshread.cpp contracts: FBX/XSI import, animation keys and budgets

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **29 / 32,766 bytes** of
them bound to `graphics/meshread.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| graphics/meshread.cpp | 29 | 32,766 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0xb6cdeec` | 24 | `0x2e2f5d`, `0x2e31e2`, `0x2e3ced`, `0x2e3e16`, `0x2e3fed`, `0x2e6773`, `0x2e6938`, `0x2e6a0e`, `0x2e6c05`, `0x2e6e88`, `0x2e72c3`, `0x2e73c7`, `0x2e7679`, `0x2e7abe`, `0x2e7c3f`, `0x2e7e44`, `0x2e865d`, `0x2e9af5`, `0x2e9ca5`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea0df`, `0x2ea474`, `0x2ea90c` |
| `0x123c034` | 14 | `0x2e2f5d`, `0x2e31e2`, `0x2e6773`, `0x2e6a0e`, `0x2e7679`, `0x2e7abe`, `0x2e7c3f`, `0x2e7e44`, `0x2e9af5`, `0x2e9ca5`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea0df`, `0x2ea474` |
| `0x113336c` | 10 | `0x2e6e88`, `0x2e73c7`, `0x2e7abe`, `0x2e7c3f`, `0x2e7e44`, `0x2e9af5`, `0x2e9ca5`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea0df` |
| `0x1133370` | 9 | `0x2e6e88`, `0x2e7abe`, `0x2e7c3f`, `0x2e7e44`, `0x2e9af5`, `0x2e9ca5`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea474` |
| `0x1258a24` | 8 | `0x2e31e2`, `0x2e7c3f`, `0x2e7e44`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea0df`, `0x2ea90c`, `0x2eaca0` |
| `0x1258a25` | 8 | `0x2e31e2`, `0x2e7c3f`, `0x2e7e44`, `0x2e9dfb`, `0x2e9f6f`, `0x2ea0df`, `0x2ea90c`, `0x2eaca0` |
| `0x113395c` | 6 | `0x2e31e2`, `0x2e3fed`, `0x2e5ed0`, `0x2e6773`, `0x2e6a0e`, `0x2ea474` |
| `0x1133b2c` | 6 | `0x2e31e2`, `0x2e3fed`, `0x2e5ed0`, `0x2e6773`, `0x2e6938`, `0x2e6a0e` |
| `0xb6cdf14` | 6 | `0x2df625`, `0x2df71f`, `0x2e3fed`, `0x2e7c3f`, `0x2e865d`, `0x2eaca0` |
| `0x11fd27c` | 5 | `0x2df625`, `0x2e3fed`, `0x2e6c05`, `0x2ea474`, `0x2eaca0` |
| `0x11ff180` | 5 | `0x2e7c3f`, `0x2e7e44`, `0x2e865d`, `0x2e9dfb`, `0x2e9f6f` |
| `0x11335ec` | 4 | `0x2e3fed`, `0x2e6773`, `0x2e6a0e`, `0x2e6e88` |
| `0x11335f0` | 4 | `0x2e31e2`, `0x2e5ed0`, `0x2ea474`, `0x2eaca0` |
| `0x1133904` | 4 | `0x2e6e88`, `0x2e73c7`, `0x2e865d`, `0x2ea90c` |
| `0x1133298` | 3 | `0x2e7abe`, `0x2e7c3f`, `0x2e7e44` |
| `0x1133364` | 3 | `0x2e7abe`, `0x2e7c3f`, `0x2e7e44` |
| `0x11337dc` | 3 | `0x2df71f`, `0x2e3fed`, `0x2e865d` |
| `0x1133b5c` | 3 | `0x2e31e2`, `0x2e3fed`, `0x2e6773` |
| `0x13dc3f4` | 3 | `0x2e5ed0`, `0x2ea474`, `0x2eaca0` |
| `0xb6cdf08` | 3 | `0x2e2f5d`, `0x2e31e2`, `0x2e865d` |
| `0xb6cdf0c` | 3 | `0x2df71f`, `0x2e6c05`, `0x2e865d` |
| `0xb6cdf20` | 3 | `0x2df71f`, `0x2e865d`, `0x2e9ca5` |
| `0xb6cdf28` | 3 | `0x2e6773`, `0x2e6e88`, `0x2e865d` |
| `0xb6cdf2c` | 3 | `0x2df71f`, `0x2e865d`, `0x2e9dfb` |
| `0xb6cdf30` | 3 | `0x2df71f`, `0x2e865d`, `0x2e9af5` |
| `0x1133900` | 2 | `0x2e5ed0`, `0x2ea474` |
| `0x1133958` | 2 | `0x2ea474`, `0x2eaca0` |
| `0x1133a68` | 2 | `0x2e31e2`, `0x2e3fed` |
| `0x1133a78` | 2 | `0x2e31e2`, `0x2e3fed` |
| `0x1133af0` | 2 | `0x2e31e2`, `0x2e3fed` |
| `0x1133af8` | 2 | `0x2e3e16`, `0x2e3fed` |
| `0x1133b64` | 2 | `0x2e31e2`, `0x2e3fed` |
| `0x1133b68` | 2 | `0x2e31e2`, `0x2e6773` |
| `0x1133bac` | 2 | `0x2e3e16`, `0x2e3fed` |
| `0x1133bb0` | 2 | `0x2e3e16`, `0x2e3fed` |
| `0x1133bd0` | 2 | `0x2df625`, `0x2e31e2` |
| `0x1133be4` | 2 | `0x2e31e2`, `0x2e3e16` |
| `0x11fd04c` | 2 | `0x2e3ced`, `0x2e72c3` |
| `0x11fd0b0` | 2 | `0x2e3fed`, `0x2e7679` |
| `0x11fd0ec` | 2 | `0x2e6c05`, `0x2e6e88` |
| `0x11fd824` | 2 | `0x2e3fed`, `0x2e7e44` |
| `0x13dc3e7` | 2 | `0x2e2f5d`, `0x2e31e2` |
| `0x13dc3e8` | 2 | `0x2df71f`, `0x2e6e88` |
| `0x13dc3ea` | 2 | `0x2e2f5d`, `0x2e31e2` |
| `0xb6cdee4` | 2 | `0x2df71f`, `0x2e865d` |
| `0xb6cdf24` | 2 | `0x2e2f5d`, `0x2ea90c` |

## Contracts

### graphics/meshread.cpp

#### `0x2df625` — read_fbx_animation (250 bytes)

Inventory name `FUN_010bf625`; body SHA-256 `40f93f9f86637d3d48f8a09aad0fa9f2a95caf1002ba53f420bd213ddfc37d0a`;
64 decoded instructions over 250 bytes;
6 direct and 2 indirect call sites.

Direct callers: `0x2eb1b3` (inside `0x2eb14d`).

Opens an animation file for ReadFBX: `MeshMan::ReadFBX: can't open animation file %s` at
tag `0x1613` and `MeshMan::ReadFBX: can't read animation file %s` at `0x161a`.
It hands off to `0x2e38ca` and `0x2e3ced`. One caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2df63a` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x2df67e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2df691` | `0x2e38ca` | FUN_010c38ca | [CORE-MESH-ANIM-READ.md](CORE-MESH-ANIM-READ.md) |
| `0x2df6d6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2df702` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x2df70b` | `0x2e3ced` | FUN_010c3ced | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadFBX: can't open animation file %s` at `0x11d0ef4`
- `MeshMan::ReadFBX: can't read animation file %s` at `0x11d0f44`

#### `0x2df71f` — mesh_man_load (7,177 bytes)

Inventory name `FUN_010bf71f`; body SHA-256 `614ddb67d43db13216839b5f7924f3b8a69050571f2d7fa07152c7a4a0adbb68`;
1699 decoded instructions over 7,177 bytes;
58 direct and 10 indirect call sites.

Direct callers: `0x2e3172` (inside `0x2e2f5d`), `0x2e3844` (inside `0x2e31e2`).

The 7,177-byte `MeshMan::Load`: it reports `MeshMan::Load: error reading %s`, resolves
through `0x73a29` and logs at `0x72e9b`.
Its frame block runs `0x688`-`0x6d4`, and the literal `SVWj` is present in its string set.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2df729` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2df781` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2df7a4` | `0x7458d` | memset | — |
| `0x2df7b7` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2df7d5` | `0x7458d` | memset | — |
| `0x2df7e8` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2df806` | `0x7458d` | memset | — |
| `0x2df82f` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2df848` | `0x7458d` | memset | — |
| `0x2df9e8` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2df9fa` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2dfa0c` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2dfa22` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2dfa41` | `0x7458d` | memset | — |
| `0x2dfabe` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2dfdcf` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2dfde1` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2dfdf0` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2dfe01` | `0x522be` | FUN_00e322be | [T-333-0x522be-FUN_00e322be.md](T-333-0x522be-FUN_00e322be.md) |
| `0x2e00fb` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e02da` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e0586` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e0714` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e07be` | `0x522be` | FUN_00e322be | [T-333-0x522be-FUN_00e322be.md](T-333-0x522be-FUN_00e322be.md) |
| `0x2e07f7` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e0803` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e080f` | `0x522fa` | FUN_00e322fa | [T-333-0x522fa-FUN_00e322fa.md](T-333-0x522fa-FUN_00e322fa.md) |
| `0x2e0827` | `0x5237c` | FUN_00e3237c | [T-333-0x5237c-FUN_00e3237c.md](T-333-0x5237c-FUN_00e3237c.md) |
| `0x2e0924` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2e0933` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2e099d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e09b1` | `0x522be` | FUN_00e322be | [T-333-0x522be-FUN_00e322be.md](T-333-0x522be-FUN_00e322be.md) |
| `0x2e0a07` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e0a6e` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e0af2` | `0x522fa` | FUN_00e322fa | [T-333-0x522fa-FUN_00e322fa.md](T-333-0x522fa-FUN_00e322fa.md) |
| `0x2e0b53` | `0x1c566` | FUN_00dfc566 | [T-290-0x1c566-FUN_00dfc566.md](T-290-0x1c566-FUN_00dfc566.md) |
| `0x2e0c26` | `0x1c566` | FUN_00dfc566 | [T-290-0x1c566-FUN_00dfc566.md](T-290-0x1c566-FUN_00dfc566.md) |
| `0x2e0c3a` | `0x7458d` | memset | — |
| `0x2e0d93` | `0x7458d` | memset | — |
| `0x2e0f42` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e109b` | `0x522be` | FUN_00e322be | [T-333-0x522be-FUN_00e322be.md](T-333-0x522be-FUN_00e322be.md) |
| `0x2e10a7` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e10b3` | `0x40468` | FUN_00e20468 | [T-331-0x40468-FUN_00e20468.md](T-331-0x40468-FUN_00e20468.md) |
| `0x2e10bf` | `0x522fa` | FUN_00e322fa | [T-333-0x522fa-FUN_00e322fa.md](T-333-0x522fa-FUN_00e322fa.md) |
| `0x2e10d5` | `0x5237c` | FUN_00e3237c | [T-333-0x5237c-FUN_00e3237c.md](T-333-0x5237c-FUN_00e3237c.md) |
| `0x2e11d8` | `0x404aa` | FUN_00e204aa | [T-331-0x404aa-FUN_00e204aa.md](T-331-0x404aa-FUN_00e204aa.md) |
| `0x2e11f2` | `0x74575` | memcpy | — |
| `0x2e1243` | `0x335d60` | FUN_01115d60 | [T-148-0x335d60-FUN_01115d60.md](T-148-0x335d60-FUN_01115d60.md) |
| `0x2e126d` | `0x335c20` | FUN_01115c20 | [T-492-0x335c20-FUN_01115c20.md](T-492-0x335c20-FUN_01115c20.md) |
| `0x2e1291` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e1298` | `0x2f1610` | FUN_010d1610 | [T-336-0x2f1610-FUN_010d1610.md](T-336-0x2f1610-FUN_010d1610.md) |
| `0x2e12b7` | `0x2fe090` | FUN_010de090 | [T-641-0x2fe090-FUN_010de090.md](T-641-0x2fe090-FUN_010de090.md) |
| `0x2e12d3` | `0x2f09f0` | FUN_010d09f0 | [T-336-0x2f09f0-FUN_010d09f0.md](T-336-0x2f09f0-FUN_010d09f0.md) |
| `0x2e12e0` | `0x2d73c0` | FUN_010b73c0 | [T-508-0x2d73c0-FUN_010b73c0.md](T-508-0x2d73c0-FUN_010b73c0.md) |
| `0x2e12f6` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2e1305` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2e1317` | `0x52263` | FUN_00e32263 | [T-332-0x52263-FUN_00e32263.md](T-332-0x52263-FUN_00e32263.md) |
| `0x2e1322` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `SVWj` at `0x10de090`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::Load: error reading %s` at `0x11d0f24`

#### `0x2e2f5d` — create_meshroot (644 bytes)

Inventory name `FUN_010c2f5d`; body SHA-256 `82bb1b9b93a00061ea5e781f82ed9f409be3dd5cfa83d533083efab99299121e`;
196 decoded instructions over 644 bytes;
24 direct and 2 indirect call sites.

Direct callers: `0x2eb085` (inside `0x2eaca0`).

Creates the mesh root: `Can't create meshroot in %s` with the fields `0x12e4`-`0x12f4`,
opening through `0x2ea90c` and `0x74530`.
It ends in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e2f86` | `0x74530` | __alloca_probe | — |
| `0x2e2fb5` | `0x2ea90c` | FUN_010ca90c | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x2e2fca` | `0x2e3a79` | FUN_010c3a79 | [T-425-0x2e3a79-FUN_010c3a79.md](T-425-0x2e3a79-FUN_010c3a79.md) |
| `0x2e2fda` | `0x50740` | FUN_00e30740 | [T-616-0x50740-FUN_00e30740.md](T-616-0x50740-FUN_00e30740.md) |
| `0x2e2ff2` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e300f` | `0x7458d` | memset | — |
| `0x2e3031` | `0x2ea474` | FUN_010ca474 | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e3039` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e3053` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2e3070` | `0x7458d` | memset | — |
| `0x2e307a` | `0x2ef0f0` | FUN_010cf0f0 | [T-324-0x2ef0f0-FUN_010cf0f0.md](T-324-0x2ef0f0-FUN_010cf0f0.md) |
| `0x2e30c6` | `0x2e9769` | FUN_010c9769 | [T-313-0x2e9769-FUN_010c9769.md](T-313-0x2e9769-FUN_010c9769.md) |
| `0x2e30e1` | `0x2e80fb` | FUN_010c80fb | [T-313-0x2e80fb-FUN_010c80fb.md](T-313-0x2e80fb-FUN_010c80fb.md) |
| `0x2e30f4` | `0x2e138e` | FUN_010c138e | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x2e3113` | `0x2e72c3` | FUN_010c72c3 | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e311d` | `0x2e1328` | FUN_010c1328 | [T-522-0x2e1328-FUN_010c1328.md](T-522-0x2e1328-FUN_010c1328.md) |
| `0x2e312f` | `0x2e6e88` | FUN_010c6e88 | [CORE-MESH-ENVELOPES.md](CORE-MESH-ENVELOPES.md) |
| `0x2e3154` | `0x72e8d` | FUN_00e52e8d | [OPERATOR-DELETE-0x72e8d.md](OPERATOR-DELETE-0x72e8d.md) |
| `0x2e3172` | `0x2df71f` | FUN_010bf71f | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e3188` | `0x2e39af` | FUN_010c39af | [T-421-0x2e39af-FUN_010c39af.md](T-421-0x2e39af-FUN_010c39af.md) |
| `0x2e3192` | `0x72ea4` | free | — |
| `0x2e31ac` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e31c9` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e31dc` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Can't create meshroot in %s` at `0x11d0e70`

#### `0x2e31e2` — read_fbx_model (1,767 bytes)

Inventory name `FUN_010c31e2`; body SHA-256 `af597c50eec7ac992a559e419fcb271e4dc5fe0b792c4c889c636d883a1f32d9`;
449 decoded instructions over 1,767 bytes;
35 direct and 41 indirect call sites.

Direct callers: `0x2eb076` (inside `0x2eaca0`).

The FBX importer: `MeshMan::ReadFBX: can't open file %s`, `Can't create meshroot in %s`
and `FBX Import: More than one model root found in %s: %s`.
It keeps `0x149c`, `0x14a0` and `0x1538` as frame offsets, calls `0x2e38ca` and
`0x2e3a79`, and ends in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e320b` | `0x74530` | __alloca_probe | — |
| `0x2e325e` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x2e329e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e32bd` | `0x2e38ca` | FUN_010c38ca | [CORE-MESH-ANIM-READ.md](CORE-MESH-ANIM-READ.md) |
| `0x2e32e0` | `0x2e3a79` | FUN_010c3a79 | [T-425-0x2e3a79-FUN_010c3a79.md](T-425-0x2e3a79-FUN_010c3a79.md) |
| `0x2e32f0` | `0x50740` | FUN_00e30740 | [T-616-0x50740-FUN_00e30740.md](T-616-0x50740-FUN_00e30740.md) |
| `0x2e3308` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e3325` | `0x7458d` | memset | — |
| `0x2e3425` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2e3442` | `0x7458d` | memset | — |
| `0x2e344c` | `0x2ef0f0` | FUN_010cf0f0 | [T-324-0x2ef0f0-FUN_010cf0f0.md](T-324-0x2ef0f0-FUN_010cf0f0.md) |
| `0x2e34c2` | `0x7458d` | memset | — |
| `0x2e34ce` | `0x15779` | FUN_00df5779 | [T-165-0x15779-FUN_00df5779.md](T-165-0x15779-FUN_00df5779.md) |
| `0x2e352e` | `0x15d77` | FUN_00df5d77 | — |
| `0x2e3549` | `0x15d77` | FUN_00df5d77 | — |
| `0x2e35cd` | `0x15d77` | FUN_00df5d77 | — |
| `0x2e365d` | `0x15ccc` | FUN_00df5ccc | [T-165-0x15ccc-FUN_00df5ccc.md](T-165-0x15ccc-FUN_00df5ccc.md) |
| `0x2e368b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3699` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2e36aa` | `0x15749` | FUN_00df5749 | [T-273-0x15749-FUN_00df5749.md](T-273-0x15749-FUN_00df5749.md) |
| `0x2e36eb` | `0x2e5269` | FUN_010c5269 | [T-313-0x2e5269-FUN_010c5269.md](T-313-0x2e5269-FUN_010c5269.md) |
| `0x2e3777` | `0xb0d9` | _Allocate<8,std::_Default_allocate_traits,0> | — |
| `0x2e37b1` | `0x2e4e05` | FUN_010c4e05 | [T-313-0x2e4e05-FUN_010c4e05.md](T-313-0x2e4e05-FUN_010c4e05.md) |
| `0x2e37cf` | `0x52486` | FUN_00e32486 | [T-167-0x52486-FUN_00e32486.md](T-167-0x52486-FUN_00e32486.md) |
| `0x2e37dc` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2e37ff` | `0x2e138e` | FUN_010c138e | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x2e3819` | `0x2e3ced` | FUN_010c3ced | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e3822` | `0x2e1328` | FUN_010c1328 | [T-522-0x2e1328-FUN_010c1328.md](T-522-0x2e1328-FUN_010c1328.md) |
| `0x2e382f` | `0x2e6703` | FUN_010c6703 | [T-313-0x2e6703-FUN_010c6703.md](T-313-0x2e6703-FUN_010c6703.md) |
| `0x2e3844` | `0x2df71f` | FUN_010bf71f | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e385a` | `0x2e39af` | FUN_010c39af | [T-421-0x2e39af-FUN_010c39af.md](T-421-0x2e39af-FUN_010c39af.md) |
| `0x2e387a` | `0x72ea4` | free | — |
| `0x2e3894` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e38b1` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e38c4` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Can't create meshroot in %s` at `0x11d0e70`
- `MeshMan::ReadFBX: can't open file %s` at `0x11d0e8c`
- `FBX Import: More than one model root found in %s: %s` at `0x11d0ebc`

#### `0x2e38ca` — find_scene (229 bytes)

Inventory name `FUN_010c38ca`; body SHA-256 `ddc97b1ebf46a1e7bd8703295c5216674b41787f84f58fe36a4f598c826b1913`;
69 decoded instructions over 229 bytes;
5 direct and 8 indirect call sites.

Direct callers: `0x2df691` (inside `0x2df625`), `0x2e32bd` (inside `0x2e31e2`).

Locates the `Scene` node and checks the offsets `0x54`-`0x70`, resolving through `0x73a29`
and `0x739d3` and reporting through `0x32d6a8`.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e38d1` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2e38f5` | `0x7458d` | memset | — |
| `0x2e3904` | `0x5208f` | FUN_00e3208f | [T-336-0x5208f-FUN_00e3208f.md](T-336-0x5208f-FUN_00e3208f.md) |
| `0x2e396d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e39a9` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Scene` at `0x11d0e3c`

#### `0x2e3ced` — read_animation_block (297 bytes)

Inventory name `FUN_010c3ced`; body SHA-256 `3be1d46b40b61e686667953bb745459a55cb7a0e69ba6bff00ee914af1b2239a`;
82 decoded instructions over 297 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0x2df70b` (inside `0x2df625`), `0x2e3819` (inside `0x2e31e2`).

Reads the animation block: `MeshMan::ReadAnim: out of memory reading %s`,
`MeshMan::ReadFBX: no animations in animation file %s` and `MeshMan::ReadFBX: no frames in
animation file %s` at tags `0xd31` and `0xd3b`.
The per-animation work goes to `0x2e3e16`. Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e3cfd` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2e3d10` | `0x7458d` | memset | — |
| `0x2e3d1a` | `0x5138a` | FUN_00e3138a | [T-619-0x5138a-FUN_00e3138a.md](T-619-0x5138a-FUN_00e3138a.md) |
| `0x2e3d62` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e3d7b` | `0x404e8` | FUN_00e204e8 | [T-331-0x404e8-FUN_00e204e8.md](T-331-0x404e8-FUN_00e204e8.md) |
| `0x2e3d85` | `0x2e3e16` | FUN_010c3e16 | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e3daa` | `0x513c3` | FUN_00e313c3 | [T-337-0x513c3-FUN_00e313c3.md](T-337-0x513c3-FUN_00e313c3.md) |
| `0x2e3dfe` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadAnim: out of memory reading %s` at `0x11d0860`
- `MeshMan::ReadFBX: no animations in animation file %s` at `0x11d0c64`
- `MeshMan::ReadFBX: no frames in animation file %s` at `0x11d0cf4`

#### `0x2e3e16` — validate_animation (471 bytes)

Inventory name `FUN_010c3e16`; body SHA-256 `23cf100630388b320546ab83395bfcbfd2851872aab62fa2da11913cfba0bd7c`;
115 decoded instructions over 471 bytes;
7 direct and 8 indirect call sites.

Direct callers: `0x2e3d85` (inside `0x2e3ced`).

Validates one animation: `FBX Import: %s contains more than one animation` at tag `0xd14`,
plus `Animation %s has animation data before animation sta` and `Animation %s has animation
data after animation end `.
It converts the keys through `0x2e3fed`. One caller is recorded.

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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX Import: %s contains more than one animation` at `0x11d0b60`
- `Animation %s has animation data after animation end time, ignoring extra data` at `0x11d0bc0`
- `Animation %s has animation data before animation start time, adjusted start time` at `0x11d0c10`
- `Animation %s discarded redundant animation data; please check result` at `0x11d0ca0`

#### `0x2e3fed` — convert_animation_keys (3,608 bytes)

Inventory name `FUN_010c3fed`; body SHA-256 `672bde92da59dd884f364d121b0fb0e2bead0f6a5860bd934f3f41b9c9b8359e`;
757 decoded instructions over 3,608 bytes;
19 direct and 49 indirect call sites.

Direct callers: `0x2e3f0e` (inside `0x2e3e16`), `0x2e4de5` (inside `0x2e3fed`).

The 3,608-byte key converter: it rejects `Animation %s:%s has scaled matrix at frame %d`
and `Animation %s:%s has skew matrix at frame %d`, and ignores extra layers with
`Animation %s:%s has multiple animation layers, ignor`.
The frame block `0x340`-`0x4c8` and the key vector at `0x52408` carry its data. Two callers
are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e3ff9` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x2e4087` | `0x7458d` | memset | — |
| `0x2e410e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e4145` | `0x7458d` | memset | — |
| `0x2e4195` | `0x52408` | FUN_00e32408 | [T-523-0x52408-FUN_00e32408.md](T-523-0x52408-FUN_00e32408.md) |
| `0x2e41b4` | `0x52408` | FUN_00e32408 | [T-523-0x52408-FUN_00e32408.md](T-523-0x52408-FUN_00e32408.md) |
| `0x2e4773` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e4b64` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e4b9a` | `0x7458d` | memset | — |
| `0x2e4bb9` | `0x73e60` | FUN_00e53e60 | [T-494-0x73e60-FUN_00e53e60.md](T-494-0x73e60-FUN_00e53e60.md) |
| `0x2e4bd0` | `0x3370b0` | FUN_011170b0 | [T-414-0x3370b0-FUN_011170b0.md](T-414-0x3370b0-FUN_011170b0.md) |
| `0x2e4c77` | `0x7458d` | memset | — |
| `0x2e4c96` | `0x73e60` | FUN_00e53e60 | [T-494-0x73e60-FUN_00e53e60.md](T-494-0x73e60-FUN_00e53e60.md) |
| `0x2e4d36` | `0x2e7679` | FUN_010c7679 | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e4d7c` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4d8d` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4da2` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4de5` | `0x2e3fed` | FUN_010c3fed | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2e4dff` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Animation %s:%s has scaled matrix at frame %d` at `0x11d0ae4`
- `Animation %s:%s has multiple animation layers, ignoring all but first` at `0x11d0b18`
- `Animation %s:%s has skew matrix at frame %d` at `0x11d0b90`

#### `0x2e5ed0` — material_setup (1,995 bytes)

Inventory name `FUN_010c5ed0`; body SHA-256 `94d56bd08338e0f77b7b227d9b8972e48202ab40bd75ff1c3cdd8067402c7ded`;
463 decoded instructions over 1,995 bytes;
33 direct and 8 indirect call sites.

Direct callers: `0x2e50c5` (inside `0x2e4e05`).

Material and texture setup: it appends `.dds`, names the material `%s_%.*s.material` and
marks the default entry ` - Default`.
Its state sits at `0x21c`, `0x2c8`, `0x2cc` and `0x2d4`. One caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e5edc` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x2e5f97` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x2e5fab` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2e5fc7` | `0x52451` | FUN_00e32451 | [T-330-0x52451-FUN_00e32451.md](T-330-0x52451-FUN_00e32451.md) |
| `0x2e5fdf` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2e5ff0` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2e6014` | `0xe692` | FUN_00dee692 | [T-160-0xe692-FUN_00dee692.md](T-160-0xe692-FUN_00dee692.md) |
| `0x2e6028` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2e6048` | `0x52451` | FUN_00e32451 | [T-330-0x52451-FUN_00e32451.md](T-330-0x52451-FUN_00e32451.md) |
| `0x2e6060` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2e6088` | `0x530a7` | FUN_00e330a7 | [T-503-0x530a7-FUN_00e330a7.md](T-503-0x530a7-FUN_00e330a7.md) |
| `0x2e60a8` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2e60b7` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2e60f5` | `0x2df51d` | FUN_010bf51d | [T-336-0x2df51d-FUN_010bf51d.md](T-336-0x2df51d-FUN_010bf51d.md) |
| `0x2e6121` | `0x2df4b4` | FUN_010bf4b4 | [T-336-0x2df4b4-FUN_010bf4b4.md](T-336-0x2df4b4-FUN_010bf4b4.md) |
| `0x2e613b` | `0x2e669b` | FUN_010c669b | [T-313-0x2e669b-FUN_010c669b.md](T-313-0x2e669b-FUN_010c669b.md) |
| `0x2e614e` | `0x32daf7` | FUN_0110daf7 | [T-617-0x32daf7-FUN_0110daf7.md](T-617-0x32daf7-FUN_0110daf7.md) |
| `0x2e61ca` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x2e61e5` | `0x2df51d` | FUN_010bf51d | [T-336-0x2df51d-FUN_010bf51d.md](T-336-0x2df51d-FUN_010bf51d.md) |
| `0x2e620f` | `0x2df4b4` | FUN_010bf4b4 | [T-336-0x2df4b4-FUN_010bf4b4.md](T-336-0x2df4b4-FUN_010bf4b4.md) |
| `0x2e622e` | `0x2df51d` | FUN_010bf51d | [T-336-0x2df51d-FUN_010bf51d.md](T-336-0x2df51d-FUN_010bf51d.md) |
| `0x2e6258` | `0x2df4b4` | FUN_010bf4b4 | [T-336-0x2df4b4-FUN_010bf4b4.md](T-336-0x2df4b4-FUN_010bf4b4.md) |
| `0x2e6277` | `0x2df51d` | FUN_010bf51d | [T-336-0x2df51d-FUN_010bf51d.md](T-336-0x2df51d-FUN_010bf51d.md) |
| `0x2e62a1` | `0x2df4b4` | FUN_010bf4b4 | [T-336-0x2df4b4-FUN_010bf4b4.md](T-336-0x2df4b4-FUN_010bf4b4.md) |
| `0x2e62d2` | `0x2df4b4` | FUN_010bf4b4 | [T-336-0x2df4b4-FUN_010bf4b4.md](T-336-0x2df4b4-FUN_010bf4b4.md) |
| `0x2e6450` | `0x2da450` | FUN_010ba450 | [T-170-0x2da450-FUN_010ba450.md](T-170-0x2da450-FUN_010ba450.md) |
| `0x2e6465` | `0x2da1c0` | FUN_010ba1c0 | [T-170-0x2da1c0-FUN_010ba1c0.md](T-170-0x2da1c0-FUN_010ba1c0.md) |
| `0x2e6502` | `0x3fe83` | FUN_00e1fe83 | [T-512-0x3fe83-FUN_00e1fe83.md](T-512-0x3fe83-FUN_00e1fe83.md) |
| `0x2e656c` | `0x50950` | FUN_00e30950 | [T-558-0x50950-FUN_00e30950.md](T-558-0x50950-FUN_00e30950.md) |
| `0x2e6596` | `0x2be7e0` | FUN_0109e7e0 | [T-169-0x2be7e0-FUN_0109e7e0.md](T-169-0x2be7e0-FUN_0109e7e0.md) |
| `0x2e662c` | `0x203d2` | FUN_00e003d2 | [T-467-0x203d2-FUN_00e003d2.md](T-467-0x203d2-FUN_00e003d2.md) |
| `0x2e6688` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e6695` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |

Referenced strings (exact):

- `.dds` at `0x1198fd4`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- ` - Default` at `0x11d0a74`
- `%s_%.*s.material` at `0x11d0a80`
- `%s_AutoMat%d.material` at `0x11d0a94`
- `FBX Material Import Issue, %s (%s) has multiple values` at `0x11d0aac`

#### `0x2e6773` — walk_skin_meshes (453 bytes)

Inventory name `FUN_010c6773`; body SHA-256 `997d35591388b62153f5e8bd975b071d784350d9d4ae204dfbddb8a4b076d020`;
126 decoded instructions over 453 bytes;
5 direct and 11 indirect call sites.

Direct callers: `0x2e6740` (inside `0x2e6703`), `0x2e6910` (inside `0x2e6773`).

The skin-mesh walk: `FBX ReadEnvelopes: can't find skin mesh %s in: %s`, recursing into
itself (`0x2e6773`) for nested nodes and calling `0x2e6938` per mesh.
The node fields sit at `0x118`-`0x128`. Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e67d9` | `0x7458d` | memset | — |
| `0x2e6870` | `0x2e6938` | FUN_010c6938 | [CORE-MESH-ENVELOPES.md](CORE-MESH-ENVELOPES.md) |
| `0x2e68d1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e6910` | `0x2e6773` | FUN_010c6773 | [CORE-MESH-ENVELOPES.md](CORE-MESH-ENVELOPES.md) |
| `0x2e6931` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX ReadEnvelopes: can't find skin mesh %s in: %s` at `0x11d09d8`

#### `0x2e6938` — reject_skinning_mode (214 bytes)

Inventory name `FUN_010c6938`; body SHA-256 `caf3a9b3e863def00ba794e2d6625f936d6611211ac831214cf6d4aae4ff5c4c`;
64 decoded instructions over 214 bytes;
2 direct and 6 indirect call sites.

Direct callers: `0x2e6870` (inside `0x2e6773`).

Rejects a skinning mode: `FBX ReadEnvelopes: mesh "%s" has unsupported skinnin` at tag
`0x8e0`, otherwise deferring to `0x2e6a0e`. One caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e69e2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e69f2` | `0x2e6a0e` | FUN_010c6a0e | [CORE-MESH-ENVELOPES.md](CORE-MESH-ENVELOPES.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `FBX ReadEnvelopes: mesh "%s" has unsupported skinning type %d in: %s` at `0x11d0a10`

#### `0x2e6a0e` — find_link_mesh (369 bytes)

Inventory name `FUN_010c6a0e`; body SHA-256 `630c0f4d1dfd8bdac70aa7a1a2b30a2afa8ab65a4773b46ecd05b4f6a776dd2f`;
97 decoded instructions over 369 bytes;
4 direct and 8 indirect call sites.

Direct callers: `0x2e69f2` (inside `0x2e6938`).

Resolves a link mesh: `Fbx ReadEnvelopes: can't find link mesh %s in: %s`, with the node
fields `0x100`-`0x128`, then calls `0x2e6b7f`. One caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e6a7b` | `0x7458d` | memset | — |
| `0x2e6afb` | `0x2e6b7f` | FUN_010c6b7f | [T-638-0x2e6b7f-FUN_010c6b7f.md](T-638-0x2e6b7f-FUN_010c6b7f.md) |
| `0x2e6b51` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e6b78` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Fbx ReadEnvelopes: can't find link mesh %s in: %s` at `0x11d092c`

#### `0x2e6c05` — vertex_bone_budget (643 bytes)

Inventory name `FUN_010c6c05`; body SHA-256 `ceb09c32dc48759d495978110b04288ac1b6ac57b9601dc34de75e273a499f15`;
192 decoded instructions over 643 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x2e6759` (inside `0x2e6703`), `0x2e7184` (inside `0x2e6e88`).

The per-vertex bone check: `Processing FBX %s vertex %d of %d used too many bone` when a
vertex exceeds its influence budget, reporting through `0x7457b`.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e6cff` | `0x7457b` | memmove | — |
| `0x2e6d13` | `0x7457b` | memmove | — |
| `0x2e6e13` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Processing FBX %s vertex %d of %d used too many bone weights, max is %d, used %d, %.1f%% weight not in first %d bones` at `0x11d0960`

#### `0x2e6e88` — match_envelopes (934 bytes)

Inventory name `FUN_010c6e88`; body SHA-256 `82151ef188bb35f2f8aaea9f83b2f2075bd65f47f44a3a8e6b293567b2493606`;
235 decoded instructions over 934 bytes;
26 direct and 9 indirect call sites.

Direct callers: `0x2e312f` (inside `0x2e2f5d`).

Matches nodes to envelopes: `Missing envelope in: %s` and `Can't find node %s in: %s`,
with `frm-` as the prefix it tests and reads through `0x525d9`.
It ends in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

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
| `0x2e7184` | `0x2e6c05` | FUN_010c6c05 | [CORE-MESH-ENVELOPES.md](CORE-MESH-ENVELOPES.md) |
| `0x2e718a` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e719c` | `0x72ea4` | free | — |
| `0x2e71a4` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |
| `0x2e71bb` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e71e7` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e71fa` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |
| `0x2e7210` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e7229` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `frm-` at `0x11d070c`
- `Missing envelope in: %s` at `0x11d08dc`
- `Can't find node %s in: %s` at `0x11d08f4`
- `Can't find mesh %s in: %s` at `0x11d0910`

#### `0x2e72c3` — read_anim_guard (260 bytes)

Inventory name `FUN_010c72c3`; body SHA-256 `81e20d3ce10e370619095ec449e0a0d514bf9ef865b599a15826b0778b7fe892`;
86 decoded instructions over 260 bytes;
9 direct and 1 indirect call sites.

Direct callers: `0x2df5ef` (inside `0x2df5a2`), `0x2e3113` (inside `0x2e2f5d`).

The animation-data guard: `MeshMan::ReadAnim: out of memory reading %s` at tag `0x75d`,
then `0x2e73c7` for the per-key work. Two callers are recorded.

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
| `0x2e738d` | `0x2e73c7` | FUN_010c73c7 | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e739f` | `0x513c3` | FUN_00e313c3 | [T-337-0x513c3-FUN_00e313c3.md](T-337-0x513c3-FUN_00e313c3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadAnim: out of memory reading %s` at `0x11d0860`

#### `0x2e73c7` — trim_redundant_keys (690 bytes)

Inventory name `FUN_010c73c7`; body SHA-256 `75084d8a8566ee94a52ce25d93ea68ac6b73bf9c3a1bc6f7439831864e0eba3b`;
190 decoded instructions over 690 bytes;
30 direct and 2 indirect call sites.

Direct callers: `0x2e738d` (inside `0x2e72c3`).

Trims redundant keys: `Animation %s: discarded redundant animation data; pl`, comparing
frames through `0x52408` inside the windows `0x224`-`0x254`.
One caller is recorded.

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
| `0x2e7516` | `0x2e7c3f` | FUN_010c7c3f | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e7525` | `0x2e7abe` | FUN_010c7abe | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
| `0x2e7534` | `0x2e7e44` | FUN_010c7e44 | [CORE-MESH-ANIM.md](CORE-MESH-ANIM.md) |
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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `frm-` at `0x11d070c`
- `Animation %s: discarded redundant animation data; please check result` at `0x11d0890`

#### `0x2e7679` — reduce_keys (1,093 bytes)

Inventory name `FUN_010c7679`; body SHA-256 `6ad28ab92a009940f3025f69638d631060d8b9dfcaa9d5d94d6ac26cd0442941`;
283 decoded instructions over 1,093 bytes;
10 direct and 1 indirect call sites.

Direct callers: `0x2e4d36` (inside `0x2e3fed`), `0x2e75ad` (inside `0x2e73c7`).

The key-reduction pass: `Animation %s removing redundant position keys for %s` and
`...rotation keys for %s`, reaching `0x3370b0`, `0x336d50` and `0x2ded20`.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e76f6` | `0x3370b0` | FUN_011170b0 | [T-414-0x3370b0-FUN_011170b0.md](T-414-0x3370b0-FUN_011170b0.md) |
| `0x2e7870` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e78e9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2e7a02` | `0x51280` | FUN_00e31280 | [T-603-0x51280-FUN_00e31280.md](T-603-0x51280-FUN_00e31280.md) |
| `0x2e7a12` | `0x336d50` | FUN_01116d50 | [T-482-0x336d50-FUN_01116d50.md](T-482-0x336d50-FUN_01116d50.md) |
| `0x2e7a4d` | `0x2ded20` | FUN_010bed20 | [T-435-0x2ded20-FUN_010bed20.md](T-435-0x2ded20-FUN_010bed20.md) |
| `0x2e7a5a` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2e7a98` | `0x2df230` | FUN_010bf230 | [T-517-0x2df230-FUN_010bf230.md](T-517-0x2df230-FUN_010bf230.md) |
| `0x2e7aa2` | `0x523c0` | FUN_00e323c0 | [T-425-0x523c0-FUN_00e323c0.md](T-425-0x523c0-FUN_00e323c0.md) |
| `0x2e7ab5` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Animation %s removing redundant position keys for %s` at `0x11d07bc`
- `Animation %s removing redundant rotation keys for %s` at `0x11d0828`

#### `0x2e7abe` — scale_key_overflow (384 bytes)

Inventory name `FUN_010c7abe`; body SHA-256 `0a9949be67227be08d2c62ee1e993f79ca95a1d89329ae52532797ee409eed9f`;
123 decoded instructions over 384 bytes;
12 direct and 6 indirect call sites.

Direct callers: `0x2e7525` (inside `0x2e73c7`).

The scale-key overflow check: `Too many scale keys in anim: %s (count=%d, max=%d)` against
the cap `0x200`, ending in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many scale keys in anim: %s (count=%d, max=%d)` at `0x11d07f4`

#### `0x2e7c3f` — position_key_overflow (516 bytes)

Inventory name `FUN_010c7c3f`; body SHA-256 `233bac7b8f4c8a67fcd4215bcaf85dec7969c9da855f877e0bae4b520d11e713`;
146 decoded instructions over 516 bytes;
12 direct and 6 indirect call sites.

Direct callers: `0x2e7516` (inside `0x2e73c7`).

The position-key twin: `Too many position keys in anim: %s (count=%d, max = ` at the same
cap `0x200`, ending in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many position keys in anim: %s (count=%d, max = %d)` at `0x11d074c`

#### `0x2e7e44` — rotation_key_overflow (694 bytes)

Inventory name `FUN_010c7e44`; body SHA-256 `18f10f8525bfebea747619f8a86e5c8f3dd281413db7d6919f604e4f861ff5d1`;
189 decoded instructions over 694 bytes;
13 direct and 7 indirect call sites.

Direct callers: `0x2e7534` (inside `0x2e73c7`).

The rotation-key twin: `Too many rotation keys in anim: %s (read %d, max = ` with the
fields `0x28`, `0x2c` and `0x30`, ending in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many rotation keys in anim: %s (read %d, max = %d)` at `0x11d0784`

#### `0x2e865d` — merge_features (4,363 bytes)

Inventory name `FUN_010c865d`; body SHA-256 `41f5b72115d86f05cc0c879eecd6e5a0e5dfc35ac2b61565b8eeccad29ee32db`;
1237 decoded instructions over 4,363 bytes;
32 direct and 9 indirect call sites.

Direct callers: `0x2e5cb5` (inside `0x2e52b7`), `0x2e986e` (inside `0x2e9769`).

The vertex/normal feature merge, and the second largest body at 4,363 bytes: it reports
`vertfeat->objCount(%d) > normfeat->objCount(%d): %s` and
`vertfeat->faceCount(%d) != normfeat->triCount(%d): %` instead of merging mismatched
features.
It calls `0x338d38`, `0x1f513` and `0x333945`, and ends in `call 0x110f7af`. Two callers are
recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e8669` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x2e86cc` | `0x1f513` | FUN_00dff513 | [T-617-0x1f513-FUN_00dff513.md](T-617-0x1f513-FUN_00dff513.md) |
| `0x2e8a7c` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e8a9d` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e8abe` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e8ae6` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e8b0a` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e8def` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2e8dfe` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2e8e0d` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2e8e2e` | `0x7458d` | memset | — |
| `0x2e90e0` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e917d` | `0x5237c` | FUN_00e3237c | [T-333-0x5237c-FUN_00e3237c.md](T-333-0x5237c-FUN_00e3237c.md) |
| `0x2e9191` | `0x1c566` | FUN_00dfc566 | [T-290-0x1c566-FUN_00dfc566.md](T-290-0x1c566-FUN_00dfc566.md) |
| `0x2e91a2` | `0x1c520` | FUN_00dfc520 | [T-290-0x1c520-FUN_00dfc520.md](T-290-0x1c520-FUN_00dfc520.md) |
| `0x2e91bb` | `0x5233e` | FUN_00e3233e | [T-333-0x5233e-FUN_00e3233e.md](T-333-0x5233e-FUN_00e3233e.md) |
| `0x2e91ce` | `0x404aa` | FUN_00e204aa | [T-331-0x404aa-FUN_00e204aa.md](T-331-0x404aa-FUN_00e204aa.md) |
| `0x2e91e5` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e91fe` | `0x7458d` | memset | — |
| `0x2e92e7` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x2e942d` | `0x335b00` | FUN_01115b00 | [T-591-0x335b00-FUN_01115b00.md](T-591-0x335b00-FUN_01115b00.md) |
| `0x2e95db` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e961c` | `0x2f0bd0` | FUN_010d0bd0 | [T-324-0x2f0bd0-FUN_010d0bd0.md](T-324-0x2f0bd0-FUN_010d0bd0.md) |
| `0x2e962d` | `0x72ea4` | free | — |
| `0x2e96e9` | `0x72ea4` | free | — |
| `0x2e96f7` | `0x72ea4` | free | — |
| `0x2e9708` | `0x72ea4` | free | — |
| `0x2e9713` | `0x72ea4` | free | — |
| `0x2e971e` | `0x72ea4` | free | — |
| `0x2e9729` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |
| `0x2e9740` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9763` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `vertfeat->objCount(%d) > normfeat->objCount(%d): %s` at `0x11d06c8`
- `vertfeat->faceCount(%d) != normfeat->triCount(%d): %s` at `0x11d0714`

#### `0x2e9af5` — vertex_budget_1 (431 bytes)

Inventory name `FUN_010c9af5`; body SHA-256 `4fe761940f502239eee1e99e41b83210126efa7a4e0f901b76f5d46a53f57329`;
144 decoded instructions over 431 bytes;
13 direct and 6 indirect call sites.

Direct callers: `0x2e9801` (inside `0x2e9769`), `0x2e980c` (inside `0x2e9769`).

A vertex budget check: `Too many vertices in: %s (have %d, reading %d more, ` against
`0xea60`, ending in `call 0x110f7af`. Two callers are recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9b14` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9b2a` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9b83` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9b96` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ba0` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c0a` | `0x2ea0df` | FUN_010ca0df | [CORE-MESH-CHUNKS.md](CORE-MESH-CHUNKS.md) |
| `0x2e9c37` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c4a` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c54` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9c60` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9c6d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9c85` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9c9f` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadTexCoords()` at `0x11d0620`

#### `0x2e9ca5` — vertex_budget_2 (341 bytes)

Inventory name `FUN_010c9ca5`; body SHA-256 `7089095a45830331dfef6d4d10ca04a71799904f83ba9e86784b869e76f977f9`;
111 decoded instructions over 341 bytes;
12 direct and 5 indirect call sites.

Direct callers: `0x2e97f6` (inside `0x2e9769`).

The same `Too many vertices in: %s (have %d, reading %d more, ` budget against `0xea60`,
with the fields `0x20` and `0x24`.
It ends in `call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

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
| `0x2e9db3` | `0x2ea0df` | FUN_010ca0df | [CORE-MESH-CHUNKS.md](CORE-MESH-CHUNKS.md) |
| `0x2e9dc1` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9dd9` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9df5` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadColors()` at `0x11d0678`

#### `0x2e9dfb` — vertex_budget_3 (371 bytes)

Inventory name `FUN_010c9dfb`; body SHA-256 `f8f2f944002635f9c6d8cd0d61edba3a0ead9d01beadc36003b4fd6c4966f115`;
117 decoded instructions over 371 bytes;
10 direct and 4 indirect call sites.

Direct callers: `0x2e97ed` (inside `0x2e9769`).

A third vertex-budget site: the same literal against `0xea60`, tag `0x281`, ending in
`call 0x110f7af`. One caller is recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9e2b` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9e41` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9e92` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ea6` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9eb9` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9ec3` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2e9f23` | `0x2ea0df` | FUN_010ca0df | [CORE-MESH-CHUNKS.md](CORE-MESH-CHUNKS.md) |
| `0x2e9f30` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e9f4d` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e9f69` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadSINormals()` at `0x11d0578`

#### `0x2e9f6f` — vertex_budget_4 (367 bytes)

Inventory name `FUN_010c9f6f`; body SHA-256 `66de7845f2147083fcb4ed740a3d94a6ad50a4cd20d239b0f5196fc3983069ee`;
117 decoded instructions over 367 bytes;
10 direct and 4 indirect call sites.

Direct callers: `0x2e97be` (inside `0x2e9769`), `0x2e9843` (inside `0x2e9769`).

A fourth vertex-budget site with the same literal and cap `0xea60`, tag `0x256`.
It ends in `call 0x110f7af`. Two callers are recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e9f9b` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2e9fb1` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea002` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea016` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea029` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea033` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea093` | `0x2ea0df` | FUN_010ca0df | [CORE-MESH-CHUNKS.md](CORE-MESH-CHUNKS.md) |
| `0x2ea0a0` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2ea0bd` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2ea0d9` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many vertices in: %s (have %d, reading %d more, max = %d) in ReadVertices()` at `0x11d05d0`

#### `0x2ea0df` — triangle_budget (916 bytes)

Inventory name `FUN_010ca0df`; body SHA-256 `8d3db6fbdcb46bd550b889542c2d5036bfb6ee8226d6f1d1d5769f3f8f761578`;
219 decoded instructions over 916 bytes;
12 direct and 5 indirect call sites.

Direct callers: `0x2e9c0a` (inside `0x2e9af5`), `0x2e9db3` (inside `0x2e9ca5`), `0x2e9f23` (inside `0x2e9dfb`), `0x2ea093` (inside `0x2e9f6f`).

The triangle budget: `Too many triangles in: %s (have %d, chunk has %d mor`,
`Too many triangles in: %s (triangles = %d, max = %d)` and
`Too many vertices in a tri in: %s (count = %d, MAX_F`.
The chunk block runs `0x410`-`0x438`; four callers are recorded and it ends in
`call 0x110f7af`.

Final instruction `call 0x110f7af` is a tail call.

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

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Too many triangles in: %s (have %d, chunk has %d more, max = %d)` at `0x11d0480`
- `Too many triangles in: %s (triangles = %d, max = %d)` at `0x11d04f4`
- `Too many vertices in a tri in: %s (count = %d, MAX_FACE_INDEX = %d)` at `0x11d0530`

#### `0x2ea474` — read_material (1,176 bytes)

Inventory name `FUN_010ca474`; body SHA-256 `807937eeda1b124b24d7dcfa26abb80eef2517e2795809a9a0061e4a3509f98b`;
299 decoded instructions over 1,176 bytes;
33 direct and 15 indirect call sites.

Direct callers: `0x2e3031` (inside `0x2e2f5d`), `0x2e9ac1` (inside `0x2e994c`).

The material reader: `MeshMan::ReadMaterial: out of memory reading %s`, appending `.dds`
to texture names, with the material block `0x310`-`0x344`.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ea49e` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2ea4a4` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea4fa` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea511` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea528` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea53e` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea54b` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea567` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea592` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea5a9` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea5bf` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea5cc` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea5f7` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea60e` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea624` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea631` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2ea63d` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea648` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea65b` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2ea668` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea67b` | `0x52692` | FUN_00e32692 | [T-167-0x52692-FUN_00e32692.md](T-167-0x52692-FUN_00e32692.md) |
| `0x2ea686` | `0x32daf7` | FUN_0110daf7 | [T-617-0x32daf7-FUN_0110daf7.md](T-617-0x32daf7-FUN_0110daf7.md) |
| `0x2ea6a4` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea6aa` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2ea701` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x2ea756` | `0x2d98f0` | FUN_010b98f0 | [T-170-0x2d98f0-FUN_010b98f0.md](T-170-0x2d98f0-FUN_010b98f0.md) |
| `0x2ea766` | `0x2dac90` | FUN_010bac90 | [T-650-0x2dac90-FUN_010bac90.md](T-650-0x2dac90-FUN_010bac90.md) |
| `0x2ea7b1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2ea7e8` | `0x3fe83` | FUN_00e1fe83 | [T-512-0x3fe83-FUN_00e1fe83.md](T-512-0x3fe83-FUN_00e1fe83.md) |
| `0x2ea8bb` | `0x50950` | FUN_00e30950 | [T-558-0x50950-FUN_00e30950.md](T-558-0x50950-FUN_00e30950.md) |
| `0x2ea8c3` | `0x203d2` | FUN_00e003d2 | [T-467-0x203d2-FUN_00e003d2.md](T-467-0x203d2-FUN_00e003d2.md) |
| `0x2ea8f3` | `0x2be7e0` | FUN_0109e7e0 | [T-169-0x2be7e0-FUN_0109e7e0.md](T-169-0x2be7e0-FUN_0109e7e0.md) |
| `0x2ea905` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `.dds` at `0x1198fd4`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadMaterial: out of memory reading %s` at `0x11d04c4`

#### `0x2ea90c` — open_mesh_file (916 bytes)

Inventory name `FUN_010ca90c`; body SHA-256 `b82071d9f648f3c0adf83573cfb0d218a5f1fca1705e094f1d3576b1191bd200`;
261 decoded instructions over 916 bytes;
28 direct and 16 indirect call sites.

Direct callers: `0x2df5bc` (inside `0x2df5a2`), `0x2e2fb5` (inside `0x2e2f5d`).

The mesh opener: it accepts the `xsi 0100txt `, `xsi 0101txt ` and `xof 0302txt ` headers,
so both XSI text variants and the XOF form pass, and reports
`MeshMan::Open: can't open file %s`.
Two callers are recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2ea916` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2ea92a` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x2ea95c` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2ea971` | `0x7458d` | memset | — |
| `0x2ea983` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2ea98f` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2ea9a5` | `0x7458d` | memset | — |
| `0x2ea9b3` | `0x51a81` | FUN_00e31a81 | [T-167-0x51a81-FUN_00e31a81.md](T-167-0x51a81-FUN_00e31a81.md) |
| `0x2ea9d9` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2ea9f2` | `0x512d0` | FUN_00e312d0 | [T-336-0x512d0-FUN_00e312d0.md](T-336-0x512d0-FUN_00e312d0.md) |
| `0x2ea9fd` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2eaa2a` | `0x31e50` | FUN_00e11e50 | [T-494-0x31e50-FUN_00e11e50.md](T-494-0x31e50-FUN_00e11e50.md) |
| `0x2eaa39` | `0x31e50` | FUN_00e11e50 | [T-494-0x31e50-FUN_00e11e50.md](T-494-0x31e50-FUN_00e11e50.md) |
| `0x2eaad8` | `0x72ea4` | free | — |
| `0x2eaafb` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2eab0d` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2eab19` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2eab2f` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2eab71` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eab88` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eab9f` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eabb6` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eabcd` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eabe3` | `0x527a6` | FUN_00e327a6 | [T-167-0x527a6-FUN_00e327a6.md](T-167-0x527a6-FUN_00e327a6.md) |
| `0x2eac15` | `0x525d9` | FUN_00e325d9 | [T-167-0x525d9-FUN_00e325d9.md](T-167-0x525d9-FUN_00e325d9.md) |
| `0x2eac49` | `0x72ea4` | free | — |
| `0x2eac90` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2eac9a` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `xsi 0100txt ` at `0x11d039c`
- `xof 0302txt ` at `0x11d03ac`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `xsi 0101txt ` at `0x11d03f0`
- `MeshMan::Open: can't open file %s` at `0x11d0400`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::Open: no geometry in %s` at `0x11d0440`
- `MeshMan::Open: bad xfile %s` at `0x11d0464`

#### `0x2eaca0` — xsi_entry (1,197 bytes)

Inventory name `FUN_010caca0`; body SHA-256 `17d9e0a217d6c2557fb4c63955ea681fca3243684bcd758decc31cbe5a2c5def`;
299 decoded instructions over 1,197 bytes;
22 direct and 9 indirect call sites.

Direct callers: `0x14412e` (inside `0x142e51`), `0x14425c` (inside `0x142e51`), `0x1443e5` (inside `0x142e51`), `0x15aac6` (inside `0x157a45`), `0x15b0f6` (inside `0x157a45`), `0x15b2ec` (inside `0x157a45`), `0x15b537` (inside `0x157a45`), `0x2eb246` (inside `0x2eb1eb`), `0x2f6e99` (inside `0x2f48d0`), `0x321b54` (inside `0x321b38`).

The XSI entry point, with ten recorded callers: it works on `.xsi` sources, writes
`%s_%.2f.msh`, and warns `Binary mesh %s not at same level as source, using %s` when the
output cannot sit beside the source.
The state block `0x220`-`0x244` carries its data.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2eacaa` | `0x73a29` | __EH_prolog3_GS | — |
| `0x2ead07` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2ead53` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x2ead8a` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2eada1` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2eadaf` | `0x2d7540` | FUN_010b7540 | [T-170-0x2d7540-FUN_010b7540.md](T-170-0x2d7540-FUN_010b7540.md) |
| `0x2eade4` | `0x65073` | FUN_00e45073 | [T-178-0x65073-FUN_00e45073.md](T-178-0x65073-FUN_00e45073.md) |
| `0x2eadf7` | `0x65073` | FUN_00e45073 | [T-178-0x65073-FUN_00e45073.md](T-178-0x65073-FUN_00e45073.md) |
| `0x2eae39` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x2eae46` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x2eaee8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2eaf04` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2eaf15` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2eaf30` | `0x2fc510` | FUN_010dc510 | [CORE-MESH-LOAD.md](CORE-MESH-LOAD.md) |
| `0x2eaf7d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2eb005` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2eb019` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x2eb076` | `0x2e31e2` | FUN_010c31e2 | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2eb085` | `0x2e2f5d` | FUN_010c2f5d | [CORE-MESH-READ-REST.md](CORE-MESH-READ-REST.md) |
| `0x2eb09f` | `0x2fc710` | FUN_010dc710 | [CORE-MESH-LOAD.md](CORE-MESH-LOAD.md) |
| `0x2eb118` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2eb147` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `.xsi` at `0x11c5870`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `%s_%.2f.msh` at `0x11d0ce8`
- `Binary mesh %s not at same level as source, using %s` at `0x11d0d28`
- `%s.msh` at `0x11d0d60`
- `Missing binary mesh %s, use %s` at `0x11d0d68`
- `Binary mesh %s older than source, using %s` at `0x11d0d88`
- `Building %s.msh (Remember to copy to MOD distribution!)` at `0x11d0db4`
- `Building %s.msh` at `0x11d0dec`
- `.fbx` at `0x11d0dfc`
- `standard` at `0x11d0e08`
- `skinned` at `0x11d0e14`
- `Done Building %s %s.msh` at `0x11d0e1c`
- `missing` at `0x11d0e34`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- Twenty-nine bodies are bound here; the JSON and BZ2 mesh readers live in other files and are named only by address.
- The 2019 build string `Sun May  5 20:43:10 2019` appears in every body; no source revision is inferred from it.
- Quoted literals are reproduced verbatim, including their truncation point and the trailing space in the key-overflow formats.
- No body was executed; recursion, budgets and the ten shared exits at 0x110f7af are static readings.

<!-- procedure-contracts:0x2df625 0x2df71f 0x2e2f5d 0x2e31e2 0x2e38ca 0x2e3ced 0x2e3e16 0x2e3fed 0x2e5ed0 0x2e6773 0x2e6938 0x2e6a0e 0x2e6c05 0x2e6e88 0x2e72c3 0x2e73c7 0x2e7679 0x2e7abe 0x2e7c3f 0x2e7e44 0x2e865d 0x2e9af5 0x2e9ca5 0x2e9dfb 0x2e9f6f 0x2ea0df 0x2ea474 0x2ea90c 0x2eaca0 -->
