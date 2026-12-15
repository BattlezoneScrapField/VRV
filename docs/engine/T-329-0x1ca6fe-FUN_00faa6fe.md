# FUN_00faa6fe (0x1ca6fe)

- Ticket: T-329
- RVA: `0x1ca6fe` / VA: `0xfaa6fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 148 bytes, decoded 148 bytes, 52 instructions
- Body SHA256: `d7f7c18c118ac0d2ba7e24d1009f9cd57fd8c0d94718c54ace3a01d50f7b79fd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ca6fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca6fe.txt`

<!-- procedure-contracts: 0x1ca6fe -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1c63e4 (FUN_00fa63e4), 0x1c6bcc (FUN_00fa6bcc), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170), 0x1ca612 (FUN_00faa612)
- Direct callers observed (2 total): 0x1c96ed (FUN_00fa8c86), 0x1c9eaa (FUN_00fa9df9)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:14, push:7, call:7, pop:4, cmp:3, test:3, je:3, xor:2, inc:2, sub:1, ja:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfaa78d, 0x111344a, 0x111426b, 0xfaa786, 0xfaa776, 0xfa63e4, 0xfa6bcc, 0xfaa768

## Supported behavioral claims
This body a 52-instruction body over 148 retained bytes with 2 observed direct callers. Mnemonic profile: mov:14, push:7, call:7, pop:4, cmp:3, test:3, je:3, xor:2. Branch census: {"calls_direct": 7, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1c63e4 (FUN_00fa63e4), 0x1c6bcc (FUN_00fa6bcc), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170). Direct callers (sample): 0x1c96ed (FUN_00fa8c86), 0x1c9eaa (FUN_00fa9df9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ca6fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00faa6fe push ebp
00faa6ff mov ebp esp
00faa701 sub esp 0xc
00faa704 push ebx
00faa705 push esi
00faa706 push edi
00faa707 mov edi ecx
00faa709 mov dword ptr [ebp - 8] edi
00faa70c cmp edi 0x17f
00faa712 ja 0xfaa78d
00faa714 push dword ptr [edi*4 + 0x129b910]
00faa71b call 0x111344a
00faa720 pop ecx
00faa721 mov ecx eax
00faa723 call 0x111426b
00faa728 cmp byte ptr [0xb6d8e18] 0
00faa72f jne 0xfaa786
00faa731 mov byte ptr [0xb6d8e18] 1
00faa738 xor esi esi
00faa73a mov edi eax
00faa73c xor eax eax
00faa73e mov ecx esi
00faa740 inc eax
00faa741 shl eax cl
00faa743 test edi eax
00faa745 je 0xfaa776
00faa747 push esi
00faa748 call 0xfa63e4
00faa74d push esi
00faa74e mov ecx 0x160c800
00faa753 mov ebx eax
00faa755 call 0xfa6bcc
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
