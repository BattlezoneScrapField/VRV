# FUN_00ecb56d (0xeb56d)

- Ticket: T-222
- RVA: `0xeb56d` / VA: `0xecb56d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 14 instructions
- Body SHA256: `fa418ca0b49ccd949a27d963dc75999e8f7773a859fc76834c3713db6b195d60`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xeb56d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb56d.txt`

<!-- procedure-contracts: 0xeb56d -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x156c38 (FUN_00f36c38), 0xe4f28 (FUN_00ec4f28)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:4, push:2, call:2, pop:2, cmp:1, jne:1, xor:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xecb584, 0xf36c38, 0xec4f28

## Supported behavioral claims
This body a 14-instruction forwarding helper. It reads the pointer [esi+0x34], compares [ecx+0x440] against 2, calls 0x156c38, and stores the returned eax into [esi+0x38] before returning. The scout census records 14 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 14)
```asm
00ecb56d push esi
00ecb56e mov esi ecx
00ecb570 mov ecx dword ptr [esi + 0x34]
00ecb573 cmp dword ptr [ecx + 0x440] 2
00ecb57a jne 0xecb584
00ecb57c call 0xf36c38
00ecb581 mov ecx dword ptr [esi + 0x34]
00ecb584 push 2
00ecb586 xor edx edx
00ecb588 call 0xec4f28
00ecb58d pop ecx
00ecb58e mov dword ptr [esi + 0x38] eax
00ecb591 pop esi
00ecb592 ret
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
