# FUN_010fbf6a (0x31bf6a)

- Ticket: T-650
- RVA: `0x31bf6a` / VA: `0x10fbf6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 27 instructions
- Body SHA256: `1aa4627eddaf5462aa50d78c1102507440131e802656129e390a236bc7613171`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-650-0x31bf6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31bf6a.txt`

<!-- procedure-contracts: 0x31bf6a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x31c241 (FUN_010fc155)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, add:3, shl:2, pop:2, call:1, inc:1, cmp:1, jne:1, and:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1133958, 0x10fbfaf

## Supported behavioral claims
A 27-instruction body over 91 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:6, add:3, shl:2, pop:2, call:1, inc:1, cmp:1, jne:1, and:1, xor:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x31c241 (FUN_010fc155). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31bf6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
010fbf6a push ebp
010fbf6b mov ebp esp
010fbf6d push esi
010fbf6e mov esi ecx
010fbf70 push -1
010fbf72 push dword ptr [ebp + 8]
010fbf75 mov eax dword ptr [esi + 0x4314]
010fbf7b shl eax 7
010fbf7e add eax 0x3910
010fbf83 add eax esi
010fbf85 push 0x80
010fbf8a push eax
010fbf8b call dword ptr [0x1133958]
010fbf91 mov eax dword ptr [esi + 0x4314]
010fbf97 add esp 0x10
010fbf9a inc eax
010fbf9b mov dword ptr [esi + 0x4314] eax
010fbfa1 cmp eax 0x14
010fbfa4 jne 0x10fbfaf
010fbfa6 and dword ptr [esi + 0x4314] 0
010fbfad xor eax eax
010fbfaf mov dword ptr [esi + 0x4310] eax
010fbfb5 shl eax 7
010fbfb8 mov byte ptr [eax + esi + 0x3910] 0
010fbfc0 pop esi
010fbfc1 pop ebp
010fbfc2 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t650.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t650.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-650` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
