# FUN_00faec02 (0x1cec02)

- Ticket: T-311
- RVA: `0x1cec02` / VA: `0xfaec02`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 37 instructions
- Body SHA256: `b58786628b93ac2f7af3ea7d9485d65624809d9126b0dd46a883c659ea149a76`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x1cec02.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cec02.txt`

<!-- procedure-contracts: 0x1cec02 -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x24170 (FUN_00e04170), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8)
- Direct callers observed (1 total): 0x1cd8a7 (FUN_00fad859)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:7, call:7, pop:6, add:2, cmp:2, jl:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x111344a, 0x111426b, 0x111344a, 0x1114225, 0xfaec11, 0xe04170, 0x111344a, 0x11141a8

## Supported behavioral claims
This body a 37-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:7, call:7, pop:6, add:2, cmp:2, jl:2, ret:1. Branch census: {"calls_direct": 7, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x24170 (FUN_00e04170), 0x33344a (FUN_0111344a). Direct callers (sample): 0x1cd8a7 (FUN_00fad859). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cec02; no runtime behavior is claimed.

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
00faec02 push ecx
00faec03 push esi
00faec04 push edi
00faec05 mov byte ptr [0x129b086] 1
00faec0c mov esi 0x129c090
00faec11 push dword ptr [esi]
00faec13 call 0x111344a
00faec18 pop ecx
00faec19 mov ecx eax
00faec1b call 0x111426b
00faec20 push eax
00faec21 push dword ptr [esi]
00faec23 call 0x111344a
00faec28 pop ecx
00faec29 mov ecx eax
00faec2b call 0x1114225
00faec30 add esi 4
00faec33 cmp esi 0x129c0d0
00faec39 jl 0xfaec11
00faec3b mov edi 0x12a1a30
00faec40 mov ecx dword ptr [edi]
00faec42 call 0xe04170
00faec47 push dword ptr [edi]
00faec49 mov esi eax
00faec4b call 0x111344a
00faec50 pop ecx
00faec51 mov edx esi
00faec53 mov ecx eax
00faec55 call 0x11141a8
00faec5a add edi 4
00faec5d cmp edi 0x12a1a50
00faec63 jl 0xfaec40
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
