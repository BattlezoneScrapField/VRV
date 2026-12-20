> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1ce188`
> Historical page: `STATUS-OVERLAY-TEXT-0x1ce188.md`
> Historical page SHA-256: `2a965744101fca09cd9e9b5a97a795ce20c3fa5527845594cad0864345b72552`
> Revision ticket: T-610

# Status overlay text composer: `0x1ce188`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because its only string literals are
formats rather than `__FILE__`/module bindings, so attribution does not place it. It is the
**debug/status overlay text composer**: it takes one record pointer, reads a fixed set of fields off
it, resolves a texture stem and writes it to the overlay receiver, and emits a multi-line text block
through three engine text objects --- a header with the resource name, a per-slot listing of up to 16
entries, a `%s %d %s` / `%s 250+ %s` counter line, a `TPS: %d` line, one line per element of a
`0x18`-byte-stride vector, and a closing block of three field lines.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `83026e86be74a69dea9979c916ef30b829f3f06f5f4ace6dfe6655b0bd31440f`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x1ce188.txt` (542 lines),
census record at `evidence/deep/coverage/scout-t71-0x1ce188.json`.
Regenerate both with `python evidence/deep/coverage/scout-t71-capture.py`.

<!-- procedure-contracts: 0x1ce188 -->

## Contract

#### `0x1ce188` --- status overlay text composer (1,794 bytes)

Inventory name `FUN_00fae188`; body SHA-256 recorded in the census JSON; 542 decoded instructions
over 1,794 bytes (every byte decodes --- no undecoded remainder); 55 direct calls, 5 indirect calls,
35 conditional jumps, 7 direct jumps, one `ret`. Five string literals and 11 data references: the
string set is all formatting, which is why attribution never placed it.

**Calling convention (pinned).** `__EH_prolog3_GS` with `push 0x3b4` / `mov eax, 0x11245e0`
(`0x1ce188`--`0x1ce192`): the frame is `0x3b4` bytes plus SEH. The body reads exactly one argument,
`[ebp+0x14]` at `0x1ce1a8` --- the record pointer, saved to `[ebp-0x3b4]`. The caller passes three
zero dwords in the three lower slots (`push eax` / `sub esp, 0xc`, see `FUN_00fae072` below), and
the body never reads them, so this page binds `[ebp+0x14]` and does not claim semantics for the
others.

**Record fields read (pinned).** `[+0xf5]` byte (entry count, `0x1ce1e7`), `[+0x50]` a `std::string`
with its capacity at `[+0x64]` (`0x1ce24d`: `cmp dword [esi+0x64], 0x10` / `lea ecx,[esi+0x50]` /
`jb` / `mov ecx,[esi+0x50]`), `[+0xa4]` and `[+0xa8]` dwords, `[+0xc4]` word (TPS, `0x1ce537`),
`[+0xc6]` word (rendered in the close, `0x1ce7f6`), `[+0xd5]` byte (mode selector, `0x1ce4b9`),
`[+0x9c]` dword (a frame/time counter compared against `0xfa`, `0x1ce4c0`), `[+0xd0]` a
`std::string` appended verbatim (`0x1ce431`), `[+0xdc]` a container copied to a local at `0x1ce577`,
and `[+0x68]` a `std::string` reached by `add esi, 0x68` at `0x1ce839` and then read through the
`cmp dword [esi+0x14], 0x10` / `mov esi,[esi]` small-buffer test. The record's `+0xac` string is
read only inside the accessor `FUN_00fc8600` (`lea eax,[ecx+0xac]`), never as a displacement in
this body. Every displacement claimed above is verified present in the retained disassembly by the
capture script.

**Text primitives (pinned).** The body does not own the text buffer. It drives three text objects,
one per output block, each loaded once from a global and passed in `ECX`:

