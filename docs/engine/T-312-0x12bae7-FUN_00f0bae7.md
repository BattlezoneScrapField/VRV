# FUN_00f0bae7 (0x12bae7)

- Ticket: T-312
- RVA: `0x12bae7` / VA: `0xf0bae7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 238 bytes, decoded 238 bytes, 71 instructions
- Body SHA256: `2a2dc847b21de7bf7c108f113d21026d705243916b618dbb16e446a802a2bbcb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x12bae7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12bae7.txt`

<!-- procedure-contracts: 0x12bae7 -->

## Observed static contract
- Direct callees observed: 0x107fc (FUN_00df07fc), 0x190e4 (FUN_00df90e4), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xa96f4 (FUN_00e89631)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:12, lea:7, call:7, xor:4, cmp:4, add:3, pop:3, sub:2, jne:2, je:2, and:2
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xf0bb10, 0xf0bbc6, 0xf0bb65, 0xdf07fc, 0xf0bb46, 0xf0bb46, 0x123d730

## Supported behavioral claims
This body a 71-instruction body over 238 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:12, lea:7, call:7, xor:4, cmp:4, add:3, pop:3. Branch census: {"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x107fc (FUN_00df07fc), 0x190e4 (FUN_00df90e4), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a). Direct callers (sample): 0xa96f4 (FUN_00e89631). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12bae7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00f0bae7 push ebp
00f0bae8 mov ebp esp
00f0baea sub esp 0x9c
00f0baf0 mov eax dword ptr [0x123c034]
00f0baf5 xor eax ebp
00f0baf7 mov dword ptr [ebp - 4] eax
00f0bafa push ebx
00f0bafb push esi
00f0bafc mov esi ecx
00f0bafe xor ebx ebx
00f0bb00 push edi
00f0bb01 cmp dword ptr [esi + 0x870] ebx
00f0bb07 jne 0xf0bb10
00f0bb09 xor al al
00f0bb0b jmp 0xf0bbc6
00f0bb10 mov edi dword ptr [esi + 0x478]
00f0bb16 cmp byte ptr [esi + 0x878] bl
00f0bb1c je 0xf0bb65
00f0bb1e lea ecx [esi + 0x860]
00f0bb24 call 0xdf07fc
00f0bb29 mov eax dword ptr [eax]
00f0bb2b mov edx dword ptr [eax + 0x664]
00f0bb31 mov eax dword ptr [esi + 0x49c]
00f0bb37 test eax eax
00f0bb39 je 0xf0bb46
00f0bb3b add dword ptr [eax] edx
00f0bb3d mov ecx dword ptr [eax + 4]
00f0bb40 cmp dword ptr [eax] ecx
00f0bb42 jle 0xf0bb46
00f0bb44 mov dword ptr [eax] ecx
00f0bb46 cmp dword ptr [0x123d730] ebx
00f0bb4c jne 0xf0bb65
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
