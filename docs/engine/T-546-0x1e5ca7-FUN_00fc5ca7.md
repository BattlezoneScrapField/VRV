# FUN_00fc5ca7 (0x1e5ca7)

- Ticket: T-546
- RVA: `0x1e5ca7` / VA: `0xfc5ca7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 15 instructions
- Body SHA256: `20476289263b2b109b47df80805bf9bf0871ab1f7c754a1e0d03ffca5e20e423`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-546-0x1e5ca7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5ca7.txt`

<!-- procedure-contracts: 0x1e5ca7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1c97e2 (FUN_00fa8c86), 0x1ea3c2 (FUN_00fca357), 0x1ea5ef (FUN_00fca4b8), 0x1ea65b (FUN_00fca60c)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, cmp:2, add:2, jne:1, cmova:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc5cd8

## Supported behavioral claims
A 15-instruction body over 50 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, cmp:2, add:2, jne:1, cmova:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c97e2 (FUN_00fa8c86), 0x1ea3c2 (FUN_00fca357), 0x1ea5ef (FUN_00fca4b8), 0x1ea65b (FUN_00fca60c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5ca7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fc5ca7 mov edx ecx
00fc5ca9 cmp dword ptr [edx + 0x28] 1
00fc5cad jne 0xfc5cd8
00fc5caf mov eax dword ptr [0x12a8e18]
00fc5cb4 mov eax dword ptr [eax + 0x78]
00fc5cb7 add eax 0xfa
00fc5cbc mov dword ptr [edx + 0x30] eax
00fc5cbf mov eax dword ptr [0x12a8e18]
00fc5cc4 mov ecx dword ptr [eax + 0x78]
00fc5cc7 mov eax dword ptr [edx + 0x34]
00fc5cca add ecx 0x3e8
00fc5cd0 cmp eax ecx
00fc5cd2 cmova eax ecx
00fc5cd5 mov dword ptr [edx + 0x34] eax
00fc5cd8 ret
```

## Acceptance
The per-RVA result in [acceptance-t546.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t546.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-546` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