| global | register | block | prepared at | appended at |
|---|---|---|---|---|
| `0x129a9b8` | `eax`, then `edi` | per-slot listing | `0x1ce1e2` | `0x1ce233` |
| `0x129a9bc` | `ebx` | header name, counter, TPS, vector, three field lines | `0x1ce3c0` | `0x1ce42c`--`0x1ce827` |
| `0x129a9b0` | `eax`, saved to `[ebp-0x3bc]`, reloaded at `0x1ce82c` | the trailing `[+0x68]` name | `0x1ce834` | `0x1ce85e` |

`FUN_010f8e53` is called once per object (`0x1ce1e2`, `0x1ce3c0`, `0x1ce834`) and *prepares* it: its
body calls `FUN_0110fff16`, `FUN_010f862f`, then `FUN_01113987(this+0x3e0, 0)` and
`FUN_01113987(this+0x3d0, 0)` (`0x318e56`--`0x318e77`), clearing two internal containers. There is
no matching "end" call and no pairing in this body, so the primitive is read here as a per-object
reset, not as an opened/closed batch.

`0x129a990` is **not** a text object: it is the overlay receiver loaded into `edi` at `0x1ce1a2`,
guarded by `test edi, edi` at `0x1ce351`, written at `[edi+0x190]`, and called through its vtable
(`[edi]` then `[eax+0x38]` / `[eax+0x34]`). After the slot listing `edi` is reassigned to the scratch
buffer (`0x1ce404`).

`FUN_010f8707` takes the text object in `ECX` and one line described by four stack words ---
`push len`, `push 0`, `push len`, `push str` (see `0x1ce420`--`0x1ce42c`); there is no fifth
argument and no `push 1` at any append site (all three `push 1` occurrences are the virtual calls).
`FUN_010f8e7e` appends an untranslated empty line to the same object (`push 0` / `push 0x1185e00`),
and `FUN_00df0844(dest, fmt, args...)` is `_vsnprintf` into the shared `0x400`-byte scratch buffer
at `0x129aa60` (its own body pushes `0x400` as the cap and calls `0xdec819`).

Because the append primitive takes an explicit length, the body computes `strlen` inline before each
append: `lea <reg>,[<reg>+1]` / `mov al,[<reg>]` / `inc <reg>` / `test al,al` / `jne`, twelve times
(eleven from `ecx` at `0x1ce2b0`, `0x1ce358`, `0x1ce3d4`, `0x1ce414`, `0x1ce439`, `0x1ce488`,
`0x1ce51a`, `0x1ce553`, `0x1ce7a5`, `0x1ce7d9`, `0x1ce80f`; one from `edx` at `0x1ce846`).

**Header (pinned).** `0x1ce24d`--`0x1ce268` copies `[+0x50]` into the `0x100`-byte local
`[ebp-0x150]` with `strncpy(buf, src, 0x100)` (via `[0x1133958]`, the same `push -1` / `push src` /
`push 0x100` / `push buf` shape the other copies use), then compares the result byte-by-byte against
the string in `[0xb65ccbc]` (`0x1ce26e`--`0x1ce2a4`, an inline two-bytes-at-a-time `strcmp`). On
difference, the name's length is computed inline at `0x1ce2aa` and, if it is longer than four
characters (`cmp ecx, 4` / `jbe` at `0x1ce2bc`) the body appends the literal bytes `"in"` + `"f"` at
the tail (`mov word [ebp+ecx-0x153], 0x6e69` and `mov byte [ebp+ecx-0x151], 0x66`,
`0x1ce2c5`--`0x1ce2d1`) --- giving a name with an `"inf"` suffix.

