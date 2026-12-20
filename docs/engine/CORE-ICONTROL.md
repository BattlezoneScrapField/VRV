# core/interface/icontrol.cpp contracts: IFace commands, control styles and text

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **14 / 6,784 bytes** of
them bound to `interface/icontrol.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| interface/icontrol.cpp | 14 | 6,784 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0xb64187c` | 10 | `0x31c93d`, `0x31ca59`, `0x31cc83`, `0x31cd47`, `0x31cf35`, `0x31d212`, `0x31d57b`, `0x31ea33`, `0x31f91d`, `0x31fa97` |
| `0xb641880` | 10 | `0x31c93d`, `0x31ca59`, `0x31cc83`, `0x31cd47`, `0x31cf35`, `0x31d212`, `0x31d57b`, `0x31ea33`, `0x31f91d`, `0x31fa97` |
| `0xb641884` | 10 | `0x31c93d`, `0x31ca59`, `0x31cc83`, `0x31cd47`, `0x31cf35`, `0x31d212`, `0x31d57b`, `0x31ea33`, `0x31f91d`, `0x31fa97` |
| `0xb641888` | 10 | `0x31c93d`, `0x31ca59`, `0x31cc83`, `0x31cd47`, `0x31cf35`, `0x31d212`, `0x31d57b`, `0x31ea33`, `0x31f91d`, `0x31fa97` |
| `0xb64188d` | 10 | `0x31c93d`, `0x31ca59`, `0x31cc83`, `0x31cd47`, `0x31cf35`, `0x31d212`, `0x31d57b`, `0x31ea33`, `0x31f91d`, `0x31fa97` |
| `0x1133958` | 2 | `0x31d212`, `0x31ea33` |

## Contracts

### interface/icontrol.cpp

#### `0x31c93d` — iface_cmd_string_arg (179 bytes)

Inventory name `FUN_010fc93d`; body SHA-256 `c95566437353382f0f0657e02c2a24c4da439a5dc1baf1ff3c9b0a00a01d0783`;
51 decoded instructions over 179 bytes;
6 direct and 2 indirect call sites.

Direct callers: `0x31cae1` (inside `0x31ca59`).

The `IFaceCmd` string-argument check: `IFaceCmd: expecting string argument` at tag
`0xd8e`, reached through `0x691f9` and `0x69cbd`.
It does not return normally: the last instruction is `jmp 0x10fc9a7`, continuing into
`0x31c9a7` in the same file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31c94f` | `0x691f9` | FUN_00e491f9 | [T-512-0x691f9-FUN_00e491f9.md](T-512-0x691f9-FUN_00e491f9.md) |
| `0x31c963` | `0x69cbd` | FUN_00e49cbd | [T-322-0x69cbd-FUN_00e49cbd.md](T-322-0x69cbd-FUN_00e49cbd.md) |
| `0x31c96b` | `0x31d212` | FUN_010fd212 | — |
| `0x31c998` | `0x691f9` | FUN_00e491f9 | [T-512-0x691f9-FUN_00e491f9.md](T-512-0x691f9-FUN_00e491f9.md) |
| `0x31c9a2` | `0x33816b` | FUN_0111816b | [T-608-0x33816b-FUN_0111816b.md](T-608-0x33816b-FUN_0111816b.md) |
| `0x31c9e8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `IFaceCmd: expecting string argument` at `0x11fac9c`

#### `0x31ca59` — dispatch_command (417 bytes)

Inventory name `FUN_010fca59`; body SHA-256 `981e888f1ab27be08933ce334c1822f653c59a8a9e09f1efc8c257a128a2fd29`;
132 decoded instructions over 417 bytes;
17 direct and 2 indirect call sites.

Direct callers: `0x31f82e` (inside `0x31f715`), `0x328def`, `0x328f8e` (inside `0x328f6b`).

