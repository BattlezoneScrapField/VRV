# FUN_00fbcdb9 (0x1dcdb9)

- Ticket: T-607
- RVA: `0x1dcdb9` / VA: `0xfbcdb9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1122 bytes, decoded 1122 bytes, 258 instructions
- Body SHA256: `7c6fc804cf7fefcb3e093211a230a06e82fba142394adea8974d01c7c0147e19`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dcdb9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcdb9.txt`

<!-- procedure-contracts: 0x1dcdb9 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x22279b (FUN_0100279b), 0x32d6a8 (FUN_0110d6a8), 0x221c47 (FUN_01001c47), 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x10844 (FUN_00df0844)
- Direct callers observed (18 total): 0x1c37e9 (FUN_00fa3791), 0x1c3b27 (FUN_00fa3a3b), 0x1c4333 (FUN_00fa4269), 0x1c4a46 (FUN_00fa4269), 0x1d04c4 (FUN_00fb043e), 0x1d963d (FUN_00fb93d7), 0x1d9a4f (FUN_00fb93d7), 0x1da782 (FUN_00fba6b8)
- Branch census: `{"calls_direct": 23, "calls_indirect": 5, "jumps_conditional": 16, "returns": 1}`
- Mnemonic profile: mov:72, push:59, call:28, lea:21, cmp:19, add:15, test:6, je:5, cmovg:4, pop:3, jne:3, jle:3
- SSE/FPU mnemonics: none
- Stack memory operands: 60
- Image immediates referenced: 0x11249bf, 0xe53a29, 0xfbd213, 0xe5458d, 0x113398c, 0x113399c, 0xfbce40, 0x11ada7c

## Supported behavioral claims
A 258-instruction body over 1122 retained bytes with 18 observed direct callers. Mnemonic profile: mov:72, push:59, call:28, lea:21, cmp:19, add:15, test:6, je:5, cmovg:4, pop:3, jne:3, jle:3. Branch census: {"calls_direct": 23, "calls_indirect": 5, "jumps_conditional": 16, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x22279b (FUN_0100279b), 0x32d6a8 (FUN_0110d6a8), 0x221c47 (FUN_01001c47), 0x1dd3ea (FUN_00fbd3ea). Direct callers (sample): 0x1c37e9 (FUN_00fa3791), 0x1c3b27 (FUN_00fa3a3b), 0x1c4333 (FUN_00fa4269), 0x1c4a46 (FUN_00fa4269), 0x1d04c4 (FUN_00fb043e), 0x1d963d (FUN_00fb93d7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcdb9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 258 instructions)
```asm
00fbcdb9 push 0x114
00fbcdbe mov eax 0x11249bf
00fbcdc3 call 0xe53a29
00fbcdc8 mov dword ptr [ebp - 0x110] ecx
00fbcdce cmp byte ptr [0x129aa2b] 0
00fbcdd5 mov eax dword ptr [ebp + 8]
00fbcdd8 mov dword ptr [ebp - 0x120] eax
00fbcdde je 0xfbd213
00fbcde4 mov esi 0x80
00fbcde9 lea eax [ebp - 0x90]
00fbcdef push esi
00fbcdf0 push 0
00fbcdf2 push eax
00fbcdf3 call 0xe5458d
00fbcdf8 add esp 0xc
00fbcdfb lea eax [ebp - 0x98]
00fbce01 push eax
00fbce02 call dword ptr [0x113398c]
00fbce08 pop ecx
00fbce09 lea eax [ebp - 0x98]
00fbce0f push eax
00fbce10 lea eax [ebp - 0x104]
00fbce16 push eax
00fbce17 call dword ptr [0x113399c]
00fbce1d pop ecx
00fbce1e pop ecx
00fbce1f test eax eax
00fbce21 jne 0xfbce40
00fbce23 lea eax [ebp - 0x104]
00fbce29 push eax
00fbce2a push 0x11ada7c
00fbce2f lea eax [ebp - 0x90]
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