It then calls `FUN_00f4a8b3(name)` (`0x1ce2df`), a lookup returning a bool. On success the body
hashes the name itself with `FUN_0110dd81` (`0x1ce2f1`, a byte-table hash: `movsx` /
`movzx table[...]` / `xor` / `shl edx,8` / `xor` table entry, `0x32dd93`--`0x32dda7`), keeps the
hash in `esi`, and issues two `FUN_00f4ac31(hash, ecx = 0x47cb37f2, edx = 0x47cb37f2, out, size, fmt)`
fetches: the first into `[ebp-0x50]` (size `0x40`, key `0xfa5e20b9`), the second into `[ebp-0x350]`
(size `0x200`, key `0x85d24508`) (`0x1ce2f8`--`0x1ce331`). `[ebp-0x50]` is the texture name tested at
`0x1ce355`; `[ebp-0x350]` is the header string tested at `0x1ce3c5`. The temporary is released
through `FUN_00f4a9f8` (`0x1ce345`).

**Texture name (pinned).** `0x1ce34a`--`0x1ce39c`: `test edi, edi` guards the whole block. If the
local `[ebp-0x50]` --- filled by the `FUN_00f4ac31` fetch above (dest `lea eax,[ebp-0x50]`, size
`0x40`, `0x1ce302`--`0x1ce30f`) --- is longer than one byte (`cmp ecx, 1` / `jbe`) and
`FUN_010a2100` accepts it, the body stores `FUN_010f5a69(name)` into `[edi+0x190]` and calls two
virtuals on the receiver (`[eax+0x38]` and `[eax+0x34]`, each with `push 1`), then sets
`[0xb673b0b] = 1`. On the empty/rejected path it resolves the literal `trans.png` (`0x1198f2c`)
the same way, calls only `[eax+0x38]`, and sets `[0xb673b0b] = 0`.
`FUN_010f5a69` copies its `ECX` string into a `0x100` local, cuts at `strrchr(buf, '.')` (`0x2e`
push, `[0x11335f0]`) and returns the stem --- so the value is a texture name being resolved to a
base name. The string is the one fetched through the hash lookup, not a record field.

**Slot listing (pinned).** `0x1ce1e7`--`0x1ce23f` loops `[+0xf5]` times, `ebx` from 0 to the count:
`FUN_00fc85c5(ecx = record, index)` returns the string of slot `index` (bounds-checked against
`0xf` with `imul eax,0x38` indexing, `0x1e85cb`--`0x1e85e0`), `FUN_00df0844` formats it with
`"%s"` (`0x1190f04`) into `0x129aa60`, and `FUN_010f8e7e` appends that buffer
(`push 0` / `push 0x129aa60`, `0x1ce229`--`0x1ce233`).

**Counter line (pinned).** `0x1ce4b9`--`0x1ce518`: `mov eax,[esi+0x9c]` is the counter,
`push [0xb65cec4]` is the trailing `%s` argument for every branch, and `cmp byte [esi+0xd5], 3`
selects the label pair. In the `== 3` branch (`0x1ce4cc`), `cmp eax, 0xfa` / `ja` picks the shape:
in range pushes `eax` then `[0xb65cec0]` and falls into `push 0x11af810` / `call 0xdf0844`; over
`0xfa` pushes `[0xb65cec0]` and jumps to the `push 0x11af81c` shape. The non-3 branch
(`0x1ce4e6`--`0x1ce504`) is the same with `[0xb65cec8]` in place of `[0xb65cec0]`. All the label and
format-pointer globals lie outside the mapped sections, so nothing about their values is readable
from the file: whether they hold text at all, and what text, is a runtime fact this page does not
settle.

**TPS line (pinned).** `0x1ce537`--`0x1ce56b`: when the word at `[+0xc4]` is non-zero, format
`"TPS: %d"` (`0x11af828`) with that word and append.

