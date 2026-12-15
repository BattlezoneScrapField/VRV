# FUN_00e02aef (0x22aef)

- Ticket: T-332
- RVA: `0x22aef` / VA: `0xe02aef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 206 bytes, decoded 206 bytes, 85 instructions
- Body SHA256: `b67d1c6f7c2eb9b2af7799f937e947f166d4b7a89c7efdbcc7cb3a2b8306fb65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x22aef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x22aef.txt`

<!-- procedure-contracts: 0x22aef -->

## Observed static contract
- Direct callees observed: 0x19267 (FUN_00df9267), 0xaef3 (FUN_00deaef3), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x229cc (FUN_00e029b0)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:27, push:17, sub:8, add:6, call:6, cmp:4, sar:3, pop:3, jmp:2, je:1, lea:1, shr:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0xe02bb8, 0xe02b38, 0xe02b3f, 0xdf9267, 0xe02b75, 0x11335fc, 0xe02b9e, 0x11335fc

## Supported behavioral claims
This body a 85-instruction body over 206 retained bytes with 1 observed direct callers. Mnemonic profile: mov:27, push:17, sub:8, add:6, call:6, cmp:4, sar:3, pop:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x19267 (FUN_00df9267), 0xaef3 (FUN_00deaef3), 0xae90 (FUN_00deae90). Direct callers (sample): 0x229cc (FUN_00e029b0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x22aef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 85 instructions)
```asm
00e02aef push ebp
00e02af0 mov ebp esp
00e02af2 sub esp 0x10
00e02af5 mov eax dword ptr [ebp + 8]
00e02af8 mov edx 0x3fffffff
00e02afd push ebx
00e02afe push esi
00e02aff push edi
00e02b00 mov edi ecx
00e02b02 mov dword ptr [ebp - 4] eax
00e02b05 mov esi eax
00e02b07 mov eax dword ptr [edi + 4]
00e02b0a sub eax dword ptr [edi]
00e02b0c sub esi dword ptr [edi]
00e02b0e sar eax 2
00e02b11 sar esi 2
00e02b14 cmp eax edx
00e02b16 je 0xe02bb8
00e02b1c lea ecx [eax + 1]
00e02b1f mov eax dword ptr [edi + 8]
00e02b22 sub eax dword ptr [edi]
00e02b24 sar eax 2
00e02b27 mov ebx eax
00e02b29 mov dword ptr [ebp - 0x10] ecx
00e02b2c shr ebx 1
00e02b2e sub edx ebx
00e02b30 cmp eax edx
00e02b32 jbe 0xe02b38
00e02b34 mov ebx ecx
00e02b36 jmp 0xe02b3f
00e02b38 add ebx eax
00e02b3a cmp ebx ecx
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
