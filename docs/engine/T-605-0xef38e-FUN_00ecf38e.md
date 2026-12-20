# FUN_00ecf38e (0xef38e)

- Ticket: T-605
- RVA: `0xef38e` / VA: `0xecf38e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 414 bytes, decoded 414 bytes, 131 instructions
- Body SHA256: `a478671097385f565256199753ebef86229f57300af49fe7d386fb7ee7984a12`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xef38e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef38e.txt`

<!-- procedure-contracts: 0xef38e -->

## Observed static contract
- Direct callees observed: 0xf5931 (FUN_00ed5931), 0xf1fe9 (FUN_00ed1fe9), 0xee436 (FUN_00ece436), 0xee4af (FUN_00ece4af), 0xf5931 (FUN_00ed5931), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0xf381c (FUN_00ed3769)
- Branch census: `{"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:37, push:32, call:12, test:11, je:9, and:4, cmp:4, pop:4, add:3, js:3, jmp:3, jns:2
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xecf3ba, 0xecf521, 0xecf3cd, 0xed5931, 0xecf521, 0xecf41b, 0xed1fe9, 0x1246afc

## Supported behavioral claims
A 131-instruction body over 414 retained bytes with 1 observed direct caller. Mnemonic profile: mov:37, push:32, call:12, test:11, je:9, and:4, cmp:4, pop:4, add:3, js:3, jmp:3, jns:2. Branch census: {"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xf5931 (FUN_00ed5931), 0xf1fe9 (FUN_00ed1fe9), 0xee436 (FUN_00ece436), 0xee4af (FUN_00ece4af), 0xf5931 (FUN_00ed5931), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xf381c (FUN_00ed3769). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef38e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 131 instructions)
```asm
00ecf38e push ebx
00ecf38f mov ebx esp
00ecf391 push ecx
00ecf392 push ecx
00ecf393 and esp 0xfffffff8
00ecf396 add esp 4
00ecf399 push ebp
00ecf39a mov ebp dword ptr [ebx + 4]
00ecf39d mov dword ptr [esp + 4] ebp
00ecf3a1 mov ebp esp
00ecf3a3 push ecx
00ecf3a4 push ecx
00ecf3a5 push esi
00ecf3a6 mov esi ecx
00ecf3a8 push edi
00ecf3a9 mov ecx dword ptr [esi + 0x1c]
00ecf3ac test ecx ecx
00ecf3ae jns 0xecf3ba
00ecf3b0 cmp dword ptr [esi + 0x10] 0
00ecf3b4 je 0xecf521
00ecf3ba mov eax dword ptr [esi + 0x18]
00ecf3bd test eax eax
00ecf3bf js 0xecf3cd
00ecf3c1 mov ecx eax
00ecf3c3 call 0xed5931
00ecf3c8 jmp 0xecf521
00ecf3cd test ecx ecx
00ecf3cf js 0xecf41b
00ecf3d1 call 0xed1fe9
00ecf3d6 mov eax dword ptr [esi + 0x1c]
00ecf3d9 push dword ptr [0x1246afc]
00ecf3df push 0
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
