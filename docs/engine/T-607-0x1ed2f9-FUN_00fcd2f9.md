# FUN_00fcd2f9 (0x1ed2f9)

- Ticket: T-607
- RVA: `0x1ed2f9` / VA: `0xfcd2f9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 605 bytes, decoded 605 bytes, 151 instructions
- Body SHA256: `622d14cca156072154430b11f0697d281b55a40d055251d1263ae6ebd1e807b6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ed2f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ed2f9.txt`

<!-- procedure-contracts: 0x1ed2f9 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1ed556 (FUN_00fcd556), 0x1ebfcf (FUN_00fcbfcf), 0x1de95e (FUN_00fbe95e), 0x7458d (memset), 0x2166ba (FUN_00ff66ba), 0x21b531 (FUN_00ffb531), 0x1eba95 (FUN_00fcba95)
- Direct callers observed (2 total): 0x1d46c1 (FUN_00fb451e), 0x1d46ca (FUN_00fb451e)
- Branch census: `{"calls_direct": 23, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:45, call:23, push:22, cmp:9, je:9, lea:9, add:5, and:5, pop:4, test:3, xor:3, inc:3
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x1125146, 0xe53a29, 0x123da00, 0xfcd550, 0xfcd334, 0x11b60e0, 0xfcd556, 0xfcd364

## Supported behavioral claims
A 151-instruction body over 605 retained bytes with 2 observed direct callers. Mnemonic profile: mov:45, call:23, push:22, cmp:9, je:9, lea:9, add:5, and:5, pop:4, test:3, xor:3, inc:3. Branch census: {"calls_direct": 23, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x1ed556 (FUN_00fcd556), 0x1ebfcf (FUN_00fcbfcf), 0x1de95e (FUN_00fbe95e), 0x7458d (memset), 0x2166ba (FUN_00ff66ba). Direct callers (sample): 0x1d46c1 (FUN_00fb451e), 0x1d46ca (FUN_00fb451e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ed2f9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 151 instructions)
```asm
00fcd2f9 push 0x174
00fcd2fe mov eax 0x1125146
00fcd303 call 0xe53a29
00fcd308 cmp dword ptr [0x123da00] 0
00fcd30f jl 0xfcd550
00fcd315 mov cl byte ptr [0x129aa0d]
00fcd31b test cl cl
00fcd31d je 0xfcd334
00fcd31f mov edx 0x4e3
00fcd324 mov ecx 0x11b60e0
00fcd329 call 0xfcd556
00fcd32e mov cl byte ptr [0x129aa0d]
00fcd334 movzx eax byte ptr [0x129aa29]
00fcd33b xor edx edx
00fcd33d inc edx
00fcd33e cmp dword ptr [0x129b31c] 0
00fcd345 cmovne eax edx
00fcd348 mov byte ptr [0x129aa29] al
00fcd34d test cl cl
00fcd34f jne 0xfcd364
00fcd351 cmp byte ptr [0x12a21a8] cl
00fcd357 je 0xfcd364
00fcd359 mov byte ptr [0x12a21e3] dl
00fcd35f jmp 0xfcd550
00fcd364 mov eax dword ptr [0x12a8e18]
00fcd369 mov ecx dword ptr [eax + 0x60]
00fcd36c call 0xfcbfcf
00fcd371 call 0xfbe95e
00fcd376 push 0x64
00fcd378 xor ebx ebx
00fcd37a lea eax [ebp - 0x17c]
00fcd380 push ebx
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
