# core/graphics/bitmapsavedds.cpp contracts: DDS read and write paths

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **2 / 5,693 bytes** of
them bound to `graphics/bitmapsavedds.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| graphics/bitmapsavedds.cpp | 2 | 5,693 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 2 | `0x2fe5d0`, `0x2fe8b0` |
| `0x13dc040` | 2 | `0x2fe5d0`, `0x2fe8b0` |
| `0x13dc070` | 2 | `0x2fe5d0`, `0x2fe8b0` |

## Contracts

### graphics/bitmapsavedds.cpp

#### `0x2fe5d0` — dds_read (726 bytes)

Inventory name `FUN_010de5d0`; body SHA-256 `304312dbbb2c45228a36f11ee07772ec437c42f0851f235d32f4afa9defedaa2`;
227 decoded instructions over 726 bytes;
17 direct and 4 indirect call sites.

Direct callers: `0x2c01e3`, `0x2c1150` (inside `0x2c1010`).

The DDS read path: 726 bytes and `ret 0xc`, so it clears three arguments.
It reports `Error opening [%s]`, `Can't read %s.` and `Out of memmory reading %s.` -- the
misspelling is in the binary -- at tags `0x3d3`, `0x3da` and `0x3e1`, opening through
`0x7458d`/`0x65126` and logging through `0x72e4c`/`0x72e9b`.
Two callers are recorded, both outside this file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fe60c` | `0x7458d` | memset | — |
| `0x2fe634` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x2fe67f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fe691` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2fe6a7` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2fe6f2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fe6fb` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2fe70d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2fe762` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fe76b` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2fe774` | `0x72ea4` | free | — |
| `0x2fe786` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x2fe83f` | `0x3005d0` | FUN_010e05d0 | [T-336-0x3005d0-FUN_010e05d0.md](T-336-0x3005d0-FUN_010e05d0.md) |
| `0x2fe851` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2fe85a` | `0x72ea4` | free | — |
| `0x2fe88c` | `0x2fe210` | FUN_010de210 | [T-332-0x2fe210-FUN_010de210.md](T-332-0x2fe210-FUN_010de210.md) |
| `0x2fe89b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Error opening [%s]` at `0x11cc540`
- `Can't read %s.` at `0x11cca54`
- `Sat Mar 17 19:51:30 2018` at `0x11d25f4`
- `e:\bigboat\bz2\source\core\graphics\bitmapsavedds.cpp` at `0x11d2610`
- `Out of memmory reading %s.` at `0x11d2c50`

#### `0x2fe8b0` — dds_write (4,967 bytes)

Inventory name `FUN_010de8b0`; body SHA-256 `08271ca61569f3cedccd1fe96a12605a192bcec3a7d77ce0740f4c2060711eb6`;
1444 decoded instructions over 4,967 bytes;
165 direct and 53 indirect call sites.

Direct callers: `0x2c0139`.

