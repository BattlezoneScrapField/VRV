# FUN_00eae19b (0xce19b)

- Ticket: T-338
- RVA: `0xce19b` / VA: `0xeae19b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 579 bytes, decoded 579 bytes, 160 instructions
- Body SHA256: `1b5773d57f0573a2df94f4f1c946e2f2bfc9a570488bcb55d44f14f922a97938`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xce19b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce19b.txt`

<!-- procedure-contracts: 0xce19b -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa325a (FUN_00e8325a), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 15, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:73, movss:12, cmp:8, call:7, push:6, jmp:6, test:6, je:6, jne:5, pop:4, subss:3, mulss:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 29
- Image immediates referenced: 0xeae1d6, 0xeae3d9, 0xeae3d2, 0xeae1f3, 0xeae3d2, 0xdeabb1, 0xeae36d, 0xeae2df

## Supported behavioral claims
This body a 160-instruction body over 579 retained bytes with 0 observed direct callers. Mnemonic profile: mov:73, movss:12, cmp:8, call:7, push:6, jmp:6, test:6, je:6. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 15, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa325a (FUN_00e8325a), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xce19b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 160 instructions)
```asm
00eae19b push ebp
00eae19c mov ebp esp
00eae19e sub esp 0x1c
00eae1a1 push ebx
00eae1a2 push esi
00eae1a3 push edi
00eae1a4 mov edi ecx
00eae1a6 mov byte ptr [ebp - 1] 1
00eae1aa mov dword ptr [ebp - 0x1c] edi
00eae1ad mov ecx dword ptr [edi + 0x14]
00eae1b0 mov eax dword ptr [ecx + 0x2e8]
00eae1b6 and eax 0xf
00eae1b9 mov dword ptr [ebp - 0x14] eax
00eae1bc mov eax dword ptr [ecx + 0xa00]
00eae1c2 cmp eax dword ptr [ecx + 0xa04]
00eae1c8 jl 0xeae1d6
00eae1ca mov dword ptr [edi + 0x34] 3
00eae1d1 jmp 0xeae3d9
00eae1d6 mov edx dword ptr [ecx + 0x49c]
00eae1dc test edx edx
00eae1de je 0xeae3d2
00eae1e4 test eax eax
00eae1e6 jg 0xeae1f3
00eae1e8 mov eax dword ptr [edx]
00eae1ea cmp eax dword ptr [edx + 4]
00eae1ed jge 0xeae3d2
00eae1f3 mov ebx dword ptr [0x126d92c]
00eae1f9 mov dword ptr [ebp - 8] ebx
00eae1fc call 0xdeabb1
00eae201 lea ecx [eax + 0x30]
00eae204 mov dword ptr [ebp - 0x10] ecx
00eae207 jmp 0xeae36d
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