**Vector report (pinned).** `0x1ce570`--`0x1ce769`: `FUN_00df204d` copies `[+0xdc]` into the local
`[ebp-0x3a4]` (`lea eax,[esi+0xdc]` / `lea ecx,[ebp-0x3a4]` / `call`, `0x1ce577`--`0x1ce58b`); then
`FUN_00fea096` fills the local container `[ebp-0x35c]` from that copy with `push 0x3b`
(`0x1ce5bc`--`0x1ce5cb`), and `FUN_00df8787` destroys the `[ebp-0x368]` temporary. Then, before the
count is even computed, one line is appended to `ebx` from `0xb65d034` and the literal `":"`
(`0x11af830`): `FUN_00df6406(dest, [0xb65d034])` at `0x1ce5dd`--`0x1ce5e9`, then `strlen(":")` and
`FUN_00df6338(dest, ":", len)` at `0x1ce5f8`--`0x1ce607`, then `FUN_010f8707` at `0x1ce631`. The
element count is `([ebp-0x358] - [ebp-0x35c]) / 0x18` --- `mov eax,[ebp-0x358]` /
`mov ecx,[ebp-0x35c]` / `sub eax,ecx` / `push 0x18` / `pop edi` / `cdq` / `idiv edi`
(`0x1ce636`--`0x1ce648`) --- and the same divisor is reused for the `esi < count` loop test and the
`edi += 0x18` element step (`0x1ce74d`--`0x1ce769`). Each element emits one line: `FUN_00df8a7d(ecx, "0")` tests a flag
against `0x11870d8` (`0x1ce669`); when set, `FUN_00ffdb72` resolves `"cfg"` (`0x119758c`) with
`"stock"` (`0x11af834`) as the second argument (`0x1ce677`--`0x1ce681`), and `FUN_00ffdb72` itself
special-cases a `~` plus a one-character name and otherwise resolves through `FUN_00ffcf79`
(`0x21db77`--`0x21db8b`); when clear, `FUN_00feb477` / `FUN_00fea18e` supply the element text (a
registry lookup by name over a `0x70`-stride table, `0x20a196`--`0x20a1c2`). Each line is
`FUN_010f8707`-appended and the temporary string destroyed with `FUN_00df20ed`.
`[ebp-0x3a8]` is deliberately repurposed here as the `0x18` divisor, overwriting the saved text
object `edi`, so it is not a live register across this block.

**Close (pinned).** `0x1ce775`--`0x1ce889`: `FUN_010f8e7e` appends a separator line to `ebx`, then
three `FUN_00df0844` + `FUN_010f8707` pairs render `[+0xa4]` (`0x1ce789`), `[+0xa8]` (`0x1ce7c2`)
and the word `[+0xc6]` (`0x1ce7f6`) through the runtime format pointers in `[0xb65ccc0]`,
`[0xb65ccc4]` and `[0xb65ce40]`, each temporary destroyed with `FUN_00df20ed`. Then `ebx` is
reloaded from `[ebp-0x3bc]` (`0x1ce82c`, = `0x129a9b0`), that object is reset by `FUN_010f8e53`
(`0x1ce834`), the `[+0x68]` name is appended to it (`0x1ce839`--`0x1ce85e`), the two remaining
container temporaries are destroyed with `FUN_00df20ed`, and the frame unwinds through
`FUN_00e539d3` (`__EH_epilog3`).

**Caller (pinned).** The single caller is `FUN_00fae072` (`0x1ce0b2`): it returns unless the byte
`[0x129a58e]` is zero, `[0x129a9b8]`, `[0x129a990]` and `[0x129a9bc]` are all non-zero, and
`FUN_00fc7c2b(ecx = [0x12a21a4])` returns non-zero; then it pushes that result plus twelve zero
bytes and calls this body (`push eax` / `sub esp, 0xc` / `call` / `add esp, 0x10`). The alternative
exit `FUN_00fae143` is a lighter path this page does not describe.

