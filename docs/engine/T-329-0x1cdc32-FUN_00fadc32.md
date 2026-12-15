# FUN_00fadc32 (0x1cdc32)

- Ticket: T-329
- RVA: `0x1cdc32` / VA: `0xfadc32`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 334 bytes, decoded 334 bytes, 93 instructions
- Body SHA256: `c18beddf2877d968c9e578ab74f029aafdd4b5652cf54692571679627db4785c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1cdc32.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cdc32.txt`

<!-- procedure-contracts: 0x1cdc32 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x24170 (FUN_00e04170), 0x16406 (FUN_00df6406), 0x24170 (FUN_00e04170), 0x3189c8 (FUN_010f89c8), 0x318d70 (FUN_010f8d70), 0x31868b (FUN_010f868b), 0x318847 (FUN_010f8847)
- Direct callers observed (2 total): 0x1c7f05 (unnamed), 0x1cdbce (FUN_00fadac6)
- Branch census: `{"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:25, mov:22, call:14, lea:8, cmp:5, add:4, test:2, je:2, xor:2, and:2, jb:2, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x1124581, 0xe53a29, 0xfadc4f, 0xfadc51, 0xfadd7a, 0xe04170, 0xdf6406, 0xe04170

## Supported behavioral claims
This body a 93-instruction body over 334 retained bytes with 2 observed direct callers. Mnemonic profile: push:25, mov:22, call:14, lea:8, cmp:5, add:4, test:2, je:2. Branch census: {"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x24170 (FUN_00e04170), 0x16406 (FUN_00df6406), 0x24170 (FUN_00e04170), 0x3189c8 (FUN_010f89c8), 0x318d70 (FUN_010f8d70). Direct callers (sample): 0x1c7f05 (unnamed), 0x1cdbce (FUN_00fadac6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cdc32; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 93 instructions)
```asm
00fadc32 push 0x32c
00fadc37 mov eax 0x1124581
00fadc3c call 0xe53a29
00fadc41 mov eax dword ptr [0x1263584]
00fadc46 test eax eax
00fadc48 je 0xfadc4f
00fadc4a mov eax dword ptr [eax + 0x18]
00fadc4d jmp 0xfadc51
00fadc4f xor eax eax
00fadc51 cmp eax 0x5b31647e
00fadc56 jne 0xfadd7a
00fadc5c mov ecx 0x8c9fe44b
00fadc61 mov byte ptr [ebp - 0x334] 1
00fadc68 call 0xe04170
00fadc6d mov edi eax
00fadc6f lea ecx [ebp - 0x330]
00fadc75 push edi
00fadc76 call 0xdf6406
00fadc7b and dword ptr [ebp - 4] 0
00fadc7f mov ecx 0xe654dd9
00fadc84 call 0xe04170
00fadc89 mov esi dword ptr [0x1133958]
00fadc8f push -1
00fadc91 push eax
00fadc92 lea eax [ebp - 0x110]
00fadc98 push 0x100
00fadc9d push eax
00fadc9e call esi
00fadca0 mov eax dword ptr [0x12a2ec0]
00fadca5 push -1
00fadca7 push edi
00fadca8 push 0x10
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
