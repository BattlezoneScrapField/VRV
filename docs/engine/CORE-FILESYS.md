# core/filesys/filesys.cpp contracts: streams, sub-directories and custom paths

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **14 / 8,508 bytes** of
them bound to `filesys/filesys.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| filesys/filesys.cpp | 14 | 8,508 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 9 | `0x6466c`, `0x64949`, `0x64b6d`, `0x64cca`, `0x64e27`, `0x652ec`, `0x65962`, `0x65f54`, `0x66725` |
| `0x11336f8` | 6 | `0x64828`, `0x64949`, `0x64b6d`, `0x64cca`, `0x64e27`, `0x65f54` |
| `0x1133948` | 4 | `0x64b6d`, `0x64cca`, `0x64e27`, `0x66725` |
| `0x113394c` | 4 | `0x64b6d`, `0x64cca`, `0x64e27`, `0x668c1` |
| `0x11336f4` | 3 | `0x652ec`, `0x66725`, `0x668c1` |
| `0x1133758` | 3 | `0x64b6d`, `0x64cca`, `0x64e27` |
| `0x1133920` | 3 | `0x64b6d`, `0x64cca`, `0x64e27` |

## Contracts

### filesys/filesys.cpp

#### `0x64550` — get_sub_accessor (67 bytes)

Inventory name `FUN_00e44550`; body SHA-256 `4ebb419aec1fe5da78af0a18b29ed1340b4f2bd986a0111fa891a3e6b39200dd`;
22 decoded instructions over 67 bytes;
3 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The `GetSub` accessor: it refuses a missing key with
`Attempt to use GetSub when key does not exist (%s)` at tag `0x529`, reading the key fields at
`0x10`, `0x14` and `0x1c`.
It does not return: the last instruction is `call 0x110f7af`, a tail call into shared code.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64556` | `0x66588` | FUN_00e46588 | [T-178-0x66588-FUN_00e46588.md](T-178-0x66588-FUN_00e46588.md) |
| `0x6457e` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x6458e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Attempt to use GetSub when key does not exist (%s)` at `0x11354d0`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x6466c` — add_sub_directory (286 bytes)

Inventory name `FUN_00e4466c`; body SHA-256 `a4d6def7d3a348bb91320030fbff155aea86c5e215c39f94b7c011c011dc6a9c`;
91 decoded instructions over 286 bytes;
9 direct and 1 indirect call sites.

Direct callers: `0x6470f` (inside `0x6466c`), `0x66df9` (inside `0x668c1`), `0x6700a` (inside `0x668c1`), `0x671fb` (inside `0x668c1`), `0x676fd` (inside `0x668c1`), `0x67835` (inside `0x668c1`), `0x679ad` (inside `0x668c1`).

Adds a sub-directory to a stream and refuses with
`Unable to add sub-dir '%s' to stream '%s'` at tag `0x58d`, recursing into itself (`0x6466c`)
for nested directories.
Three call sites are recorded inside `0x668c1` plus one self-site at `0x6470f`, and the body
copies through the `0x260` and `0x22c` offsets.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64691` | `0x64594` | FUN_00e44594 | [T-162-0x64594-FUN_00e44594.md](T-162-0x64594-FUN_00e44594.md) |
| `0x646b0` | `0x32f512` | FUN_0110f512 | [T-181-0x32f512-FUN_0110f512.md](T-181-0x32f512-FUN_0110f512.md) |
| `0x646fb` | `0x32e9a8` | FUN_0110e9a8 | [T-260-0x32e9a8-FUN_0110e9a8.md](T-260-0x32e9a8-FUN_0110e9a8.md) |
| `0x6470f` | `0x6466c` | FUN_00e4466c | — |
| `0x64733` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x6474a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x6475e` | `0x32f57a` | FUN_0110f57a | [T-337-0x32f57a-FUN_0110f57a.md](T-337-0x32f57a-FUN_0110f57a.md) |
| `0x64773` | `0x32f5a7` | FUN_0110f5a7 | [T-643-0x32f5a7-FUN_0110f5a7.md](T-643-0x32f5a7-FUN_0110f5a7.md) |
| `0x64783` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Unable to add sub-dir '%s' to stream '%s'` at `0x1135514`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x64828` — recursive_stream_guard (289 bytes)

