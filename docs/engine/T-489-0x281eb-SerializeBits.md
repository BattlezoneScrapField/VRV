# SerializeBits (0x281eb)

- Ticket: T-489
- RVA: `0x281eb` / VA: `0xe081eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 20 instructions
- Body SHA256: `6a2918ca79a69ddf18493f1a9ea7204761376c5e50f347a3bc38944dd4c21997`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-489-0x281eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x281eb.txt`

<!-- procedure-contracts: 0x281eb -->

## Observed static contract
- Direct callees observed: 0x2939f5 (FUN_010739f5), 0x293ad4 (FUN_01073ad4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:7, mov:2, cmp:2, call:2, jmp:2, je:1, ja:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xe08206, 0x10739f5, 0xe0821e, 0xe08210, 0xe0821e, 0x1073ad4

## Supported behavioral claims
A 20-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:2, cmp:2, call:2, jmp:2, je:1, ja:1, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2939f5 (FUN_010739f5), 0x293ad4 (FUN_01073ad4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x281eb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e081eb push ebp
00e081ec mov ebp esp
00e081ee cmp byte ptr [ebp + 8] 0
00e081f2 je 0xe08206
00e081f4 push dword ptr [ebp + 0x14]
00e081f7 push dword ptr [ebp + 0x10]
00e081fa push dword ptr [ebp + 0xc]
00e081fd call 0x10739f5
00e08202 mov al 1
00e08204 jmp 0xe0821e
00e08206 cmp dword ptr [ebp + 0x10] 0
00e0820a ja 0xe08210
00e0820c xor al al
00e0820e jmp 0xe0821e
00e08210 push dword ptr [ebp + 0x14]
00e08213 push dword ptr [ebp + 0x10]
00e08216 push dword ptr [ebp + 0xc]
00e08219 call 0x1073ad4
00e0821e pop ebp
00e0821f ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t489.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t489.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-489` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
