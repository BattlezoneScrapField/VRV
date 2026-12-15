# FUN_00e1be5e (0x3be5e)

- Ticket: T-333
- RVA: `0x3be5e` / VA: `0xe1be5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `4abb9f842a0acf6a018f8a55c2ecbf717e10a1ba894d8db73a98d89642b7f2b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3be5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3be5e.txt`

<!-- procedure-contracts: 0x3be5e -->

## Observed static contract
- Direct callees observed: 0x22f148 (FUN_0100f148), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11bf598, 0x100f148, 0xe1be95, 0xe1be88, 0x110c88b, 0xe1be95, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22f148 (FUN_0100f148), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3be5e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e1be5e push ebp
00e1be5f mov ebp esp
00e1be61 push esi
00e1be62 mov esi ecx
00e1be64 mov dword ptr [esi] 0x11bf598
00e1be6a call 0x100f148
00e1be6f test byte ptr [ebp + 8] 1
00e1be73 je 0xe1be95
00e1be75 test byte ptr [ebp + 8] 4
00e1be79 jne 0xe1be88
00e1be7b push esi
00e1be7c mov ecx 0x18619b0
00e1be81 call 0x110c88b
00e1be86 jmp 0xe1be95
00e1be88 push 0x5c0
00e1be8d push esi
00e1be8e call 0xdeabb0
00e1be93 pop ecx
00e1be94 pop ecx
00e1be95 mov eax esi
00e1be97 pop esi
00e1be98 pop ebp
00e1be99 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
