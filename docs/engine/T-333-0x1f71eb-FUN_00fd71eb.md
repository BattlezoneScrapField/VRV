# FUN_00fd71eb (0x1f71eb)

- Ticket: T-333
- RVA: `0x1f71eb` / VA: `0xfd71eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 161 bytes, decoded 161 bytes, 54 instructions
- Body SHA256: `5e98e3f5d015e385753180743a5934c981a4d873d6ea15f0c8eac4c081b10c2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f71eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f71eb.txt`

<!-- procedure-contracts: 0x1f71eb -->

## Observed static contract
- Direct callees observed: 0x1f5f04 (FUN_00fd5f04), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:10, xor:4, call:3, pop:3, test:2, cmovg:2, lea:1, dec:1, cmovs:1, cmp:1, imul:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x1185e00, 0xfd5f04, 0xe52e4c

## Supported behavioral claims
This body a 54-instruction body over 161 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, push:10, xor:4, call:3, pop:3, test:2, cmovg:2, lea:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1f5f04 (FUN_00fd5f04), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0x1f71eb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00fd71eb push ebp
00fd71ec mov ebp esp
00fd71ee push ecx
00fd71ef push ecx
00fd71f0 mov eax dword ptr [0x123c034]
00fd71f5 xor eax ebp
00fd71f7 mov dword ptr [ebp - 4] eax
00fd71fa push ebx
00fd71fb push esi
00fd71fc push edi
00fd71fd mov edi dword ptr [ebp + 8]
00fd7200 mov ebx ecx
00fd7202 push 0x1185e00
00fd7207 push 4
00fd7209 lea ecx [ebp - 8]
00fd720c mov eax dword ptr [edi]
00fd720e mov esi dword ptr [ebx + 0x4a0]
00fd7214 push ecx
00fd7215 mov ecx edi
00fd7217 call dword ptr [eax + 0x94]
00fd721d mov eax dword ptr [esi + 0x7b0]
00fd7223 xor ecx ecx
00fd7225 dec eax
00fd7226 test eax eax
00fd7228 push edi
00fd7229 cmovg ecx eax
00fd722c mov eax dword ptr [ebp - 8]
00fd722f xor edx edx
00fd7231 test eax eax
00fd7233 cmovs eax edx
00fd7236 cmp eax ecx
00fd7238 cmovg eax ecx
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
