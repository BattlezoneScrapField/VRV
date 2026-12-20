# fun3d/loadsavegame.cpp contracts: the load path, its version gate and the CLEANUP switch

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **6 / 5,712 bytes** of
them bound to `loadsavegame.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| loadsavegame.cpp | 6 | 5,712 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x11330f8` | 2 | `0x21c6de`, `0x21cb93` |
| `0x123c034` | 2 | `0x38148`, `0x21b499` |
| `0x129aa0e` | 2 | `0x21b9ad`, `0x21cb93` |

## Contracts

### loadsavegame.cpp

#### `0x38148` — finished_load_notice (120 bytes)

Inventory name `FUN_00e18148`; body SHA-256 `c45bd9251586760a7110e6fe0ca27d02c564723a54999876706725cd266eba7c`;
28 decoded instructions over 120 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The completion notifier: 120 bytes that log `Finished LoadGame Type %s` (`0x11bdf0c`) from
inside an SEH frame (`push -1`, `push 0x1119420`, the `fs:[0]` chain on top).
It sets the source globals at `0xb642058`, `0xb64205c`, `0xb642060`, `0xb642064` and
`0xb642069` and calls the formatter `0x110d6a8` once; no other function is called.
No direct caller is recorded; it ends with `leave` and `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x381ab` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`
- `Finished LoadGame Type %s` at `0x11bdf0c`

#### `0x21b499` — switch_to_cleanup_prompt (152 bytes)

Inventory name `FUN_00ffb499`; body SHA-256 `a4d6b010578da85d288cebd5a8d1f3a3e92376aa3fdab76f2f103c4549f5abab`;
40 decoded instructions over 152 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x1938c0` (inside `0x1938b5`).

The prompted load switch: it builds the save path in a `0x60`-byte stack buffer
(`lea ecx, [ebp - 0x60]`, `call 0xf8abca`) and logs `Switching to CLEANUP, loading game`
(`0x11bde00`).
It then requests the `CLEANUP` phase (`0x1196854`) through `0xef89a9` and `0xe525d6`, with the
cookie check at `0xe52e4c`; one caller is recorded, inside `0x1938b5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21b4ad` | `0x1aabca` | FUN_00f8abca | [T-416-0x1aabca-FUN_00f8abca.md](T-416-0x1aabca-FUN_00f8abca.md) |
| `0x21b4b8` | `0x1aa902` | FUN_00f8a902 | [OBJPROC-OBJECT-OPEN-0x1aa902.md](OBJPROC-OBJECT-OPEN-0x1aa902.md) |
| `0x21b4c8` | `0x1189a9` | FUN_00ef89a9 | [T-556-0x1189a9-FUN_00ef89a9.md](T-556-0x1189a9-FUN_00ef89a9.md) |
| `0x21b508` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21b519` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |
| `0x21b52a` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `CLEANUP` at `0x1196854`
- `Switching to CLEANUP, loading game` at `0x11bde00`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`

#### `0x21b9ad` — load_game (3,377 bytes)

Inventory name `FUN_00ffb9ad`; body SHA-256 `aa17349f7e78a74540529a0467220830e276bb5c34238a4fbf7f2b27f31cd727`;
828 decoded instructions over 3,377 bytes;
99 direct and 25 indirect call sites.

Direct callers: `0x191dd7` (inside `0x191d81`), `0x192634` (inside `0x192608`), `0x21ccd2` (inside `0x21cb93`), `0x21cf00` (inside `0x21cb93`).

