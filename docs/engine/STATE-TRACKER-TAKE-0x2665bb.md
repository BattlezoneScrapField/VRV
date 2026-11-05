# Global tracker take at `0x2665bb`

The take half of the pair whose reset half is `0x266597`. It saves the current
value of `0x6369310`, passes that value as an in/out argument to `0xe1f846`, zeroes
both `0x6369310` and `0x6369314`, and returns the saved pointer in `eax`. Unlike
`0x266597`, which passes the global's **address**, this body passes its **value**.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x2665bb.txt` (19 lines), census at
`evidence/deep/coverage/scout-t97-0x2665bb.json`.

<!-- procedure-contracts: 0x2665bb -->

## Contract

#### RVA `0x2665bb` (VA `0x10465bb`) — tracker value take

| site | instruction | effect |
|---|---|---|
| `0x10465c2` | `mov esi, 0x6369310` | the value, not the address |
| `0x10465ca` | `mov dword ptr [ebp - 4], esi` | kept in a local for the call |
| `0x10465cd` | `push dword ptr [ebp - 4]` | value passed as an argument |
| `0x10465d6` | `call 0xe1f846` | the callee is outside this batch |
| `0x10465db` | `and dword ptr [0x6369310], 0` | pointer cleared after the call |
| `0x10465e2` | `mov eax, esi` | the taken value is the return value |
| `0x10465e4` | `and dword ptr [0x6369314], 0` | companion cleared |
| `0x10465ec` | `leave; ret` | 51-byte body, no cookie, no `add esp` |

The census records one caller at `0x6cde`, inside the low-address cluster of
one-instruction log/assert thunks, and the VA `0x10465bb` does not occur in any
data section. The call is therefore not a registration edge.

## What remains unknown

- `0xe1f846` is not documented; the take reading rests on the saved-and-returned
  value and the two clears, not on the callee.
- Whether the returned pointer is still valid after the two globals are cleared
  depends on `0xe1f846`'s contract, which this body does not establish.
- No gameplay effect is claimed.
