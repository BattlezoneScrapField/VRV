# FUN_00fbc5f3 (0x1dc5f3)

- Ticket: T-337
- RVA: `0x1dc5f3` / VA: `0xfbc5f3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 132 bytes, decoded 132 bytes, 45 instructions
- Body SHA256: `f0e1e85dcad81b618716510f278477dbae8de9a40876a845f4c37563bc806dc6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dc5f3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc5f3.txt`

<!-- procedure-contracts: 0x1dc5f3 -->

## Observed static contract
- Direct callees observed: 0x1e0590 (FUN_00fc0590)
- Direct callers observed (1 total): 0x1d5d17 (FUN_00fb5cb0)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, add:6, push:4, imul:4, pop:4, cmp:3, je:2, and:2, test:2, jmp:2, ja:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfbc66b, 0x123d730, 0xfbc63e, 0xfc0590, 0xfbc63e, 0xfbc670, 0xfbc670

## Supported behavioral claims
This body a 45-instruction body over 132 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, add:6, push:4, imul:4, pop:4, cmp:3, je:2, and:2. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e0590 (FUN_00fc0590). Direct callers (sample): 0x1d5d17 (FUN_00fb5cb0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc5f3; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00fbc5f3 push ebp
00fbc5f4 mov ebp esp
00fbc5f6 mov edx dword ptr [ebp + 8]
00fbc5f9 push ebx
00fbc5fa push esi
00fbc5fb push edi
00fbc5fc mov edi ecx
00fbc5fe cmp edx 0xf
00fbc601 ja 0xfbc66b
00fbc603 cmp dword ptr [0x123d730] 0
00fbc60a mov ebx 0x1ff
00fbc60f mov esi dword ptr [ebp + 0xc]
00fbc612 je 0xfbc63e
00fbc614 mov eax esi
00fbc616 and eax ebx
00fbc618 imul ecx eax 0x1f0
00fbc61e imul eax edx 0x3e010
00fbc624 add ecx eax
00fbc626 mov eax dword ptr [edi + 0x1f0]
00fbc62c add eax 0x10
00fbc62f add ecx eax
00fbc631 call 0xfc0590
00fbc636 test al al
00fbc638 je 0xfbc63e
00fbc63a mov eax ecx
00fbc63c jmp 0xfbc670
00fbc63e mov ecx dword ptr [edi + 0x1f0]
00fbc644 xor eax eax
00fbc646 imul edx edx 0x3e010
00fbc64c test esi esi
00fbc64e cmovs esi eax
00fbc651 cmp esi dword ptr [ecx + edx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
