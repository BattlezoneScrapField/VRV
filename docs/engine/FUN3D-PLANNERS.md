# fun3d/planners.cpp contracts: the AIP plan reader and the SetPlan gate

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **2 / 8,858 bytes** of
them bound to `planners.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| planners.cpp | 2 | 8,858 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x1133958` | 2 | `0x28d836`, `0x2907cf` |
| `0x12a8e18` | 2 | `0x28d836`, `0x2907cf` |
| `0x13bb0b6` | 2 | `0x28d836`, `0x2907cf` |

## Contracts

### planners.cpp

#### `0x28d836` — load_aip_plans (8,191 bytes)

Inventory name `FUN_0106d836`; body SHA-256 `858de8d8fc8b347f55503706bbc15a2453150b354d28a87ff4bdc10691f86539`;
2490 decoded instructions over 8,191 bytes;
195 direct and 85 indirect call sites.

Direct callers: `0x2909f4` (inside `0x2907cf`).

The AIP plan reader: it opens an SEH frame of `0x68c` bytes (`push 0x68c`, scope table
`0x112a788`) and announces itself with `SetAIP - cfg(%s) team(%d)` (`0x11c9a6c`).
It accepts a compiled plan set or a Lua plan file: `.lua` (`0x11c9b24`) and `InitAIPLua`
(`0x11c9b18`) sit on that path, and the name table is bounded by
`Length of all plans name is too long (%d, max %d)` (`0x11c9c40`).
The plan-type vocabulary it resolves is fixed: `BuildMinimums` (`0x11c89f4`), `BuildLoop`,
`BaseBuildMinimums`, `BaseBuildLoop`, `CollectField`, `CollectPool`, `Explorer`, `Attacker`,
`ClearArea`, `DefendArea`, `DistributeUnits`, `Defender`, `Upgrade`, `Recover`, `Service`,
`Hold`, `SwitchAIP` and `Deployer` (`0x11c90f0`), with the `loop` and `select` keywords at
`0x119e530` and `0x11c9c74`.
Conditions are a key family plus an operator vocabulary: `planConditionClass` (`0x11c9cf8`),
`planConditionCount`, `planCondition`, `planConditionPath`, `planCompare`,
`planConditionClassProvided`, `planConditionOr` and `LuaFunction` (`0x11c9d84`), with numbered
variants such as `planCondition%d` (`0x11c9d90`) and `planConditionPath%d` (`0x11c9dc8`).
The operator names it recognises include `Exists` (`0x11c9e20`), the friendly, my, his and
not-variants, `PathBuildingExists` (`0x11c7ca8`), `PathExists` (`0x11c7cbc`),
`NotPathExists` (`0x11c9ee0`) and `NotMyMoney` (`0x11c9e54`).
Groups are keyed by `groupPriority%d` (`0x11c9c30`) and `groupType%d` (`0x11c9c24`). The body
calls `0x16979a` 21 times and `0x16b037` six times for those reads, `0x72e5d` 39 times and
`memset` 22 times; one caller is recorded, inside `0x2907cf`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x28d840` | `0x73a29` | __EH_prolog3_GS | — |
| `0x28d85d` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28d89d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x28d8bc` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x28d8cc` | `0x2900fd` | FUN_010700fd | [AIP-PLANNER-ERROR-0x2900fd.md](AIP-PLANNER-ERROR-0x2900fd.md) |
| `0x28d8dc` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x28d8fb` | `0x28aa69` | FUN_0106aa69 | [T-329-0x28aa69-FUN_0106aa69.md](T-329-0x28aa69-FUN_0106aa69.md) |
| `0x28d903` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28d91c` | `0x28aac6` | FUN_0106aac6 | [T-436-0x28aac6-FUN_0106aac6.md](T-436-0x28aac6-FUN_0106aac6.md) |
| `0x28d933` | `0x21dea7` | FUN_00ffdea7 | [T-337-0x21dea7-FUN_00ffdea7.md](T-337-0x21dea7-FUN_00ffdea7.md) |
| `0x28d946` | `0x21dfa2` | FUN_00ffdfa2 | [T-335-0x21dfa2-FUN_00ffdfa2.md](T-335-0x21dfa2-FUN_00ffdfa2.md) |
| `0x28d954` | `0x2892b3` | FUN_010692b3 | [T-626-0x2892b3-FUN_010692b3.md](T-626-0x2892b3-FUN_010692b3.md) |
| `0x28d9ac` | `0x21e08b` | FUN_00ffe08b | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x28da1b` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28da54` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28da75` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28daf7` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28db42` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28db8a` | `0x28cb6b` | FUN_0106cb6b | [AIP-IDLE-LOG-0x28cb6b.md](AIP-IDLE-LOG-0x28cb6b.md) |
| `0x28dbaf` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28dbb9` | `0x28b2ed` | FUN_0106b2ed | [T-661-0x28b2ed-FUN_0106b2ed.md](T-661-0x28b2ed-FUN_0106b2ed.md) |
| `0x28dbc8` | `0x28c515` | FUN_0106c515 | [T-503-0x28c515-FUN_0106c515.md](T-503-0x28c515-FUN_0106c515.md) |
| `0x28dc2d` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28dc3f` | `0xa0d22` | FUN_00e80d22 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x28dc86` | `0xabca` | FUN_00deabca | [T-335-0xabca-FUN_00deabca.md](T-335-0xabca-FUN_00deabca.md) |
| `0x28dc90` | `0x28ce5e` | FUN_0106ce5e | [T-204-0x28ce5e-FUN_0106ce5e.md](T-204-0x28ce5e-FUN_0106ce5e.md) |
| `0x28dd31` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ddba` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28ddcf` | `0x156a43` | FUN_00f36a43 | [T-238-0x156a43-FUN_00f36a43.md](T-238-0x156a43-FUN_00f36a43.md) |
| `0x28ddda` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28de00` | `0x16ace9` | FUN_00f4ace9 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x28de13` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28de33` | `0x16ace9` | FUN_00f4ace9 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x28de4c` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28de65` | `0x1a54a` | FUN_00dfa54a | [T-639-0x1a54a-FUN_00dfa54a.md](T-639-0x1a54a-FUN_00dfa54a.md) |
| `0x28de7a` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28deb0` | `0x17051` | FUN_00df7051 | [T-335-0x17051-FUN_00df7051.md](T-335-0x17051-FUN_00df7051.md) |
| `0x28decd` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28def3` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28df06` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28df66` | `0x464db` | FUN_00e264db | [T-640-0x464db-FUN_00e264db.md](T-640-0x464db-FUN_00e264db.md) |
| `0x28df79` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28df9f` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28dfe7` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e046` | `0x28fcd8` | FUN_0106fcd8 | [AIP-MATCHING-FORCE-REBUILD-0x28fcd8.md](AIP-MATCHING-FORCE-REBUILD-0x28fcd8.md) |
| `0x28e05e` | `0x7458d` | memset | — |
| `0x28e072` | `0x28f835` | FUN_0106f835 | [AIP-PLAN-LIST-STRING-0x28f835.md](AIP-PLAN-LIST-STRING-0x28f835.md) |
| `0x28e0cd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x28e0df` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x28e11e` | `0x7458d` | memset | — |
| `0x28e140` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e15e` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28e188` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e1a4` | `0x7458d` | memset | — |
| `0x28e1af` | `0x4228e` | FUN_00e2228e | [T-337-0x4228e-FUN_00e2228e.md](T-337-0x4228e-FUN_00e2228e.md) |
| `0x28e1d9` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e1f2` | `0x7458d` | memset | — |
| `0x28e1fd` | `0x42336` | FUN_00e22336 | [T-337-0x42336-FUN_00e22336.md](T-337-0x42336-FUN_00e22336.md) |
| `0x28e227` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e240` | `0x7458d` | memset | — |
| `0x28e24b` | `0x42430` | FUN_00e22430 | [T-337-0x42430-FUN_00e22430.md](T-337-0x42430-FUN_00e22430.md) |
| `0x28e26c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e285` | `0x7458d` | memset | — |
| `0x28e290` | `0x424d5` | FUN_00e224d5 | [T-337-0x424d5-FUN_00e224d5.md](T-337-0x424d5-FUN_00e224d5.md) |
| `0x28e2b4` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e2cd` | `0x7458d` | memset | — |
| `0x28e2d8` | `0x42547` | FUN_00e22547 | [T-337-0x42547-FUN_00e22547.md](T-337-0x42547-FUN_00e22547.md) |
| `0x28e2fc` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e315` | `0x7458d` | memset | — |
| `0x28e320` | `0x42633` | FUN_00e22633 | [T-337-0x42633-FUN_00e22633.md](T-337-0x42633-FUN_00e22633.md) |
| `0x28e344` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e35d` | `0x7458d` | memset | — |
| `0x28e368` | `0x4274a` | FUN_00e2274a | [T-337-0x4274a-FUN_00e2274a.md](T-337-0x4274a-FUN_00e2274a.md) |
| `0x28e38c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e3a5` | `0x7458d` | memset | — |
| `0x28e3b0` | `0x283b32` | FUN_01063b32 | [T-336-0x283b32-FUN_01063b32.md](T-336-0x283b32-FUN_01063b32.md) |
| `0x28e3d4` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e3ed` | `0x7458d` | memset | — |
| `0x28e3f8` | `0x286d8c` | FUN_01066d8c | [T-336-0x286d8c-FUN_01066d8c.md](T-336-0x286d8c-FUN_01066d8c.md) |
| `0x28e41c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e43b` | `0x7458d` | memset | — |
| `0x28e446` | `0x286d8c` | FUN_01066d8c | [T-336-0x286d8c-FUN_01066d8c.md](T-336-0x286d8c-FUN_01066d8c.md) |
| `0x28e470` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e489` | `0x7458d` | memset | — |
| `0x28e494` | `0x42c62` | FUN_00e22c62 | [T-337-0x42c62-FUN_00e22c62.md](T-337-0x42c62-FUN_00e22c62.md) |
| `0x28e4b8` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e4d7` | `0x7458d` | memset | — |
| `0x28e4e2` | `0x286d8c` | FUN_01066d8c | [T-336-0x286d8c-FUN_01066d8c.md](T-336-0x286d8c-FUN_01066d8c.md) |
| `0x28e50c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e525` | `0x7458d` | memset | — |
| `0x28e530` | `0x4411b` | FUN_00e2411b | [T-333-0x4411b-FUN_00e2411b.md](T-333-0x4411b-FUN_00e2411b.md) |
| `0x28e554` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e573` | `0x7458d` | memset | — |
| `0x28e57e` | `0x43203` | FUN_00e23203 | [T-337-0x43203-FUN_00e23203.md](T-337-0x43203-FUN_00e23203.md) |
| `0x28e5ac` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e5c5` | `0x7458d` | memset | — |
| `0x28e5d0` | `0x43203` | FUN_00e23203 | [T-337-0x43203-FUN_00e23203.md](T-337-0x43203-FUN_00e23203.md) |
| `0x28e5f4` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e60d` | `0x7458d` | memset | — |
| `0x28e618` | `0x45192` | FUN_00e25192 | [T-333-0x45192-FUN_00e25192.md](T-333-0x45192-FUN_00e25192.md) |
| `0x28e63b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e651` | `0x45c2c` | FUN_00e25c2c | [T-333-0x45c2c-FUN_00e25c2c.md](T-333-0x45c2c-FUN_00e25c2c.md) |
| `0x28e675` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28e68e` | `0x7458d` | memset | — |
| `0x28e699` | `0x44929` | FUN_00e24929 | [T-337-0x44929-FUN_00e24929.md](T-337-0x44929-FUN_00e24929.md) |
| `0x28e6f4` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e72d` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x28e74c` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e775` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e7c8` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e81e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e874` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e8cf` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e922` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e978` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28e9ce` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ea32` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ea8e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28eaec` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28eb4a` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ebb4` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ec13` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ec71` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28eccf` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ed16` | `0x7458d` | memset | — |
| `0x28edcc` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28eddc` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28edeb` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28edf7` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28ee38` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ee48` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ee57` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28ee63` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28ee7a` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28ee94` | `0x7458d` | memset | — |
| `0x28eeac` | `0x289b66` | FUN_01069b66 | [T-336-0x289b66-FUN_01069b66.md](T-336-0x289b66-FUN_01069b66.md) |
| `0x28eefc` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef11` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef26` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef3b` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef50` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef65` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef7a` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x28ef94` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28efa4` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28efb3` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28efbf` | `0x16ace9` | FUN_00f4ace9 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x28efeb` | `0x109ab` | FUN_00df09ab | [T-335-0x109ab-FUN_00df09ab.md](T-335-0x109ab-FUN_00df09ab.md) |
| `0x28f011` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f01c` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f02b` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f037` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f057` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f067` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f076` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f082` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f0a2` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f0b2` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f0c1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f0cd` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28f151` | `0x7458d` | memset | — |
| `0x28f176` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f186` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f195` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f1a1` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28f1b9` | `0xa0d22` | FUN_00e80d22 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x28f1e1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f1f1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f200` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x28f20c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x28f24b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f2c3` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f302` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f33a` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f372` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f3ae` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f3f0` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f42f` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f467` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f49f` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f4db` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f51d` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f55c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f59b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f5dd` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f629` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f69b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f6ca` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f6f2` | `0x288cf2` | FUN_01068cf2 | [T-635-0x288cf2-FUN_01068cf2.md](T-635-0x288cf2-FUN_01068cf2.md) |
| `0x28f723` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f74c` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x28f7b3` | `0x2900fd` | FUN_010700fd | [AIP-PLANNER-ERROR-0x2900fd.md](AIP-PLANNER-ERROR-0x2900fd.md) |
| `0x28f81c` | `0x2900fd` | FUN_010700fd | [AIP-PLANNER-ERROR-0x2900fd.md](AIP-PLANNER-ERROR-0x2900fd.md) |
| `0x28f82a` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x28f82f` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Upgrade` at `0x1187cd8`
- `loop` at `0x119e530`
- `Mon Apr 29 01:59:46 2019` at `0x11a5e1c`
- `Attacker` at `0x11c5e54`
- `ClearArea` at `0x11c6c10`
- `PathBuildingExists` at `0x11c7ca8`
- `PathExists` at `0x11c7cbc`
- `BuildMinimums` at `0x11c89f4`
- `BaseBuildMinimums` at `0x11c8a04`
- `BuildLoop` at `0x11c8a18`
- `CollectField` at `0x11c8a24`
- `BaseBuildLoop` at `0x11c8a34`
- `DefendArea` at `0x11c8a44`
- `CollectPool` at `0x11c8a50`
- `Defender` at `0x11c8a70`
- `Explorer` at `0x11c8a9c`
- `DistributeUnits` at `0x11c8bfc`
- `Recover` at `0x11c8e60`
- `Deployer` at `0x11c90f0`
- `e:\bigboat\bz2\source\fun3d\planners.cpp` at `0x11c91bc`
- `SwitchAIP` at `0x11c9574`
- `SetAIP - cfg(%s) team(%d)` at `0x11c9a6c`
- `InitAIPLua` at `0x11c9b18`
- `.lua` at `0x11c9b24`
- `groupType%d` at `0x11c9c24`
- `groupPriority%d` at `0x11c9c30`
- `Length of all plans name is too long (%d, max %d)` at `0x11c9c40`
- `select` at `0x11c9c74`
- `Hold` at `0x11c9c7c`
- `Service` at `0x11c9c84`
- `planConditionCount` at `0x11c9ce4`
- `planConditionClass` at `0x11c9cf8`
- `planConditionPath` at `0x11c9d0c`
- `planCondition` at `0x11c9d20`
- `planConditionClassProvided` at `0x11c9d30`
- `planCompare` at `0x11c9d4c`
- `planConditionOr` at `0x11c9d5c`
- `planConditionClass%d` at `0x11c9d6c`
- `LuaFunction` at `0x11c9d84`
- `planCondition%d` at `0x11c9d90`
- `planConditionCount%d` at `0x11c9da0`
- `planCompare%d` at `0x11c9db8`
- `planConditionPath%d` at `0x11c9dc8`
- `planConditionOr%d` at `0x11c9ddc`
- `planConditionClassProvided%d` at `0x11c9df0`
- `FriendlyExists` at `0x11c9e10`
- `Exists` at `0x11c9e20`
- `MyUnits` at `0x11c9e28`
- `MyMoney` at `0x11c9e30`
- `NotExists` at `0x11c9e38`
- `FriendlyUnits` at `0x11c9e44`
- `NotMyMoney` at `0x11c9e54`
- `NotFriendlyExists` at `0x11c9e60`
- `NotFriendlyUnits` at `0x11c9e74`
- `NotMyUnits` at `0x11c9e88`
- `HisMoney` at `0x11c9e94`
- `HisExists` at `0x11c9ea0`
- `NotHisExists` at `0x11c9eac`
- `HisUnits` at `0x11c9ebc`
- `NotHisUnits` at `0x11c9ec8`
- `NotHisMoney` at `0x11c9ed4`
- `NotPathExists` at `0x11c9ee0`
- `NotPathBuildingExists` at `0x11c9ef0`

