# FUN_00fbdfd7 (0x1ddfd7)

- Ticket: T-488
- RVA: `0x1ddfd7` / VA: `0xfbdfd7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 619 bytes, decoded 619 bytes, 178 instructions
- Body SHA256: `5197211672bb7cd06cfa33b1cbf53006a94b68badaf95bd2ee5e6b832d0e13d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-488-0x1ddfd7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ddfd7.txt`

<!-- procedure-contracts: 0x1ddfd7 -->

## Observed static contract
- Direct callees observed: 0x192897 (FUN_00f72897), 0xa056b (FUN_00e8056b), 0x1a4dac (FUN_00f84dac), 0x189dbc (FUN_00f69dbc), 0x151e3c (FUN_00f31e3c), 0x1a4e03 (FUN_00f84e03), 0x1a4dd6 (FUN_00f84dd6), 0x13321d (FUN_00f1321d)
- Direct callers observed (1 total): 0x1df7e0 (FUN_00fbf4dd)
- Branch census: `{"calls_direct": 13, "calls_indirect": 4, "jumps_conditional": 30, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:61, cmp:18, je:17, call:17, test:12, push:11, jne:8, pop:7, and:5, xor:4, or:3, inc:3
- SSE/FPU mnemonics: none
- Stack memory operands: 29
- Image immediates referenced: 0xfbe23b, 0xfbe23b, 0x123d730, 0xf72897, 0xe8056b, 0xf84dac, 0xfbe22d, 0xfbe08c

## Supported behavioral claims
A 178-instruction body over 619 retained bytes with 1 observed direct caller. Mnemonic profile: mov:61, cmp:18, je:17, call:17, test:12, push:11, jne:8, pop:7, and:5, xor:4, or:3, inc:3. Branch census: {"calls_direct": 13, "calls_indirect": 4, "jumps_conditional": 30, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x192897 (FUN_00f72897), 0xa056b (FUN_00e8056b), 0x1a4dac (FUN_00f84dac), 0x189dbc (FUN_00f69dbc), 0x151e3c (FUN_00f31e3c), 0x1a4e03 (FUN_00f84e03). Direct callers (sample): 0x1df7e0 (FUN_00fbf4dd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ddfd7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 178 instructions)
```asm
00fbdfd7 push ebp
00fbdfd8 mov ebp esp
00fbdfda and esp 0xfffffff8
00fbdfdd sub esp 0x24
00fbdfe0 mov eax edx
00fbdfe2 push ebx
00fbdfe3 mov dword ptr [esp + 8] eax
00fbdfe7 mov ebx ecx
00fbdfe9 dec eax
00fbdfea mov dword ptr [esp + 0x10] ebx
00fbdfee push esi
00fbdfef push edi
00fbdff0 cmp eax 0xe
00fbdff3 ja 0xfbe23b
00fbdff9 cmp ebx -1
00fbdffc je 0xfbe23b
00fbe002 mov eax dword ptr [0x123d730]
00fbe007 xor ecx ecx
00fbe009 mov dword ptr [esp + 0x2c] eax
00fbe00d mov eax dword ptr [0x129b31c]
00fbe012 mov dword ptr [esp + 0x20] eax
00fbe016 call 0xf72897
00fbe01b mov ecx ebx
00fbe01d call 0xe8056b
00fbe022 mov ebx dword ptr [0x126d8c4]
00fbe028 mov eax dword ptr [0x129b324]
00fbe02d push ecx
00fbe02e and dword ptr [esp] 0
00fbe032 mov dword ptr [esp + 0x2c] ebx
00fbe036 mov dword ptr [esp + 0x18] eax
00fbe03a call 0xf84dac
00fbe03f mov esi dword ptr [ebx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t488.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t488.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-488` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