**What the bytes do not settle.** No literal in this body names the owning class or the overlay it
feeds; the entry is reached through `FUN_00fae072`, which is itself called through an indirect
table, so no static caller chain places it. Every label and format pointer this body dereferences
(`0xb65ccbc`, `0xb65ccc0`, `0xb65ccc4`, `0xb65ce40`, `0xb65cec0`, `0xb65cec4`, `0xb65cec8`,
`0xb65cea0`, `0xb65cea4`, `0xb65d034`, plus the text objects `0x129a9b0`/`0x129a9b8`/`0x129a9bc`
and the receiver `0x129a990`) lies outside the mapped sections, so its value is not readable from
the file at all and none of that text is recoverable statically. The two flag bytes
`[0xb673b0b]` and `[0xb673b1b]` are likewise outside the mapped sections. `[ebp+8]`, `[ebp+0xc]`
and `[ebp+0x10]` are always zero from the one known caller; the body never reads them, and this page
does not claim what they were meant to be. The semantics of the three virtual calls
(`[eax+0x38]` at `0x1ce389` and `0x1ce3b4`, `[eax+0x34]` at `0x1ce392`, each taking one argument)
are not established by this body alone.

## Bound addresses

| VA | role |
|---|---|
| `0x1ce188` | entry (`[ebp+0x14]` = record pointer) |
| `0x1ce1e7`--`0x1ce23f` | per-slot listing loop over `[+0xf5]` entries |
| `0x1ce24d`--`0x1ce2a4` | `strncpy(name, 0x100)` and comparison against `[0xb65ccbc]` |
| `0x1ce2aa`--`0x1ce2df` | length test, `"in"`+`"f"` suffix bytes, then `FUN_00f4a8b3(name)` |
| `0x1ce302`--`0x1ce345` | two `FUN_00f4ac31` fetches into `[ebp-0x50]`/`[ebp-0x350]`, release |
| `0x1ce34a`--`0x1ce39c` | texture-name resolution, `trans.png` fallback, two virtuals |
| `0x1ce4b9`--`0x1ce518` | counter line, `"%s %d %s"` / `"%s 250+ %s"` |
| `0x1ce537`--`0x1ce56b` | `"TPS: %d"` line |
| `0x1ce577`--`0x1ce631` | `[+0xdc]` container copy, fill, destroy, then the `[0xb65d034]`+`":"` line |
| `0x1ce636`--`0x1ce648` | element count `([ebp-0x358]-[ebp-0x35c]) / 0x18` |
| `0x1ce657`--`0x1ce769` | vector report loop, `"cfg"`/`"stock"` or registry lookup |
| `0x1ce775`--`0x1ce889` | separator, three field lines, `[+0x68]` name to `0x129a9b0`, unwind |

## Direct call edges

| site | target | role |
|---|---|---|
| `0x1ce192` | `0x73a29` | `__EH_prolog3_GS` |
| `0x1ce1e2`, `0x1ce3c0`, `0x1ce834` | `0x318e53` | reset/prime a text object (`this+0x3e0` and `this+0x3d0` cleared) |
| `0x1ce21e`, `0x1ce40a`, `0x1ce47e`, `0x1ce4fa`, `0x1ce510`, `0x1ce549`, `0x1ce79b`, `0x1ce7cf`, `0x1ce805` | `0x10844` | `_vsnprintf` into the `0x400`-byte scratch buffer |
| `0x1ce42c`, `0x1ce451`, `0x1ce4a0`, `0x1ce532`, `0x1ce56b`, `0x1ce631`, `0x1ce6bb`, `0x1ce72c`, `0x1ce7bd`, `0x1ce7f1`, `0x1ce827`, `0x1ce85e` | `0x318707` | append one line (explicit length) |
| `0x1ce233`, `0x1ce465`, `0x1ce4b4`, `0x1ce784` | `0x318e7e` | append through the second text target |
| `0x1ce20e` | `0x1e85c5` | slot string by index (bounds `0xf`, stride `0x38`) |
| `0x1ce2df` / `0x1ce345` | `0x16a8b3` / `0x16a9f8` | hash + lookup a name (returns bool) / release the temporary |
| `0x1ce2f1` | `0x32dd81` | byte-table hash over a C string |
| `0x1ce30f`, `0x1ce331` | `0x16ac31` | fetch a table entry by (hash, type, key), two keys |
| `0x1ce36c` / `0x1ce378`, `0x1ce3a3` | `0x2c2100` / `0x315a69` | accept a name / resolve it to a texture stem |
| `0x1ce46c` | `0x1e8600` | record `std::string` accessor |
| `0x1ce58b` | `0x1204d` | copy the `[+0xdc]` container into a local |
| `0x1ce5cb` | `0x20a096` | fill the report container (`push 0x3b`) |
| `0x1ce5d8`, `0x1ce874` | `0x18787` | destroy a container |
| `0x1ce5e9`, `0x1ce68d` / `0x1ce607` | `0x16406` / `0x16338` | build a temporary `std::string` from a format |
| `0x1ce66e` | `0x18a7d` | compare a container element against a key |
| `0x1ce681` | `0x21db72` | resolve a `cfg`/`~` name |
| `0x1ce6f5` / `0x1ce702` | `0x20b477` / `0x20a18e` | lazy registry init / lookup by name |
| `0x1ce6ca`, `0x1ce73b`, `0x1ce869`, `0x1ce87f` | `0x120ed` | destroy a temporary `std::string` |
| `0x1ce884` | `0x739d3` | `__EH_epilog3` |

