# Object constructor at `0x263b70`, vtable `0x11c4884`

A `thiscall` constructor that returns its own `this` in `eax` and pops three
argument dwords (`ret 0xc`). It is the only member of the T-97 batch whose
*vtable* is visible as a code immediate: `0x1043b88` stores the VA `0x11c4884`
into the object's first dword, so the class the batch has been circling is at
least partly reachable through that table. No dispatcher edge leads here: the
call sites recorded in the census are all outside `FUN_00e4c6a2`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x263b70.txt` (76 lines), census at
`evidence/deep/coverage/scout-t97-0x263b70.json`.

<!-- procedure-contracts: 0x263b70 -->

## Contract

#### RVA `0x263b70` (VA `0x1043b70`) — constructor of the `0x11c4884` class

**Arguments.** `ecx` is `this` (saved to `[ebp - 4]` at `0x1043b7d`, `esi`
from `0x1043b79`); the frame reads `[ebp + 8]`, `[ebp + 0xc]` and `[ebp + 0x10]`
and `ret 0xc` releases exactly three dwords.

**Header writes.**

| site | instruction | field |
|---|---|---|
| `0x1043b81` | `mov dword ptr [esi + 4], 1` | reference count initialised to one |
| `0x1043b88` | `mov dword ptr [esi], 0x11c4884` | vtable pointer |
| `0x1043b8e` | `mov dword ptr [esi + 0x38], ecx` | cleared (`ecx` is zero from `0x1043b7b`) |
| `0x1043b91` | `mov dword ptr [esi + 0x54], ecx` | cleared |

**Mode argument.** `0x1043b74` loads the third argument into `eax` and
`0x1043b94`..`0x1043ba0` walk it as a subtract-and-compare chain with **no**
default store:

| argument | site | store to `[esi + 0x10]` |
|---|---|---|
| `0` | `0x1043bb0` | word `0x100` |
| `1` | `0x1043baa` | word `ecx` (zero) |
| `2` | `0x1043ba2` | word `1` |
| anything else | — | field left as the caller's memory had it, because no `je` matches and the chain falls through to `0x1043bb6` |

That fall-through is the one place where the constructor does not fully
initialise the object; the other nineteen stores are unconditional.

**First block.** `0x1043bb6`..`0x1043bd0` calls `0xe5458d` with
`(this + 0x58, 0, 0xb00)`, that is a 2,816-byte zero fill of the main body.
Before it, `0x1043bbf` writes word `1` to `[esi + 8]`, `0x1043bc6` byte `1` to
`[esi + 0xa]`, and `0x1043bca`/`0x1043bcd` clear the bytes at `+0x12` and `+0xe`.

**Second block.** `0x1043beb`..`0x1043bfd` calls `0xe5458d` with
`(this + 0xb8c, 0, 0x50)`, an 80-byte zero fill. Between the halves the two
16-bit arguments are stored: `[esi + 0xb5c] = word [ebp + 8]` at `0x1043be0` and
`[esi + 0xb5e] = word [ebp + 0xc]` at `0x1043bed`, and `[esi + 0xb58]` is cleared
at `0x1043bd9`.

**Tail zeroing.** `0x1043c12` (`add esp, 0x18`) releases the six argument dwords
of the two memsets at once. Then, in order: byte `[esi + 0xf]`, dword `[esi + 0xbdc]`,
three dwords at `+0x14` (`stosd` ×3), dword `[esi + 0xbe0]`, four dwords at
`+0xbe4`, word `[esi + 0xc]`, seven dwords at `+0x20` (`rep stosd`, count taken
from the `push 7` at `0x1043c16`), and seven dwords at `+0x3c` (`push 7` at
`0x1043c38`). `0x1043c41` returns `esi`.

Because `+0xbe4` is the highest field written, the object is at least 3,060 bytes
(`0xbe4 + 16 = 0xbf4`); the constructor does not touch anything past that.

## What remains unknown

- The vtable `0x11c4884` is stored but not read here, so which virtual methods the
  class declares is not established by this body; that requires the table itself.
- The meaning of the two 16-bit arguments and of the mode argument's three values
  is not established. In particular the `0`/`1`/`2` encoding at `+0x10` is only
  measured, not named.
- `0xe5458d` is assumed to be a memset from its `(dest, value, size)` shape; it is
  not documented in this batch.
- `0xe1f6b6`-style teardown, the destructor and the free path for this class are
  outside the batch, so the object's lifetime is only partly covered.
- No gameplay effect is claimed.
