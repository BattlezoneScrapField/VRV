# EntityClass two-argument constructor — template copy, ODF load and animation binding: `0x1f1fec`

The [coverage ledger](COVERAGE.md) ranks this body in its gap: it carries no `__FILE__`
literal of its own and no module-binding string, so attribution does not place it and its
evidence is numeric. The class it belongs to is fixed by the vtable head it installs, and the
class's *own* string block names the source. It is the `EntityClass` constructor that takes a
source `EntityClass` record plus an ODF file name: it copies the source's cached fields,
allocates two lazily created singleton word sets, resolves the ODF through the database,
binds the two cockpit/entity animation sets and then copies or rebuilds the bounding-box and
origin fields.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x1f1fec.txt` (422 lines),
census record at `evidence/deep/coverage/scout-t73-0x1f1fec.json`.
Regenerate both with `python evidence/deep/coverage/scout-t73-capture.py`.

<!-- procedure-contracts: 0x1f1fec -->

## Contract

#### `0x1f1fec` — EntityClass source-and-ODF constructor (1,731 bytes)

Inventory name `FUN_00fd1fec`; body SHA-256
`be9c7bab9970fd5058fd247ce4fe75c588ca8f92b165bd7e63596f8a2015ce3c`;
422 decoded instructions over 1,731 bytes (every byte decodes — no undecoded remainder);
44 `call` instructions, 42 of them direct over 22 distinct targets and 2 indirect; 22
conditional jumps, 5 direct jumps, one bare `ret 8`. No string operand in the body and 12
static data references. The frame begins `push 0x1a4` and then calls `__EH_prolog3_GS`
(`0xe53a29`) at `0x1f1ff6`, so the body carries a C++ exception frame and unwinds through
`FUN_00e539d3` (`0x1f26a7`) before the single `ret 8`.

**Owning class (pinned).** The body writes the vtable head `0x11b6f94` to `[ebx]` at
`0x1f200f`. The Complete Object Locator one dword before that head, at `0x1208de4`, points at
TypeDescriptor `0x125a1c0`, whose decorated name is `.?AVEntityClass@@`; its Class Hierarchy
Descriptor (`0x1200ba0`) records **one** base-class entry and that entry resolves back to
`.?AVEntityClass@@` itself — the isolated-hierarchy shape of a class that derives from
nothing. The class's own string block carries the file literal
`e:\bigboat\bz2\source\obj76\entityclass.cpp` at `0x11b6dc4`. Three bodies write the same vtable
head: `0x1f1ced` (a sibling constructor) and `0x1f1fd4` (the default constructor) install it
too, so all three are `EntityClass` constructors and this body is the two-argument overload.

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the object under
construction, saved to `EBX` at `0x1f1ffb`. Two stack arguments popped by `ret 8`: `[ebp + 8]`
is the source `EntityClass` record (saved to `ESI` at `0x1f1ffd`, and to `[ebp-0x19c]` at
`0x1f201e`), and `[ebp + 0xc]` is the ODF file-name pointer, kept on the frame at
`[ebp-0x198]` (`0x1f2009`) for the sprintf at `0x1f21f2`. The source's cached scalars are
copied field by field (`[esi+0x18]`, `[esi+0x20]`, `[esi+0x188]`, `[edi+0xb0]`, `[edi+0x178]`
into the matching object slots), and the class is a plain member function, not a virtual
entry: no dword anywhere in the image equals this body's VA, so it is no vtable slot.

**Lazy singletons (pinned).** `0x1f2061`–`0x1f20df`. Two globals `0x12a23d0` and `0x12a23d4`
are created on first use. Each is a null-check (`cmp dword ptr [0x12a23d0], 0` / `jne`) that,
when zero, calls the allocator `FUN_00e52e5d(0x20)` (`0x1f206c`, `0x1f20aa`), zeroes the
0x20 bytes with eight `rep stosd`, runs `FUN_00deb467(constructor)` and stores the result with
`FUN_00e0f919`. A third global `0x12a23b9` is a byte read at `0x1f20e0` and copied into
`[ebx+0x600]` at `0x1f20f4`.

**Object initialisation (pinned).** `0x1f20e5`–`0x1f21a0`. `[ebx+0x10]` is zeroed, `[ebx+0x18]`
receives the source's `[edi+0x18]` and `[ebx+0x20]` the source's `[edi+0x20]`; the byte at
`[edi+0x178]` is copied to `[ebx+0x178]`. `[ebx+0x28]` is a char buffer filled by an indirect
call through the IAT slot `0x1133958` (`call dword ptr [0x1133958]` at `0x1f2165`) and then
`FUN_0110dd81` (`0x1f216e`); its result is stored to `[ebx+0x1c]` and `[ebx+0x24]`. The six
dwords `[ebx+0x1a4]`, `[ebx+0x1a8]`, `[ebx+0x1b0]`, `[ebx+0x1b4]`, `[ebx+0x19c]`, `[ebx+0x1b8]`,
`[ebx+0x198]`, `[ebx+0x1a0]`, `[ebx+0x1ac]` are all cleared. `FUN_00e0fa8f`
(`0x1f219c`, `0x1f21e1`) and `FUN_00dedb5b` (`0x1f21b5`) run a keyed lookup that compares
`[eax]` against the source's handle `[ecx+4]`; a match plus `FUN_00fb094d` (`0x1f21e6`,
returning a flag `al`) enters the ODF path.

**ODF load and naming (pinned).** `0x1f21ef`–`0x1f22d3`. When the lookup matched, the source's
class id `[ebx+0x18]` is tested: `dec eax` then `cmp eax, 0xd` and `ja`, so ids `1..14` take the
`0x11b6b78` `UHOH: MP late-loading "%s.odf"…` warning string and every other id the
`0x11b6bf8` non-Gameobject variant; `FUN_00dee692` formats it and `FUN_00ff7b9b` reports it as
an error. `FUN_00dec1e0` (`0x1f2245`) then formats `"%s.odf"` (`0x118d800`) from the ODF name
plus the object's name buffer `[ebx+0x28]` into `[ebp-0x94]`; a length scan compares the
result against `0x3e` and, when over, `FUN_00ff7b9b` reports
`ERROR: ENTITY "%s" is longer than safe max of %d characters` (`0x11b6c98`). The name is
copied into `[ebx+0x68]` through the IAT slot and `FUN_0110dd81` stores the result to
`[ebx+0xac]`; the object name buffer resolves to `[ebx+0xa8]`.

**Animation binding (pinned).** `0x1f22b3`–`0x1f246b`. Two calls to `FUN_00fd1887` — itself an
`EntityClass` sibling that cites the same `entityclass.cpp` literal — bind the animation sets:
the entity pair with keys `0xa87a9d0f`/`0xa23aa56`/`0xc939d9b6`/`0xe38dff56` and the name
literals `animFile%d` (`0x11b6cd4`) and `animName%d` (`0x11b6ce0`) at
`0x1f22df`, storing to `[ebx+0x19c]`; and the cockpit pair with `0xb64e05a2`/`0xf5648aef`/
`0x491301c4` and `animFileCockpit%d` (`0x11b6cec`) and `animNameCockpit%d` (`0x11b6d00`) at
`0x1f23e2`, storing to `[ebx+0x1b8]`. When the first lookup returned non-null the body adds
`0x2c0` to it and calls `FUN_00df9b5c` (`0x1f22fe`) to install it; otherwise it copies the
source's `+0xb8` triple via `FUN_00dfd372` (`0x1f23a2`) and its `+0xd0` via `FUN_00df9b5c`
(`0x1f23b4`). Either way the body builds a bounding box: `[ebx+0xb8]`/`[ebx+0xbc]`/`[ebx+0xc0]`
are `[ebx+0x100]−[ebx+0x110]` and the matching y/z differences, and `[ebx+0xc4]`/`[ebx+0xc8]`/
`[ebx+0xcc]` are the sums, with `FUN_00df9b5c` re-installing the triple.

**Conditional fields and error paths (pinned).** `0x1f23e7`–`0x1f26a5`. `FUN_00f4b037` reads
the object's flag bytes and a cockpit mask (`0x3273711b`, `0xb80d2258`) into `[ebx+0xb5]` and
`[ebx+0xb4]`; `FUN_00f4ac31` (`0x1f246b`, `0x1f2546`) fills a 0x40-byte scratch string.
When `[ebx+0x19c]` is non-null, its `+0x328` flag byte lacks `0x10`, and the scratch string is
non-empty, the body looks up a second instance with `FUN_010cb1eb` (`0x1f24a8`, `0x1f256e`,
passing `[eax+0x324]` in `xmm3`) and reads two floats with `FUN_00f4b0a5` (`0x1f2505`,
`0x1f2527`, `0x1f25f0`, `0x1f2615`) using the fixed float bit patterns `0x40000000` (2.0),
`0x447a0000` (1000.0), `0x3f800000` (1.0) and `0x44fa0000` (2000.0). If that second lookup is
null the body reports
`ERROR: '%s' has [EntityClass]::geometryName == [LOD1]::geometryName that. MUST fix!`
(`0x11b6d18`, `0x1f25a9`); if the first is non-null but the second null it reports the `[LOD2]`
variant (`0x11b6d70`, `0x1f25c5`). The two duplicate-geometry floats are then scaled: `0x1f262e`
multiplies `[ebx+0x1a4]` by `0.9` (`0x11fd250`) when the stored value exceeds it, and `0x1f2647`
multiplies `[ebx+0x1a8]` by `1.1` (`0x11fd2a0`). When the first animation lookup instead
returned null, the fallback at `0x1f2655` copies the source's `+0x18c`-guarded block
(`[edi+0x1a0]`…`[edi+0x1b4]`) straight into the object. The body returns `EBX` (the constructed
object) in `EAX` at `0x1f26a5` before the unwind helper and `ret 8`.

**What the bytes do not settle.** Five direct callers reach this body (`0xf37a45+0x3b`,
`0xfd17da+0x51`, `0xfe4d32+0x1f`, `0x1018fbc+0x2b`, `0x102264c+0x18`), but no symbol names
them, so the "clone from a source EntityClass" reading comes from the copied field offsets, not
from a naming table. The two globals `0x12a23d0` and `0x12a23d4` are consumed here as
lazily created keyed sets, not defined; their element type is not established by these bytes.
The IAT slot `0x1133958` is called indirectly twice and its import name is not resolved in this
capture. The keys `0x3273711b`, `0xb80d2258`, `0xa87a9d0f`, `0xa23aa56`, `0xc939d9b6`,
`0xe38dff56`, `0xb64e05a2`, `0xf5648aef`, `0x491301c4`, `0xbfa39551` and `0xf049d69d` are
opaque 32-bit hashes passed to the animation/property lookups; the bytes do not say what they
hash. The class-id range `1..14` is read as "GameObject" only from the branch that selects the
two warning strings.

## Bound addresses

| VA | role |
|---|---|
| `0xfd1fec` | entry (`ECX` = object, `[ebp+8]` = source EntityClass, `[ebp+0xc]` = ODF name) |
| `0xfd1ff6` | `__EH_prolog3_GS` — C++ exception frame |
| `0xfd200f` | `mov [ebx], 0x11b6f94` — installs the EntityClass vtable head |
| `0xfd2061`–`0xfd20df` | lazy singleton creation for globals `0x12a23d0`/`0x12a23d4` |
| `0xfd20e5`–`0xfd21a0` | field copy from the source record and object zeroing |
| `0xfd2165` | indirect call through the IAT slot `0x1133958` (name buffer) |
| `0xfd219c`, `0xfd21e1` | `FUN_00e0fa8f` — keyed set lookup |
| `0xfd21b5` | `FUN_00dedb5b` — set comparison |
| `0xfd21e6` | `FUN_00fb094d` — ODF-path flag |
| `0xfd2204`, `0xfd220b` | the `1..14` class-id test and the two LD-warning strings |
| `0xfd2245` | `FUN_00dec1e0` — `"%s.odf"` format |
| `0xfd226d` | `ERROR: ENTITY "%s" is longer than safe max…` message |
| `0xfd22df`, `0xfd23e2` | `FUN_00fd1887` — entity/cockpit animation binding |
| `0xfd2303`–`0xfd238b` | bounding-box min/max rebuild into `+0xb8`…`+0xcc` |
| `0xfd2395`, `0xfd23a2`, `0xfd23b4` | fallback copy of the source's `+0xb8`/`+0xd0` |
| `0xfd246b`, `0xfd2546` | `FUN_00f4ac31` — 0x40-byte scratch string |
| `0xfd24a8`, `0xfd256e` | `FUN_010cb1eb` — second-instance lookup |
| `0xfd2505`, `0xfd2527` | `FUN_00f4b0a5` — float property reads (2.0 / 1000.0) |
| `0xfd25a9`, `0xfd25c5` | LOD1 / LOD2 duplicate-geometry error reports |
| `0xfd262e`, `0xfd2647` | `0.9` / `1.1` scaling of `[ebx+0x1a4]` / `[ebx+0x1a8]` |
| `0xfd2655`–`0xfd269f` | fallback copy of the source's `+0x1a0`…`+0x1b4` block |
| `0xfd26a5`, `0xfd26a7` | return `EBX`, unwind via `FUN_00e539d3`, `ret 8` |
| `0x11b6f94` | vtable head installed (COL `0x1208de4` → `.?AVEntityClass@@`) |
| `0x1f1ced`, `0x1f1fd4` | the two sibling constructors that install the same head |
| `0x11b6dc4` | `e:\bigboat\bz2\source\obj76\entityclass.cpp` (the class's own literal) |
| `0x11b6b78`, `0x11b6bf8` | `UHOH: MP late-loading "%s.odf"…` / non-Gameobject variant |
| `0x118d800` | `"%s.odf"` |
| `0x11b6c98` | `ERROR: ENTITY "%s" is longer than safe max of %d characters` |
| `0x11b6cd4`, `0x11b6ce0`, `0x11b6cec`, `0x11b6d00` | `animFile%d`, `animName%d`, `animFileCockpit%d`, `animNameCockpit%d` |
| `0x11b6d18`, `0x11b6d70` | LOD1 / LOD2 `[EntityClass]::geometryName` errors |
| `0x11fd250`, `0x11fd2a0` | `0.9` / `1.1` (duplicate-geometry scale) |
| `0x12a23d0`, `0x12a23d4`, `0x12a23b9` | the two lazy singletons and the copied byte |
| `0x1133958` | IAT slot of the two indirect calls |

## Regenerate

```
python evidence/deep/coverage/scout-t73-capture.py
python tools/coverage_ledger.py
```
