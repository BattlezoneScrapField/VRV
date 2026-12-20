# FUN_00fba2e9 (0x1da2e9)

- Ticket: T-607
- RVA: `0x1da2e9` / VA: `0xfba2e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 256 bytes, decoded 256 bytes, 73 instructions
- Body SHA256: `704b9077ab48bd386851f51cba9fc37035f190383aed734520fd4e7ba84dd7a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1da2e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da2e9.txt`

<!-- procedure-contracts: 0x1da2e9 -->

## Observed static contract
- Direct callees observed: 0x1bc45e (FUN_00f9c45e), 0x1e9d88 (FUN_00fc9d88), 0x1d8c57 (FUN_00fb8c57), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (2 total): 0x1d9e0c (FUN_00fb9cb5), 0x1d9eaf (FUN_00fb9e1e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:14, cmp:7, je:6, test:4, call:4, xor:3, pop:3, inc:2, and:2, jne:2, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xfba3e2, 0xfba3db, 0xf9c45e, 0xfba3c0, 0xfba3db, 0x123da00, 0xfba3b0, 0xfba389

## Supported behavioral claims
A 73-instruction body over 256 retained bytes with 2 observed direct callers. Mnemonic profile: mov:19, push:14, cmp:7, je:6, test:4, call:4, xor:3, pop:3, inc:2, and:2, jne:2, jle:1. Branch census: {"calls_direct": 4, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1bc45e (FUN_00f9c45e), 0x1e9d88 (FUN_00fc9d88), 0x1d8c57 (FUN_00fb8c57), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0x1d9e0c (FUN_00fb9cb5), 0x1d9eaf (FUN_00fb9e1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1da2e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00fba2e9 push ebp
00fba2ea mov ebp esp
00fba2ec push ecx
00fba2ed push ebx
00fba2ee push esi
00fba2ef mov esi ecx
00fba2f1 push edi
00fba2f2 mov eax dword ptr [esi + 0x228]
00fba2f8 test eax eax
00fba2fa je 0xfba3e2
00fba300 cmp byte ptr [eax + 4] 0
00fba304 je 0xfba3db
00fba30a push dword ptr [ebp + 8]
00fba30d mov ecx dword ptr [esi + 0x230]
00fba313 push dword ptr [esi + 0x22c]
00fba319 push eax
00fba31a call 0xf9c45e
00fba31f mov eax dword ptr [esi + 0x200]
00fba325 inc eax
00fba326 and eax 0x1fff
00fba32b cmp byte ptr [0x129aa0d] 0
00fba332 mov dword ptr [esi + 0x200] eax
00fba338 je 0xfba3c0
00fba33e mov ebx dword ptr [0x129aa58]
00fba344 xor edi edi
00fba346 test ebx ebx
00fba348 jle 0xfba3db
00fba34e xor ecx ecx
00fba350 mov dword ptr [ebp + 8] ecx
00fba353 cmp edi dword ptr [0x123da00]
00fba359 je 0xfba3b0
00fba35b mov eax dword ptr [0x129aa54]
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
