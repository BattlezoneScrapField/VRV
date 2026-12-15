# FUN_00e0db4b (0x2db4b)

- Ticket: T-337
- RVA: `0x2db4b` / VA: `0xe0db4b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 550 bytes, decoded 550 bytes, 240 instructions
- Body SHA256: `9bbc58883b2d93bc0c326d828a77cd37e1051c9f3f65fd192db9ab35393d52e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x2db4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2db4b.txt`

<!-- procedure-contracts: 0x2db4b -->

## Observed static contract
- Direct callees observed: 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20)
- Direct callers observed (1 total): 0x2d953 (FUN_00e0d922)
- Branch census: `{"calls_direct": 4, "calls_indirect": 8, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:90, push:28, pop:21, cmp:16, call:12, sub:11, jne:10, add:9, test:8, lea:7, jmp:6, je:5
- SSE/FPU mnemonics: none
- Stack memory operands: 56
- Image immediates referenced: 0xe0dbd4, 0xe0df20, 0xe0df20, 0xe0df20, 0xe0dbd6, 0xe0df20, 0xe0dc1c, 0xe0dc19

## Supported behavioral claims
This body a 240-instruction body over 550 retained bytes with 1 observed direct callers. Mnemonic profile: mov:90, push:28, pop:21, cmp:16, call:12, sub:11, jne:10, add:9. Branch census: {"calls_direct": 4, "calls_indirect": 8, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20), 0x2df20 (FUN_00e0df20). Direct callers (sample): 0x2d953 (FUN_00e0d922). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2db4b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 240 instructions)
```asm
00e0db4b push ebp
00e0db4c mov ebp esp
00e0db4e sub esp 0x14
00e0db51 mov dword ptr [ebp - 0x14] ecx
00e0db54 mov ecx dword ptr [ebp + 8]
00e0db57 mov eax ecx
00e0db59 sub eax edx
00e0db5b mov dword ptr [ebp - 0xc] edx
00e0db5e sar eax 3
00e0db61 add ecx -4
00e0db64 push ebx
00e0db65 push esi
00e0db66 push edi
00e0db67 lea ebx [edx + eax*4]
00e0db6a mov dword ptr [ebp - 0x10] ecx
00e0db6d mov eax ecx
00e0db6f sub eax edx
00e0db71 sar eax 2
00e0db74 cmp eax 0x28
00e0db77 jle 0xe0dbd4
00e0db79 push dword ptr [ebp + 0xc]
00e0db7c inc eax
00e0db7d sar eax 3
00e0db80 mov esi eax
00e0db82 mov edi eax
00e0db84 shl esi 2
00e0db87 shl edi 3
00e0db8a lea ecx [esi + edx]
00e0db8d lea eax [edi + edx]
00e0db90 mov dword ptr [ebp - 8] ecx
00e0db93 mov edx ecx
00e0db95 mov ecx dword ptr [ebp - 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
