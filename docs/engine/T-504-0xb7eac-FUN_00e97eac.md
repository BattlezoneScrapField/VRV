# FUN_00e97eac (0xb7eac)

- Ticket: T-504
- RVA: `0xb7eac` / VA: `0xe97eac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 26 instructions
- Body SHA256: `7119033135e2f1e5cc10ed95f318709ff3c5d147512b2baccd75c09b1443d13c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-504-0xb7eac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb7eac.txt`

<!-- procedure-contracts: 0xb7eac -->

## Observed static contract
- Direct callees observed: 0xe1be6 (FUN_00ec1be6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, sub:4, je:4, jmp:2, and:2, push:1, dec:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe97ee0, 0xe97ece, 0xe97ee0, 0xe97ee0, 0xec1be6, 0xe97eec, 0xe97eec

## Supported behavioral claims
A 26-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, sub:4, je:4, jmp:2, and:2, push:1, dec:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe1be6 (FUN_00ec1be6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb7eac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e97eac push esi
00e97ead mov esi ecx
00e97eaf mov eax dword ptr [esi + 0x24]
00e97eb2 sub eax 7
00e97eb5 je 0xe97ee0
00e97eb7 dec eax
00e97eb8 sub eax 1
00e97ebb je 0xe97ece
00e97ebd sub eax 1
00e97ec0 je 0xe97ee0
00e97ec2 sub eax 1
00e97ec5 je 0xe97ee0
00e97ec7 call 0xec1be6
00e97ecc jmp 0xe97eec
00e97ece mov eax dword ptr [esi + 0x34]
00e97ed1 mov eax dword ptr [eax + 0x448]
00e97ed7 mov dword ptr [esi + 0x40] eax
00e97eda mov byte ptr [esi + 0x44] 0
00e97ede jmp 0xe97eec
00e97ee0 mov eax dword ptr [esi + 0x34]
00e97ee3 mov eax dword ptr [eax + 0x444]
00e97ee9 mov dword ptr [esi + 0x3c] eax
00e97eec and dword ptr [esi + 0x28] 0
00e97ef0 and dword ptr [esi + 0x2c] 0
00e97ef4 pop esi
00e97ef5 ret
```

## Acceptance
The per-RVA result in [acceptance-t504.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t504.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-504` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
