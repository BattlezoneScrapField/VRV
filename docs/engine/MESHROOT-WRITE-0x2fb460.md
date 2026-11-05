# MeshRoot block writer at `0x2fb460`

This body is a private, non-virtual `MeshRoot` method that serialises one compiled mesh
root into the block file handed to it in a context argument. It is the writer the
`.msh` block writer `FUN_010dc710` (`CORE-MESH-LOAD.md`) calls once it has opened the
file and selected the block keyed `MeshRoot 1.0`; every field of the object leaves through
the block-file write primitive, so the byte order below is the on-disk record order, not a
reading order.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x2fb460.txt` (496 lines), census at
`evidence/deep/coverage/scout-t91-0x2fb460.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-91 --rva 0x2fb460`.

<!-- procedure-contracts: 0x2fb460 -->

## Contract

#### RVA `0x2fb460` (VA `0x10db460`) — `MeshRoot` BlockFile serialiser

**Identity (pinned by RTTI, not by symbol).** The body is not a vtable entry: a search of
the whole capture for the little-endian VA `0x10db460` returns no hit in any section, so no
virtual table and no data table holds it. `ECX` is the object written; its constructor is
`FUN_010cf0f0` (`0x2ef0f0`, 1,062 bytes), which installs the primary vtable `0x11d1098`
whose complete-object locator resolves through its TypeDescriptor to `.?AVMeshRoot@@`, and
initialises exactly the offsets this body writes (`+0x288`, `+0x28c`, `+0x2ac`, `+0x2b4`,
`+0x2c0`, `+0x300`..`+0x328`, `+0x32c`, `+0x33c`, `+0x34c`, `+0x350`, `+0x35c`, `+0x380`,
`+0x38c`, `+0x39c`, `+0x3a0`, `+0x3b8`, `+0x3c8`, `+0x3cc`, `+0x3d8`, `+0x3dc`, `+0x3e4`,
`+0x3ac`). The class chain, read from the constructors' own vtable stores, is
`MeshRoot` : `Mesh` : `FamilyNode`:

| class | vtable | constructor | evidence |
|---|---|---|---|
| `MeshRoot` | `0x11d1098` | `FUN_010cf0f0` (`0x2ef0f0`) | RTTI `.?AVMeshRoot@@` |
| `Mesh` | `0x11a2cb4` | `FUN_00e00306` (`0x20306`) | RTTI `.?AVMesh@@`; called first by the `MeshRoot` ctor |
| `FamilyNode` | `0x11cc1d4` | `FUN_01096e10` (`0x2b6e10`) | RTTI `.?AVFamilyNode@@`; called first by the `Mesh` ctor; its third statement writes the terminating zero of the inline name at `+4` (`mov byte ptr [esi+4], 0` at `0x1096e1e`) |

So the inline name at `+4` is a `FamilyNode` member that both this body and the tail
writer emit, and the object is 0x5a0 bytes (the allocation `FUN_010dc510` performs before
calling the constructor; `FUN_010dc510` is contracted by `CORE-MESH-LOAD.md`).

**Inventory row equals body (no KL-001 tail).** The inventory row for this procedure is
1,663 bytes (`0x2fb460`–`0x2fbade`) and 496 instructions; body SHA-256
`9b02dc0a9fb2dc0ed60fbd53b1b667957c785dd06359dce4f8c0d17fd206dcd0`. The last decoded
instruction is the only `ret`, a `ret 4` at `0x2fbadc` (VA `0x10dbadc`) that ends on the
last byte of the row. The byte at `0x2fbadf` is a single `0xcc` (`int3`) alignment pad that
belongs to no inventory row, and the next row `FUN_010dbae0` begins at `0x2fbae0`
(487 bytes).

**Calling convention (pinned).** `ECX` is the `MeshRoot` and is copied to `ESI` at
`0x2fb475`. There is one caller-cleaned stack argument at `[ebp+8]`, confirmed by the
`ret 4` epilogue: a 16-byte context whose only field this body reads is `+0xc`, the block
file. `EDI` holds that context for the whole body and every write reloads
`ECX = [edi+0xc]`. The frame is `and esp, -16` / `sub esp, 0x68` with the stack cookie at
`[esp+0x64]`, checked at `0x2fbad4` through `__security_check_cookie` (`0x72e4c`). The
caller `FUN_010dc710` builds the context on its own frame immediately before the call
(`0x2fc920`–`0x2fc944`): `[ebp-0x84c] = 0` (context `+0`), `movlpd [ebp-0x848], xmm0` with
`xmm0` zeroed (context `+4`..`+0xb`), and `[ebp-0x840] = &the block-file handle` (context
`+0xc`); it then pushes `&context` and calls this body with `ECX` still the mesh object.

**The write primitive (pinned).** All 43 data writes go through `FUN_00e7ca7f`
(`0x9ca7f`, 9 bytes), which is a transparent thunk: `push ebp; mov ebp, esp; pop ebp; jmp
0xe7c479`. The target `FUN_00e7c479` (`0x9c479`, 82 bytes) calls `0x110f2d0` with
`ECX = &block file + 0x54` and the arguments `(src, size, 1)`, compares the returned count
with `size`, and on a short transfer loads the assert record with the source path
`e:\bigboat\bz2\source\core\filesys\blockfile.cpp` (VA `0x11784d4`) at line `0xb3` and
formats `Failed writing %d bytes to block file '%s'` (VA `0x1178530`); on success it adds
`size` to the running counter at `[block file+0x6c]`. The calls in this body are therefore
block-file **writes**: `ECX` the file, second argument the source buffer, third the byte
count. Nothing in the body reads from the file.

**Field order (all writes, in execution order).** The table below is the record layout this
body emits; the "site" column is the RVA of the `call 0xe7ca7f` that performs the write, and
`len` is the byte count pushed for it.

| # | field | address / source | `len` | site |
|---|---|---|---|---|
| 1 | name length | `u16` of `strlen(this+4)+1`, computed at `0x2fb47f` | 2 | `0x2fb4a2` |
| 2 | name bytes | `this+4`, including the terminating zero | `strlen+1` | `0x2fb4b4` |
| 3 | scalar | `this+0x30c` | 4 | `0x2fb4c5` |
| 4 | matrix | `this+0x2c0`, copied to `[esp+0x20]` by four `movups`/`movaps` first | `0x40` | `0x2fb504` |
| 5 | scalar | `this+0x300` | 4 | `0x2fb515` |
| 6 | scalar | `this+0x304` | 4 | `0x2fb526` |
| 7 | scalar | `this+0x308` | 4 | `0x2fb537` |
| 8 | reserved zero | the literal `0` stored to a stack slot | 4 | `0x2fb54e` |
| 9 | scalar (float) | `this+0x324`; the caller compares it with `0x11fd27c` to pick the `%s_%.2f.msh` name | 4 | `0x2fb55f` |
| 10 | flag bit 0 | `([this+0x328] & 1)`, widened to a dword | 4 | `0x2fb57b` |
| 11 | flag bit 1 | `([this+0x328] >> 1) & 1` | 4 | `0x2fb599` |
| 12 | flag bit 2 | `([this+0x328] >> 2) & 1` | 4 | `0x2fb5b8` |
| 13 | boolean | `([this+0x1c4] != 0)` via `cmp` / `setne` | 4 | `0x2fb5d6` |
| 14 | flag bit 4 | `([this+0x328] >> 4) & 1` | 4 | `0x2fb5f5` |
| 15 | nested array | `FUN_00e37de0(ctx, this+0x32c)` — a count and 0xc-byte records | — | `0x2fb602` |
| 16 | nested array | `FUN_00e37de0(ctx, this+0x33c)` | — | `0x2fb60f` |
| 17 | array | count `this+0x350`, elements 8 bytes from `[this+0x358]+8i` | 4 / 8 | `0x2fb620` / `0x2fb642` |
| 18 | array | count `this+0x360`, elements 4 bytes from `[this+0x368]+4i` | 4 / 4 | `0x2fb664` / `0x2fb68f` |
| 19 | array | count `this+0x380`, elements `0x14` bytes from `[this+0x388]+0x14i`, written as 2 + 6 + 6 + 6 | 4 | `0x2fb6b5` |
| 19a | └ record | `+0`, `+2`, `+8`, `+0xe` of each 0x14-byte record | 2,6,6,6 | `0x2fb6df`, `0x2fb6ed`, `0x2fb6fb`, `0x2fb709` |
| 20 | nested array | `FUN_00e37e30(ctx, this+0x38c)` — a count and records that reach their own objects | — | `0x2fb736` |
| 21 | array | count `this+0x3a0`, records `0x1c` bytes from `[this+0x3a8]+0x1ci` | 4 | `0x2fb74b` |
| 21a | └ inner | inner count at the record's `+0`, then per `j` a 4-byte word at `+0xc+4j` and a 2-byte word at `+4+2j` | 4 / 2 | `0x2fb782`, `0x2fb79d`, `0x2fb7b2` |
| 22 | nested array | `FUN_00e37fd0(ctx, this+0x3b8)` | — | `0x2fb7e8` |
| 23 | array | count `this+0x3cc`, elements 2 bytes from `[this+0x3d4]+2i` | 4 / 2 | `0x2fb7f9` / `0x2fb81f` |
| 24 | array | count `this+0x3dc`, elements `0x10` bytes from `[this+0x3e4]+0x10i` | 4 / 0x10 | `0x2fb841` / `0x2fb86e` |
| 25 | array | count `this+0x2ac`, elements `0x40` bytes from `[this+0x2b4]+0x40i` | 4 / 0x40 | `0x2fb89b` / `0x2fb8ce` |
| 26 | nested array | `FUN_00e37d50(ctx, this+0x298)` | — | `0x2fb8f7` |
| 27 | optional handle | gate byte `this+0x288`; the value `this+0x290` when it is non-zero, else a literal `0` | 4 | `0x2fb91d` |
| 28 | anim tree | in-order walk of `[this+0x28c]` (see below) | — | `0x2fb922`–`0x2fba9e` |
| 29 | inherited record | `FUN_010dbae0(ECX = ctx, EDX = this)`; writes tag `0xf18f2bde` then the record at `this+0x3ac` | — | `0x2fbaa4` |
| 30 | inherited record | `FUN_010dab10(ECX = this, ctx)` — see below | — | `0x2fbaae` |
| 31 | trailer | the literal `0xe3bb47f1` | 4 | `0x2fbac5` |
| 32 | return | `mov al, 1` at `0x2fbace`, then the cookie check and `ret 4` | — | — |

**Flag grouping.** The `+0x328` dword is not written whole: bits 0, 1, 2 and 4 leave as four
separate dwords (`and`/`shr`+`and` before each write), and bits 3, 5, 6, 7 stay in the
object. The constructor masks the low byte of the dword twice — `and [edi+0x328],
0xffffff1f` at `0x10cf3e4` and `and [edi+0x328], 0xffffffe0` at `0x10cf431` — so no bit of
it survives construction uninitialised and the four serialised bits are cleared by the
constructor itself.

**The four nested array writers (pinned by their own bodies).** Each takes the context in
`ECX` and the member address in `EDX`, and reloads `[ctx+0xc]` for every write, so they
target the same block file:

| procedure | body | shape written |
|---|---|---|
| `FUN_00e37de0` (`0x57de0`, 76 B) | count at `[edx+4]`, then `count` × `0xc` bytes from `[edx+0xc]` | used for `this+0x32c` and `this+0x33c`, whose constructors install `Array4<Vector, 4>` vtables (`0x11d1050`) |
| `FUN_00e37d50` (`0x57d50`, 131 B) | count at `[edx+4]`, then per record 4 bytes at `+0x1c`, 4 at `+0x20`, `0x10` at `+0`, `0xc` at `+0x10` | used for the `Array<AnimKey, 11>` member at `+0x298` and for the anim-list payload at `+0x2c` |
| `FUN_00e37e30` (`0x57e30`, 411 B) | count at `[edx+4]`, then per record 4 bytes at `+4`, `+8`, `+0xc`, and a pointer at `+0`; when that object exists and its byte `+0x214` is non-zero it writes the tag `0x9709513e` and calls `FUN_010b9c70(ctx, obj)` | used for the `Array<BuckyDesc, ?>` member at `+0x38c` (vtable `0x11d1088`) |
| `FUN_00e37fd0` (`0x57fd0`, 449 B) | count at `[edx+4]`, then per record a u16 from `+0xa`, a u16 from `+0`, a dword from `+4`, a u16 from `+8`, each widened to a dword, and the chain at `+0xc` | used for the `Array<VertGroup, ?>` member at `+0x3b8` (vtable `0x11a2d4c`) |

The member-type names in this table are the RTTI of the vtables the `MeshRoot` constructor
stores at those bases, not names recovered from this body.

**The anim tree walk (`0x2fb922`–`0x2fba9e`).** The root is `[this+0x28c]`, inside the
`NBinTree<AnimList, unsigned long>` sub-object whose vtable `0x11d1048` the constructor
installs at `+0x284`. The walk is in-order over nodes shaped `{ payload +4; left +8;
right +0xc; parent +0x10 }` — `0x2fb937` and `0x2fba65` descend by `+8`, `0x2fba58` ascends
by `+0xc`, and `0x2fba80` follows `+0x10` while testing `[esi+8] == eax` — and for each
node's payload (non-null, `0x2fb940`) it writes:

| field | source in the payload | `len` | site |
|---|---|---|---|
| name length + bytes | `payload+0x44`, same `u16`-length + bytes shape as the root name | 2 / n | `0x2fb980` / `0x2fb992` |
| scalar | `payload+0x3c` | 4 | `0x2fb9ac` |
| scalar | `payload+0x24` | 4 | `0x2fb9be` |
| scalar | `payload+0x28` | 4 | `0x2fb9d0` |
| nested array | `FUN_00e37d50(ctx, payload+0x2c)` | — | `0x2fb9de` |
| scalar | `payload+0xc` | 4 | `0x2fb9f8` |
| chain | list at `payload+4`, each node holding an object serialised as 4 bytes at `obj+0x18`, 4 at `obj+4`, then `FUN_00e37d50(ctx, obj+8)` | 4 / 4 | `0x2fba21`, `0x2fba33`, `0x2fba41` |

The chain loop advances through `[node+4]` (`0x10dba4c`) and stops when the node or its
object pointer is null (`0x2fba0c`, `0x2fba16`).

**The two tail calls (pinned).**

`FUN_010dbae0` (`0x2fbae0`, 487 bytes) receives the context in `ECX` and the `MeshRoot` in
`EDX` (the swap is at `0x2fba9e`–`0x2fbaa4`) and writes one tagged record: the literal
`0xf18f2bde` (`0x10dbb36`), then the sub-object at `this+0x3ac` — its count dword, the
dwords at `+4`, `+8`, `+0xc`, a computed `u16` sum at `+0x10`, and per record (`0x14`
stride from `[this+0x3ac+0x10]`) a `u16`-driven element loop. Its own writes use
`[esi+0xc]` where `ESI` is the context, the same block file.

`FUN_010dab10` (`0x2fab10`, 562 bytes) receives the `MeshRoot` in `ECX` and the context as
its stack argument, and is the writer of the inherited half of the layout: the same inline
name at `+4` (so that name is emitted twice in one serialisation), the dword at `+0x1cc`,
the dword at `+0x1c4`, the dword at `+0x150`, the `0x40` bytes at `+0x50`, the arrays at
`+0x1d0`, `+0x1e0` (through `FUN_00e37fd0`), `+0x1f0`, `+0x210`, `+0x220`, `+0x1f4`, and
then a hierarchy walk: the object at `this+0xf4` is recursed into with the same routine
after a virtual predicate at vtable slot offset `0x44` (`0x10dacb9`–`0x10dacbe`) passes,
bracketed by the tags `0xf74c51ee` (`0x10daccd`) and `0xa93eb864` (`0x10dacee`), and the
object at `this+0xf8` continues the same loop after that predicate passes, behind the tag
`0xb8990880` (`0x10dad18`, `jmp 0x10dab28`). Its recursion site `0x2face0` is the only one
of its two callers that is not this body.

**Callers (pinned).** One direct call site reaches this body:

| site | owner | what the caller is |
|---|---|---|
| `0x2fc944` | `FUN_010dc710` (`0x2fc710`, 692 bytes), contracted by `CORE-MESH-LOAD.md` | The `.msh` block writer. It rejects the call behind the global byte gate `0x13dc3e4`, builds a `0x208`-byte path through the import thunks `0x1133720`/`0x11335f0`, formats `%s_%.2f.msh` or `%s.msh` from `[this+0x324]` against `0x11fd27c`, zeroes and constructs a `0x178`-byte block file (`0xe7c536`) and opens it with mode `0` (`0xe7c5e1`, `0x2fc860`), walks the literal `MeshRoot 1.0` byte by byte through the table at `0x11821c0` with a running dword, passes the inverted key to `0xe7c886` (`0x2fc911`), and only then builds the context and calls this body (`ECX` = the mesh object, one argument) |

**Callees (pinned).** Eight distinct targets: the write thunk `FUN_00e7ca7f` at 43 sites
and the four nested array writers above, the two inherited-record writers
`FUN_010dbae0` and `FUN_010dab10`, and `__security_check_cookie` (`0x72e4c`). No call is
indirect and no target is a vtable entry; all eight were resolved by direct immediate. The
census records 32 conditional jumps, 5 direct jumps and 1 return, all internal to the row.

**What the bytes do not settle.** The page names the writer and its class from the RTTI of
the constructor's vtables; no symbol names this method, and the sub-object types are the
constructor's own vtable stores, read through those RTTI records, not declared field types.
The meanings of the individual scalars (`+0x300`, `+0x304`, `+0x308`, `+0x30c`, `+0x324`,
`+0x1c4`) and of the four serialised `+0x328` bits are not recovered: only their widths,
their read order and the fact that `+0x324` selects the mesh file-name form through the
caller are observed. The `0x40` bytes at `+0x2c0` and the `+0x50` bytes the tail writer
emits are treated as matrices from their width and the constructor's `1.0` diagonal stores,
not from a type. The two tags `0xf74c51ee` and `0xa93eb864` around the `+0xf4` recursion and
the tag `0xb8990880` before the `+0xf8` continuation are recorded as literals; which section
boundaries they mark is not established here. The virtual predicate at vtable slot offset
`0x44` that gates both chain edges is called but not entered, so its condition is unknown.
No procedure was executed: every claim is a static reading of the capture at the SHA-256
stated at the top.

## Bound addresses

Entries below are RVAs for code and VAs for data.

| address | role |
|---|---|
| `0x2fb460` | entry (VA `0x10db460`); `ECX` = the `MeshRoot`, copied to `ESI` at `0x2fb475` |
| `0x2fb47f`–`0x2fb4b4` | inline name at `+4`: `strlen` loop, `u16` length write, name bytes write |
| `0x2fb4c5` | scalar `+0x30c` |
| `0x2fb4ca`–`0x2fb504` | `0x40`-byte block at `+0x2c0` copied to `[esp+0x20]` and written |
| `0x2fb515`, `0x2fb526`, `0x2fb537` | scalars `+0x300`, `+0x304`, `+0x308` |
| `0x2fb54e` | reserved zero dword |
| `0x2fb55f` | float `+0x324` (the caller's file-name selector) |
| `0x2fb57b`, `0x2fb599`, `0x2fb5b8`, `0x2fb5f5` | flag bits 0, 1, 2 and 4 of `+0x328` |
| `0x2fb5d6` | boolean `[+0x1c4] != 0` |
| `0x2fb602`, `0x2fb60f` | `FUN_00e37de0(ctx, +0x32c)` and `(ctx, +0x33c)` |
| `0x2fb620`–`0x2fb642` | array `+0x350`, elements 8 bytes |
| `0x2fb664`–`0x2fb68f` | array `+0x360`, elements 4 bytes |
| `0x2fb6b5`–`0x2fb709` | array `+0x380`, 0x14-byte records written 2+6+6+6 |
| `0x2fb736` | `FUN_00e37e30(ctx, +0x38c)` |
| `0x2fb74b`–`0x2fb7b2` | array `+0x3a0`, 0x1c-byte records with an inner 4-byte/2-byte pair |
| `0x2fb7e8` | `FUN_00e37fd0(ctx, +0x3b8)` |
| `0x2fb7f9`–`0x2fb81f` | array `+0x3cc`, elements 2 bytes |
| `0x2fb841`–`0x2fb86e` | array `+0x3dc`, elements 0x10 bytes |
| `0x2fb89b`–`0x2fb8ce` | array `+0x2ac`, elements 0x40 bytes |
| `0x2fb8f7` | `FUN_00e37d50(ctx, +0x298)` |
| `0x2fb91d` | optional handle: gate `+0x288`, value `+0x290` else zero |
| `0x2fb922`–`0x2fba9e` | in-order walk of the `NBinTree<AnimList, unsigned long>` rooted at `[this+0x28c]` |
| `0x2fbaa4` | `FUN_010dbae0(ECX = ctx, EDX = this)`, tag `0xf18f2bde` |
| `0x2fbaae` | `FUN_010dab10(ECX = this, ctx)`, the inherited-half writer |
| `0x2fbac5` | trailer literal `0xe3bb47f1` |
| `0x2fbace` | `mov al, 1` (return value) |
| `0x2fbadc` | `ret 4` (row end; `0x2fbadf` is an `int3` pad, next row `0x2fbae0`) |
| `0x2fc944` | caller site inside `FUN_010dc710` |
| `0x2fc710` | caller `FUN_010dc710`, the `.msh` block writer (`CORE-MESH-LOAD.md`) |
| `0x2ef0f0` | `MeshRoot` constructor `FUN_010cf0f0` (installs vtable `0x11d1098`) |
| `0x20306` | `Mesh` constructor `FUN_00e00306` (installs vtable `0x11a2cb4`) |
| `0x2b6e10` | `FamilyNode` constructor `FUN_01096e10` (installs vtable `0x11cc1d4`) |
| `0x9ca7f` | write thunk `FUN_00e7ca7f` (43 sites), `jmp 0x9c479` |
| `0x9c479` | `FUN_00e7c479`, the block-file write wrapper (`blockfile.cpp`) |
| `0x57d50`, `0x57de0`, `0x57e30`, `0x57fd0` | `FUN_00e37d50`, `FUN_00e37de0`, `FUN_00e37e30`, `FUN_00e37fd0` |
| `0x2fbae0`, `0x2fab10` | `FUN_010dbae0`, `FUN_010dab10`, the two inherited-record writers |
| `0x72e4c` | `__security_check_cookie` |
| `0x11d1098` | `MeshRoot` vtable (`.?AVMeshRoot@@`) |
| `0x11a2cb4` | `Mesh` vtable (`.?AVMesh@@`) |
| `0x11cc1d4` | `FamilyNode` vtable (`.?AVFamilyNode@@`) |
| `0x11d1048` | `NBinTree<AnimList, unsigned long>` vtable (`+0x284`) |
| `0x11993e8` | `Array<AnimKey, 11>` vtable (`+0x298`) |
| `0x11d1058` | `Array<Matrix, 4>` vtable (`+0x2a8`) |
| `0x11d1050` | `Array4<Vector, 4>` vtable (`+0x32c`, `+0x33c`) |
| `0x11d1060` | `Array4<UVPair, 4>` vtable (`+0x34c`) |
| `0x11a2d3c` | `Array4<Color, 4>` vtable (`+0x35c`) |
| `0x11d1070` | `Array<FaceObj, ?>` vtable (`+0x37c`) |
| `0x11d1088` | `Array<BuckyDesc, ?>` vtable (`+0x38c`) |
| `0x11d1080` | `Array<VertIndex, ?>` vtable (`+0x39c`) |
| `0x11a2d4c` | `Array<VertGroup, ?>` vtable (`+0x3b8`) |
| `0x11a2d54` | `Array4<G, 4>` vtable (`+0x3c8`) |
| `0x11d1040` | `Array<Plane, ?>` vtable (`+0x3d8`) |
| `0x11d1090` | `Array<MeshRoot*, 11>` vtable (`+0x3e8`) |
| `0x11784d4` | source path `e:\bigboat\bz2\source\core\filesys\blockfile.cpp` |
| `0x1178530` | format `Failed writing %d bytes to block file '%s'` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-91 --rva 0x2fb460
python tools/coverage_ledger.py
```