The main `LoadGame` body: it logs `Started LoadGame Type %s` (`0x11bded4`) and refuses an old
save with `SaveVersion too old. CANNOT LOAD PROPERLY!` (`0x11bdf34`) rather than half-loading it.
It names the inputs it needs -- `binarySave` (`0x11bdf90`), `saveGame`, `saveTimestamp`,
`saveConfig` (`0x11bdfc4`, `0x11bdfe8`, `0x11bdfdc`), `pathing.ini` (`0x11bdf9c`), `clsn.odf`
(`0x11bdfd0`), `bzone.cfg` (`0x123d480`) and `weapon` (`0x11ba624`) -- and refuses a missing map
with the message at `0x11bdf60`.
The state it patches lives at `0x12a2e54`, `0x123d6d6`, `0x12f8cd8`, `0x18619a4` through
`0x18619ac`, `0x186200c` through `0x1862014` and the slots from `0x12592b0` to `0x12592e0`;
seven `memset` calls clear the load buffers.
It calls the map and terrain helpers `0x104bedf` and `0x104bf7a` twice each and the state writers
`0x100273e` (five times) and `0x1002a6b` (four), and finishes with `Finished LoadGame Type %s`
(`0x11bdf0c`). Four call sites reach it, including `0x191d81`, `0x192608` and `0x21cb93`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21b9b9` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x21ba34` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21ba5a` | `0x7458d` | memset | — |
| `0x21ba6e` | `0x7458d` | memset | — |
| `0x21ba7e` | `0x214062` | FUN_00ff4062 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x21ba8f` | `0x21ab1b` | FUN_00ffab1b | [T-321-0x21ab1b-FUN_00ffab1b.md](T-321-0x21ab1b-FUN_00ffab1b.md) |
| `0x21ba9b` | `0x2b3c10` | FUN_01093c10 | [T-322-0x2b3c10-FUN_01093c10.md](T-322-0x2b3c10-FUN_01093c10.md) |
| `0x21bab8` | `0x3752a` | FUN_00e1752a | [T-212-0x3752a-FUN_00e1752a.md](T-212-0x3752a-FUN_00e1752a.md) |
| `0x21bb02` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21bb26` | `0x3752a` | FUN_00e1752a | [T-212-0x3752a-FUN_00e1752a.md](T-212-0x3752a-FUN_00e1752a.md) |
| `0x21bb48` | `0x222c41` | FUN_01002c41 | [T-337-0x222c41-FUN_01002c41.md](T-337-0x222c41-FUN_01002c41.md) |
| `0x21bb61` | `0x213104` | FUN_00ff3104 | [T-300-0x213104-FUN_00ff3104.md](T-300-0x213104-FUN_00ff3104.md) |
| `0x21bb86` | `0x7458d` | memset | — |
| `0x21bb9b` | `0x21a313` | FUN_00ffa313 | [T-296-0x21a313-FUN_00ffa313.md](T-296-0x21a313-FUN_00ffa313.md) |
| `0x21bc19` | `0x7458d` | memset | — |
| `0x21bc2e` | `0x21a313` | FUN_00ffa313 | [T-296-0x21a313-FUN_00ffa313.md](T-296-0x21a313-FUN_00ffa313.md) |
| `0x21bc8d` | `0xa8372` | FUN_00e88372 | [T-439-0xa8372-FUN_00e88372.md](T-439-0xa8372-FUN_00e88372.md) |
| `0x21bde2` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x21be2a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21beaa` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21bebc` | `0x2907b7` | FUN_010707b7 | [T-335-0x2907b7-FUN_010707b7.md](T-335-0x2907b7-FUN_010707b7.md) |
| `0x21bec1` | `0xa4367` | FUN_00e84367 | [T-390-0xa4367-FUN_00e84367.md](T-390-0xa4367-FUN_00e84367.md) |
| `0x21becd` | `0x192dbd` | FUN_00f72dbd | [T-285-0x192dbd-FUN_00f72dbd.md](T-285-0x192dbd-FUN_00f72dbd.md) |
| `0x21bedf` | `0x32dd5e` | FUN_0110dd5e | [NETWORK-STATE.md](NETWORK-STATE.md) |
| `0x21beee` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x21befc` | `0x1bf5e0` | FUN_00f9f5e0 | [T-335-0x1bf5e0-FUN_00f9f5e0.md](T-335-0x1bf5e0-FUN_00f9f5e0.md) |
| `0x21bf06` | `0x1bf340` | FUN_00f9f340 | [T-606-0x1bf340-FUN_00f9f340.md](T-606-0x1bf340-FUN_00f9f340.md) |
| `0x21bf10` | `0x1bf340` | FUN_00f9f340 | [T-606-0x1bf340-FUN_00f9f340.md](T-606-0x1bf340-FUN_00f9f340.md) |
| `0x21bfea` | `0x11e65c` | FUN_00efe65c | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x21bfef` | `0x192dbd` | FUN_00f72dbd | [T-285-0x192dbd-FUN_00f72dbd.md](T-285-0x192dbd-FUN_00f72dbd.md) |
| `0x21c03e` | `0x7458d` | memset | — |
| `0x21c050` | `0x26bedf` | FUN_0104bedf | [CORE-TERRAIN.md](CORE-TERRAIN.md) |
| `0x21c055` | `0x26bf7a` | FUN_0104bf7a | [CORE-TERRAIN.md](CORE-TERRAIN.md) |
| `0x21c05a` | `0x25af61` | FUN_0103af61 | [T-224-0x25af61-FUN_0103af61.md](T-224-0x25af61-FUN_0103af61.md) |
| `0x21c086` | `0x26bedf` | FUN_0104bedf | [CORE-TERRAIN.md](CORE-TERRAIN.md) |
| `0x21c08b` | `0x26bf7a` | FUN_0104bf7a | [CORE-TERRAIN.md](CORE-TERRAIN.md) |
| `0x21c0e3` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x21c10d` | `0x218f7d` | FUN_00ff8f7d | [T-296-0x218f7d-FUN_00ff8f7d.md](T-296-0x218f7d-FUN_00ff8f7d.md) |
| `0x21c11b` | `0x25af09` | FUN_0103af09 | [T-425-0x25af09-FUN_0103af09.md](T-425-0x25af09-FUN_0103af09.md) |
| `0x21c139` | `0x1bf74c` | FUN_00f9f74c | [T-265-0x1bf74c-FUN_00f9f74c.md](T-265-0x1bf74c-FUN_00f9f74c.md) |
| `0x21c17b` | `0x1a16bb` | FUN_00f816bb | [T-319-0x1a16bb-FUN_00f816bb.md](T-319-0x1a16bb-FUN_00f816bb.md) |
| `0x21c187` | `0x1a16bb` | FUN_00f816bb | [T-319-0x1a16bb-FUN_00f816bb.md](T-319-0x1a16bb-FUN_00f816bb.md) |
| `0x21c19f` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x21c1af` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x21c1e9` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x21c1f6` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x21c203` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x21c20a` | `0x22298e` | FUN_0100298e | [T-523-0x22298e-FUN_0100298e.md](T-523-0x22298e-FUN_0100298e.md) |
| `0x21c24c` | `0x26e94d` | FUN_0104e94d | [T-146-0x26e94d-FUN_0104e94d.md](T-146-0x26e94d-FUN_0104e94d.md) |
| `0x21c25c` | `0x18205e` | FUN_00f6205e | [T-336-0x18205e-FUN_00f6205e.md](T-336-0x18205e-FUN_00f6205e.md) |
| `0x21c267` | `0x2198bf` | FUN_00ff98bf | [T-561-0x2198bf-FUN_00ff98bf.md](T-561-0x2198bf-FUN_00ff98bf.md) |
| `0x21c273` | `0x150a23` | FUN_00f30a23 | [FUN3D-GAMEOBJECT.md](FUN3D-GAMEOBJECT.md) |
| `0x21c27a` | `0x1a1329` | FUN_00f81329 | — |
| `0x21c287` | `0x1a29fb` | FUN_00f829fb | [T-648-0x1a29fb-FUN_00f829fb.md](T-648-0x1a29fb-FUN_00f829fb.md) |
| `0x21c294` | `0x18205e` | FUN_00f6205e | [T-336-0x18205e-FUN_00f6205e.md](T-336-0x18205e-FUN_00f6205e.md) |
| `0x21c2a1` | `0xa008d` | FUN_00e8008d | [T-218-0xa008d-FUN_00e8008d.md](T-218-0xa008d-FUN_00e8008d.md) |
| `0x21c2ae` | `0xa8170` | FUN_00e88170 | [T-288-0xa8170-FUN_00e88170.md](T-288-0xa8170-FUN_00e88170.md) |
| `0x21c2b5` | `0xa108f` | FUN_00e8108f | [T-218-0xa108f-FUN_00e8108f.md](T-218-0xa108f-FUN_00e8108f.md) |
| `0x21c2c2` | `0x1924ce` | FUN_00f724ce | — |
| `0x21c2d9` | `0x1d04d6` | FUN_00fb04d6 | [NETWORK-IMPROVEMENTS.md](NETWORK-IMPROVEMENTS.md) |
| `0x21c369` | `0xd32a` | FUN_00ded32a | [T-495-0xd32a-FUN_00ded32a.md](T-495-0xd32a-FUN_00ded32a.md) |
| `0x21c3a4` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x21c3db` | `0x1df39d` | FUN_00fbf39d | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x21c3e4` | `0x1cfb15` | FUN_00fafb15 | [NETWORK-PACKETS.md](NETWORK-PACKETS.md) |
| `0x21c41b` | `0x1b23cd` | FUN_00f923cd | [T-656-0x1b23cd-FUN_00f923cd.md](T-656-0x1b23cd-FUN_00f923cd.md) |
| `0x21c42b` | `0x21991c` | FUN_00ff991c | [T-336-0x21991c-FUN_00ff991c.md](T-336-0x21991c-FUN_00ff991c.md) |
| `0x21c438` | `0xa1892` | FUN_00e81892 | [T-218-0xa1892-FUN_00e81892.md](T-218-0xa1892-FUN_00e81892.md) |
| `0x21c43d` | `0x2198bf` | FUN_00ff98bf | [T-561-0x2198bf-FUN_00ff98bf.md](T-561-0x2198bf-FUN_00ff98bf.md) |
| `0x21c442` | `0xa155d` | FUN_00e8155d | [T-327-0xa155d-FUN_00e8155d.md](T-327-0xa155d-FUN_00e8155d.md) |
| `0x21c47b` | `0xac84` | FUN_00deac84 | [T-379-0xac84-FUN_00deac84.md](T-379-0xac84-FUN_00deac84.md) |
| `0x21c490` | `0xda176` | FUN_00eba176 | [T-331-0xda176-FUN_00eba176.md](T-331-0xda176-FUN_00eba176.md) |
| `0x21c4a1` | `0x7458d` | memset | — |
| `0x21c4b6` | `0x7458d` | memset | — |
| `0x21c50a` | `0x11975e` | FUN_00ef975e | [T-590-0x11975e-FUN_00ef975e.md](T-590-0x11975e-FUN_00ef975e.md) |
| `0x21c522` | `0xa0063` | FUN_00e80063 | — |
| `0x21c529` | `0x15094e` | FUN_00f3094e | [T-332-0x15094e-FUN_00f3094e.md](T-332-0x15094e-FUN_00f3094e.md) |
| `0x21c530` | `0x192476` | FUN_00f72476 | — |
| `0x21c535` | `0x1a29bc` | FUN_00f829bc | [T-332-0x1a29bc-FUN_00f829bc.md](T-332-0x1a29bc-FUN_00f829bc.md) |
| `0x21c540` | `0x1dcb71` | FUN_00fbcb71 | [T-313-0x1dcb71-FUN_00fbcb71.md](T-313-0x1dcb71-FUN_00fbcb71.md) |
| `0x21c56d` | `0xa17b8` | FUN_00e817b8 | — |
| `0x21c574` | `0xda111` | FUN_00eba111 | [T-337-0xda111-FUN_00eba111.md](T-337-0xda111-FUN_00eba111.md) |
| `0x21c579` | `0x1b23a2` | FUN_00f923a2 | [T-338-0x1b23a2-FUN_00f923a2.md](T-338-0x1b23a2-FUN_00f923a2.md) |
| `0x21c58e` | `0x1bf63a` | FUN_00f9f63a | [T-335-0x1bf63a-FUN_00f9f63a.md](T-335-0x1bf63a-FUN_00f9f63a.md) |
| `0x21c5ad` | `0x21b2e7` | FUN_00ffb2e7 | [T-438-0x21b2e7-FUN_00ffb2e7.md](T-438-0x21b2e7-FUN_00ffb2e7.md) |
| `0x21c5ce` | `0x117541` | FUN_00ef7541 | [CORE-VIEWMODE.md](CORE-VIEWMODE.md) |
| `0x21c5d8` | `0x1175c4` | FUN_00ef75c4 | [T-488-0x1175c4-FUN_00ef75c4.md](T-488-0x1175c4-FUN_00ef75c4.md) |
| `0x21c5ee` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x21c5f9` | `0x2227e3` | FUN_010027e3 | [T-494-0x2227e3-FUN_010027e3.md](T-494-0x2227e3-FUN_010027e3.md) |
| `0x21c60a` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x21c617` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x21c624` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x21c631` | `0x155377` | FUN_00f35377 | [T-335-0x155377-FUN_00f35377.md](T-335-0x155377-FUN_00f35377.md) |
| `0x21c636` | `0x1ab100` | FUN_00f8b100 | [T-598-0x1ab100-FUN_00f8b100.md](T-598-0x1ab100-FUN_00f8b100.md) |
| `0x21c63b` | `0x26e9b8` | FUN_0104e9b8 | [T-658-0x26e9b8-FUN_0104e9b8.md](T-658-0x26e9b8-FUN_0104e9b8.md) |
| `0x21c660` | `0x216747` | FUN_00ff6747 | [T-336-0x216747-FUN_00ff6747.md](T-336-0x216747-FUN_00ff6747.md) |
| `0x21c66b` | `0x215503` | FUN_00ff5503 | [T-336-0x215503-FUN_00ff5503.md](T-336-0x215503-FUN_00ff5503.md) |
| `0x21c676` | `0x214043` | FUN_00ff4043 | [T-336-0x214043-FUN_00ff4043.md](T-336-0x214043-FUN_00ff4043.md) |
| `0x21c6c7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21c6d8` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `weapon` at `0x11ba624`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`
- `Started LoadGame Type %s` at `0x11bded4`
- `Finished LoadGame Type %s` at `0x11bdf0c`
- `SaveVersion too old. CANNOT LOAD PROPERLY!` at `0x11bdf34`
- `Map '%s' not found. Cannot proceed with load :(` at `0x11bdf60`
- `binarySave` at `0x11bdf90`
- `pathing.ini` at `0x11bdf9c`
- `saveGame` at `0x11bdfc4`
- `clsn.odf` at `0x11bdfd0`
- `saveConfig` at `0x11bdfdc`
- `saveTimestamp` at `0x11bdfe8`
- `bzone.cfg` at `0x123d480`

