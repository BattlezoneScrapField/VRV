# IsAliveAndPilot (0xd8a23)

- Ticket: T-605
- RVA: `0xd8a23` / VA: `0xeb8a23`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 34 instructions
- Body SHA256: `419338faabd60ff1373c91a18aedbc9a69144cfc69aa1ead6d75255c34fa98fd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8a23.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8a23.txt`

<!-- procedure-contracts: 0xd8a23 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, test:5, je:5, call:3, push:2, jmp:2, cmp:2, pop:2, dec:1, ja:1, and:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb8a78, 0xdeb37d, 0xeb8a75, 0xeb8a50, 0xeb8a6f, 0xeb8a71, 0xeb8a75, 0xeb8a78

## Supported behavioral claims
A 34-instruction body over 90 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, test:5, je:5, call:3, push:2, jmp:2, cmp:2, pop:2, dec:1, ja:1, and:1, xor:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8a23; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00eb8a23 push ebp
00eb8a24 mov ebp esp
00eb8a26 push esi
00eb8a27 mov esi dword ptr [ebp + 8]
00eb8a2a mov ecx dword ptr [esi]
00eb8a2c test ecx ecx
00eb8a2e je 0xeb8a78
00eb8a30 call 0xdeb37d
00eb8a35 mov ecx eax
00eb8a37 test ecx ecx
00eb8a39 je 0xeb8a75
00eb8a3b test byte ptr [ecx + 0x2e8] 0xc0
00eb8a42 je 0xeb8a50
00eb8a44 mov edx dword ptr [ecx]
00eb8a46 call dword ptr [edx + 0xd4]
00eb8a4c test al al
00eb8a4e jmp 0xeb8a6f
00eb8a50 mov eax dword ptr [ecx + 0x2ec]
00eb8a56 dec eax
00eb8a57 cmp eax 1
00eb8a5a ja 0xeb8a71
00eb8a5c cmp dword ptr [ecx + 0x47c] 0
00eb8a63 je 0xeb8a75
00eb8a65 mov edx dword ptr [ecx]
00eb8a67 call dword ptr [edx + 0x18c]
00eb8a6d test eax eax
00eb8a6f je 0xeb8a78
00eb8a71 mov al 1
00eb8a73 jmp 0xeb8a7a
00eb8a75 and dword ptr [esi] 0
00eb8a78 xor al al
00eb8a7a pop esi
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
