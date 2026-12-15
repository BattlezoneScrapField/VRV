# FUN_00fac9ee (0x1cc9ee)

- Ticket: T-331
- RVA: `0x1cc9ee` / VA: `0xfac9ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 29 instructions
- Body SHA256: `e505a762f25865772682e627224feee09d4827642f9d968f5c53378bd8780a41`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cc9ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cc9ee.txt`

<!-- procedure-contracts: 0x1cc9ee -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225)
- Direct callers observed (1 total): 0x1c76bc (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, cmp:3, pop:3, call:2, jne:1, test:1, jns:1, xor:1, jmp:1, cmovg:1, sar:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfaca40, 0xfac9ff, 0xfaca07, 0xfaca3f, 0x111344a, 0x1114225

## Supported behavioral claims
This body a 29-instruction body over 83 retained bytes with 1 observed direct callers. Mnemonic profile: push:4, mov:4, cmp:3, pop:3, call:2, jne:1, test:1, jns:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1c76bc (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cc9ee; no runtime behavior is claimed.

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
00fac9ee cmp dword ptr [0x129b324] 1
00fac9f5 jne 0xfaca40
00fac9f7 test ecx ecx
00fac9f9 jns 0xfac9ff
00fac9fb xor ecx ecx
00fac9fd jmp 0xfaca07
00fac9ff push 2
00faca01 pop eax
00faca02 cmp ecx eax
00faca04 cmovg ecx eax
00faca07 push esi
00faca08 mov esi dword ptr [0x129b32c]
00faca0e mov eax esi
00faca10 sar eax 8
00faca13 movzx eax al
00faca16 cmp eax ecx
00faca18 je 0xfaca3f
00faca1a shl ecx 8
00faca1d and esi 0xffff00ff
00faca23 or esi ecx
00faca25 push esi
00faca26 push dword ptr [0x129b92c]
00faca2c call 0x111344a
00faca31 pop ecx
00faca32 mov ecx eax
00faca34 call 0x1114225
00faca39 mov dword ptr [0x129b32c] esi
00faca3f pop esi
00faca40 ret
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
