# FBX import: the remaining eight bodies of `graphics/meshread.cpp`

This page contracts the eight bodies the coverage ledger still attributed to `graphics/meshread.cpp`
without a citation: **8 procedures / 21,823 bytes**, of
which `0` (0 bytes) were not cited before.

The file closes at `29/29` bound procedures cited,
`0` uncited. Counting rule: a procedure counts as cited once an authored engine page contracts it; generated pages are excluded.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The eight names are read from the binary's own diagnostics -- `MeshMan::Load`, `MeshMan::ReadFBX`,
`MeshMan::ReadMaterial` appear in referenced literals -- or from where the body sits in the measured
cluster. They are contract labels, not recovered symbols.

## Contract summary

| RVA | label | bytes | instructions | direct callers |
|---|---|---|---|---|
| `0x2df71f` | geometry_load | 7,177 | 1,699 | 2 |
| `0x2e2f5d` | meshroot_path | 644 | 196 | 1 |
| `0x2e31e2` | read_fbx_entry | 1,767 | 449 | 1 |
| `0x2e3fed` | animation_layer_read | 3,608 | 757 | 2 |
| `0x2e5ed0` | material_import | 1,995 | 463 | 1 |
| `0x2e7679` | redundant_key_removal | 1,093 | 283 | 2 |
| `0x2e865d` | feature_reconciliation | 4,363 | 1,237 | 2 |
| `0x2ea474` | read_material | 1,176 | 299 | 2 |

## Contracts

## `0x2df71f` — geometry_load (7,177 bytes)

Inventory name `FUN_010bf71f`; body SHA-256 `614ddb67d43db13216839b5f7924f3b8a69050571f2d7fa07152c7a4a0adbb68`;
1699 decoded instructions over 7,177 bytes.

Direct callers: `0x2e3172`, `0x2e3844`.

The geometry import body, entered from `0x2e2f5d` and `0x2e31e2`. Its frame is `0x6c8` bytes and its
first act allocates: `push 0x1d4c0` goes to `0xe52e9b`, the result is filled through `0xe5458d` with
`0xff`, and buffers of `0x1fde60` and `0x3fbcc` bytes follow the same pattern.
Three engine floats are read through `0x1113945` from `0x1258fc0`, `0x1258fd0` and `0x1258fe0` and kept
in locals; the feature walk then strides 0x1c-, 0x14-, 0xc- and 6-byte records with `imul`, writes
16-bit indices with `mov word ptr [ebx + edx*2], ax`, and makes eight indirect calls through
`dword ptr [0x11337dc]`, each preceded by `cvtps2pd`.
On the failure path it sets `dword ptr [0xb642064]` and `byte ptr [0xb642069]` and reports
`MeshMan::Load: error reading %s` through `0x110d6a8`.
It ends by storing `xmm0` at `+0x324` of `ebx`, calling `0x10d09f0` and then `0x10b73c0`, releasing
three stack locals through `0xe32263`, and returning the success byte it keeps at `-0x69c`.

| measured | value |
|---|---|
| constants | `0xa`, `0xc`, `0x14`, `0x1c`, `0xffff` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `SVWj` at `0x10de090`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::Load: error reading %s` at `0x11d0f24`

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

## `0x2e2f5d` — meshroot_path (644 bytes)

Inventory name `FUN_010c2f5d`; body SHA-256 `82bb1b9b93a00061ea5e781f82ed9f409be3dd5cfa83d533083efab99299121e`;
196 decoded instructions over 644 bytes.

Direct callers: `0x2eb085`.

The path that builds a mesh root from an opened scene: `mov eax, 0x12e8` reserves the frame and
`0xe54530` sizes it. It calls `0x10ca90c` with a `0x12e4` local, then `0x10c3a79`; a zero result takes
the diagnostic tail `0x110f78a` at line `0xfd1` with `Can't create meshroot in %s`.
Once the root exists the body calls, in order, `0x10ca474`, `0x10cf0f0`, `0x10c9769`, `0x10c80fb`,
`0x10c138e`, `0x10c72c3`, `0x10c1328` and `0x10c6e88`, then hands the root to the geometry load
`0x10bf71f`, calls an indirect slot of the root, and closes through `0x10c39af`.
Both failure exits share the abort tail: `0x110f78a` with line `0xfd1`, then `0x110f7af` with
`Can't create meshroot in %s` and the value at `0xb6cdeec`.

