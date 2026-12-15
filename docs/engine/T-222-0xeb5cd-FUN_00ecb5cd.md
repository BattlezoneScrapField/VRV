# FUN_00ecb5cd (0xeb5cd)

- Ticket: T-222
- RVA: `0xeb5cd` / VA: `0xecb5cd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 12 instructions
- Body SHA256: `ad76d7252ec67638f69ba8a96514152c692f62b1d663dfe958258823b348b684`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xeb5cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb5cd.txt`

<!-- procedure-contracts: 0xeb5cd -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xe4f28 (FUN_00ec4f28)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:5, push:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdeb37d, 0xec4f28

## Supported behavioral claims
This body a 12-instruction forwarding helper structurally identical to 0xeb593/0xeb5b0: reads [esi+0x3c], calls 0xb37d, stores eax to [esi+0x38]. The scout census records 12 decoded instructions and the one call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE state/field-update family
of BZCC 2.0.185. Three 12-14 instruction forwarders (0xeb56d..0xeb5cd) read a
pointer from [esi+0x34/0x3c] and store a result to [esi+0x38]; 0xeaf59,
0xeb70e and 0xebb1f share the helper set 0xb37d/0xe81bb7/0xca48/0xe6069;
0xe5476, 0xe84ac and 0xec803 are SSE-heavy float-field bodies. All groupings
rest on observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 12)
```asm
00ecb5cd push esi
00ecb5ce mov esi ecx
00ecb5d0 mov ecx dword ptr [esi + 0x3c]
00ecb5d3 call 0xdeb37d
00ecb5d8 mov ecx dword ptr [esi + 0x34]
00ecb5db mov edx eax
00ecb5dd push 4
00ecb5df call 0xec4f28
00ecb5e4 pop ecx
00ecb5e5 mov dword ptr [esi + 0x38] eax
00ecb5e8 pop esi
00ecb5e9 ret
```

## Acceptance
The per-RVA result in [T-222 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t222.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t222.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
