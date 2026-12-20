# SwapTeamStratColors (0xd315b)

- Ticket: T-604
- RVA: `0xd315b` / VA: `0xeb315b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 9 instructions
- Body SHA256: `ac81940be909aa0f3ea6adc6d8bc66424cd5a6f2f5409a2e6366ec1b0dcde549`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd315b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd315b.txt`

<!-- procedure-contracts: 0xd315b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x192ea2 (FUN_00f72e26)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, add:1, cmp:1, jle:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb3160

## Supported behavioral claims
A 9-instruction body over 27 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, add:1, cmp:1, jle:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x192ea2 (FUN_00f72e26). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd315b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb315b mov edx 0x16ae4e0
00eb3160 mov eax dword ptr [edx]
00eb3162 mov ecx dword ptr [edx + 0x14]
00eb3165 mov dword ptr [edx] ecx
00eb3167 mov dword ptr [edx + 0x14] eax
00eb316a add edx 4
00eb316d cmp edx 0x16ae4f0
00eb3173 jle 0xeb3160
00eb3175 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
