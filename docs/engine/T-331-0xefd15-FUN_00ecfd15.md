# FUN_00ecfd15 (0xefd15)

- Ticket: T-331
- RVA: `0xefd15` / VA: `0xecfd15`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 27 instructions
- Body SHA256: `ee428f2d3b2adb634ca4c7dbda454748809045fd852c5dd8a185b883df23e67c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xefd15.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefd15.txt`

<!-- procedure-contracts: 0xefd15 -->

## Observed static contract
- Direct callees observed: 0x338053 (FUN_01118053), 0xefd67 (FUN_00ecfd67)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: pop:5, cmp:4, push:3, mov:3, jmp:2, ret:2, call:2, je:1, jne:1, xor:1, jbe:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xecfd32, 0xecfd38, 0xed21fb, 0xecfd3a, 0x1191304, 0x1118053, 0xecfd65, 0xecfd67

## Supported behavioral claims
This body a 27-instruction body over 82 retained bytes with 0 observed direct callers. Mnemonic profile: pop:5, cmp:4, push:3, mov:3, jmp:2, ret:2, call:2, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0x338053 (FUN_01118053), 0xefd67 (FUN_00ecfd67). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xefd15; no runtime behavior is claimed.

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
00ecfd15 push ebp
00ecfd16 mov ebp esp
00ecfd18 cmp dword ptr [ebp + 8] 0x451278bf
00ecfd1f je 0xecfd32
00ecfd21 cmp dword ptr [ebp + 8] 0xc80a52c9
00ecfd28 jne 0xecfd38
00ecfd2a mov cl 1
00ecfd2c pop ebp
00ecfd2d jmp 0xed21fb
00ecfd32 pop ebp
00ecfd33 jmp 0xecfd3a
00ecfd38 pop ebp
00ecfd39 ret
00ecfd3a push esi
00ecfd3b push 0x1191304
00ecfd40 call 0x1118053
00ecfd45 xor esi esi
00ecfd47 pop ecx
00ecfd48 cmp dword ptr [0x126ac74] esi
00ecfd4e jbe 0xecfd65
00ecfd50 mov ecx dword ptr [esi*4 + 0x126ac90]
00ecfd57 call 0xecfd67
00ecfd5c inc esi
00ecfd5d cmp esi dword ptr [0x126ac74]
00ecfd63 jb 0xecfd50
00ecfd65 pop esi
00ecfd66 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