| measured | value |
|---|---|
| constants | `0x12e8` |
| contracted calls | `0x2ea474`, `0x2df71f` |
| cookie | `0x72e4c` |
| clear | `0x7458d` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Can't create meshroot in %s` at `0x11d0e70`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2e2f86` | `0x74530` | __alloca_probe | — |
| `0x2e2fb5` | `0x2ea90c` | FUN_010ca90c | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x2e2fca` | `0x2e3a79` | FUN_010c3a79 | [T-425-0x2e3a79-FUN_010c3a79.md](T-425-0x2e3a79-FUN_010c3a79.md) |
| `0x2e2fda` | `0x50740` | FUN_00e30740 | [T-616-0x50740-FUN_00e30740.md](T-616-0x50740-FUN_00e30740.md) |
| `0x2e2ff2` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2e300f` | `0x7458d` | memset | — |
| `0x2e3031` | `0x2ea474` | FUN_010ca474 | — |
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
| `0x2e3172` | `0x2df71f` | FUN_010bf71f | — |
| `0x2e3188` | `0x2e39af` | FUN_010c39af | [T-421-0x2e39af-FUN_010c39af.md](T-421-0x2e39af-FUN_010c39af.md) |
| `0x2e3192` | `0x72ea4` | free | — |
| `0x2e31ac` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e31c9` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e31dc` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e31e2` — read_fbx_entry (1,767 bytes)

Inventory name `FUN_010c31e2`; body SHA-256 `af597c50eec7ac992a559e419fcb271e4dc5fe0b792c4c889c636d883a1f32d9`;
449 decoded instructions over 1,767 bytes.

Direct callers: `0x2eb076`.

The top-level `MeshMan::ReadFBX` entry: frame `0x1538`, the caller's name copied through `0xe4502c`,
and the open attempt at `dword ptr [0x1133bd0]`. A null file reports
`MeshMan::ReadFBX: can't open file %s` through `0x110d6a8` and returns zero.
It opens the scene with `0x10c38ca`, then clears `byte ptr [0x1258a25]` and combines the two axis
flags `0x1258a24` and `0x1258a25` before the import. A second model root reports
`FBX Import: More than one model root found in %s: %s` at line `0xf85`; a root that cannot be created
reports `Can't create meshroot in %s` at line `0xf4e`.
The successful path calls `0x10c3ced`, `0x10c1328`, `0x10c6703` and the geometry load `0x10bf71f`,
closes the file through `dword ptr [eax]`, and finishes with `0x10c39af`.

