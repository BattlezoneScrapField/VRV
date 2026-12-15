# FUN_00facced (0x1ccced)

- Ticket: T-329
- RVA: `0x1ccced` / VA: `0xfacced`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 265 bytes, decoded 265 bytes, 66 instructions
- Body SHA256: `914caec2285b7d832653ec53d266249c9a6d0b02cd0355cf94b26d19f7af0feb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ccced.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccced.txt`

<!-- procedure-contracts: 0x1ccced -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1e0187 (FUN_00fc0187), 0x16406 (FUN_00df6406), 0x1c6151 (FUN_00fa6151), 0x120ed (FUN_00df20ed), 0x1cfb15 (FUN_00fafb15), 0x16406 (FUN_00df6406), 0x1c6151 (FUN_00fa6151)
- Direct callers observed (1 total): 0x1c779e (unnamed)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: call:12, mov:11, push:8, add:8, lea:8, pop:4, cmp:2, jmp:2, and:2, or:2, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x1124500, 0xe53a29, 0x123d9e5, 0xfc0187, 0xfacdf0, 0x123da00, 0xfacd25, 0xfacde5

## Supported behavioral claims
This body a 66-instruction body over 265 retained bytes with 1 observed direct callers. Mnemonic profile: call:12, mov:11, push:8, add:8, lea:8, pop:4, cmp:2, jmp:2. Branch census: {"calls_direct": 12, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x1e0187 (FUN_00fc0187), 0x16406 (FUN_00df6406), 0x1c6151 (FUN_00fa6151), 0x120ed (FUN_00df20ed), 0x1cfb15 (FUN_00fafb15). Direct callers (sample): 0x1c779e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ccced; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00facced push 0x438
00faccf2 mov eax 0x1124500
00faccf7 call 0xe53a29
00faccfc mov cl byte ptr [0x123d9e5]
00facd02 call 0xfc0187
00facd07 mov edi eax
00facd09 test edi edi
00facd0b js 0xfacdf0
00facd11 cmp edi dword ptr [0x123da00]
00facd17 jne 0xfacd25
00facd19 push ecx
00facd1a mov ecx dword ptr [0xb65ce10]
00facd20 jmp 0xfacde5
00facd25 mov eax dword ptr [0x129aa54]
00facd2a imul esi edi 0xf70
00facd30 add eax 0x14
00facd33 add eax esi
00facd35 cmp byte ptr [0x129aa0d] 0
00facd3c push eax
00facd3d je 0xfacd86
00facd3f lea ecx [ebp - 0x42c]
00facd45 call 0xdf6406
00facd4a and dword ptr [ebp - 4] 0
00facd4e lea ecx [ebp - 0x42c]
00facd54 mov edx dword ptr [0x129aa54]
00facd5a add edx 0x88
00facd60 add edx esi
00facd62 call 0xfa6151
00facd67 or dword ptr [ebp - 4] 0xffffffff
00facd6b lea ecx [ebp - 0x42c]
00facd71 call 0xdf20ed
00facd76 push 0
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
