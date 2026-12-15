# FUN_00e2ece0 (0x4ece0)

- Ticket: T-332
- RVA: `0x4ece0` / VA: `0xe2ece0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 18 instructions
- Body SHA256: `05ea365dd111c1aabe5e08dfd9f66ef958b92a1ef7088817b1f1a354e47ade2e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x4ece0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ece0.txt`

<!-- procedure-contracts: 0x4ece0 -->

## Observed static contract
- Direct callees observed: 0x301ce0 (FUN_010e1ce0), 0x72ea4 (free)
- Direct callers observed (4 total): 0x301cec (FUN_010e1ce0), 0x301d01 (FUN_010e1ce0), 0x301d16 (FUN_010e1ce0), 0x301d2b (FUN_010e1ce0)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:2, call:2, test:1, je:1, add:1, cmp:1, jbe:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10e1ce0, 0xe2ecf7, 0xe52ea4, 0xe2ed03

## Supported behavioral claims
This body a 18-instruction body over 54 retained bytes with 4 observed direct callers. Mnemonic profile: mov:7, push:2, call:2, test:1, je:1, add:1, cmp:1, jbe:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x301ce0 (FUN_010e1ce0), 0x72ea4 (free). Direct callers (sample): 0x301cec (FUN_010e1ce0), 0x301d01 (FUN_010e1ce0), 0x301d16 (FUN_010e1ce0), 0x301d2b (FUN_010e1ce0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ece0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e2ece0 push esi
00e2ece1 mov esi ecx
00e2ece3 call 0x10e1ce0
00e2ece8 mov eax dword ptr [esi]
00e2ecea test eax eax
00e2ecec je 0xe2ecf7
00e2ecee push eax
00e2ecef call 0xe52ea4
00e2ecf4 add esp 4
00e2ecf7 cmp dword ptr [0xb640358] 0
00e2ecfe jbe 0xe2ed03
00e2ed00 mov byte ptr [esi] 0
00e2ed03 mov eax dword ptr [0xb64036c]
00e2ed08 mov dword ptr [esi] eax
00e2ed0a mov eax esi
00e2ed0c mov dword ptr [0xb64036c] esi
00e2ed12 pop esi
00e2ed13 ret 4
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