| measured | value |
|---|---|
| constants | `0x1538` |
| axis flags | `0x1258a24`, `0x1258a25` |
| contracted calls | `0x2df71f` |
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Can't create meshroot in %s` at `0x11d0e70`
- `MeshMan::ReadFBX: can't open file %s` at `0x11d0e8c`
- `FBX Import: More than one model root found in %s: %s` at `0x11d0ebc`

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
| `0x2e3844` | `0x2df71f` | FUN_010bf71f | — |
| `0x2e385a` | `0x2e39af` | FUN_010c39af | [T-421-0x2e39af-FUN_010c39af.md](T-421-0x2e39af-FUN_010c39af.md) |
| `0x2e387a` | `0x72ea4` | free | — |
| `0x2e3894` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2e38b1` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2e38c4` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2e3fed` — animation_layer_read (3,608 bytes)

Inventory name `FUN_010c3fed`; body SHA-256 `672bde92da59dd884f364d121b0fb0e2bead0f6a5860bd934f3f41b9c9b8359e`;
757 decoded instructions over 3,608 bytes.

Direct callers: `0x2e3f0e`, `0x2e4de5`.

The animation layer reader: frame `0x4c8`, and recursive -- the body calls `0x10c3fed` itself.
It fills a `0x338`-byte local through `0x1133bac` and `0x1133af8` and tests the result against 1; the
layer count is read through `0x1133bb0`. More than one layer reports
`Animation %s:%s has multiple animation layers, ignoring all but first` (`0x11d0b18`).
Key matrices are converted through `dword ptr [0x11337d8]` and `dword ptr [0x11337dc]`. A scaled
matrix reports `Animation %s:%s has scaled matrix at frame %d` (`0x11d0ae4`) and a skewed one reports
`Animation %s:%s has skew matrix at frame %d` (`0x11d0b90`), both through `0x110d6a8`.
It builds `0x30`-byte and `0x1c`-byte records with `imul` strides, calls the key remover `0x10c7679`
and releases three stack strings through `0xdf8e55` before returning.

| measured | value |
|---|---|
| constants | `0x30`, `0x100` |
| recursive | yes — the body calls itself |
| contracted calls | `0x2e7679`, `0x2e3fed` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Animation %s:%s has scaled matrix at frame %d` at `0x11d0ae4`
- `Animation %s:%s has multiple animation layers, ignoring all but first` at `0x11d0b18`
- `Animation %s:%s has skew matrix at frame %d` at `0x11d0b90`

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
| `0x2e4d36` | `0x2e7679` | FUN_010c7679 | — |
| `0x2e4d7c` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4d8d` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4da2` | `0x18e55` | FUN_00df8e55 | [T-290-0x18e55-FUN_00df8e55.md](T-290-0x18e55-FUN_00df8e55.md) |
| `0x2e4de5` | `0x2e3fed` | FUN_010c3fed | — |
| `0x2e4dff` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |

## `0x2e5ed0` — material_import (1,995 bytes)

Inventory name `FUN_010c5ed0`; body SHA-256 `94d56bd08338e0f77b7b227d9b8972e48202ab40bd75ff1c3cdd8067402c7ded`;
463 decoded instructions over 1,995 bytes.

Direct callers: `0x2e50c5`.

The material importer. It assembles two names: `%s_%.*s.material` (`0x11d0a80`) from the model name and
a slice, and the fallback `%s_AutoMat%d.material` (`0x11d0a94`). The suffix ` - Default` (`0x11d0a74`)
is compared against the slice, and the character bounds `0xa`, `0xb` and `0xf` gate it.
Texture names take the extension `.dds` (`0x1198fd4`). More than one value for a channel reports
`FBX Material Import Issue, %s (%s) has multiple values` (`0x11d0aac`) through `0x110d6a8`.
The body calls `0x10bf51d` and `0x10bf4b4` in four consecutive pairs, then `0x10ba450`, `0x10ba1c0`,
`0xe1fe83`, `0xe30950`, `0x109e7e0` and `0xe003d2`, and writes `0x3f800000` at `+0x234` of `esi`.

| measured | value |
|---|---|
| constants | `0xa`, `0xb`, `0xf` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `.dds` at `0x1198fd4`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- ` - Default` at `0x11d0a74`
- `%s_%.*s.material` at `0x11d0a80`
- `%s_AutoMat%d.material` at `0x11d0a94`
- `FBX Material Import Issue, %s (%s) has multiple values` at `0x11d0aac`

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

## `0x2e7679` — redundant_key_removal (1,093 bytes)

Inventory name `FUN_010c7679`; body SHA-256 `6ad28ab92a009940f3025f69638d631060d8b9dfcaa9d5d94d6ac26cd0442941`;
283 decoded instructions over 1,093 bytes.

Direct callers: `0x2e4d36`, `0x2e75ad`.

The key remover called by the animation layer reader. It indexes `0x30`-byte records with
`imul esi, dword ptr [esp + 0x2c], 0x30` and stops when `dword ptr [edi + 0xf0]` is zero.
Two removals are logged through `0x110d6a8`: `Animation %s removing redundant position keys for %s`
(`0x11d07bc`) and `Animation %s removing redundant rotation keys for %s` (`0x11d0828`), each behind a
byte flag at `esp + 0xb`.
It finishes through `0x10bed20`, `0x10bf230`, `0xe323c0` and the cookie check `0xe52e4c`.