Inventory name `FUN_00e44828`; body SHA-256 `9a6df61f5801fb60bba59649d17e72c2ec0e5ae14c4cee7a428f1876a227b07a`;
94 decoded instructions over 289 bytes;
13 direct and 2 indirect call sites.

Direct callers: `0x67be7` (inside `0x668c1`).

Guards a stream that references itself:
`Recursive stream reference ignored! ("%s")` at tag `0x5cf`, after comparing the handles at
`0x104` and `0x114` and resolving through `0x73a29`.
One caller is recorded, inside `0x668c1` at `0x67be7`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64832` | `0x73a29` | __EH_prolog3_GS | — |
| `0x64886` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x6488c` | `0x65a0f` | FUN_00e45a0f | [T-515-0x65a0f-FUN_00e45a0f.md](T-515-0x65a0f-FUN_00e45a0f.md) |
| `0x648a2` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x648ac` | `0x65787` | FUN_00e45787 | [T-613-0x65787-FUN_00e45787.md](T-613-0x65787-FUN_00e45787.md) |
| `0x648cf` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x648e1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x648ef` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x64908` | `0x7458d` | memset | — |
| `0x64919` | `0x6af1e` | FUN_00e4af1e | [T-328-0x6af1e-FUN_00e4af1e.md](T-328-0x6af1e-FUN_00e4af1e.md) |
| `0x6492b` | `0x666ae` | FUN_00e466ae | [T-162-0x666ae-FUN_00e466ae.md](T-162-0x666ae-FUN_00e466ae.md) |
| `0x6493c` | `0x660a6` | FUN_00e460a6 | [T-550-0x660a6-FUN_00e460a6.md](T-550-0x660a6-FUN_00e460a6.md) |
| `0x64943` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Recursive stream reference ignored! ("%s")` at `0x1135540`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x64949` — set_active_stream (165 bytes)

Inventory name `FUN_00e44949`; body SHA-256 `c2e7592128b1e509120aec6c0949b789b2a609ab1b00909d1508e3c7317ff031`;
55 decoded instructions over 165 bytes;
7 direct and 1 indirect call sites.

Direct callers: `0x65526` (inside `0x652ec`), `0x72b99` (inside `0x729fb`).

Sets the active stream and refuses a name it cannot find:
`Attempt to set active stream (%s) but not found` at tag `0x5ed`, resolving through
`0x65a0f` and `0x67d9f`.
Two callers are recorded, inside `0x652ec` and `0x729fb`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64986` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x6498c` | `0x65a0f` | FUN_00e45a0f | [T-515-0x65a0f-FUN_00e45a0f.md](T-515-0x65a0f-FUN_00e45a0f.md) |
| `0x6499c` | `0x67d9f` | FUN_00e47d9f | [T-322-0x67d9f-FUN_00e47d9f.md](T-322-0x67d9f-FUN_00e47d9f.md) |
| `0x649a3` | `0x16fb9` | FUN_00df6fb9 | [T-335-0x16fb9-FUN_00df6fb9.md](T-335-0x16fb9-FUN_00df6fb9.md) |
| `0x649ca` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x649d6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x649e7` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Attempt to set active stream (%s) but not found` at `0x113556c`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x64b6d` — custom_pilots_dir (349 bytes)

Inventory name `FUN_00e44b6d`; body SHA-256 `00ef11e17fac83a0bd848c06c3b0fd8bfff6fa6b97383748434f167aaf00ba0f`;
110 decoded instructions over 349 bytes;
5 direct and 8 indirect call sites.

Direct callers: `0x65329` (inside `0x652ec`), `0x65563` (inside `0x652ec`).

