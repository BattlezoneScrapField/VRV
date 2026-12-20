# IsNotDeadAndPilot2 (0xd2e94)

- Ticket: T-604
- RVA: `0xd2e94` / VA: `0xeb2e94`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 31 instructions
- Body SHA256: `6f922a46f19e525ff4025aea5bef70e28f90a28e88f7a3c293b0ec77859a1ccd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2e94.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2e94.txt`

<!-- procedure-contracts: 0xd2e94 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:7, test:5, je:5, call:3, cmp:2, pop:2, ret:2, push:1, jmp:1, dec:1, ja:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb2ee3, 0xf36c88, 0xeb2ee3, 0xeb2ebe, 0xeb2edd, 0xeb2edf, 0xeb2ee3, 0xeb2ee3

## Supported behavioral claims
A 31-instruction body over 83 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, test:5, je:5, call:3, cmp:2, pop:2, ret:2, push:1, jmp:1, dec:1, ja:1, xor:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2e94; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00eb2e94 push ebp
00eb2e95 mov ebp esp
00eb2e97 mov ecx dword ptr [ebp + 8]
00eb2e9a test ecx ecx
00eb2e9c je 0xeb2ee3
00eb2e9e call 0xf36c88
00eb2ea3 mov ecx eax
00eb2ea5 test ecx ecx
00eb2ea7 je 0xeb2ee3
00eb2ea9 test byte ptr [ecx + 0x2e8] 0xc0
00eb2eb0 je 0xeb2ebe
00eb2eb2 mov edx dword ptr [ecx]
00eb2eb4 call dword ptr [edx + 0xd4]
00eb2eba test al al
00eb2ebc jmp 0xeb2edd
00eb2ebe mov eax dword ptr [ecx + 0x2ec]
00eb2ec4 dec eax
00eb2ec5 cmp eax 1
00eb2ec8 ja 0xeb2edf
00eb2eca cmp dword ptr [ecx + 0x47c] 0
00eb2ed1 je 0xeb2ee3
00eb2ed3 mov edx dword ptr [ecx]
00eb2ed5 call dword ptr [edx + 0x18c]
00eb2edb test eax eax
00eb2edd je 0xeb2ee3
00eb2edf mov al 1
00eb2ee1 pop ebp
00eb2ee2 ret
00eb2ee3 xor al al
00eb2ee5 pop ebp
00eb2ee6 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