| measured | value |
|---|---|
| constants | `0x30` |
| cookie | `0x72e4c` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `Animation %s removing redundant position keys for %s` at `0x11d07bc`
- `Animation %s removing redundant rotation keys for %s` at `0x11d0828`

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

## `0x2e865d` — feature_reconciliation (4,363 bytes)

Inventory name `FUN_010c865d`; body SHA-256 `41f5b72115d86f05cc0c879eecd6e5a0e5dfc35ac2b61565b8eeccad29ee32db`;
1237 decoded instructions over 4,363 bytes.

Direct callers: `0x2e5cb5`, `0x2e986e`.

The body that reconciles vertex and normal features: frame `0x90`, arrays based at `[esi + 0xafc9c]`,
and 0xc-, 0x1c-, 0x30- and 6-byte strides. Two counts are guarded up front:
`vertfeat->objCount(%d) > normfeat->objCount(%d): %s` (`0x11d06c8`) and
`vertfeat->faceCount(%d) != normfeat->triCount(%d): %s` (`0x11d0714`), both through `0x110f78a`.
It reads the same three engine floats through `0x1113945` from `0x1258fc0`, `0x1258fd0` and
`0x1258fe0`, and allocates with `0xe52e9b` five times in a row before the remap.
`0xffff` is the index sentinel (`cmp edx, 0xffff`), and remapped indices are written as words with
`mov word ptr [eax + ecx*2], dx`. The body ends through `0x10d0bd0`, six `free` calls at `0xe52ea4`
and the diagnostic tails at lines `0x4e6` and `0x4e0`.

| measured | value |
|---|---|
| constants | `0x3`, `0x6`, `0xc`, `0x1c`, `0xffff` |
| clear | `0x7458d` |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `vertfeat->objCount(%d) > normfeat->objCount(%d): %s` at `0x11d06c8`
- `vertfeat->faceCount(%d) != normfeat->triCount(%d): %s` at `0x11d0714`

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

## `0x2ea474` — read_material (1,176 bytes)

Inventory name `FUN_010ca474`; body SHA-256 `807937eeda1b124b24d7dcfa26abb80eef2517e2795809a9a0061e4a3509f98b`;
299 decoded instructions over 1,176 bytes.

Direct callers: `0x2e3031`, `0x2e9ac1`.

`MeshMan::ReadMaterial`. It assembles a name ending in `.dds` (`0x1198fd4`) through fifteen `0xe327a6`
calls alternating with `0xe325d9` and `0xe32692` tests and indirect calls through
`dword ptr [0x1133370]`; a failed allocation reports
`MeshMan::ReadMaterial: out of memory reading %s` (`0x11d04c4`) through `0x110d6a8`.
`cmp eax, 8` and `cmp eax, 0x16` gate two parsed lengths before the record is filled.
It writes floats at `+0x244`, `+0x254` and `+0x258` of `esi`, then calls `0xe1fe83`, `0xe30950`,
`0xe003d2` and `0x109e7e0`, and closes through `0xe52e4c`.

| measured | value |
|---|---|
| constants | `0x16`, `0x100` |
| cookie | `0x72e4c` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `.dds` at `0x1198fd4`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::ReadMaterial: out of memory reading %s` at `0x11d04c4`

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

## Limits

- The eight bodies are contracted at their calls, guards, literals and field offsets; no data layout beyond those offsets is established.
- The indirect calls through `[0x11337d8]`, `[0x11337dc]`, `[0x1133bac]`, `[0x1133bb0]`, `[0x1133370]` and the other import slots are recorded as call sites, not resolved targets.
- The names geometry_load, material_import and read_material come from the engine's own diagnostics; the remaining labels describe the measured cluster position, not recovered symbols.
- `0xb6cdeec`, `0xb642064`/`0xb642069`, `0xb6cdf14` and the `0x1258f**` floats are named by address only; their meaning is not measured.
- Nothing was executed: which branches run for a given asset, and what the imported records mean to the renderer, remain unobserved.

<!-- procedure-contracts:0x2df71f 0x2e2f5d 0x2e31e2 0x2e3fed 0x2e5ed0 0x2e7679 0x2e865d 0x2ea474 -->
