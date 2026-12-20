# FUN_00f6edce (0x18edce)

- Ticket: T-638
- RVA: `0x18edce` / VA: `0xf6edce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 38 instructions
- Body SHA256: `9a64480623ebd83eeefb1fe8c6fc4490554f930d11841b1b42cb6fb92e9a40e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-638-0x18edce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18edce.txt`

<!-- procedure-contracts: 0x18edce -->

## Observed static contract
- Direct callees observed: 0x13fadc (FUN_00f1fadc)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119cb64, 0x1186a78, 0xf1fadc

## Supported behavioral claims
A 38-instruction body over 89 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, and:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x13fadc (FUN_00f1fadc). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18edce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00f6edce push ebp
00f6edcf mov ebp esp
00f6edd1 push ebx
00f6edd2 push esi
00f6edd3 push edi
00f6edd4 mov edi dword ptr [ebp + 8]
00f6edd7 mov ebx ecx
00f6edd9 push 0x119cb64
00f6edde push 4
00f6ede0 mov ecx edi
00f6ede2 mov eax dword ptr [edi]
00f6ede4 lea esi [ebx + 0x860]
00f6edea push esi
00f6edeb call dword ptr [eax + 0x5c]
00f6edee and dword ptr [esi] 0
00f6edf1 lea eax [ebx + 0x858]
00f6edf7 mov edx dword ptr [edi]
00f6edf9 mov esi 0x1186a78
00f6edfe push esi
00f6edff push 4
00f6ee01 push eax
00f6ee02 mov ecx edi
00f6ee04 call dword ptr [edx + 0x30]
00f6ee07 mov edx dword ptr [edi]
00f6ee09 lea eax [ebx + 0x85c]
00f6ee0f push esi
00f6ee10 push 4
00f6ee12 push eax
00f6ee13 mov ecx edi
00f6ee15 call dword ptr [edx + 0x30]
00f6ee18 push edi
00f6ee19 mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t638.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t638.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-638` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