The command dispatcher: a missing control is reported as
`INFO: %s: Control [%s] not found. Ignoring command` at tag `0xcb5`.
It looks the control up through `0x6907a`/`0x6926e`, hands the command to `0x31e62a` and
returns with `ret 4`. Callers are recorded outside this file as well.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31ca6f` | `0x59c57` | FUN_00e39c57 | [T-528-0x59c57-FUN_00e39c57.md](T-528-0x59c57-FUN_00e39c57.md) |
| `0x31ca80` | `0x6907a` | FUN_00e4907a | [T-505-0x6907a-FUN_00e4907a.md](T-505-0x6907a-FUN_00e4907a.md) |
| `0x31cabf` | `0x70c57` | FUN_00e50c57 | [SCRIPT-HASH-DISPATCH-0x70c57.md](SCRIPT-HASH-DISPATCH-0x70c57.md) |
| `0x31cacc` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31cad4` | `0x31e62a` | FUN_010fe62a | [T-298-0x31e62a-FUN_010fe62a.md](T-298-0x31e62a-FUN_010fe62a.md) |
| `0x31cae1` | `0x31c93d` | FUN_010fc93d | — |
| `0x31caf1` | `0x6920f` | FUN_00e4920f | [T-227-0x6920f-FUN_00e4920f.md](T-227-0x6920f-FUN_00e4920f.md) |
| `0x31caff` | `0x69cbd` | FUN_00e49cbd | [T-322-0x69cbd-FUN_00e49cbd.md](T-322-0x69cbd-FUN_00e49cbd.md) |
| `0x31cb08` | `0x326e78` | FUN_01106e78 | [T-155-0x326e78-FUN_01106e78.md](T-155-0x326e78-FUN_01106e78.md) |
| `0x31cb45` | `0x69cbd` | FUN_00e49cbd | [T-322-0x69cbd-FUN_00e49cbd.md](T-322-0x69cbd-FUN_00e49cbd.md) |
| `0x31cb4d` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x31cb5d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31cb91` | `0x3206c3` | FUN_011006c3 | [T-216-0x3206c3-FUN_011006c3.md](T-216-0x3206c3-FUN_011006c3.md) |
| `0x31cb9a` | `0x3201c8` | FUN_011001c8 | [T-216-0x3201c8-FUN_011001c8.md](T-216-0x3201c8-FUN_011001c8.md) |
| `0x31cbaf` | `0x31ff7d` | FUN_010fff7d | [T-640-0x31ff7d-FUN_010fff7d.md](T-640-0x31ff7d-FUN_010fff7d.md) |
| `0x31cbd4` | `0x3207a2` | FUN_011007a2 | [T-281-0x3207a2-FUN_011007a2.md](T-281-0x3207a2-FUN_011007a2.md) |
| `0x31cbde` | `0x69539` | FUN_00e49539 | [T-491-0x69539-FUN_00e49539.md](T-491-0x69539-FUN_00e49539.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `INFO: %s: Control [%s] not found. Ignoring command` at `0x11facc0`

#### `0x31cbfa` — action_already_defined (111 bytes)

Inventory name `FUN_010fcbfa`; body SHA-256 `b94f9d5a88ebbcd8bd6b68f4750d2d82a1b224ce97019263e7c32c7cf843a83d`;
42 decoded instructions over 111 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0x31ece7` (inside `0x31ea33`), `0x32a40d` (inside `0x32a37d`).

Rejects a duplicate action: `Action [%s] already defined for [%s]` at tag `0xc89`, with
the table walk through `0x690a1`.
It ends in `call 0x110f7af`, a shared exit, rather than a plain return. Callers are recorded
outside the file.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31cc07` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31cc19` | `0x59c57` | FUN_00e39c57 | [T-528-0x59c57-FUN_00e39c57.md](T-528-0x59c57-FUN_00e39c57.md) |
| `0x31cc26` | `0x690a1` | FUN_00e490a1 | [T-328-0x690a1-FUN_00e490a1.md](T-328-0x690a1-FUN_00e490a1.md) |
| `0x31cc2f` | `0x59c94` | FUN_00e39c94 | [T-333-0x59c94-FUN_00e39c94.md](T-333-0x59c94-FUN_00e39c94.md) |
| `0x31cc4c` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31cc56` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31cc64` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Action [%s] already defined for [%s]` at `0x11fac1c`

#### `0x31cc83` — justification_parse (196 bytes)

Inventory name `FUN_010fcc83`; body SHA-256 `d3ab27a5b737cca6e928b434bcc932ac6bf80484b2898a0c0f88450a13d7ab27`;
46 decoded instructions over 196 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x31ec5b` (inside `0x31ea33`).

