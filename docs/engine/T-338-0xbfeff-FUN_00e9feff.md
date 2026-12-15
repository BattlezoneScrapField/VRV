# FUN_00e9feff (0xbfeff)

- Ticket: T-338
- RVA: `0xbfeff` / VA: `0xe9feff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 37 instructions
- Body SHA256: `d1bd8b60309488a4cf6d9921287876f5e7a4cb63d299dc65af523dd08ba6b076`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbfeff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfeff.txt`

<!-- procedure-contracts: 0xbfeff -->

## Observed static contract
- Direct callees observed: 0xbff53 (FUN_00e9ff53), 0xefde (FUN_00deefde), 0xbff53 (FUN_00e9ff53)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:11, push:6, call:4, je:3, cmp:3, pop:3, test:2, xor:1, jne:1, inc:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9ff53, 0xe9ff40, 0xe9ff3b, 0xe9ff35, 0xe9ff20, 0xdeefde, 0xe9ff06, 0xe9ff53

## Supported behavioral claims
This body a 37-instruction body over 84 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:6, call:4, je:3, cmp:3, pop:3, test:2, xor:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0xbff53 (FUN_00e9ff53), 0xefde (FUN_00deefde), 0xbff53 (FUN_00e9ff53). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfeff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00e9feff push ebx
00e9ff00 push esi
00e9ff01 push edi
00e9ff02 mov ebx ecx
00e9ff04 xor edi edi
00e9ff06 push edi
00e9ff07 mov ecx ebx
00e9ff09 call 0xe9ff53
00e9ff0e mov ecx dword ptr [0x126ab54]
00e9ff14 test ecx ecx
00e9ff16 je 0xe9ff40
00e9ff18 mov eax dword ptr [ecx]
00e9ff1a mov esi dword ptr [eax]
00e9ff1c cmp esi eax
00e9ff1e je 0xe9ff3b
00e9ff20 mov edx dword ptr [esi + 8]
00e9ff23 test edx edx
00e9ff25 je 0xe9ff35
00e9ff27 mov eax dword ptr [edx]
00e9ff29 mov ecx edx
00e9ff2b push 1
00e9ff2d call dword ptr [eax]
00e9ff2f mov ecx dword ptr [0x126ab54]
00e9ff35 mov esi dword ptr [esi]
00e9ff37 cmp esi dword ptr [ecx]
00e9ff39 jne 0xe9ff20
00e9ff3b call 0xdeefde
00e9ff40 inc edi
00e9ff41 cmp edi 3
00e9ff44 jl 0xe9ff06
00e9ff46 push 0
00e9ff48 mov ecx ebx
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
