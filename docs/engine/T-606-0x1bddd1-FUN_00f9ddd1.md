# FUN_00f9ddd1 (0x1bddd1)

- Ticket: T-606
- RVA: `0x1bddd1` / VA: `0xf9ddd1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 670 bytes, decoded 670 bytes, 195 instructions
- Body SHA256: `6eb97be8d56aedf6830883a0b1cea02864a6150fb034d04a31bdd84c3fc6cff9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1bddd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bddd1.txt`

<!-- procedure-contracts: 0x1bddd1 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x10844 (FUN_00df0844), 0x1e01b5 (FUN_00fc01b5), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1bc406 (FUN_00f9c406), 0x74575 (memcpy), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (1 total): 0x208460 (unnamed)
- Branch census: `{"calls_direct": 15, "calls_indirect": 3, "jumps_conditional": 15, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:45, push:38, add:23, call:18, lea:12, jne:10, imul:9, test:7, cmp:7, jmp:5, je:3, inc:3
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x1123f1a, 0xe53a29, 0x123da00, 0xf9e069, 0xf9de02, 0xf9de02, 0xf9de05, 0xf9ddf4

## Supported behavioral claims
A 195-instruction body over 670 retained bytes with 1 observed direct caller. Mnemonic profile: mov:45, push:38, add:23, call:18, lea:12, jne:10, imul:9, test:7, cmp:7, jmp:5, je:3, inc:3. Branch census: {"calls_direct": 15, "calls_indirect": 3, "jumps_conditional": 15, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x10844 (FUN_00df0844), 0x1e01b5 (FUN_00fc01b5), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1bc406 (FUN_00f9c406). Direct callers (sample): 0x208460 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bddd1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 195 instructions)
```asm
00f9ddd1 push 0x48
00f9ddd3 mov eax 0x1123f1a
00f9ddd8 call 0xe53a29
00f9dddd mov bl dl
00f9dddf mov eax ecx
00f9dde1 mov dword ptr [ebp - 0x38] eax
00f9dde4 mov edi dword ptr [0x123da00]
00f9ddea test edi edi
00f9ddec js 0xf9e069
00f9ddf2 mov esi eax
00f9ddf4 mov al byte ptr [esi]
00f9ddf6 cmp al 0x20
00f9ddf8 je 0xf9de02
00f9ddfa cmp al 9
00f9ddfc je 0xf9de02
00f9ddfe cmp al 0xa
00f9de00 jne 0xf9de05
00f9de02 inc esi
00f9de03 jmp 0xf9ddf4
00f9de05 mov ecx esi
00f9de07 lea edx [ecx + 1]
00f9de0a mov al byte ptr [ecx]
00f9de0c inc ecx
00f9de0d test al al
00f9de0f jne 0xf9de0a
00f9de11 mov eax dword ptr [0x129aa54]
00f9de16 sub ecx edx
00f9de18 jne 0xf9de3f
00f9de1a imul ecx edi 0xf70
00f9de20 add eax 0x14
00f9de23 add eax ecx
00f9de25 push eax
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