#### `0x2907cf` — set_plan (667 bytes)

Inventory name `SetPlan`; body SHA-256 `636dcf77bbed5cbda5ff980233b0db669f9bf95871c6564f0b84ae0b90af1973`;
219 decoded instructions over 667 bytes;
15 direct and 6 indirect call sites.

Direct callers: `0x45d4e` (inside `0x45cfc`), `0x461a4` (inside `0x460a6`), `0xa1dee` (inside `0xa1d33`), `0x192d61` (inside `0x192be8`).

`SetPlan` -- the inventory carries that name for this export. It takes the plan name and team
(`SetPlan(%s, %d)`, `0x11c9930`) and refuses a change under three measured conditions:
`** AIP Plans locked. Cannot change! **` (`0x11c98e0`), `** Multiworld is on. Can't change AIPs
from console **` (`0x11c9940`) and a filename that is too long (`0x11c99e0`).
A plan that is already running is not replaced: `*** NOT SETTING %s FOR %d -- already running!`
(`0x11c9978`). A real change logs `*** Setting %s for team %d. turnNow = %d World=%d`
(`0x11c9a24`), and a clear logs `*** Clearing for team %d. turnNow = %d World=%d` (`0x11c99a8`).
It tests the AIP lock byte at `0x13bb0b6` on entry (`cmp byte ptr [0x13bb0b6], 0`), consults
the join flag at `0x123d730`, dispatches the load to the plan
reader `0x28d836`, with `0x28d54a` three times and the turn words at `0x1133958` and
`0x1133964`.
Four call sites reach it -- `0x45cfc`, `0x460a6`, `0xa1d33` and `0x192be8` -- and it returns
with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2907ef` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x29081a` | `0x338053` | FUN_01118053 | [T-335-0x338053-FUN_01118053.md](T-335-0x338053-FUN_01118053.md) |
| `0x290890` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x2908b0` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x2908b7` | `0x29071c` | FUN_0107071c | [T-542-0x29071c-FUN_0107071c.md](T-542-0x29071c-FUN_0107071c.md) |
| `0x2908e9` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x29092b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x29093d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x290944` | `0x28fc20` | FUN_0106fc20 | [T-335-0x28fc20-FUN_0106fc20.md](T-335-0x28fc20-FUN_0106fc20.md) |
| `0x2909f4` | `0x28d836` | FUN_0106d836 | — |
| `0x290a17` | `0x2d922` | FUN_00e0d922 | [T-337-0x2d922-FUN_00e0d922.md](T-337-0x2d922-FUN_00e0d922.md) |
| `0x290a38` | `0x28d54a` | FUN_0106d54a | [T-142-0x28d54a-FUN_0106d54a.md](T-142-0x28d54a-FUN_0106d54a.md) |
| `0x290a42` | `0x29071c` | FUN_0107071c | [T-542-0x29071c-FUN_0107071c.md](T-542-0x29071c-FUN_0107071c.md) |
| `0x290a49` | `0x28fc20` | FUN_0106fc20 | [T-335-0x28fc20-FUN_0106fc20.md](T-335-0x28fc20-FUN_0106fc20.md) |
| `0x290a5b` | `0x7458d` | memset | — |

Referenced strings (exact):

- `Mon Apr 29 01:59:46 2019` at `0x11a5e1c`
- `e:\bigboat\bz2\source\fun3d\planners.cpp` at `0x11c91bc`
- `** AIP Plans locked. Cannot change! **` at `0x11c98e0`
- `SetPlan(%s, %d)` at `0x11c9930`
- `** Multiworld is on. Can't change AIPs from console **` at `0x11c9940`
- ` *** NOT SETTING %s FOR %d -- already running!` at `0x11c9978`
- ` *** Clearing for team %d. turnNow = %d World=%d` at `0x11c99a8`
- `ERROR: SetPlan() passed a too-long aip filename. First part: '%s'` at `0x11c99e0`
- ` *** Setting %s for team %d. turnNow = %d World=%d` at `0x11c9a24`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The plan-type and condition names are literals the reader compares against; which plan a given AIP chooses at run time is not established here.
- The lock byte and the join flag are read by measured instructions; who sets them is outside this file.
- No body was executed; the parse order and the Lua hand-off are static readings.

<!-- procedure-contracts:0x28d836 0x2907cf -->
