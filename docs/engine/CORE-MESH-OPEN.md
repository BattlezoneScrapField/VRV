# Mesh opening contracts: the X-file probe and the `.msh` cache selector

Every body in `graphics/meshread.cpp` references
`e:\bigboat\bz2\source\core\graphics\meshread.cpp`. This page contracts the two entry bodies
that decide what a mesh file is: **2 procedures /
2,113 bytes**, leaving the file at
`29/29` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Both bodies are decoded in full and hashed. The header body is read down to its token loop; the
cache body is read down to its rebuild gates. The readers they call stay uncontracted, and the page
says so rather than describing code it did not measure.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2ea90c` — open_xfile_header (916 bytes)

Inventory name `FUN_010ca90c`; body SHA-256 `b82071d9f648f3c0adf83573cfb0d218a5f1fca1705e094f1d3576b1191bd200`;
261 decoded instructions over 916 bytes;
28 direct and 16 indirect call sites.

Direct callers: `0x2df5bc`, `0x2e2fb5`.

The X-file probe. It reads `0xc` bytes into a stack buffer, zero-terminates byte 12, and compares
those twelve bytes against three magics with a length-limited compare: `xof 0302txt `,
`xsi 0100txt ` and `xsi 0101txt `. Any match continues; all three failing reaches
`MeshMan::Open: bad xfile %s`.
Before the `xsi` comparisons it writes the byte at `0xb69269b` as 1, so that byte distinguishes the
`xof` path from the two `xsi` paths.
The accepted path scans the token stream through `0xe325d9` for the value 3, requires 16 next, then
loops on further tokens: 4 returns to the 16 check, 7 returns the object, and 26 reaches
`MeshMan::Open: no geometry in %s`. Six integer fields are read through `[0x1133368]` into
`-0x118..-0x12c`, and two global bytes are derived from them: `0x1258a25` is 1 unless the field at
`-0x118` is 5, and `0x1258a24` is set when the field at `-0x120` is 0.
Those two bytes are the flags the vertex and normal readers test before negating a component, so this
body is where the axis conversion is chosen; which components each flag selects is measured in the
reader bodies, not here.

Referenced strings (exact):

- `xsi 0100txt ` at `0x11d039c`
- `xof 0302txt ` at `0x11d03ac`
- `e:\bigboat\bz2\source\core\graphics\meshread.cpp` at `0x11d03bc`
- `xsi 0101txt ` at `0x11d03f0`
- `MeshMan::Open: can't open file %s` at `0x11d0400`
- `Sun May  5 20:43:10 2019` at `0x11d0424`
- `MeshMan::Open: no geometry in %s` at `0x11d0440`
- `MeshMan::Open: bad xfile %s` at `0x11d0464`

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

## `0x2eaca0` — msh_cache_select (1,197 bytes)

Inventory name `FUN_010caca0`; body SHA-256 `17d9e0a217d6c2557fb4c63955ea681fca3243684bcd758decc31cbe5a2c5def`;
299 decoded instructions over 1,197 bytes;
22 direct and 9 indirect call sites.

Direct callers: `0x14412e`, `0x14425c`, `0x1443e5`, `0x15aac6`, `0x15b0f6`, `0x15b2ec`, `0x15b537`, `0x2eb246`, `0x2f6e99`, `0x321b54`.

The `.msh` cache selector. It formats two candidate names through `0xdeac68`: `%s_%.2f.msh` (the
source name with a two-decimal version stamp) and `%s.msh`.
Its own literals state the three decisions it reports: `Binary mesh %s not at same level as source,
using %s`, `Binary mesh %s older than source, using %s` and `Missing binary mesh %s, use %s`.
The rebuild paths print `Building %s.msh` and
`Building %s.msh (Remember to copy to MOD distribution!)`, and completion prints
`Done Building %s %s.msh` with `standard`, `skinned` or `missing` in the first slot.
When it loads a cache it checks the dword at `+0x18` against `0xa293faeb` and `0xabaa7b48`, and
repeats that tag check after building, so those are the accepted `.msh` tags in this body.
The source extension decides the build path: `.x` and then `.fbx` are tested through `[0x1133908]`,
and a match reaches `0x2e31e2` (the source reader) before `0x2e2f5d` (the binary loader) is called
for the resulting file.
It reads the bytes at `0x13dc3e4` and `0x13dc3e5` while choosing the rebuild path; the bodies of
`0x2e31e2` and `0x2e2f5d` stay uncontracted here.

Immediate format tags: `0xa293faeb`, `0xabaa7b48`.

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

## Limits

- The page contracts the header and cache decisions, not the readers: `0x2e31e2` (source reader) and `0x2e2f5d` (binary loader) remain uncontracted, as do the chunk readers in the same file.
- The two global bytes at `0x1258a24` and `0x1258a25` are described from this body's derivation and the readers' tests; the axis convention they select is not established.
- String-to-branch mapping is quoted from the literals and the surrounding calls; the full `std::string` flow of the cache comparison is not reconstructed.
- `0xa293faeb` and `0xabaa7b48` are read as the tags this body accepts; no other `.msh` version tag is claimed.

<!-- procedure-contracts:0x2ea90c 0x2eaca0 -->