The justification parser: `Unknown Justification [%s] for [%s]` at tag `0xc48`, so an
unrecognised keyword is reported instead of silently accepted.
It compares against the small set held in `0xfc` and `0x100` and returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31cc8e` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31cd04` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Unknown Justification [%s] for [%s]` at `0x11fabf8`

#### `0x31cd47` — get_text_string_guard (139 bytes)

Inventory name `FUN_010fcd47`; body SHA-256 `d7c3e498cf1ec8f90e859082f9b58589a158b9fdeee7d4a9da9fe892eec02c05`;
38 decoded instructions over 139 bytes;
2 direct and 1 indirect call sites.

Direct callers: `0x31fab6` (inside `0x31fa97`), `0x31fc9a` (inside `0x31fc67`).

The text getter's argument guard: `IControl::GetTextString got bad params %p %d` at tag
`0xc05`, checking the pointer at `0x258` and the index at `0xfc`.
It returns with `ret 8` and does not raise anything but a report through `0x32d6a8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31cd71` | `0x32db91` | FUN_0110db91 | [T-260-0x32db91-FUN_0110db91.md](T-260-0x32db91-FUN_0110db91.md) |
| `0x31cdc5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `IControl::GetTextString got bad params %p %d` at `0x11fac6c`

#### `0x31cf35` — geometry_setting (567 bytes)