Callers: `FUN_00fae072` only (`0x1ce0b2`), after its four-global guard and
`FUN_00fc7c2b([0x12a21a4])`.

## Strings

| VA | text | role |
|---|---|---|
| `0x1190f04` | `%s` | per-slot line |
| `0x11af810` | `%s %d %s` | counter line, in range |
| `0x11af81c` | `%s 250+ %s` | counter line, `> 0xfa` |
| `0x11af828` | `TPS: %d` | TPS line |
| `0x11af834` | `stock` | second argument of the `cfg` lookup |
| `0x119758c` | `cfg` | key of the vector report |
| `0x11870d8` | `0` | comparison key for the per-element flag |
| `0x1198f2c` | `trans.png` | texture-name fallback |
| `0x1185e00` | *(empty)* | format passed to the table fetches |
| `0x11af830` | `:` | separator appended before the `[0xb65d034]` label |

## Constants

| value | address | role |
|---|---|---|
| `0x400` | immediate | `_vsnprintf` cap |
| `0x100` | immediate | name-copy buffer size |
| `0x10` | `.rdata`/ring | `std::string` small-buffer threshold |
| `0x18` | immediate | vector element stride |
| `0xfa` | immediate | counter threshold for the `250+` shape |
| `0x3b` | immediate | fill argument to `FUN_00fea096` |
| `0x47cb37f2` | immediate | type argument to both `FUN_00f4ac31` fetches |
| `0xfa5e20b9` | immediate | key of the `0x40`-byte fetch (the texture name) |
| `0x85d24508` | immediate | key of the `0x200`-byte fetch (the header text) |
| `0x11245e0` | `.rdata` | SEH scope table pointer for `__EH_prolog3_GS` |
| `0x129a9b8`, `0x129a9bc`, `0x129a9b0` | globals | the three text objects |
| `0x129a990` | global | overlay receiver (texture stem at `+0x190`, vtable calls) |
| `0x129aa60` | global | shared `0x400`-byte scratch buffer |
| `0xb65ccbc` | global | name to compare the header against |
| `0xb65cec0`, `0xb65cec4`, `0xb65cec8`, `0xb65ce40`, `0xb65ccc0`, `0xb65ccc4`, `0xb65cea0`, `0xb65cea4`, `0xb65d034` | globals | runtime labels/formats --- outside the mapped sections, value unreadable |
| `0xb673b0b`, `0xb673b1b` | globals | flag bytes --- outside the mapped sections |

The body does not load the stack cookie itself: `0x123c034` appears nowhere in its 542 instructions.
`__EH_prolog3_GS` installs the SEH frame instead, and the body's only security-relevant call is at
the tail (`FUN_00e539d3`, `__EH_epilog3`).

## Regenerate

```
python evidence/deep/coverage/scout-t71-capture.py
python tools/coverage_ledger.py
```