Validates the custom pilots directory: it refuses with
`Custom pilots dir '%s' is not in valid directory. Must be sub` and reports a failed creation
with `Tried to create directory '%s', but got error` at tag `0x60c`.
Two callers are recorded, both inside `0x652ec`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64c20` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64c52` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x64c9f` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64cb1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x64cc3` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Tried to create directory '%s', but got error` at `0x113559c`
- `Custom pilots dir '%s' is not in valid directory. Must be subfolder of bz2 install, or subfolder of @mydocsdir` at `0x11355d0`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x64cca` — custom_saves_dir (349 bytes)

Inventory name `FUN_00e44cca`; body SHA-256 `db0bc19aadb66c6cb703e71e6ea76febfa15870f65f65a23c403c92e94ad4490`;
110 decoded instructions over 349 bytes;
5 direct and 8 indirect call sites.

Direct callers: `0x65348` (inside `0x652ec`), `0x654f9` (inside `0x652ec`).

The saves-directory twin of the pilots path: the same `Tried to create directory '%s', but got
error` literal, with `Custom saves dir '%s' is not in valid directory. Must be sub` and tag
`0x62c`.
Two callers are recorded, both inside `0x652ec`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64d7d` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64daf` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x64dfc` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64e0e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x64e20` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Tried to create directory '%s', but got error` at `0x113559c`
- `Custom saves dir '%s' is not in valid directory. Must be subfolder of bz2 install, or subfolder of @mydocsdir` at `0x1135640`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x64e27` — custom_editor_dir (375 bytes)

Inventory name `FUN_00e44e27`; body SHA-256 `20eb1d16f360ea4dc6076a3d4fddcb5299129644de5d74691740b8d084ba1b07`;
114 decoded instructions over 375 bytes;
6 direct and 9 indirect call sites.

Direct callers: `0x653e1` (inside `0x652ec`).

The editor-directory twin: `Custom editor dir '%s' is not in valid directory. Must be su` with
the shared creation failure `Tried to create directory '%s', but got error` at tag `0x64f`.
One caller is recorded, inside `0x652ec` at `0x653e1`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x64edc` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64eee` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x64f26` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x64f73` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x64f85` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x64f97` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Tried to create directory '%s', but got error` at `0x113559c`
- `Custom editor dir '%s' is not in valid directory. Must be subfolder of bz2 install, or subfolder of @mydocsdir` at `0x11356b0`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x65197` — fastfind_deleted_stream (92 bytes)