The DDS write path, and the larger body at 4,967 bytes with `ret 0x10`, clearing four
arguments.
It opens through `0x73e8c` and drives the writer chain `0x761b0`, `0x773d0`, `0x77530`,
`0x74d90`, `0x77380` and `0x74670`, reporting through `0x32d6a8`.
Its header fields are the offsets `0x10`, `0x14`, `0x18`, `0x1c`, `0x28`, `0x2c`, `0x34`,
`0x74` and `0x88`. One caller is recorded, outside this file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fe90d` | `0x73e8c` | operator_new | — |
| `0x2fe987` | `0x761b0` | FUN_00e561b0 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x2fe9fd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fea13` | `0x773d0` | FUN_00e573d0 | [T-504-0x773d0-FUN_00e573d0.md](T-504-0x773d0-FUN_00e573d0.md) |
| `0x2fea22` | `0x77530` | FUN_00e57530 | [T-570-0x77530-FUN_00e57530.md](T-570-0x77530-FUN_00e57530.md) |
| `0x2fea31` | `0x74d90` | FUN_00e54d90 | [T-336-0x74d90-FUN_00e54d90.md](T-336-0x74d90-FUN_00e54d90.md) |
| `0x2fea5b` | `0x77380` | FUN_00e57380 | [T-336-0x77380-FUN_00e57380.md](T-336-0x77380-FUN_00e57380.md) |
| `0x2fea7a` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2feab2` | `0x73e8c` | operator_new | — |
| `0x2feb02` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2feb0d` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2feb24` | `0x77ed0` | FUN_00e57ed0 | [T-335-0x77ed0-FUN_00e57ed0.md](T-335-0x77ed0-FUN_00e57ed0.md) |
| `0x2feb36` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2feb41` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2fec23` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2fec2b` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2fecb7` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2fecef` | `0x73e8c` | operator_new | — |
| `0x2fed3f` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2fed4a` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2fed63` | `0x84c60` | FUN_00e64c60 | [T-295-0x84c60-FUN_00e64c60.md](T-295-0x84c60-FUN_00e64c60.md) |
| `0x2fed75` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2fed80` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2fee69` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2fee7c` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2fee88` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2feeb5` | `0x73e8c` | operator_new | — |
| `0x2fef07` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2fef12` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2fef3a` | `0x860b0` | FUN_00e660b0 | [T-295-0x860b0-FUN_00e660b0.md](T-295-0x860b0-FUN_00e660b0.md) |
| `0x2fef4c` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2fef57` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff03b` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ff045` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff051` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff088` | `0x73e8c` | operator_new | — |
| `0x2ff0da` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff0e5` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff110` | `0x77860` | FUN_00e57860 | [T-497-0x77860-FUN_00e57860.md](T-497-0x77860-FUN_00e57860.md) |
| `0x2ff122` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff12d` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff22b` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ff235` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff241` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff255` | `0x58860` | FUN_00e38860 | [T-635-0x58860-FUN_00e38860.md](T-635-0x58860-FUN_00e38860.md) |
| `0x2ff261` | `0x73e8c` | operator_new | — |
| `0x2ff276` | `0x586d0` | FUN_00e386d0 | [T-526-0x586d0-FUN_00e386d0.md](T-526-0x586d0-FUN_00e386d0.md) |
| `0x2ff283` | `0x58970` | FUN_00e38970 | [T-620-0x58970-FUN_00e38970.md](T-620-0x58970-FUN_00e38970.md) |
| `0x2ff28f` | `0x588e0` | FUN_00e388e0 | [T-571-0x588e0-FUN_00e388e0.md](T-571-0x588e0-FUN_00e388e0.md) |
| `0x2ff29d` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff2ac` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff2dc` | `0x10420` | operator_unsigned_int | — |
| `0x2ff2e2` | `0x749c0` | FUN_00e549c0 | [T-390-0x749c0-FUN_00e549c0.md](T-390-0x749c0-FUN_00e549c0.md) |
| `0x2ff311` | `0x10420` | operator_unsigned_int | — |
| `0x2ff317` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff330` | `0x58760` | FUN_00e38760 | [T-632-0x58760-FUN_00e38760.md](T-632-0x58760-FUN_00e38760.md) |
| `0x2ff33e` | `0x10420` | operator_unsigned_int | — |
| `0x2ff344` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff34d` | `0x87cb0` | FUN_00e67cb0 | [T-295-0x87cb0-FUN_00e67cb0.md](T-295-0x87cb0-FUN_00e67cb0.md) |
| `0x2ff36a` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ff372` | `0x10420` | operator_unsigned_int | — |
| `0x2ff379` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff387` | `0x588e0` | FUN_00e388e0 | [T-571-0x588e0-FUN_00e388e0.md](T-571-0x588e0-FUN_00e388e0.md) |
| `0x2ff3a1` | `0x10420` | operator_unsigned_int | — |
| `0x2ff3a8` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff3d2` | `0x10420` | operator_unsigned_int | — |
| `0x2ff3d8` | `0x749c0` | FUN_00e549c0 | [T-390-0x749c0-FUN_00e549c0.md](T-390-0x749c0-FUN_00e549c0.md) |
| `0x2ff3ee` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff3fd` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff41e` | `0x10420` | operator_unsigned_int | — |
| `0x2ff424` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff43d` | `0x58760` | FUN_00e38760 | [T-632-0x58760-FUN_00e38760.md](T-632-0x58760-FUN_00e38760.md) |
| `0x2ff44b` | `0x10420` | operator_unsigned_int | — |
| `0x2ff451` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff45a` | `0x87cb0` | FUN_00e67cb0 | [T-295-0x87cb0-FUN_00e67cb0.md](T-295-0x87cb0-FUN_00e67cb0.md) |
| `0x2ff477` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff486` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff4aa` | `0x10420` | operator_unsigned_int | — |
| `0x2ff4b0` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff4c2` | `0x10420` | operator_unsigned_int | — |
| `0x2ff4c8` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff4d9` | `0x2fe170` | FUN_010de170 | [T-332-0x2fe170-FUN_010de170.md](T-332-0x2fe170-FUN_010de170.md) |
| `0x2ff4f9` | `0x10420` | operator_unsigned_int | — |
| `0x2ff4ff` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff511` | `0x10420` | operator_unsigned_int | — |
| `0x2ff517` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff528` | `0x2fe170` | FUN_010de170 | [T-332-0x2fe170-FUN_010de170.md](T-332-0x2fe170-FUN_010de170.md) |
| `0x2ff543` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ff54f` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff55b` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff57b` | `0x58860` | FUN_00e38860 | [T-635-0x58860-FUN_00e38860.md](T-635-0x58860-FUN_00e38860.md) |
| `0x2ff587` | `0x73e8c` | operator_new | — |
| `0x2ff59c` | `0x586d0` | FUN_00e386d0 | [T-526-0x586d0-FUN_00e386d0.md](T-526-0x586d0-FUN_00e386d0.md) |
| `0x2ff5a9` | `0x58970` | FUN_00e38970 | [T-620-0x58970-FUN_00e38970.md](T-620-0x58970-FUN_00e38970.md) |
| `0x2ff5b5` | `0x588e0` | FUN_00e388e0 | [T-571-0x588e0-FUN_00e388e0.md](T-571-0x588e0-FUN_00e388e0.md) |
| `0x2ff5c3` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff5d2` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff5e5` | `0x10420` | operator_unsigned_int | — |
| `0x2ff5f3` | `0x10420` | operator_unsigned_int | — |
| `0x2ff5fa` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff603` | `0x10420` | operator_unsigned_int | — |
| `0x2ff60a` | `0x10420` | operator_unsigned_int | — |
| `0x2ff613` | `0x10420` | operator_unsigned_int | — |
| `0x2ff61a` | `0x58750` | FUN_00e38750 | — |
| `0x2ff620` | `0x8ccf0` | FUN_00e6ccf0 | [T-335-0x8ccf0-FUN_00e6ccf0.md](T-335-0x8ccf0-FUN_00e6ccf0.md) |
| `0x2ff627` | `0x10420` | operator_unsigned_int | — |
| `0x2ff635` | `0x10420` | operator_unsigned_int | — |
| `0x2ff63c` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff645` | `0x10420` | operator_unsigned_int | — |
| `0x2ff64c` | `0x10420` | operator_unsigned_int | — |
| `0x2ff655` | `0x10420` | operator_unsigned_int | — |
| `0x2ff65c` | `0x58750` | FUN_00e38750 | — |
| `0x2ff662` | `0x8d000` | FUN_00e6d000 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x2ff674` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff683` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff690` | `0x10420` | operator_unsigned_int | — |
| `0x2ff697` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff76e` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ff778` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff784` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff78d` | `0x58790` | FUN_00e38790 | [T-497-0x58790-FUN_00e38790.md](T-497-0x58790-FUN_00e38790.md) |
| `0x2ff7a0` | `0x588e0` | FUN_00e388e0 | [T-571-0x588e0-FUN_00e388e0.md](T-571-0x588e0-FUN_00e388e0.md) |
| `0x2ff7b0` | `0x10420` | operator_unsigned_int | — |
| `0x2ff7b7` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff7c8` | `0x588d0` | FUN_00e388d0 | — |
| `0x2ff7d1` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff7d9` | `0x10420` | operator_unsigned_int | — |
| `0x2ff7e0` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ff8c6` | `0x77290` | FUN_00e57290 | [T-553-0x77290-FUN_00e57290.md](T-553-0x77290-FUN_00e57290.md) |
| `0x2ff8e3` | `0x10420` | operator_unsigned_int | — |
| `0x2ff8e9` | `0x74bb0` | FUN_00e54bb0 | — |
| `0x2ff90b` | `0x58870` | FUN_00e38870 | [T-283-0x58870-FUN_00e38870.md](T-283-0x58870-FUN_00e38870.md) |
| `0x2ff919` | `0x10420` | operator_unsigned_int | — |
| `0x2ff91f` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ff944` | `0x10420` | operator_unsigned_int | — |
| `0x2ff94b` | `0x10420` | operator_unsigned_int | — |
| `0x2ff958` | `0x58860` | FUN_00e38860 | [T-635-0x58860-FUN_00e38860.md](T-635-0x58860-FUN_00e38860.md) |
| `0x2ff964` | `0x73e8c` | operator_new | — |
| `0x2ff979` | `0x586d0` | FUN_00e386d0 | [T-526-0x586d0-FUN_00e386d0.md](T-526-0x586d0-FUN_00e386d0.md) |
| `0x2ff986` | `0x58970` | FUN_00e38970 | [T-620-0x58970-FUN_00e38970.md](T-620-0x58970-FUN_00e38970.md) |
| `0x2ff992` | `0x588e0` | FUN_00e388e0 | [T-571-0x588e0-FUN_00e388e0.md](T-571-0x588e0-FUN_00e388e0.md) |
| `0x2ff9a0` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ff9ab` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ff9db` | `0x10420` | operator_unsigned_int | — |
| `0x2ff9fd` | `0x8e970` | FUN_00e6e970 | [T-335-0x8e970-FUN_00e6e970.md](T-335-0x8e970-FUN_00e6e970.md) |
| `0x2ffa0a` | `0x10420` | operator_unsigned_int | — |
| `0x2ffa2c` | `0x84070` | FUN_00e64070 | [T-295-0x84070-FUN_00e64070.md](T-295-0x84070-FUN_00e64070.md) |
| `0x2ffa3e` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ffa49` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ffa5a` | `0x10420` | operator_unsigned_int | — |
| `0x2ffa61` | `0x58740` | FUN_00e38740 | [T-542-0x58740-FUN_00e38740.md](T-542-0x58740-FUN_00e38740.md) |
| `0x2ffb38` | `0x58950` | FUN_00e38950 | [T-526-0x58950-FUN_00e38950.md](T-526-0x58950-FUN_00e38950.md) |
| `0x2ffb44` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ffb4e` | `0x586a0` | FUN_00e386a0 | — |
| `0x2ffb5a` | `0x586c0` | FUN_00e386c0 | — |
| `0x2ffb6d` | `0x586b0` | FUN_00e386b0 | — |
| `0x2ffb7b` | `0x10420` | operator_unsigned_int | — |
| `0x2ffb81` | `0x74670` | FUN_00e54670 | [T-467-0x74670-FUN_00e54670.md](T-467-0x74670-FUN_00e54670.md) |
| `0x2ffba6` | `0x10420` | operator_unsigned_int | — |
| `0x2ffbad` | `0x10420` | operator_unsigned_int | — |
| `0x2ffbc0` | `0x75220` | FUN_00e55220 | — |
| `0x2ffbd2` | `0x58980` | FUN_00e38980 | [T-490-0x58980-FUN_00e38980.md](T-490-0x58980-FUN_00e38980.md) |
| `0x2ffbe7` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ffbef` | `0x588f0` | FUN_00e388f0 | [T-283-0x588f0-FUN_00e388f0.md](T-283-0x588f0-FUN_00e388f0.md) |
| `0x2ffc09` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sat Mar 17 19:51:30 2018` at `0x11d25f4`
- `e:\bigboat\bz2\source\core\graphics\bitmapsavedds.cpp` at `0x11d2610`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- Only two bodies are bound here; the DDS writer itself lives in other files and is named only by its addresses.
- The 2018 build string `Sat Mar 17 19:51:30 2018` is present in both bodies; no source revision is inferred from it.
- No body was executed; the argument counts come from ret 0xc and ret 0x10, and the field offsets are reported as measured.

<!-- procedure-contracts:0x2fe5d0 0x2fe8b0 -->
