# FUN_00efedc4 (0x11edc4)

- Ticket: T-275
- RVA: `0x11edc4` / VA: `0xefedc4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 66 instructions
- Body SHA256: `51501f7b1e5f0b9580f29c50b596afd3b32b6dad02332575557bda06259528a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-275-0x11edc4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11edc4.txt`

<!-- procedure-contracts: 0x11edc4 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x3339b4 (FUN_011139b4), 0x1880e (FUN_00df880e), 0x32f3ce (FUN_0110f3ce), 0x3169d6 (FUN_010f69d6), 0x3169a7 (FUN_010f69a7), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72)
- Direct callers observed (2 total): 0x12122d (unnamed), 0x123b2c (FUN_00f0368d)
- Branch census: `{"calls_direct": 14, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, push:14, call:14, add:3, test:3, je:3, lea:2, jmp:1, pop:1, and:1, or:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x111ff61, 0xe53a29, 0x1248440, 0x11139b4, 0x1198cd8, 0xdf880e, 0x110f3ce, 0xefee22

## Supported behavioral claims
This body a 66-instruction body over 229 retained bytes with 2 observed direct callers. Mnemonic profile: mov:21, push:14, call:14, add:3, test:3, je:3, lea:2, jmp:1. Branch census: {"calls_direct": 14, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x3339b4 (FUN_011139b4), 0x1880e (FUN_00df880e), 0x32f3ce (FUN_0110f3ce), 0x3169d6 (FUN_010f69d6), 0x3169a7 (FUN_010f69a7). Direct callers (sample): 0x12122d (unnamed), 0x123b2c (FUN_00f0368d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11edc4; no runtime behavior is claimed.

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
00efedc4 push 0x8c
00efedc9 mov eax 0x111ff61
00efedce call 0xe53a29
00efedd3 mov bl cl
00efedd5 mov ecx 0x1248440
00efedda call 0x11139b4
00efeddf push eax
00efede0 lea eax [ebp - 0x90]
00efede6 push 0x1198cd8
00efedeb push eax
00efedec call 0xdf880e
00efedf1 add esp 0xc
00efedf4 lea edx [ebp - 0x90]
00efedfa call 0x110f3ce
00efedff test al al
00efee01 je 0xefee22
00efee03 test bl bl
00efee05 je 0xefee1b
00efee07 mov ecx 0x1197bdc
00efee0c call 0x10f69d6
00efee11 mov ecx 0x1197be8
00efee16 call 0x10f69a7
00efee1b mov al 1
00efee1d jmp 0xefeea3
00efee22 test bl bl
00efee24 je 0xefeea1
00efee26 mov esi 0x1193328
00efee2b mov edx 0x119331c
00efee30 mov ecx esi
00efee32 call 0xffdb72
00efee37 mov edx 0x119903c
00efee3c mov dword ptr [ebp - 0x94] eax
```

## Acceptance
The per-RVA result in [acceptance-t275.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t275.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-275` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
