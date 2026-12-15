# AddressOrGUID (0x102b5)

- Ticket: T-335
- RVA: `0x102b5` / VA: `0xdf02b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 22 instructions
- Body SHA256: `676f1de7144296a2a3f8e60b38a19eb6ea57142735496cea2722d6af28f870f5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x102b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x102b5.txt`

<!-- procedure-contracts: 0x102b5 -->

## Observed static contract
- Direct callees observed: 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572)
- Direct callers observed (37 total): 0x293e46 (FUN_01073dd5), 0x293f34 (FUN_01073ebb), 0x2941ea (FUN_01074090), 0x294352 (FUN_01074245), 0x2946c3 (FUN_010745dc), 0x29495b (FUN_0107493e), 0x294a2e (FUN_0107493e), 0x294b7a (FUN_01074b63)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:9, push:4, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1072597, 0x1072501, 0x1246a50, 0x1246a54, 0x1246a58, 0x1072572

## Supported behavioral claims
This body a 22-instruction body over 64 retained bytes with 37 observed direct callers. Mnemonic profile: mov:9, push:4, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572). Direct callers (sample): 0x293e46 (FUN_01073dd5), 0x293f34 (FUN_01073ebb), 0x2941ea (FUN_01074090), 0x294352 (FUN_01074245), 0x2946c3 (FUN_010745dc), 0x29495b (FUN_0107493e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x102b5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00df02b5 push ebp
00df02b6 mov ebp esp
00df02b8 push esi
00df02b9 push edi
00df02ba mov edi ecx
00df02bc call 0x1072597
00df02c1 lea ecx [edi + 0x10]
00df02c4 call 0x1072501
00df02c9 mov eax dword ptr [0x1246a50]
00df02ce lea ecx [edi + 0x10]
00df02d1 push dword ptr [ebp + 8]
00df02d4 mov dword ptr [edi] eax
00df02d6 mov eax dword ptr [0x1246a54]
00df02db mov dword ptr [edi + 4] eax
00df02de mov ax word ptr [0x1246a58]
00df02e4 mov word ptr [edi + 8] ax
00df02e8 call 0x1072572
00df02ed mov eax edi
00df02ef pop edi
00df02f0 pop esi
00df02f1 pop ebp
00df02f2 ret 4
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
