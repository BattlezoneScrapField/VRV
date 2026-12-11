# fun3d/walkerclass.cpp contracts: skeleton binding, foot checks and the gait tables

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **1 / 4,574 bytes** of
them bound to `walkerclass.cpp`, so that file is fully covered while the module does not close here:
`7` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| walkerclass.cpp | 1 | 4,574 |

## Contracts

### walkerclass.cpp

#### `0x18fdbd` — walker_init (4,574 bytes)

Inventory name `FUN_00f6fdbd`; body SHA-256 `613f75baac256d77b890938a605a8797055116300e5f90b4336a3044680d5a2d`;
987 decoded instructions over 4,574 bytes;
73 direct and 2 indirect call sites.

Direct callers: `0x18fda5`.

The walker body: it binds the leg and foot nodes of a walker skeleton and reports a missing
piece as `Walker "%s" skeleton missing left foot piece "%s". Need to fix ODF and/or model node
name.` (`0x11a7660`) or the right-foot twin (`0x11a76c0`).
It resolves thirty-four nodes through `0xf4b0a5`, eight through `0xf4ac31`, eight bone lookups
through `0xdfa550` and `0xf4b037` twice; the craft-base helpers `0xf22e51`, `0xf21e04` and
`0xf222c3` are called once each.
Its field block runs `0x36f0` through `0x399c`, with the walker groups at `0x3714` through
`0x3770`, `0x3830`, `0x3870` through `0x38f0` and `0x3970` through `0x399c`.
The gait and motion tables it reads are `0x11fd100`, `0x11fd15c`, `0x11fd160`, `0x11fd1a4`,
`0x11fd208`, `0x11fd238`, `0x11fd250`, `0x11fd27c`, `0x11fd544`, `0x11fd584`, `0x11fd5c4`
and `0x11fd5e8`.
It clears seven buffers with `memset`, normalises five names through `0x110dd81`, writes into
`0x2c0` through `0x308` and `0x2e6c`/`0x2e70`, logs twice, and returns `ret 8`; one caller is
recorded, inside `0x18fda5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x18fdc4` | `0x739f5` | __EH_prolog3 | — |
| `0x18fdd5` | `0x142e51` | FUN_00f22e51 | [FUN3D-CRAFTCLASS.md](FUN3D-CRAFTCLASS.md) |
| `0x18fdea` | `0xe8fb` | FUN_00dee8fb | [T-507-0xe8fb-FUN_00dee8fb.md](T-507-0xe8fb-FUN_00dee8fb.md) |
| `0x18fdfd` | `0x7458d` | memset | — |
| `0x18fe1b` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18fe3d` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x18fe77` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18fea3` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18feca` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18fef6` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ff1d` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ff49` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ff70` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ff9c` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ffc3` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x18ffef` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190016` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190042` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190090` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1900b7` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1900e3` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19013e` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19019f` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1901d8` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190219` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190240` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19026c` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1902c9` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19030c` | `0x7458d` | memset | — |
| `0x19032b` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x190333` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190349` | `0x7458d` | memset | — |
| `0x190368` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x190373` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190389` | `0x7458d` | memset | — |
| `0x1903a8` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1903b0` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1903c6` | `0x7458d` | memset | — |
| `0x1903e5` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1903f0` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190406` | `0x7458d` | memset | — |
| `0x190425` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x19042d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19045a` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x19047c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1904a1` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1904cd` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19050e` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19054f` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190590` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1905bc` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1905fd` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190640` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190668` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190689` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1906fd` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190725` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x190738` | `0x7458d` | memset | — |
| `0x190787` | `0x141e04` | FUN_00f21e04 | [FUN3D-CRAFTCLASS.md](FUN3D-CRAFTCLASS.md) |
| `0x190799` | `0x1422c3` | FUN_00f222c3 | [FUN3D-CRAFTCLASS.md](FUN3D-CRAFTCLASS.md) |
| `0x1907e7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x190837` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x190866` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x19088e` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1909ac` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190a97` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190b96` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190c42` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190cee` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190de5` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190edc` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190f8c` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x190f93` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\walkerclass.cpp` at `0x11a7630`
- `Walker "%s" skeleton missing left foot piece "%s". Need to fix ODF and/or model node name.` at `0x11a7660`
- `Walker "%s" skeleton missing right foot piece "%s". Need to fix ODF and/or model node name.` at `0x11a76c0`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- One 4,574-byte body carries the whole file; the internal phases are read from its call sites, not from symbols.
- The gait tables are named by address only; their contents are not decoded here.
- No body was executed; the foot checks are a static reading.

<!-- procedure-contracts:0x18fdbd -->
