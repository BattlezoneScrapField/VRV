# FUN_00f16cca (0x136cca)

- Ticket: T-338
- RVA: `0x136cca` / VA: `0xf16cca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 29 instructions
- Body SHA256: `aca77a47fd1712e504b0180ed7a5984d753796a33d594117acc09a0646891476`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x136cca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x136cca.txt`

<!-- procedure-contracts: 0x136cca -->

## Observed static contract
- Direct callees observed: 0x1175c4 (FUN_00ef75c4), 0x1b27b5 (FUN_00f927b5), 0x1976c1 (FUN_00f776c1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:6, cmp:5, jne:3, xor:3, call:3, push:2, pop:2, movzx:1, cmove:1, and:1, je:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf16d30, 0x123d730, 0x123d740, 0xf16d30, 0xef75c4, 0xf927b5, 0x123d72c, 0xf16d30

## Supported behavioral claims
This body a 29-instruction body over 110 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, cmp:5, jne:3, xor:3, call:3, push:2, pop:2, movzx:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): 0x1175c4 (FUN_00ef75c4), 0x1b27b5 (FUN_00f927b5), 0x1976c1 (FUN_00f776c1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x136cca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00f16cca push esi
00f16ccb mov esi ecx
00f16ccd cmp dword ptr [esi + 0x590] 2
00f16cd4 jne 0xf16d30
00f16cd6 mov eax dword ptr [0x123d730]
00f16cdb xor ecx ecx
00f16cdd cmp eax dword ptr [0x123d740]
00f16ce3 movzx edx byte ptr [0x128a0c3]
00f16cea cmove edx ecx
00f16ced mov byte ptr [0x128a0c3] dl
00f16cf3 cmp esi dword ptr [0x126d8c8]
00f16cf9 jne 0xf16d30
00f16cfb push 4
00f16cfd xor dl dl
00f16cff pop ecx
00f16d00 call 0xef75c4
00f16d05 xor ecx ecx
00f16d07 call 0xf927b5
00f16d0c mov eax dword ptr [esi + 0x2e8]
00f16d12 and eax 0xf
00f16d15 cmp eax dword ptr [0x123d72c]
00f16d1b jne 0xf16d30
00f16d1d mov eax dword ptr [esi + 0x478]
00f16d23 cmp byte ptr [eax + 0x395c] cl
00f16d29 je 0xf16d30
00f16d2b call 0xf776c1
00f16d30 mov ecx esi
00f16d32 pop esi
00f16d33 jmp 0xf67142
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
