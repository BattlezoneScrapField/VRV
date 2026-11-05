# Entry bootstrap

The entry point is `0xb753310` -- `.bind` RVA `0xa973310`, `0x310` bytes into the section.
`BYTE-MAP.md` calls the first 9,995 bytes of the section a stub and the remaining 137,317 a payload.
This page measures what the stub is made of, and tests that cut against the code's own control flow
rather than against the inventory row that produced it.

## What the header says

| field | value | reading |
|---|---|---|
| machine | `0x14c` | i386 -- PE32, not PE32+ |
| optional magic | `0x10b` | PE32 |
| sections | 6 | same six as the byte map |
| entry | `0xb753310` | .bind, RVA `0xa973310` |

Machine `0x14c` is the fact the whole page rests on: this stub is 32-bit x86. Disassembled as x64 it still
decodes -- the first bytes are a valid `call` in both modes -- and every count below would be wrong, so the
mode is asserted rather than assumed.

## Two decodes, not one

| decode | instructions | bytes | question answered |
|---|---|---|---|
| linear | 2,313 | 9,994 | what the stub's bytes decode to, start to finish |
| reachable | 2,283 | 10,097 | what the entry point can actually execute |

The linear sweep of the window consumes 9,994 of 9,995 bytes. What it leaves is not data: the byte at `0xb755a1a` is the first byte of `sub ecx, 1` (3 bytes), which the section decodes and the window cannot -- the cut falls inside an instruction.
The worklist reaches 24 islands of code: blocks separated by data the entry point never falls into,
which is why the reachable count is smaller than the linear one and why neither number is a claim about code that no branch mentions.

## The boundary is not where the map puts it

`BYTE-MAP.md`'s cut is 9,995 bytes. The control-flow graph reaches 25 instructions and
102 bytes past it, and the last instruction it executes is `ret` at
`0xb755a80` -- a return, not a trap. Code that returns 102 bytes beyond the declared end is
the measurement that matters: the cut is an inventory boundary, so the executable prefix of
`.bind` is at least 10,097 bytes and at least 102 bytes of what the map calls payload
are loader code. That is a lower bound, not the stub's true length.

The two branches that leave the declared stub target `0xb755a25`, `0xb755a7c`. Both land on instruction boundaries that decode
cleanly and continue into the same block structure as the rest of the stub, which is why they are treated as code
rather than as accidents in the payload.

## What it does before it transfers control

| shape | count | reading |
|---|---|---|
| `call $+5` | 1 | the position-independent anchor: the return address *is* the program counter |
| `fs:` access | 1 | `mov eax, dword ptr fs:[0x18]` at `0xb753380` |
| direct calls | 4 | into the stub itself |
| memory-indirect calls | 44 | through pointers the stub builds before use |
| distinct call slots | 25 | locals such as `dword ptr [ebp - 0x41c]`, `dword ptr [ebp - 0x444]`, `dword ptr [ebp - 0x424]` |
| indirect jumps | 0 | targets computed, never immediate |
| `int3` traps | 2 | padding between blocks; the walk stops on them |

The first instructions are `call 0xb753315 push eax push ebx push ecx push edx push esi push edi push ebp`. The `call` to the next address pushes the program counter, so the
return address *is* the position the stub needs -- that is how 32-bit position-independent code finds itself with no
relocation. The `push` instructions that follow save every register the stub borrows, and its `pop`s restore them.
The single `fs:` read works one level up: `fs:[0x18]` is the thread environment block, the anchor for the loader
structures the stub walks next.

44 of the stub's 48 calls go through stack slots rather than through an
import table, and the other 4 are immediate calls into the stub itself. The bound-import directory is
absent from this image, so there was no table for the loader to fill: whatever the stub calls, it had to locate and
store in its own frame first.

## The instruction census

| mnemonic | count |
|---|---|
| mov | 1190 |
| jmp | 192 |
| cmp | 140 |
| add | 136 |
| push | 112 |
| je | 76 |
| call | 48 |
| lea | 46 |
| jne | 43 |
| sub | 39 |
| jbe | 33 |
| movzx | 29 |

These twelve mnemonics cover 2,084 of the 2,313 linearly decoded instructions; the other
20 distinct opcodes make up the remainder. `mov` dominates, and the compares and conditional
branches that a table walk needs are the next largest groups.

## What this page does not claim

It does not disassemble the payload. Its 137,317 bytes sit at 7.998 bits per byte
with all 256 byte values present, which is the signature of compressed or encrypted content; decoding it as code would
produce instructions and prove nothing. It does not name the exports the stub resolves: any names it hashes are
computed at run time from strings the stub never stores. And it does not claim the overrun is the stub's true
length -- only that the graph reaches 10,097 bytes, which is a lower bound on the executable prefix.

## Invariants

- `.bind` entry at `0xb753310`, stub sha256 `e643c750aa742daf...`
- linear 2,313 instructions / 9,994 bytes; reachable 2,283 / 10,097 bytes
- 10,097 >= 9,995: the map's cut is a lower bound, never an upper one
- PE32 x86 asserted from the header before any count is taken

Regenerate with `python tools/bootstrap_surface.py`; `python tools/verify_bootstrap_docs.py` re-checks every number above.
