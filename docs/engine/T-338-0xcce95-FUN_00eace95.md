# FUN_00eace95 (0xcce95)

- Ticket: T-338
- RVA: `0xcce95` / VA: `0xeace95`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 579 bytes, decoded 579 bytes, 160 instructions
- Body SHA256: `302323dafa0a949b96d13b813acbe6d50459314ae413be09b415bf33d007474e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcce95.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcce95.txt`

<!-- procedure-contracts: 0xcce95 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa325a (FUN_00e8325a), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 15, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:73, movss:12, cmp:8, call:7, push:6, jmp:6, test:6, je:6, jne:5, pop:4, subss:3, mulss:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 29
- Image immediates referenced: 0xeaced0, 0xead0d3, 0xead0cc, 0xeaceed, 0xead0cc, 0xdeabb1, 0xead067, 0xeacfd9

## Supported behavioral claims
This body a 160-instruction body over 579 retained bytes with 0 observed direct callers. Mnemonic profile: mov:73, movss:12, cmp:8, call:7, push:6, jmp:6, test:6, je:6. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 15, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa325a (FUN_00e8325a), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xcce95; no runtime behavior is claimed.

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
00eace95 push ebp
00eace96 mov ebp esp
00eace98 sub esp 0x1c
00eace9b push ebx
00eace9c push esi
00eace9d push edi
00eace9e mov edi ecx
00eacea0 mov byte ptr [ebp - 1] 1
00eacea4 mov dword ptr [ebp - 0x1c] edi
00eacea7 mov ecx dword ptr [edi + 0x14]
00eaceaa mov eax dword ptr [ecx + 0x2e8]
00eaceb0 and eax 0xf
00eaceb3 mov dword ptr [ebp - 0x14] eax
00eaceb6 mov eax dword ptr [ecx + 0x930]
00eacebc cmp eax dword ptr [ecx + 0x934]
00eacec2 jl 0xeaced0
00eacec4 mov dword ptr [edi + 0x34] 3
00eacecb jmp 0xead0d3
00eaced0 mov edx dword ptr [ecx + 0x49c]
00eaced6 test edx edx
00eaced8 je 0xead0cc
00eacede test eax eax
00eacee0 jg 0xeaceed
00eacee2 mov eax dword ptr [edx]
00eacee4 cmp eax dword ptr [edx + 4]
00eacee7 jge 0xead0cc
00eaceed mov ebx dword ptr [0x126d92c]
00eacef3 mov dword ptr [ebp - 8] ebx
00eacef6 call 0xdeabb1
00eacefb lea ecx [eax + 0x30]
00eacefe mov dword ptr [ebp - 0x10] ecx
00eacf01 jmp 0xead067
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
