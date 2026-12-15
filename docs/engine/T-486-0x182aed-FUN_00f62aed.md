# FUN_00f62aed (0x182aed)

- Ticket: T-486
- RVA: `0x182aed` / VA: `0xf62aed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 40 instructions
- Body SHA256: `da11e297c048c1968a8750197db508587494ef4ad41d494c9fdefe2d08c47a54`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-486-0x182aed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x182aed.txt`

<!-- procedure-contracts: 0x182aed -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (22 total): 0x42f6a (FUN_00e22eea), 0xa29f8 (FUN_00e829ca), 0xa50d0 (FUN_00e84fe7), 0xd0ad1 (FUN_00eb0ac3), 0xd1909 (FUN_00eb18fb), 0xd4e72 (GetObjectByTeamSlot), 0x12b485 (FUN_00f0b422), 0x13060d (FUN_00f105ae)
- Branch census: `{"jumps_conditional": 8, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, cmp:5, pop:5, je:3, test:2, jmp:2, ja:1, jge:1, jle:1, lea:1, jg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf62b3c, 0xf62b3c, 0xf62b0f, 0xf62b3e, 0xf62b3c, 0xf62b3c, 0xf62b3c, 0xf62b45

## Supported behavioral claims
A 40-instruction body over 92 retained bytes with 22 observed direct callers. Mnemonic profile: mov:8, push:5, cmp:5, pop:5, je:3, test:2, jmp:2, ja:1, jge:1, jle:1, lea:1, jg:1. Branch census: {"jumps_conditional": 8, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x42f6a (FUN_00e22eea), 0xa29f8 (FUN_00e829ca), 0xa50d0 (FUN_00e84fe7), 0xd0ad1 (FUN_00eb0ac3), 0xd1909 (FUN_00eb18fb), 0xd4e72 (GetObjectByTeamSlot). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x182aed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00f62aed push ebp
00f62aee mov ebp esp
00f62af0 push ebx
00f62af1 push esi
00f62af2 mov esi dword ptr [ebp + 8]
00f62af5 push edi
00f62af6 cmp esi 0x1ff
00f62afc ja 0xf62b3c
00f62afe test ecx ecx
00f62b00 je 0xf62b3c
00f62b02 push 0xf
00f62b04 pop edx
00f62b05 cmp esi edx
00f62b07 jge 0xf62b0f
00f62b09 mov eax dword ptr [ecx + esi*4 + 0x20]
00f62b0d jmp 0xf62b3e
00f62b0f mov ebx dword ptr [ecx + 0x820]
00f62b15 cmp ebx edx
00f62b17 jle 0xf62b3c
00f62b19 lea edi [ecx + 0x5c]
00f62b1c mov ecx dword ptr [edi]
00f62b1e test ecx ecx
00f62b20 je 0xf62b3c
00f62b22 mov eax dword ptr [ecx + 0x478]
00f62b28 mov eax dword ptr [eax + 0x16d0]
00f62b2e cmp eax esi
00f62b30 jg 0xf62b3c
00f62b32 je 0xf62b45
00f62b34 inc edx
00f62b35 add edi 4
00f62b38 cmp edx ebx
00f62b3a jl 0xf62b1c
```

## Acceptance
The per-RVA result in [acceptance-t486.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t486.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-486` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