#### `0x21c6de` — load_version_check (990 bytes)

Inventory name `FUN_00ffc6de`; body SHA-256 `5d473348993ba4c89a206c445d2c68a9246a0a52dcc0e4d88c2d879aca0c6330`;
260 decoded instructions over 990 bytes;
26 direct and 9 indirect call sites.

Direct callers: `0x11c181`, `0x11d3dd` (inside `0x11d283`).

The version-check companion: it repeats the refusal with a `%ls` prefix (the message at
`0x11be0c8`) after reporting the same `binarySave` (`0x11bdf90`), `saveGame` (`0x11bdfc4`) and
`saveTimestamp` (`0x11bdfe8`) keys.
It clears a `0x100`-byte buffer at `0xb6916a0` (`push 0x100`, `push 0xb6916a0`) and frees the
previous allocations through `0xe52e9b` and `free` (three times), so the check is also the
teardown path.
Its own fields are at `0x10`, `0x1c`, `0x20`, `0x28`, `0x60`, `0x80`, `0x94`, `0xa4`, `0xac`,
`0xcc` and `0xd`, and it calls `0x110f29f` twice for the string state; two call sites reach it
(`0x11c181`, `0x11d283`).

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21c6e8` | `0x73a29` | __EH_prolog3_GS | — |
| `0x21c708` | `0x7458d` | memset | — |
| `0x21c736` | `0x32f078` | FUN_0110f078 | [FILESYS-CREATE-WIDE-0x32f078.md](FILESYS-CREATE-WIDE-0x32f078.md) |
| `0x21c75c` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x21c76b` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21c776` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x21c785` | `0x7458d` | memset | — |
| `0x21c794` | `0x214062` | FUN_00ff4062 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x21c7a5` | `0x21ab1b` | FUN_00ffab1b | [T-321-0x21ab1b-FUN_00ffab1b.md](T-321-0x21ab1b-FUN_00ffab1b.md) |
| `0x21c7be` | `0x3752a` | FUN_00e1752a | [T-212-0x3752a-FUN_00e1752a.md](T-212-0x3752a-FUN_00e1752a.md) |
| `0x21c814` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21c81d` | `0x72ea4` | free | — |
| `0x21c83d` | `0x3752a` | FUN_00e1752a | [T-212-0x3752a-FUN_00e1752a.md](T-212-0x3752a-FUN_00e1752a.md) |
| `0x21c865` | `0x213104` | FUN_00ff3104 | [T-300-0x213104-FUN_00ff3104.md](T-300-0x213104-FUN_00ff3104.md) |
| `0x21c87a` | `0x7458d` | memset | — |
| `0x21c88f` | `0x21a313` | FUN_00ffa313 | [T-296-0x21a313-FUN_00ffa313.md](T-296-0x21a313-FUN_00ffa313.md) |
| `0x21c8ec` | `0x7458d` | memset | — |
| `0x21c8fb` | `0x21a313` | FUN_00ffa313 | [T-296-0x21a313-FUN_00ffa313.md](T-296-0x21a313-FUN_00ffa313.md) |
| `0x21c9eb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21c9f4` | `0x72ea4` | free | — |
| `0x21ca7a` | `0x72ea4` | free | — |
| `0x21ca91` | `0x216747` | FUN_00ff6747 | [T-336-0x216747-FUN_00ff6747.md](T-336-0x216747-FUN_00ff6747.md) |
| `0x21ca9c` | `0x215503` | FUN_00ff5503 | [T-336-0x215503-FUN_00ff5503.md](T-336-0x215503-FUN_00ff5503.md) |
| `0x21caa7` | `0x214043` | FUN_00ff4043 | [T-336-0x214043-FUN_00ff4043.md](T-336-0x214043-FUN_00ff4043.md) |
| `0x21caaf` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x21cab6` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`
- `binarySave` at `0x11bdf90`
- `saveGame` at `0x11bdfc4`
- `saveTimestamp` at `0x11bdfe8`
- `%ls SaveVersion too old. CANNOT LOAD PROPERLY!` at `0x11be0c8`

