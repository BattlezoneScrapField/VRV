# FUN_00f9af4f (0x1baf4f)

- Ticket: T-313
- RVA: `0x1baf4f` / VA: `0xf9af4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 42 instructions
- Body SHA256: `f57a5570d6fbfcd5f883e6c04c7c4bf917daf8221d45b9bbf1f25f08431d9779`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1baf4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1baf4f.txt`

<!-- procedure-contracts: 0x1baf4f -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:9, xor:3, call:3, pop:3, cmp:2, inc:2, je:1, dec:1, neg:1, sbb:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xf9af96, 0x1113966, 0xf9af77, 0x11abef4, 0xe52e4c

## Supported behavioral claims
This body a 42-instruction body over 105 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:9, xor:3, call:3, pop:3, cmp:2, inc:2, je:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1baf4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00f9af4f push ebp
00f9af50 mov ebp esp
00f9af52 push ecx
00f9af53 push ecx
00f9af54 mov eax dword ptr [0x123c034]
00f9af59 xor eax ebp
00f9af5b mov dword ptr [ebp - 4] eax
00f9af5e push ebx
00f9af5f mov ebx dword ptr [ebp + 8]
00f9af62 push esi
00f9af63 xor esi esi
00f9af65 cmp byte ptr [0xb65cc01] 0
00f9af6c mov dword ptr [ebp - 8] esi
00f9af6f je 0xf9af96
00f9af71 push edi
00f9af72 mov edi 0x1608e18
00f9af77 mov ecx edi
00f9af79 call 0x1113966
00f9af7e dec eax
00f9af7f neg eax
00f9af81 sbb al al
00f9af83 add edi 0x10
00f9af86 inc al
00f9af88 mov byte ptr [ebp + esi - 8] al
00f9af8c inc esi
00f9af8d cmp edi 0x1608e58
00f9af93 jl 0xf9af77
00f9af95 pop edi
00f9af96 mov eax dword ptr [ebx]
00f9af98 lea ecx [ebp - 8]
00f9af9b push 0x11abef4
00f9afa0 push 4
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
