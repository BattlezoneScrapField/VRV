# FUN_00ede0aa (0xfe0aa)

- Ticket: T-605
- RVA: `0xfe0aa` / VA: `0xede0aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 142 bytes, decoded 142 bytes, 39 instructions
- Body SHA256: `d269bbe93bbaf6194c8e52b9f1206c6da50b6e39885275dbe1f4f95e3944bad2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfe0aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe0aa.txt`

<!-- procedure-contracts: 0xfe0aa -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (15 total): 0xfdb1b (FUN_00eddb07), 0xfdb30 (FUN_00eddb07), 0xfdb57 (FUN_00eddb07), 0xfdb70 (FUN_00eddb07), 0xfdb89 (FUN_00eddb07), 0xfdba2 (FUN_00eddb07), 0xfe2e8 (FUN_00ede2a0), 0xfe2f9 (FUN_00ede2a0)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:9, call:4, pop:3, je:2, test:2, jmp:2, cmp:1, jne:1, add:1, and:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xede134, 0x1106e78, 0xede10c, 0x11947f8, 0x1185e58, 0x1193504, 0x110d6a8, 0xede134

## Supported behavioral claims
A 39-instruction body over 142 retained bytes with 15 observed direct callers. Mnemonic profile: mov:11, push:9, call:4, pop:3, je:2, test:2, jmp:2, cmp:1, jne:1, add:1, and:1, or:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xfdb1b (FUN_00eddb07), 0xfdb30 (FUN_00eddb07), 0xfdb57 (FUN_00eddb07), 0xfdb70 (FUN_00eddb07), 0xfdb89 (FUN_00eddb07), 0xfdba2 (FUN_00eddb07). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfe0aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00ede0aa cmp byte ptr [0x148c206] 0
00ede0b1 push ebx
00ede0b2 push esi
00ede0b3 push edi
00ede0b4 mov bl dl
00ede0b6 mov edi ecx
00ede0b8 je 0xede134
00ede0ba push 0
00ede0bc push edi
00ede0bd call 0x1106e78
00ede0c2 mov esi eax
00ede0c4 test esi esi
00ede0c6 jne 0xede10c
00ede0c8 push edi
00ede0c9 push 0x11947f8
00ede0ce push 0xb642054
00ede0d3 mov dword ptr [0xb642060] 0x1185e58
00ede0dd mov dword ptr [0xb642058] 0x1193504
00ede0e7 mov dword ptr [0xb64205c] 0xa58
00ede0f1 mov dword ptr [0xb642064] 2
00ede0fb mov byte ptr [0xb642069] 1
00ede102 call 0x110d6a8
00ede107 add esp 0xc
00ede10a jmp 0xede134
00ede10c mov ecx esi
00ede10e push 1
00ede110 test bl bl
00ede112 je 0xede125
00ede114 and dword ptr [esi + 0x118] 0xfffffdff
00ede11e mov eax dword ptr [esi]
00ede120 call dword ptr [eax + 0x34]
00ede123 jmp 0xede134
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