Inventory name `FUN_00e45197`; body SHA-256 `50560f6ff8966d9376d1a9a077dbbe4796652ad84f28eeea6ff55fda784a646c`;
36 decoded instructions over 92 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x52144` (inside `0x52132`).

The fast-find failure path: `FastFind failed (%s) : stream deleted!` at tag `0x753`, so a
stream removed during a find is reported rather than silently skipped.
One caller is recorded, inside `0x52132`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x651a1` | `0x16fb9` | FUN_00df6fb9 | [T-335-0x16fb9-FUN_00df6fb9.md](T-335-0x16fb9-FUN_00df6fb9.md) |
| `0x651ce` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x651e5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `FastFind failed (%s) : stream deleted!` at `0x1135720`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x652ec` — config_dispatch (703 bytes)

Inventory name `FUN_00e452ec`; body SHA-256 `326e9e13fdac59d08d8d26c6474acefd613a28b6cc970a6636cda95c100d43e5`;
199 decoded instructions over 703 bytes;
31 direct and 6 indirect call sites.

Direct callers: `0x70d9a` (inside `0x70c57`).

The config dispatcher: it runs the three directory validators `0x64b6d`, `0x64cca` and
`0x64e27`, parses through `0x668c1`, and logs `Ignoring unexpected function '%s'` at tag
`0x7c9` for anything it does not recognise.
Its frame keeps offsets `0x20c`, `0x210`, `0x214` and `0x218`; one caller is recorded, inside
`0x70c57`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x6531d` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x65329` | `0x64b6d` | FUN_00e44b6d | — |
| `0x6533c` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x65348` | `0x64cca` | FUN_00e44cca | — |
| `0x65352` | `0x69539` | FUN_00e49539 | [T-491-0x69539-FUN_00e49539.md](T-491-0x69539-FUN_00e49539.md) |
| `0x653ab` | `0x668c1` | FUN_00e468c1 | — |
| `0x653b7` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x653db` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x653e1` | `0x64e27` | FUN_00e44e27 | — |
| `0x653ed` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x65411` | `0x649ee` | FUN_00e449ee | [T-178-0x649ee-FUN_00e449ee.md](T-178-0x649ee-FUN_00e449ee.md) |
| `0x6541d` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x65441` | `0x64a51` | FUN_00e44a51 | [T-178-0x64a51-FUN_00e44a51.md](T-178-0x64a51-FUN_00e44a51.md) |
| `0x6544c` | `0x6681e` | FUN_00e4681e | [T-162-0x6681e-FUN_00e4681e.md](T-162-0x6681e-FUN_00e4681e.md) |
| `0x654a9` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x654b0` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x654c0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x654cf` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x654f3` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x654f9` | `0x64cca` | FUN_00e44cca | — |
| `0x65502` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x65526` | `0x64949` | FUN_00e44949 | — |
| `0x65530` | `0x64af5` | FUN_00e44af5 | [T-178-0x64af5-FUN_00e44af5.md](T-178-0x64af5-FUN_00e44af5.md) |
| `0x65539` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x6555d` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x65563` | `0x64b6d` | FUN_00e44b6d | — |
| `0x6556e` | `0x66725` | FUN_00e46725 | — |
| `0x65576` | `0x69539` | FUN_00e49539 | [T-491-0x69539-FUN_00e49539.md](T-491-0x69539-FUN_00e49539.md) |
| `0x6558a` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x65596` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x655a4` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Ignoring unexpected function '%s'` at `0x1135788`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x655ab` — log_stream_data (190 bytes)

Inventory name `FUN_00e455ab`; body SHA-256 `39623ebec458345ebd332a7a7153aacb46899a919f8a5d66a85e740d0bd6a65a`;
68 decoded instructions over 190 bytes;
7 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Dumps the stream table: `Logging FileSys Stream Data` and `Current Stream` are the two
headers, and the rows come from `0x65962`.
No direct caller is recorded, so the dump is reached from a debug command rather than from
engine code.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x655c8` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x655d3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x655f3` | `0x16fb9` | FUN_00df6fb9 | [T-335-0x16fb9-FUN_00df6fb9.md](T-335-0x16fb9-FUN_00df6fb9.md) |
| `0x6560b` | `0x16fb9` | FUN_00df6fb9 | [T-335-0x16fb9-FUN_00df6fb9.md](T-335-0x16fb9-FUN_00df6fb9.md) |
| `0x65636` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x65641` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x65654` | `0x65962` | FUN_00e45962 | — |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Logging FileSys Stream Data` at `0x11357ac`
- `Current Stream` at `0x11357c8`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x65962` — print_stream (173 bytes)

Inventory name `FUN_00e45962`; body SHA-256 `f2bcefd3f5c05fceff973d01bd66393f9d1bb5f8a6d27c8b25f12f214a5ab5e5`;
67 decoded instructions over 173 bytes;
5 direct and 1 indirect call sites.

Direct callers: `0x65654` (inside `0x655ab`), `0x6b100` (inside `0x6b0cf`).

Prints one stream row: the format is `%sSTREAM %s`, with the state at `0x10` and `0x14` and
`ret 4` cleaning one argument.
Two callers are recorded, inside `0x655ab` and `0x6b0cf`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x6597b` | `0x73ae0` | __alloca_probe_16 | — |
| `0x65986` | `0x7458d` | memset | — |
| `0x659aa` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x659c6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x65a06` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `%sSTREAM %s` at `0x11352e0`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x65f54` — file_clash_guard (263 bytes)

Inventory name `FUN_00e45f54`; body SHA-256 `6a906ea27230ed372dca0324f714a9f8e44e37a04d6c0b645bd680d04cc778b8`;
84 decoded instructions over 263 bytes;
3 direct and 5 indirect call sites.

