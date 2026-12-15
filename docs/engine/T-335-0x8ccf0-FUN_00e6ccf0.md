# FUN_00e6ccf0 (0x8ccf0)

- Ticket: T-335
- RVA: `0x8ccf0` / VA: `0xe6ccf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 782 bytes, decoded 782 bytes, 249 instructions
- Body SHA256: `a8b2974f922858a21877277fbf55d3afb8d77d2fa6ac70021d76edb0415f1ff4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x8ccf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8ccf0.txt`

<!-- procedure-contracts: 0x8ccf0 -->

## Observed static contract
- Direct callees observed: 0x58790 (FUN_00e38790), 0x773d0 (FUN_00e573d0), 0x77380 (FUN_00e57380), 0x8ddb0 (FUN_00e6ddb0), 0x8e750 (FUN_00e6e750), 0x76ce0 (FUN_00e56ce0), 0x8e710 (FUN_00e6e710), 0x8e6f0 (FUN_00e6e6f0)
- Direct callers observed (1 total): 0x2ff620 (FUN_010de8b0)
- Branch census: `{"calls_direct": 22, "jumps_conditional": 34, "jumps_direct": 7, "returns": 3}`
- Mnemonic profile: push:65, mov:41, call:22, cmp:17, add:17, test:15, pop:15, je:13, jne:9, lea:8, jmp:7, js:5
- SSE/FPU mnemonics: none
- Stack memory operands: 40
- Image immediates referenced: 0x111c6c8, 0x123c034, 0xe6cfe7, 0xe6cfe7, 0xe6cfe7, 0xe6cd60, 0xe6cd49, 0xe38790

## Supported behavioral claims
This body a 249-instruction body over 782 retained bytes with 1 observed direct callers. Mnemonic profile: push:65, mov:41, call:22, cmp:17, add:17, test:15, pop:15, je:13. Branch census: {"calls_direct": 22, "jumps_conditional": 34, "jumps_direct": 7, "returns": 3}. Resolved callees (sample): 0x58790 (FUN_00e38790), 0x773d0 (FUN_00e573d0), 0x77380 (FUN_00e57380), 0x8ddb0 (FUN_00e6ddb0), 0x8e750 (FUN_00e6e750), 0x76ce0 (FUN_00e56ce0). Direct callers (sample): 0x2ff620 (FUN_010de8b0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8ccf0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 249 instructions)
```asm
00e6ccf0 push ebp
00e6ccf1 mov ebp esp
00e6ccf3 push -1
00e6ccf5 push 0x111c6c8
00e6ccfa mov eax dword ptr fs:[0]
00e6cd00 push eax
00e6cd01 sub esp 0xc
00e6cd04 push ebx
00e6cd05 push esi
00e6cd06 push edi
00e6cd07 mov eax dword ptr [0x123c034]
00e6cd0c xor eax ebp
00e6cd0e push eax
00e6cd0f lea eax [ebp - 0xc]
00e6cd12 mov dword ptr fs:[0] eax
00e6cd18 cmp dword ptr [ebp + 8] 0
00e6cd1c je 0xe6cfe7
00e6cd22 cmp dword ptr [ebp + 0xc] 0
00e6cd26 je 0xe6cfe7
00e6cd2c mov edi dword ptr [ebp + 0x10]
00e6cd2f mov esi dword ptr [edi + 0x1c]
00e6cd32 lea eax [esi - 1]
00e6cd35 cmp eax 0xbd
00e6cd3a ja 0xe6cfe7
00e6cd40 test dword ptr [ebp + 0x14] 0x20000000
00e6cd47 je 0xe6cd60
00e6cd49 mov eax 0x80070032
00e6cd4e mov ecx dword ptr [ebp - 0xc]
00e6cd51 mov dword ptr fs:[0] ecx
00e6cd58 pop ecx
00e6cd59 pop edi
00e6cd5a pop esi
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
