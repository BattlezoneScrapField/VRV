# FUN_00ed11ec (0xf11ec)

- Ticket: T-331
- RVA: `0xf11ec` / VA: `0xed11ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 254 bytes, decoded 254 bytes, 77 instructions
- Body SHA256: `5384c639a0c51cb0479b0617f2a425a45d4af2e0f59d5fc555900e234f5bde19`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xf11ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf11ec.txt`

<!-- procedure-contracts: 0xf11ec -->

## Observed static contract
- Direct callees observed: 0xf2a3a (FUN_00ed2a3a), 0x12533 (FUN_00df2533), 0x1f10d9 (FUN_00fd10d9)
- Direct callers observed (4 total): 0xf1427 (FUN_00ed1305), 0xf3243 (FUN_00ed314a), 0xf361f (FUN_00ed3426), 0x1196a2 (FUN_00ef95e1)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:28, push:11, test:6, and:6, je:5, call:4, pop:4, lea:2, or:2, movss:2, rep movsd:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0xed2a3a, 0xed1217, 0xed122e, 0xed122e, 0xed127b, 0xdf2533, 0xed12a1, 0xfd10d9

## Supported behavioral claims
This body a 77-instruction body over 254 retained bytes with 4 observed direct callers. Mnemonic profile: mov:28, push:11, test:6, and:6, je:5, call:4, pop:4, lea:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xf2a3a (FUN_00ed2a3a), 0x12533 (FUN_00df2533), 0x1f10d9 (FUN_00fd10d9). Direct callers (sample): 0xf1427 (FUN_00ed1305), 0xf3243 (FUN_00ed314a), 0xf361f (FUN_00ed3426), 0x1196a2 (FUN_00ef95e1). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xf11ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 77 instructions)
```asm
00ed11ec push ebp
00ed11ed mov ebp esp
00ed11ef push ecx
00ed11f0 push ecx
00ed11f1 push ebx
00ed11f2 push esi
00ed11f3 push edi
00ed11f4 mov edi ecx
00ed11f6 mov dword ptr [ebp - 8] edx
00ed11f9 mov dword ptr [ebp - 4] edi
00ed11fc call 0xed2a3a
00ed1201 mov esi dword ptr [ebp + 0xc]
00ed1204 mov ebx eax
00ed1206 lea edx [ebx + 0x24]
00ed1209 test esi esi
00ed120b je 0xed1217
00ed120d push 0x1e
00ed120f pop ecx
00ed1210 mov edi edx
00ed1212 rep movsd dword ptr es:[edi] dword ptr [esi]
00ed1214 mov edi dword ptr [ebp - 4]
00ed1217 mov esi dword ptr [ebp + 8]
00ed121a test esi esi
00ed121c je 0xed122e
00ed121e test byte ptr [esi + 0x2e8] 0x40
00ed1225 je 0xed122e
00ed1227 or dword ptr [ebx + 0x7c] 0x400
00ed122e mov dword ptr [ebx + 4] esi
00ed1231 test esi esi
00ed1233 je 0xed127b
00ed1235 mov ecx esi
00ed1237 call 0xdf2533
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
