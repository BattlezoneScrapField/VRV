# fun3d/craft.cpp contracts: the craft constructor and the damage/cheat-check path

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **2 / 3,744 bytes** of
them bound to `craft.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| craft.cpp | 2 | 3,744 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123d730` | 2 | `0x13d950`, `0x13f25a` |

## Contracts

### craft.cpp

#### `0x13d950` — craft_constructor (1,864 bytes)

Inventory name `FUN_00f1d950`; body SHA-256 `0c3c06c14295f5d2b9d5bbfbfb0ae373ea6a57370d31fe2050e79236bc0f5992`;
521 decoded instructions over 1,864 bytes;
44 direct and 5 indirect call sites.

Direct callers: `0x1273eb` (inside `0x1273d6`), `0x12f34f` (inside `0x12f33b`), `0x141df9`, `0x15d8c9` (inside `0x15d8b4`), `0x163d7c` (inside `0x163d68`), `0x16d9a7` (inside `0x16d992`), `0x184cda` (inside `0x184cb7`), `0x18aa90` (inside `0x18aa7c`), `0x18f86a` (inside `0x18f855`).

A craft constructor: after the documented base `GameObject` constructor `0x151e54` it resolves
the spray and smoke pieces `hp_spray_r`, `waterSpray_r`, `hp_spray_l`, `waterSpray_l`,
`hp_smoke`, `smoke` and the numbered `hp_moresmoke_%d`.
It clears six buffers with `memset` and initialises seven vectors through `0x110c613`, then
finishes by writing the word `0x101` at `[esi + 0x824]`.
Its fields run `0x170c`, `0x26d4`, `0x26d8`, `0x46c`, `0x478`, `0x56c`, `0x590` through `0x598`,
the block `0x5a0`, the vectors `0x730`/`0x734`, `0x7d0` through `0x7e0`, `0x824` through
`0x830`, the tables `0x3190`/`0x3194` and `0x11fd04c`.
It shares the entity-size refusal (`0x11879b4`); nine call sites are recorded, including
`0x1273d6`, `0x12f33b` and `0x184cb7`, and it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x13d959` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x13d970` | `0x151e54` | FUN_00f31e54 | [FUN3D-GAMEOBJECT.md](FUN3D-GAMEOBJECT.md) |
| `0x13d985` | `0x1f3831` | FUN_00fd3831 | [T-336-0x1f3831-FUN_00fd3831.md](T-336-0x1f3831-FUN_00fd3831.md) |
| `0x13d99f` | `0x735f8` | `eh_vector_constructor_iterator' | [T-375-0x735f8-_eh_vector_constructor_iterator_.md](T-375-0x735f8-_eh_vector_constructor_iterator_.md) |
| `0x13da10` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13da1d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x13da8d` | `0x155d53` | FUN_00f35d53 | [T-500-0x155d53-FUN_00f35d53.md](T-500-0x155d53-FUN_00f35d53.md) |
| `0x13daf1` | `0x15cc05` | FUN_00f3cc05 | [T-335-0x15cc05-FUN_00f3cc05.md](T-335-0x15cc05-FUN_00f3cc05.md) |
| `0x13db0e` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x13db28` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13db42` | `0x7458d` | memset | — |
| `0x13db52` | `0x221bbd` | FUN_01001bbd | [MENU-SPRAYPUFF-CTOR-0x221bbd.md](MENU-SPRAYPUFF-CTOR-0x221bbd.md) |
| `0x13db67` | `0x151d76` | FUN_00f31d76 | [T-513-0x151d76-FUN_00f31d76.md](T-513-0x151d76-FUN_00f31d76.md) |
| `0x13db86` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13dba0` | `0x7458d` | memset | — |
| `0x13dbb0` | `0x221c07` | FUN_01001c07 | [MENU-DUSTTRAIL-CTOR-0x221c07.md](MENU-DUSTTRAIL-CTOR-0x221c07.md) |
| `0x13dbc5` | `0x151d76` | FUN_00f31d76 | [T-513-0x151d76-FUN_00f31d76.md](T-513-0x151d76-FUN_00f31d76.md) |
| `0x13dbe1` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x13dbfb` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13dc15` | `0x7458d` | memset | — |
| `0x13dc25` | `0x221bbd` | FUN_01001bbd | [MENU-SPRAYPUFF-CTOR-0x221bbd.md](MENU-SPRAYPUFF-CTOR-0x221bbd.md) |
| `0x13dc3a` | `0x151d76` | FUN_00f31d76 | [T-513-0x151d76-FUN_00f31d76.md](T-513-0x151d76-FUN_00f31d76.md) |
| `0x13dc59` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13dc73` | `0x7458d` | memset | — |
| `0x13dc83` | `0x221c07` | FUN_01001c07 | [MENU-DUSTTRAIL-CTOR-0x221c07.md](MENU-DUSTTRAIL-CTOR-0x221c07.md) |
| `0x13dc98` | `0x151d76` | FUN_00f31d76 | [T-513-0x151d76-FUN_00f31d76.md](T-513-0x151d76-FUN_00f31d76.md) |
| `0x13dcaf` | `0x1f33b0` | FUN_00fd33b0 | [T-335-0x1f33b0-FUN_00fd33b0.md](T-335-0x1f33b0-FUN_00fd33b0.md) |
| `0x13dccb` | `0x151df5` | FUN_00f31df5 | [T-336-0x151df5-FUN_00f31df5.md](T-336-0x151df5-FUN_00f31df5.md) |
| `0x13dcee` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13dd08` | `0x7458d` | memset | — |
| `0x13dd13` | `0x1779b4` | FUN_00f579b4 | [T-336-0x1779b4-FUN_00f579b4.md](T-336-0x1779b4-FUN_00f579b4.md) |
| `0x13dd72` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x13dd85` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x13ddd2` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x13ddef` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x13de91` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13de9f` | `0xe111` | FUN_00dee111 | [T-566-0xe111-FUN_00dee111.md](T-566-0xe111-FUN_00dee111.md) |
| `0x13deca` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x13dee6` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x13df28` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x13dfa6` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x13dfc0` | `0x7458d` | memset | — |
| `0x13dfd3` | `0x2b8e90` | FUN_01098e90 | [T-310-0x2b8e90-FUN_01098e90.md](T-310-0x2b8e90-FUN_01098e90.md) |
| `0x13e090` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\craft.cpp` at `0x119c9a4`
- `Sun Apr 28 18:24:56 2019` at `0x119c9cc`
- `hp_spray_r` at `0x119c9e8`
- `waterSpray_r` at `0x119c9f4`
- `hp_spray_l` at `0x119ca04`
- `waterSpray_l` at `0x119ca10`
- `hp_smoke` at `0x119ca20`
- `smoke` at `0x119ca2c`
- `hp_moresmoke_%d` at `0x119ca34`

#### `0x13f25a` — damage_cheat_check (1,880 bytes)

Inventory name `FUN_00f1f25a`; body SHA-256 `8160be0494314647475426460243086b845809df10c003ac56754d94b496556c`;
492 decoded instructions over 1,880 bytes;
18 direct and 27 indirect call sites.

Direct callers: `0x124b35` (inside `0x124a6f`), `0x160779` (inside `0x160558`), `0x163be0` (inside `0x163aa5`), `0x16c70a` (inside `0x16c5fb`), `0x18543b` (inside `0x18533b`), `0x189a43` (inside `0x189875`), `0x18ef7f` (inside `0x18ee27`).

The damage and cheat-check path: a hit is checked against the object's reported health and
ammo, and a mismatch is reported as `Possible cheating detected for team %u unit cfg %s - %s
health %g of %g ammo %g of %g` (`0x119cb00`).
It reaches object state through the documented `0xdf0a78`, mission state through `0xfbf39d`,
the network path through `0xfafb15`, and one more helper `0xf337c3`; the tables it reads are
`0x11fd27c`, `0x11fd0ec` and `0x123d9f4`.
Its fields include `0x478`, `0x590` through `0x598`, `0x5a0`, `0x620`, the vectors
`0x730`/`0x734`, `0x7ec`, `0x808` through `0x824`, `0x840`, the pair `0x45c0` through `0x45cc`
and the counters `0x564`/`0x568`.
Seven call sites are recorded, including `0x124a6f`, `0x160558` and `0x18ee27`, and it returns
with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x13f307` | `0x10a78` | FUN_00df0a78 | [OBJECT-STATE.md](OBJECT-STATE.md) |
| `0x13f358` | `0x24c6a5` | FUN_0102c6a5 | [T-337-0x24c6a5-FUN_0102c6a5.md](T-337-0x24c6a5-FUN_0102c6a5.md) |
| `0x13f389` | `0x25ba44` | FUN_0103ba44 | [T-224-0x25ba44-FUN_0103ba44.md](T-224-0x25ba44-FUN_0103ba44.md) |
| `0x13f392` | `0x24c800` | FUN_0102c800 | [T-302-0x24c800-FUN_0102c800.md](T-302-0x24c800-FUN_0102c800.md) |
| `0x13f3cf` | `0x177937` | FUN_00f57937 | [T-638-0x177937-FUN_00f57937.md](T-638-0x177937-FUN_00f57937.md) |
| `0x13f439` | `0xc81f5` | FUN_00ea81f5 | [T-626-0xc81f5-FUN_00ea81f5.md](T-626-0xc81f5-FUN_00ea81f5.md) |
| `0x13f455` | `0x1f358c` | FUN_00fd358c | [T-211-0x1f358c-FUN_00fd358c.md](T-211-0x1f358c-FUN_00fd358c.md) |
| `0x13f489` | `0x21abe0` | FUN_00ffabe0 | [T-205-0x21abe0-FUN_00ffabe0.md](T-205-0x21abe0-FUN_00ffabe0.md) |
| `0x13f4ea` | `0x205515` | FUN_00fe5515 | [T-322-0x205515-FUN_00fe5515.md](T-322-0x205515-FUN_00fe5515.md) |
| `0x13f520` | `0x21ad12` | FUN_00ffad12 | [T-205-0x21ad12-FUN_00ffad12.md](T-205-0x21ad12-FUN_00ffad12.md) |
| `0x13f658` | `0x15cd81` | FUN_00f3cd81 | [T-476-0x15cd81-FUN_00f3cd81.md](T-476-0x15cd81-FUN_00f3cd81.md) |
| `0x13f685` | `0x1df39d` | FUN_00fbf39d | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x13f68e` | `0x1cfb15` | FUN_00fafb15 | [NETWORK-PACKETS.md](NETWORK-PACKETS.md) |
| `0x13f6ac` | `0x21ae44` | FUN_00ffae44 | [T-205-0x21ae44-FUN_00ffae44.md](T-205-0x21ae44-FUN_00ffae44.md) |
| `0x13f6b4` | `0x1537c3` | FUN_00f337c3 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x13f981` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x13f992` | `0x1d3901` | FUN_00fb3901 | [T-307-0x1d3901-FUN_00fb3901.md](T-307-0x1d3901-FUN_00fb3901.md) |
| `0x13f9a7` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\craft.cpp` at `0x119c9a4`
- `Sun Apr 28 18:24:56 2019` at `0x119c9cc`
- `Possible cheating detected for team %u unit cfg %s - %s health %g of %g ammo %g of %g` at `0x119cb00`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The cheat check reads reported health and ammo; whether it also acts on a mismatch is not shown by these bytes.
- The field block is measured; which of its slots are vectors or scalars is read from the surrounding calls.
- No body was executed; the constructor and the check are a static reading.

<!-- procedure-contracts:0x13d950 0x13f25a -->
