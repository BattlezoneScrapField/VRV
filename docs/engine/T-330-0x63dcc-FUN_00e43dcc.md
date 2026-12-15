# FUN_00e43dcc (0x63dcc)

- Ticket: T-330
- RVA: `0x63dcc` / VA: `0xe43dcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 28 instructions
- Body SHA256: `558f4f0423a7db80fed5bdf7c736fe0cbe16e356bfd883f672aaf4be42dabdbd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x63dcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x63dcc.txt`

<!-- procedure-contracts: 0x63dcc -->

## Observed static contract
- Direct callees observed: 0x63d39 (FUN_00e43d39), 0x63d39 (FUN_00e43d39)
- Direct callers observed (2 total): 0x617ef (FUN_00e41700), 0x6186b (FUN_00e41813)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, lea:3, call:3, pop:3, cmp:1, jge:1, sub:1, dec:1, imul:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe43e00, 0xe43d39, 0xe43d39, 0x11335fc

## Supported behavioral claims
This body a 28-instruction body over 61 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:6, lea:3, call:3, pop:3, cmp:1, jge:1, sub:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x63d39 (FUN_00e43d39), 0x63d39 (FUN_00e43d39). Direct callers (sample): 0x617ef (FUN_00e41700), 0x6186b (FUN_00e41813). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x63dcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00e43dcc push ebx
00e43dcd push esi
00e43dce push edi
00e43dcf mov edi ecx
00e43dd1 mov ebx edx
00e43dd3 mov esi dword ptr [edi]
00e43dd5 lea eax [esi - 1]
00e43dd8 cmp ebx eax
00e43dda jge 0xe43e00
00e43ddc sub esi ebx
00e43dde lea edx [ebx + 1]
00e43de1 dec esi
00e43de2 imul esi dword ptr [edi + 8]
00e43de6 push esi
00e43de7 call 0xe43d39
00e43dec push eax
00e43ded mov edx ebx
00e43def call 0xe43d39
00e43df4 push eax
00e43df5 call dword ptr [0x11335fc]
00e43dfb mov esi dword ptr [edi]
00e43dfd add esp 0xc
00e43e00 lea eax [esi - 1]
00e43e03 mov dword ptr [edi] eax
00e43e05 pop edi
00e43e06 pop esi
00e43e07 pop ebx
00e43e08 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
