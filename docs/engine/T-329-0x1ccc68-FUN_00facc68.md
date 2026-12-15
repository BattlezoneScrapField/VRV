# FUN_00facc68 (0x1ccc68)

- Ticket: T-329
- RVA: `0x1ccc68` / VA: `0xfacc68`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 42 instructions
- Body SHA256: `a32f31b043f308cd5103bb5e22a314c55300948602d3a600de01ca9a02216e4f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ccc68.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccc68.txt`

<!-- procedure-contracts: 0x1ccc68 -->

## Observed static contract
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x1e0187 (FUN_00fc0187)
- Direct callers observed (1 total): 0x1c79d3 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:10, cmp:5, push:5, jmp:4, jne:3, pop:3, call:2, add:2, and:1, ret:1, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfacc86, 0xf9f1e2, 0x123dc48, 0xfacc9b, 0xfacc79, 0x123d9e5, 0xfc0187, 0x123da00

## Supported behavioral claims
This body a 42-instruction body over 133 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, cmp:5, push:5, jmp:4, jne:3, pop:3, call:2, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x1bf1e2 (FUN_00f9f1e2), 0x1e0187 (FUN_00fc0187). Direct callers (sample): 0x1c79d3 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ccc68; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00facc68 cmp byte ptr [0x129aa0d] 0
00facc6f push esi
00facc70 jne 0xfacc86
00facc72 push ecx
00facc73 mov ecx dword ptr [0xb65ce68]
00facc79 mov eax esp
00facc7b and dword ptr [eax] 0
00facc7e call 0xf9f1e2
00facc83 pop ecx
00facc84 pop esi
00facc85 ret
00facc86 cmp dword ptr [0x123dc48] 0xfffffc22
00facc90 je 0xfacc9b
00facc92 push ecx
00facc93 mov ecx dword ptr [0xb65ce80]
00facc99 jmp 0xfacc79
00facc9b mov cl byte ptr [0x123d9e5]
00facca1 call 0xfc0187
00facca6 mov edx eax
00facca8 cmp edx dword ptr [0x123da00]
00faccae jne 0xfaccb9
00faccb0 push ecx
00faccb1 mov ecx dword ptr [0xb65ce74]
00faccb7 jmp 0xfacc79
00faccb9 mov esi dword ptr [0x129aa58]
00faccbf xor ecx ecx
00faccc1 test esi esi
00faccc3 jle 0xfaccdc
00faccc5 mov eax dword ptr [0x129aa54]
00faccca add eax 0xc
00facccd cmp dword ptr [eax] 5
00faccd0 jne 0xfacce4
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