#### `0x21cb29` — switch_to_cleanup_quiet (106 bytes)

Inventory name `FUN_00ffcb29`; body SHA-256 `4e6454d6b62acc3775abb31725e71ab8d1d42fd9b75d77bfc0b4b4413cf29d84`;
20 decoded instructions over 106 bytes;
3 direct and 1 indirect call sites.

Direct callers: `0x11c414` (inside `0x11c3d8`), `0x1938cc` (inside `0x1938b5`).

The unprompted load switch: 106 bytes that log `Switching to CLEANUP, loading game no prompt`
(`0x11bde78`), request `CLEANUP` (`0x1196854`) through `0xef89a9` and `0xe525d6`, and set the
source line `0xbe` (190) at `0xb64205c`.
It returns `1` in `eax` (`xor eax, eax`, `inc eax`) after the phase request, so the caller
learns the switch was issued; two call sites reach it, `0x11c3d8` and `0x1938b5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21cb3a` | `0x1189a9` | FUN_00ef89a9 | [T-556-0x1189a9-FUN_00ef89a9.md](T-556-0x1189a9-FUN_00ef89a9.md) |
| `0x21cb78` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21cb8a` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `CLEANUP` at `0x1196854`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`
- `Switching to CLEANUP, loading game no prompt` at `0x11bde78`