Direct callers: `0x66519` (inside `0x661df`), `0x66533` (inside `0x661df`).

Detects a file clash and names both sides: `File clash: %s\\%s` at tag `0x65`, with the
paths at `0x208`, `0x20c` and `0x210`.
Two callers are recorded, inside `0x661df`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x65fc7` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x65fe0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x66054` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `File clash: %s\%s` at `0x1135234`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x66725` — resolve_stream_path (249 bytes)

Inventory name `FUN_00e46725`; body SHA-256 `fadd50f025cecf54b8d182f4738e7bf028c5b50f9bf6c8fdefb7d6a8d1c478f2`;
76 decoded instructions over 249 bytes;
9 direct and 3 indirect call sites.

Direct callers: `0x6556e` (inside `0x652ec`).

Re-reads a stream by path: it goes through `0x6926e`, resolves with `0x67c1f` and `0x6424c`,
and creates through `0x64275`, with the fields at `0x20c`, `0x210` and `0x214`.
Tag `0x47d` marks its assert. One caller is recorded, inside `0x652ec`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x6673c` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x66765` | `0x67c1f` | FUN_00e47c1f | [T-635-0x67c1f-FUN_00e47c1f.md](T-635-0x67c1f-FUN_00e47c1f.md) |
| `0x6679b` | `0x6424c` | SHGetKnownFolderPath | [T-644-0x6424c-SHGetKnownFolderPath.md](T-644-0x6424c-SHGetKnownFolderPath.md) |
| `0x667b7` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x667bd` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x667e3` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x667ef` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x667fd` | `0x643d2` | FUN_00e443d2 | [T-162-0x643d2-FUN_00e443d2.md](T-162-0x643d2-FUN_00e443d2.md) |
| `0x66817` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

#### `0x668c1` — config_parse (4,958 bytes)

Inventory name `FUN_00e468c1`; body SHA-256 `134fb105ad3f9b672a4f63ba60ee3c414650c05d4b742ca818889ee5e8720579`;
1269 decoded instructions over 4,958 bytes;
182 direct and 28 indirect call sites.

Direct callers: `0x653ab` (inside `0x652ec`).

The config reader, and the largest body in the file. It prints `Config: '%s' :: '%s'` per
entry, uses `(EMPTY) ` for an empty value, and announces additions with
`Config: '%s' ** Adding %s%ls`.
Its 4,958 bytes keep the parse state at `0x628`, `0x62c`, `0x678`, `0x6a0`, `0x6a8` and
`0x6b4`. One caller is recorded, inside `0x652ec` at `0x653ab`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x668cb` | `0x73a29` | __EH_prolog3_GS | — |
| `0x668db` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x668e7` | `0x598f4` | FUN_00e398f4 | [T-307-0x598f4-FUN_00e398f4.md](T-307-0x598f4-FUN_00e398f4.md) |
| `0x668fa` | `0x69539` | FUN_00e49539 | [T-491-0x69539-FUN_00e49539.md](T-491-0x69539-FUN_00e49539.md) |
| `0x66960` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x6697f` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66987` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66997` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x669bf` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x669cd` | `0x74569` | strrchr | [T-562-0x74569-strrchr.md](T-562-0x74569-strrchr.md) |
| `0x66a2b` | `0xd95b` | FUN_00ded95b | [T-160-0xd95b-FUN_00ded95b.md](T-160-0xd95b-FUN_00ded95b.md) |
| `0x66a39` | `0x74593` | strchr | — |
| `0x66ab1` | `0x6478a` | FUN_00e4478a | [T-336-0x6478a-FUN_00e4478a.md](T-336-0x6478a-FUN_00e4478a.md) |
| `0x66ad1` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66aee` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66b0e` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66b15` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66b25` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x66b58` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x66b5f` | `0x2093a1` | FUN_00fe93a1 | [T-336-0x2093a1-FUN_00fe93a1.md](T-336-0x2093a1-FUN_00fe93a1.md) |
| `0x66b95` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0x66ba7` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x66bd1` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x66beb` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x66c3f` | `0x64594` | FUN_00e44594 | [T-162-0x64594-FUN_00e44594.md](T-162-0x64594-FUN_00e44594.md) |
| `0x66c5f` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66c7c` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66c8c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x66c94` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x66c9a` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x66cb5` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x66cc3` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x66cd2` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x66cec` | `0x229d5` | FUN_00e029d5 | [T-331-0x229d5-FUN_00e029d5.md](T-331-0x229d5-FUN_00e029d5.md) |
| `0x66cf8` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x66cff` | `0x2093e7` | FUN_00fe93e7 | [T-336-0x2093e7-FUN_00fe93e7.md](T-336-0x2093e7-FUN_00fe93e7.md) |
| `0x66d35` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0x66d47` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x66d71` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x66d8b` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x66da5` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x66df9` | `0x6466c` | FUN_00e4466c | — |
| `0x66e19` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66e36` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66e46` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x66e4e` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x66e54` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x66e6f` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x66e7d` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x66e88` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x66ea6` | `0x18787` | FUN_00df8787 | [T-291-0x18787-FUN_00df8787.md](T-291-0x18787-FUN_00df8787.md) |
| `0x66ec6` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x66ecd` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x66edd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x66ee5` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x66eec` | `0x20b577` | FUN_00feb577 | [T-336-0x20b577-FUN_00feb577.md](T-336-0x20b577-FUN_00feb577.md) |
| `0x66f23` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x66f2a` | `0x20943d` | FUN_00fe943d | [T-641-0x20943d-FUN_00fe943d.md](T-641-0x20943d-FUN_00fe943d.md) |
| `0x66f60` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0x66f72` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x66f9c` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x66fb6` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x6700a` | `0x6466c` | FUN_00e4466c | — |
| `0x6702a` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67047` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67057` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x6705f` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x67065` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x67080` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x6708e` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x67099` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x670ba` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x670d9` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x670e1` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x670f1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x670f9` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x67100` | `0x20b577` | FUN_00feb577 | [T-336-0x20b577-FUN_00feb577.md](T-336-0x20b577-FUN_00feb577.md) |
| `0x67118` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x67121` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x67128` | `0x20b589` | FUN_00feb589 | — |
| `0x67141` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x6714b` | `0x745c3` | strlen | — |
| `0x6715d` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x67163` | `0x745c3` | strlen | — |
| `0x67171` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x671ad` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x671fb` | `0x6466c` | FUN_00e4466c | — |
| `0x6721b` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67238` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67248` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67250` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x67256` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x67263` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x67275` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x6728f` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67296` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x672a6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x672d9` | `0x20b477` | FUN_00feb477 | [T-164-0x20b477-FUN_00feb477.md](T-164-0x20b477-FUN_00feb477.md) |
| `0x672e0` | `0x209412` | FUN_00fe9412 | [T-336-0x209412-FUN_00fe9412.md](T-336-0x209412-FUN_00fe9412.md) |
| `0x67316` | `0x20b4f5` | FUN_00feb4f5 | [T-157-0x20b4f5-FUN_00feb4f5.md](T-157-0x20b4f5-FUN_00feb4f5.md) |
| `0x67328` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x67352` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x6736c` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x673c0` | `0x64594` | FUN_00e44594 | [T-162-0x64594-FUN_00e44594.md](T-162-0x64594-FUN_00e44594.md) |
| `0x673e0` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x673fd` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x6740d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67415` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x6741b` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x67436` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x67444` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x6744f` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x67470` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x6748f` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67497` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x674a7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x674ff` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x67512` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x67533` | `0x64594` | FUN_00e44594 | [T-162-0x64594-FUN_00e44594.md](T-162-0x64594-FUN_00e44594.md) |
| `0x67553` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67570` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67580` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x675c5` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x675cc` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x675dc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x675e8` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x6760d` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67615` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67625` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67656` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x67674` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x67679` | `0x21dba5` | FUN_00ffdba5 | [T-538-0x21dba5-FUN_00ffdba5.md](T-538-0x21dba5-FUN_00ffdba5.md) |
| `0x67695` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x676af` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x676fd` | `0x6466c` | FUN_00e4466c | — |
| `0x6771d` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x6773a` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x6774a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67752` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x6775f` | `0x74569` | strrchr | [T-562-0x74569-strrchr.md](T-562-0x74569-strrchr.md) |
| `0x67765` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x67780` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x67795` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x677b3` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x677c5` | `0x68056` | FUN_00e48056 | [T-338-0x68056-FUN_00e48056.md](T-338-0x68056-FUN_00e48056.md) |
| `0x677e7` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x67835` | `0x6466c` | FUN_00e4466c | — |
| `0x67855` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67872` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67882` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x6788a` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x67897` | `0x74569` | strrchr | [T-562-0x74569-strrchr.md](T-562-0x74569-strrchr.md) |
| `0x6789d` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x678b8` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x678c6` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x678d5` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x678ed` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x6790c` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67914` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67924` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x6794c` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x67988` | `0x6453c` | FUN_00e4453c | [T-493-0x6453c-FUN_00e4453c.md](T-493-0x6453c-FUN_00e4453c.md) |
| `0x679ad` | `0x6466c` | FUN_00e4466c | — |
| `0x679cd` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x679ef` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x679ff` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67a0d` | `0x11e479` | FUN_00efe479 | [T-335-0x11e479-FUN_00efe479.md](T-335-0x11e479-FUN_00efe479.md) |
| `0x67a15` | `0x74569` | strrchr | [T-562-0x74569-strrchr.md](T-562-0x74569-strrchr.md) |
| `0x67a89` | `0xf8d54` | FUN_00ed8d54 | [T-274-0xf8d54-FUN_00ed8d54.md](T-274-0xf8d54-FUN_00ed8d54.md) |
| `0x67a96` | `0x661df` | FUN_00e461df | [T-162-0x661df-FUN_00e461df.md](T-162-0x661df-FUN_00e461df.md) |
| `0x67aa5` | `0x6926e` | FUN_00e4926e | [T-335-0x6926e-FUN_00e4926e.md](T-335-0x6926e-FUN_00e4926e.md) |
| `0x67ac4` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67acc` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67adc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67b00` | `0x74569` | strrchr | [T-562-0x74569-strrchr.md](T-562-0x74569-strrchr.md) |
| `0x67bae` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x67bbc` | `0x69053` | FUN_00e49053 | [T-326-0x69053-FUN_00e49053.md](T-326-0x69053-FUN_00e49053.md) |
| `0x67bcc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x67be7` | `0x64828` | FUN_00e44828 | — |
| `0x67bf5` | `0x69539` | FUN_00e49539 | [T-491-0x69539-FUN_00e49539.md](T-491-0x69539-FUN_00e49539.md) |
| `0x67c14` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x67c19` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\filesys\filesys.cpp` at `0x1135204`
- `Config: '%s' :: '%s'` at `0x11352ec`
- `(EMPTY) ` at `0x1135304`
- `Config: '%s' ** Adding %s%ls` at `0x1135310`
- `Config: '%s'` at `0x1135330`
- `Config: '%s' ** Adding %sRecurse %ls` at `0x1135374`
- `(empty) ` at `0x11353ac`
- `@workshop\` at `0x11353cc`
- `data` at `0x11353d8`
- `Config: '%s' ** Adding %sPack %ls` at `0x11353e0`
- `Config: '%s' ** Adding Stream %ls` at `0x1135404`
- `Config: Ignoring unexpected function '%s'` at `0x1135428`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- The ledger binds a procedure by the module its __FILE__ references name most often; these fourteen are the bodies whose primary file is filesys/filesys.cpp.
- The sixteen-byte key layout implied by the 0x10/0x14/0x1c offsets is reported as measured offsets, not as a named struct.
- No body was executed; the tail call, recursion and custom-path rules are static readings.

<!-- procedure-contracts:0x64550 0x6466c 0x64828 0x64949 0x64b6d 0x64cca 0x64e27 0x65197 0x652ec 0x655ab 0x65962 0x65f54 0x66725 0x668c1 -->