Inventory name `FUN_010fcf35`; body SHA-256 `b84e7567a8b0a4b709d7c31ea506452afc0d3a6a9da4ed390f87394110aeb4d4`;
136 decoded instructions over 567 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x31d7a5` (inside `0x31d78e`), `0x32a1e3` (inside `0x32a15a`), `0x32a208` (inside `0x32a15a`).

The geometry setter: `Unknown Geometry setting [%s] for [%s]` at tag `0xadf`.
It compares the keyword against `0xa`, `0xb`, `0xd` and `0x120`, and returns with `ret 8`.
Callers are recorded outside this file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31cf40` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31d0f8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Unknown Geometry setting [%s] for [%s]` at `0x11fac44`

#### `0x31d212` — find_var_name (171 bytes)

Inventory name `FUN_010fd212`; body SHA-256 `b3c14ffb389940dbf5ba6a8ddd58e88ad9808cbaee5db3db18f87e4e21db5701`;
58 decoded instructions over 171 bytes;
3 direct and 2 indirect call sites.

Direct callers: `0x31c96b` (inside `0x31c93d`), `0x31e9ea` (inside `0x31e9a1`), `0x324076` (inside `0x323ffe`), `0x3275ae` (inside `0x327572`).

Resolves a variable name to a control: `FindVarName: could not find control [%s]` at tag
`0x90c`, searching through `0x326e78` and `0x31ddb0`.
It does not return: the last instruction is `jmp 0x10fd2b0`, continuing into `0x31d2b0`. One
caller is inside this file and two are outside it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31d256` | `0x326e78` | FUN_01106e78 | [T-155-0x326e78-FUN_01106e78.md](T-155-0x326e78-FUN_01106e78.md) |
| `0x31d29b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31d2b0` | `0x31ddb0` | FUN_010fddb0 | [T-479-0x31ddb0-FUN_010fddb0.md](T-479-0x31ddb0-FUN_010fddb0.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `FindVarName: could not find control [%s]` at `0x11fab74`

#### `0x31d57b` — tab_stop_parse (447 bytes)

Inventory name `FUN_010fd57b`; body SHA-256 `21dcdc4bca3979ea5e505bcdfb2d2b4af4a3f98ada6e13e9f7568385c58bdc74`;
159 decoded instructions over 447 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x31e70c` (inside `0x31e68e`), `0x31f871` (inside `0x31f715`), `0x328cf0` (inside `0x328b4f`).

Parses the tab order and refuses a bad source: `'From' [%s] is not a tab stop`, with the
state at `0x175` and `0x28c`.
It runs three lookups through `0x59554`/`0x59d4e` and returns with `ret 8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31d62d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31d639` | `0x59554` | FUN_00e39554 | [T-495-0x59554-FUN_00e39554.md](T-495-0x59554-FUN_00e39554.md) |
| `0x31d651` | `0x59d4e` | FUN_00e39d4e | [T-508-0x59d4e-FUN_00e39d4e.md](T-508-0x59d4e-FUN_00e39d4e.md) |
| `0x31d65e` | `0x59554` | FUN_00e39554 | [T-495-0x59554-FUN_00e39554.md](T-495-0x59554-FUN_00e39554.md) |
| `0x31d6fe` | `0x59d4e` | FUN_00e39d4e | [T-508-0x59d4e-FUN_00e39d4e.md](T-508-0x59d4e-FUN_00e39d4e.md) |
| `0x31d705` | `0x59554` | FUN_00e39554 | [T-495-0x59554-FUN_00e39554.md](T-495-0x59554-FUN_00e39554.md) |
| `0x31d71e` | `0x3164fe` | FUN_010f64fe | [T-230-0x3164fe-FUN_010f64fe.md](T-230-0x3164fe-FUN_010f64fe.md) |
| `0x31d731` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `'From' [%s] is not a tab stop` at `0x11fa8dc`
- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`

#### `0x31d867` — notification_already_defined (147 bytes)

Inventory name `FUN_010fd867`; body SHA-256 `54f75f9248e96e9c70d4a5d107f34e59894391c50ec44258a5e5ce69754e1fbf`;
46 decoded instructions over 147 bytes;
11 direct and 0 indirect call sites.

Direct callers: `0x31b599` (inside `0x31ad55`), `0x31f460` (inside `0x31ea33`), `0x32a3fe` (inside `0x32a37d`), `0x32acb1` (inside `0x32ac36`).

Rejects a duplicate notification: `Notification [%s] already defined for [%s]` at tag
`0xd03`, walking the table through `0x739f5` and `0x58bec`.
It also uses `0x58cad` and `0x72e5d`, and ends in `call 0x110f7af`.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31d86e` | `0x739f5` | __EH_prolog3 | — |
| `0x31d87a` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31d88c` | `0x59c57` | FUN_00e39c57 | [T-528-0x59c57-FUN_00e39c57.md](T-528-0x59c57-FUN_00e39c57.md) |
| `0x31d897` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x31d8a6` | `0x58bec` | FUN_00e38bec | [T-307-0x58bec-FUN_00e38bec.md](T-307-0x58bec-FUN_00e38bec.md) |
| `0x31d8b6` | `0x58cad` | FUN_00e38cad | [T-335-0x58cad-FUN_00e38cad.md](T-335-0x58cad-FUN_00e38cad.md) |
| `0x31d8bf` | `0x59c94` | FUN_00e39c94 | [T-333-0x59c94-FUN_00e39c94.md](T-333-0x59c94-FUN_00e39c94.md) |
| `0x31d8c4` | `0x739be` | __EH_epilog3 | — |
| `0x31d8dd` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31d8e7` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31d8f5` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Notification [%s] already defined for [%s]` at `0x11facf4`

#### `0x31e7c8` — var_not_specified (187 bytes)

Inventory name `FUN_010fe7c8`; body SHA-256 `71ec8035eebcba3305241dda22066ff22dd8e33bbf68ab55abff57f8787721d3`;
61 decoded instructions over 187 bytes;
10 direct and 0 indirect call sites.

Direct callers: `0x317b2c` (inside `0x317af6`), `0x320a80` (inside `0x320a5f`), `0x3211b1`, `0x3232f2` (inside `0x3232d1`), `0x327ce3` (inside `0x327cc7`), `0x3286b6` (inside `0x32867c`), `0x3286c2` (inside `0x32867c`), `0x3286ce` (inside `0x32867c`), `0x3294f3` (inside `0x3294d7`), `0x32b6d3` (inside `0x32b6b7`), `0x32bb14` (inside `0x32baf8`).

Reports a missing variable: `Var not specified for [%s]`, with tags `0x8a9`, `0x8b2` and
`0x8b8` marking the three exits.
It ends in `call 0x110f7af` after reporting through `0x32f78a`/`0x594d9`. Callers are
recorded outside the file.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31e7d8` | `0x327572` | FUN_01107572 | [T-155-0x327572-FUN_01107572.md](T-155-0x327572-FUN_01107572.md) |
| `0x31e808` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31e812` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31e836` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31e840` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31e84b` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |
| `0x31e861` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31e86b` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31e873` | `0x33336a` | FUN_0111336a | — |
| `0x31e87e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Var not specified for [%s]` at `0x11fab30`
- `Var not setup for [%s]` at `0x11fabc4`
- `%s var expected for [%s]` at `0x11fabdc`

#### `0x31e9a1` — var_already_setup (145 bytes)

Inventory name `FUN_010fe9a1`; body SHA-256 `f0590e22e987bcc7d05d289239e27fac4c8126f6070aac903bc44cc911f981ad`;
48 decoded instructions over 145 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0x31794e` (inside `0x317755`), `0x320a2a` (inside `0x320a0c`), `0x32184c` (inside `0x3217bc`), `0x32325e` (inside `0x323232`), `0x327b5c` (inside `0x327b11`), `0x3295c4` (inside `0x329569`), `0x32b57e` (inside `0x32b52b`), `0x32ba64` (inside `0x32ba46`).

Rejects a variable that is already bound: `Var already setup for [%s]` at tag `0x897`,
resolving the name through `0x31d212` and `0x6926e`.
It ends in `call 0x110f7af`. Three callers outside this file are recorded.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31e9a8` | `0x739f5` | __EH_prolog3 | — |
| `0x31e9c2` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x31e9df` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31e9ea` | `0x31d212` | FUN_010fd212 | — |
| `0x31e9f3` | `0x32749b` | FUN_0110749b | [T-325-0x32749b-FUN_0110749b.md](T-325-0x32749b-FUN_0110749b.md) |
| `0x31e9ff` | `0x739be` | __EH_epilog3 | — |
| `0x31ea18` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31ea22` | `0x594d9` | FUN_00e394d9 | [T-505-0x594d9-FUN_00e394d9.md](T-505-0x594d9-FUN_00e394d9.md) |
| `0x31ea2d` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Var already setup for [%s]` at `0x11fab14`

#### `0x31ea33` — build_control (3,237 bytes)

Inventory name `FUN_010fea33`; body SHA-256 `dd353e9b0ec40e15db287adb57a2ff4443c37cb7c4d478614d5c21dd96978a77`;
893 decoded instructions over 3,237 bytes;
144 direct and 25 indirect call sites.

Direct callers: `0x31797f` (inside `0x317755`), `0x320a1c` (inside `0x320a0c`), `0x3218f7` (inside `0x3217bc`), `0x323250` (inside `0x323232`), `0x323757` (inside `0x32370d`), `0x327c01` (inside `0x327b11`), `0x329590` (inside `0x329569`), `0x329fba` (inside `0x329faa`), `0x32a39a` (inside `0x32a37d`), `0x32b22c` (inside `0x32b200`), `0x32b558` (inside `0x32b52b`), `0x32ba56` (inside `0x32ba46`).

The control builder, and the largest body in the file at 3,237 bytes: it constructs from
the `%s` properties and accepts the `.tga` texture extension.
It parses through `0x6920f`, `0x69c11`, `0x69195` and `0x6927e` and keeps the frame offsets
`0xc0`, `0x13`, `0x190` and `0x28c`. It ends in `call 0x110f7af`.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31ea3d` | `0x73a29` | __EH_prolog3_GS | — |
| `0x31eab3` | `0x6920f` | FUN_00e4920f | [T-227-0x6920f-FUN_00e4920f.md](T-227-0x6920f-FUN_00e4920f.md) |
| `0x31eabe` | `0x69c11` | FUN_00e49c11 | [T-322-0x69c11-FUN_00e49c11.md](T-322-0x69c11-FUN_00e49c11.md) |
| `0x31eadb` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eaf7` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31eb03` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb0d` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb17` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb21` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb2d` | `0x31cde2` | FUN_010fcde2 | [T-587-0x31cde2-FUN_010fcde2.md](T-587-0x31cde2-FUN_010fcde2.md) |
| `0x31eb37` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31eb47` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb50` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31eb59` | `0x31ce6c` | FUN_010fce6c | [T-571-0x31ce6c-FUN_010fce6c.md](T-571-0x31ce6c-FUN_010fce6c.md) |
| `0x31eb67` | `0x69cbd` | FUN_00e49cbd | [T-322-0x69cbd-FUN_00e49cbd.md](T-322-0x69cbd-FUN_00e49cbd.md) |
| `0x31eb6e` | `0x31d78e` | FUN_010fd78e | [T-530-0x31d78e-FUN_010fd78e.md](T-530-0x31d78e-FUN_010fd78e.md) |
| `0x31eb7c` | `0x6920f` | FUN_00e4920f | [T-227-0x6920f-FUN_00e4920f.md](T-227-0x6920f-FUN_00e4920f.md) |
| `0x31eba9` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31ebb2` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31ebb9` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31ebd9` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31ec08` | `0x32033f` | FUN_0110033f | [T-501-0x32033f-FUN_0110033f.md](T-501-0x32033f-FUN_0110033f.md) |
| `0x31ec18` | `0x6920f` | FUN_00e4920f | [T-227-0x6920f-FUN_00e4920f.md](T-227-0x6920f-FUN_00e4920f.md) |
| `0x31ec2d` | `0x69cbd` | FUN_00e49cbd | [T-322-0x69cbd-FUN_00e49cbd.md](T-322-0x69cbd-FUN_00e49cbd.md) |
| `0x31ec3e` | `0x6920f` | FUN_00e4920f | [T-227-0x6920f-FUN_00e4920f.md](T-227-0x6920f-FUN_00e4920f.md) |
| `0x31ec53` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ec5b` | `0x31cc83` | FUN_010fcc83 | — |
| `0x31ec67` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ec6e` | `0x3194ba` | FUN_010f94ba | [T-322-0x3194ba-FUN_010f94ba.md](T-322-0x3194ba-FUN_010f94ba.md) |
| `0x31ecb3` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ecbd` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31ecc8` | `0x31518a` | FUN_010f518a | [T-323-0x31518a-FUN_010f518a.md](T-323-0x31518a-FUN_010f518a.md) |
| `0x31ecdf` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ece7` | `0x31cbfa` | FUN_010fcbfa | — |
| `0x31ecf4` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ed01` | `0x21da99` | FUN_00ffda99 | [T-335-0x21da99-FUN_00ffda99.md](T-335-0x21da99-FUN_00ffda99.md) |
| `0x31ed0a` | `0x31d7f0` | FUN_010fd7f0 | [T-247-0x31d7f0-FUN_010fd7f0.md](T-247-0x31d7f0-FUN_010fd7f0.md) |
| `0x31ed16` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31ed1f` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31ed26` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31ed46` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31ed7c` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31ed9c` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31edb9` | `0x339110` | FUN_01119110 | — |
| `0x31edd6` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31ee03` | `0x315fd8` | FUN_010f5fd8 | [T-336-0x315fd8-FUN_010f5fd8.md](T-336-0x315fd8-FUN_010f5fd8.md) |
| `0x31ee11` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x31ee3e` | `0x3050c` | FUN_00e1050c | [T-333-0x3050c-FUN_00e1050c.md](T-333-0x3050c-FUN_00e1050c.md) |
| `0x31ee55` | `0x3050c` | FUN_00e1050c | [T-333-0x3050c-FUN_00e1050c.md](T-333-0x3050c-FUN_00e1050c.md) |
| `0x31ee75` | `0x59e2f` | FUN_00e39e2f | [T-544-0x59e2f-FUN_00e39e2f.md](T-544-0x59e2f-FUN_00e39e2f.md) |
| `0x31ee81` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x31eea4` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x31eead` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x31eee0` | `0x59e2f` | FUN_00e39e2f | [T-544-0x59e2f-FUN_00e39e2f.md](T-544-0x59e2f-FUN_00e39e2f.md) |
| `0x31eef4` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x31eefd` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x31ef17` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x31ef23` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x31ef32` | `0x1856d` | operator= | — |
| `0x31ef3d` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef45` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef4d` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef58` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef63` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef72` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31ef85` | `0x315a69` | FUN_010f5a69 | [T-230-0x315a69-FUN_010f5a69.md](T-230-0x315a69-FUN_010f5a69.md) |
| `0x31ef92` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31efa2` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31efac` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31efb6` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31efc0` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31efcf` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31eff8` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f021` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f04a` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f07b` | `0x31cde2` | FUN_010fcde2 | [T-587-0x31cde2-FUN_010fcde2.md](T-587-0x31cde2-FUN_010fcde2.md) |
| `0x31f082` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31f08e` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f098` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f0a3` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f0cc` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f0f7` | `0x31ce6c` | FUN_010fce6c | [T-571-0x31ce6c-FUN_010fce6c.md](T-571-0x31ce6c-FUN_010fce6c.md) |
| `0x31f0ff` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x31f141` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f148` | `0x3194ba` | FUN_010f94ba | [T-322-0x3194ba-FUN_010f94ba.md](T-322-0x3194ba-FUN_010f94ba.md) |
| `0x31f15a` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f1c2` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f1cb` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f1d5` | `0x316166` | FUN_010f6166 | [T-322-0x316166-FUN_010f6166.md](T-322-0x316166-FUN_010f6166.md) |
| `0x31f202` | `0x31fef0` | FUN_010ffef0 | [T-491-0x31fef0-FUN_010ffef0.md](T-491-0x31fef0-FUN_010ffef0.md) |
| `0x31f212` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f21a` | `0x31ddb0` | FUN_010fddb0 | [T-479-0x31ddb0-FUN_010fddb0.md](T-479-0x31ddb0-FUN_010fddb0.md) |
| `0x31f226` | `0x33353a` | FUN_0111353a | [T-608-0x33353a-FUN_0111353a.md](T-608-0x33353a-FUN_0111353a.md) |
| `0x31f239` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f241` | `0x31ddb0` | FUN_010fddb0 | [T-479-0x31ddb0-FUN_010fddb0.md](T-479-0x31ddb0-FUN_010fddb0.md) |
| `0x31f247` | `0x3335c8` | FUN_011135c8 | [T-608-0x3335c8-FUN_011135c8.md](T-608-0x3335c8-FUN_011135c8.md) |
| `0x31f256` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f263` | `0x325eff` | FUN_01105eff | [T-331-0x325eff-FUN_01105eff.md](T-331-0x325eff-FUN_01105eff.md) |
| `0x31f271` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f277` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f2a8` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f2b1` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f2b8` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f2d8` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f2f5` | `0x339110` | FUN_01119110 | — |
| `0x31f315` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f31d` | `0x31ddb0` | FUN_010fddb0 | [T-479-0x31ddb0-FUN_010fddb0.md](T-479-0x31ddb0-FUN_010fddb0.md) |
| `0x31f324` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x31f343` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f34a` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f367` | `0x339110` | FUN_01119110 | — |
| `0x31f379` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f380` | `0x3165fb` | FUN_010f65fb | [T-336-0x3165fb-FUN_010f65fb.md](T-336-0x3165fb-FUN_010f65fb.md) |
| `0x31f39d` | `0x339110` | FUN_01119110 | — |
| `0x31f432` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x31f442` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31f44e` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f457` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f460` | `0x31d867` | FUN_010fd867 | — |
| `0x31f46c` | `0x6927e` | FUN_00e4927e | [T-335-0x6927e-FUN_00e4927e.md](T-335-0x6927e-FUN_00e4927e.md) |
| `0x31f47b` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31f487` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f494` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f4a1` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f4ae` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f4be` | `0x69195` | FUN_00e49195 | [T-534-0x69195-FUN_00e49195.md](T-534-0x69195-FUN_00e49195.md) |
| `0x31f4db` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f4e8` | `0x6928e` | FUN_00e4928e | [T-227-0x6928e-FUN_00e4928e.md](T-227-0x6928e-FUN_00e4928e.md) |
| `0x31f554` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f55d` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f569` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f5aa` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f5d3` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f5fc` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f625` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31f637` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f641` | `0x31cf0a` | FUN_010fcf0a | [T-308-0x31cf0a-FUN_010fcf0a.md](T-308-0x31cf0a-FUN_010fcf0a.md) |
| `0x31f684` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31f692` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x31f69f` | `0x21da99` | FUN_00ffda99 | [T-335-0x21da99-FUN_00ffda99.md](T-335-0x21da99-FUN_00ffda99.md) |
| `0x31f6a8` | `0x32083c` | FUN_0110083c | [T-247-0x32083c-FUN_0110083c.md](T-247-0x32083c-FUN_0110083c.md) |
| `0x31f6ad` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |
| `0x31f6c6` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x31f6d3` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `.tga` at `0x11cc3e0`
- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `colorize.tga` at `0x11fa974`
- `colorize_x` at `0x11fa984`
- `Error creating control [%s]` at `0x11fa990`
- `Unable to align to control '%s' (not found)` at `0x11fa9ac`
- `Poll interval must not be negative` at `0x11faa0c`
- `Unknown IControl setting [%s] for [%s]` at `0x11faa30`

#### `0x31f91d` — control_style (378 bytes)

Inventory name `FUN_010ff91d`; body SHA-256 `b3f585097c80c30a4f92cee2e68fc8c01a4e2ec7b057e96c02b378e7f757347d`;
95 decoded instructions over 378 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x3172f6` (inside `0x3172b9`), `0x32329d` (inside `0x323275`), `0x3234d1` (inside `0x3234a9`), `0x327aee` (inside `0x327acd`), `0x328d69` (inside `0x328d3a`), `0x32a441` (inside `0x32a419`).

The control-style parser: `Unknown Control Style [%s] for [%s]` at tag `0xa7c`, comparing
against the values around `0xa`, `0xfc`, `0x11c` and `0x14`.
It returns with `ret 8`. Callers are recorded outside this file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31f928` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x31fa37` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`
- `Unknown Control Style [%s] for [%s]` at `0x11faba0`

#### `0x31fa97` — draw_text (463 bytes)

Inventory name `FUN_010ffa97`; body SHA-256 `1b82915d4a55f970e9de3b7d9ef0b4d2f71f93a339348bb5310b11066403fe82`;
125 decoded instructions over 463 bytes;
5 direct and 1 indirect call sites.

Direct callers: `0x328ad4` (inside `0x328aa3`), `0x329819` (inside `0x3295e0`).

The text drawing path: `Cannot draw text for [%s] font:0x%.8X` reports a font it cannot
use, after calling the argument guard `0x31cd47`.
It reaches `0x2319b`, `0x319dfa` and `0x319629`, with the rect at `0xfc`/`0x100` and the
height at `0x1f6`; it returns with `ret 8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x31fab6` | `0x31cd47` | FUN_010fcd47 | — |
| `0x31fb15` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x31fb3f` | `0x2319b` | FUN_00e0319b | [T-491-0x2319b-FUN_00e0319b.md](T-491-0x2319b-FUN_00e0319b.md) |
| `0x31fb62` | `0x319dfa` | FUN_010f9dfa | [T-272-0x319dfa-FUN_010f9dfa.md](T-272-0x319dfa-FUN_010f9dfa.md) |
| `0x31fc5a` | `0x319629` | FUN_010f9629 | [T-272-0x319629-FUN_010f9629.md](T-272-0x319629-FUN_010f9629.md) |

Referenced strings (exact):

- `Cannot draw text for [%s] font:0x%.8X` at `0x11fa8fc`
- `e:\bigboat\bz2\source\core\interface\icontrol.cpp` at `0x11fa924`
- `Thu May  2 23:43:46 2019` at `0x11fa958`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- The 2019 build string `Thu May  2 23:43:46 2019` is present in every body; the page does not infer a source revision from it.
- Property and keyword names are quoted only where the body prints them; no property table is reconstructed.
- No body was executed; the three non-returning continuations (0x31c9a7, 0x31d2b0 and the shared 0x110f7af exit) are static readings.

<!-- procedure-contracts:0x31c93d 0x31ca59 0x31cbfa 0x31cc83 0x31cd47 0x31cf35 0x31d212 0x31d57b 0x31d867 0x31e7c8 0x31e9a1 0x31ea33 0x31f91d 0x31fa97 -->
