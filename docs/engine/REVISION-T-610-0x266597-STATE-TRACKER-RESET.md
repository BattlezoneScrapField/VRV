> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x266597`
> Historical page: `STATE-TRACKER-RESET-0x266597.md`
> Historical page SHA-256: `03795c22add894455d5f45eba91abb5e96e7417f94fd504c92e91cc2060d97ce`
> Revision ticket: T-610

# Global tracker reset at `0x266597`

A 36-byte adapter that resets the global pair `0x6369310`/`0x6369314`. It passes
the address of `0x6369310` as an out-slot to `0xe1f6b6`, then zeroes both globals.
Its sibling `0x2665bb` performs the same reset while returning the value it took
over, so the pair is a take/reset couple over one tracker global.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6cffcd0b42a0c6a847b1b6cafb27d266517954a8787bd2fbfe6891e026dc6e76`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x266597.txt` (11 lines), census at
`evidence/deep/coverage/scout-t97-0x266597.json`.

<!-- procedure-contracts: 0x266597 -->

## Contract

#### RVA `0x266597` (VA `0x1046597`) — tracker address reset

| site | instruction | effect |
|---|---|---|
| `0x104659b` | `lea eax, [ebp - 4]` | stack slot holds the **address** `0x6369310`, not its value |
| `0x104659e` | `mov dword ptr [ebp - 4], 0x6369310` | the global's address is the argument |
| `0x10465a5` | `push eax; call 0xe1f6b6` | the callee is outside this batch and had no other reference in the census |
| `0x10465ab` | `and dword ptr [0x6369310], 0` | pointer cleared |
| `0x10465b2` | `and dword ptr [0x6369314], 0` | its companion cleared |

The body has **no callers** in the inventory: the census records zero call sites,
and its VA `0x1046597` does not occur in any data section, so it is not in a table
either. It is therefore only reachable from code the inventory does not classify as
a procedure, or not reachable at all in this build.

## What remains unknown

- `0xe1f6b6` is not documented; the "reset" reading comes from the two stores that
  follow, not from the callee's contract.
- What the tracker at `0x6369310`/`0x6369314` tracks, and whether the pair is a
  head/tail or head/count, is not established.
- No gameplay effect is claimed.
