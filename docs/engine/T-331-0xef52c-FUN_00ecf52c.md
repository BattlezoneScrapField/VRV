# FUN_00ecf52c (0xef52c)

- Ticket: T-331
- RVA: `0xef52c` / VA: `0xecf52c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 25 instructions
- Body SHA256: `5a0940dc776ab593096f86615c46f3dbaebada9e99e6090a9450acd419a43b40`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xef52c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef52c.txt`

<!-- procedure-contracts: 0xef52c -->

## Observed static contract
- Direct callees observed: 0xef294 (FUN_00ecf294)
- Direct callers observed (14 total): 0x1f38cf (FUN_00fd38c2), 0x1f60cb (FUN_00fd60be), 0x1f7168 (FUN_00fd715b), 0x1f816e (FUN_00fd8161), 0x1fa221 (FUN_00fda214), 0x1fba3f (FUN_00fdba32), 0x1fbeb2 (FUN_00fdbea5), 0x1fc616 (FUN_00fdc609)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, cmp:3, push:2, xor:2, test:2, jne:2, pop:2, je:1, call:1, inc:1, jb:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecf559, 0xecf554, 0xecf294, 0xecf55e, 0xecf53b, 0xecf55b

## Supported behavioral claims
This body a 25-instruction body over 69 retained bytes with 14 observed direct callers. Mnemonic profile: mov:5, cmp:3, push:2, xor:2, test:2, jne:2, pop:2, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xef294 (FUN_00ecf294). Direct callers (sample): 0x1f38cf (FUN_00fd38c2), 0x1f60cb (FUN_00fd60be), 0x1f7168 (FUN_00fd715b), 0x1f816e (FUN_00fd8161), 0x1fa221 (FUN_00fda214), 0x1fba3f (FUN_00fdba32). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef52c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ecf52c mov eax dword ptr [0x126ac74]
00ecf531 push esi
00ecf532 xor esi esi
00ecf534 push edi
00ecf535 mov edi ecx
00ecf537 test eax eax
00ecf539 je 0xecf559
00ecf53b mov ecx dword ptr [esi*4 + 0x126ac90]
00ecf542 cmp dword ptr [ecx] edi
00ecf544 jne 0xecf554
00ecf546 call 0xecf294
00ecf54b test al al
00ecf54d jne 0xecf55e
00ecf54f mov eax dword ptr [0x126ac74]
00ecf554 inc esi
00ecf555 cmp esi eax
00ecf557 jb 0xecf53b
00ecf559 xor al al
00ecf55b pop edi
00ecf55c pop esi
00ecf55d ret
00ecf55e mov eax dword ptr [esi*4 + 0x126ac90]
00ecf565 cmp dword ptr [eax + 0xa4] 0
00ecf56c setne al
00ecf56f jmp 0xecf55b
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