#### `0x21cb93` — load_from_file (967 bytes)

Inventory name `FUN_00ffcb93`; body SHA-256 `aae30c2358860f0905c379719a91807b13274fc0c79a7c9c93ea0feabce76710`;
280 decoded instructions over 967 bytes;
19 direct and 17 indirect call sites.

Direct callers: `0x1191b7`.

The file loader: it rejects a null or empty path (`test ebx, ebx`, `cmp word ptr [ebx], ax`),
reads through `0xe45126` and `0xe451f3`, and logs `Loaded from file %s` (`0x11bdef0`) under the
`File` key (`0x11bdec0`).
The load itself is delegated to the main body `0x21b9ad`, called twice, with the timer words at
`0x11336f4`, `0x11336f8`, `0x1133954` and `0x1133958` and the state at `0x126b168`, `0x126b375`
and `0x129aa0e`.
Failures free their buffers (`0xe52e9b` twice, `free` twice) and jump to the shared exit at
`0xffcd2e`; one call site reaches it, inside `0x1191b7`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21cb9d` | `0x73a29` | __EH_prolog3_GS | — |
| `0x21cc8e` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x21ccab` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x21ccc1` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x21ccd2` | `0x21b9ad` | FUN_00ffb9ad | — |
| `0x21cd1f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21cd28` | `0x72ea4` | free | — |
| `0x21cd7e` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x21cd9e` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x21ce77` | `0x21b133` | FUN_00ffb133 | [T-296-0x21b133-FUN_00ffb133.md](T-296-0x21b133-FUN_00ffb133.md) |
| `0x21ceae` | `0x32f078` | FUN_0110f078 | [FILESYS-CREATE-WIDE-0x32f078.md](FILESYS-CREATE-WIDE-0x32f078.md) |
| `0x21ced1` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x21cee3` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21cef1` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x21cf00` | `0x21b9ad` | FUN_00ffb9ad | — |
| `0x21cf08` | `0x72ea4` | free | — |
| `0x21cf3b` | `0x21b133` | FUN_00ffb133 | [T-296-0x21b133-FUN_00ffb133.md](T-296-0x21b133-FUN_00ffb133.md) |
| `0x21cf48` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x21cf54` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\loadsavegame.cpp` at `0x11bde24`
- `File` at `0x11bdec0`
- `Loaded from file %s` at `0x11bdef0`

## Limits

- All six bodies bound to loadsavegame.cpp are contracted here, so the file is covered at its binding lower bound; fun3d itself stays open.
- Two of the six were already cited by the mission-state page; this page re-contracts them from their own bytes rather than assuming that description is exact.
- The named keys prove which save inputs the loader consults, not the full on-disk save schema or the fixup order.
- No body was executed; the version gate and the CLEANUP transition are static readings.

<!-- procedure-contracts:0x38148 0x21b499 0x21b9ad 0x21c6de 0x21cb29 0x21cb93 -->
