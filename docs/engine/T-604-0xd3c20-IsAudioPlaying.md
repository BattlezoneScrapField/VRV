# IsAudioPlaying (0xd3c20)

- Ticket: T-604
- RVA: `0xd3c20` / VA: `0xeb3c20`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 17 instructions
- Body SHA256: `51c6251e5bf592588081ed39f56b15a7e2d2a2a2b5c56232821c28d1228c3e0b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3c20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3c20.txt`

<!-- procedure-contracts: 0xd3c20 -->

## Observed static contract
- Direct callees observed: 0xf36c4 (FUN_00ed36c4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, test:2, pop:2, lea:1, call:1, sete:1, jne:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xed36c4, 0xeb3c40

## Supported behavioral claims
A 17-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, test:2, pop:2, lea:1, call:1, sete:1, jne:1, and:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xf36c4 (FUN_00ed36c4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3c20; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00eb3c20 push ebp
00eb3c21 mov ebp esp
00eb3c23 push esi
00eb3c24 mov esi dword ptr [ebp + 8]
00eb3c27 lea ecx [ebp + 8]
00eb3c2a mov eax dword ptr [esi]
00eb3c2c mov dword ptr [ebp + 8] eax
00eb3c2f call 0xed36c4
00eb3c34 test al al
00eb3c36 sete cl
00eb3c39 test al al
00eb3c3b jne 0xeb3c40
00eb3c3d and dword ptr [esi] 0
00eb3c40 mov al cl
00eb3c42 pop esi
00eb3c43 pop ebp
00eb3c44 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
