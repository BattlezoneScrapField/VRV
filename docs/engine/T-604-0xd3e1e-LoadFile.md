# LoadFile (0xd3e1e)

- Ticket: T-604
- RVA: `0xd3e1e` / VA: `0xeb3e1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 40 instructions
- Body SHA256: `516c58c65d6ef22199bc0bf571a4b76a28c063f6b111a3e3360cdaaea433277b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3e1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3e1e.txt`

<!-- procedure-contracts: 0xd3e1e -->

## Observed static contract
- Direct callees observed: 0x65126 (FUN_00e45126), 0x74575 (memcpy), 0x651f3 (FUN_00e451f3), 0x651f3 (FUN_00e451f3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:8, call:6, pop:4, jmp:2, cmp:2, test:1, jne:1, and:1, jb:1, je:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe45126, 0xeb3e38, 0xeb3e73, 0xeb3e6a, 0xeb3e6a, 0xe54575, 0xe451f3, 0xeb3e75

## Supported behavioral claims
A 40-instruction body over 90 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:8, call:6, pop:4, jmp:2, cmp:2, test:1, jne:1, and:1, jb:1, je:1, add:1. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x65126 (FUN_00e45126), 0x74575 (memcpy), 0x651f3 (FUN_00e451f3), 0x651f3 (FUN_00e451f3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3e1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00eb3e1e push ebp
00eb3e1f mov ebp esp
00eb3e21 push esi
00eb3e22 push dword ptr [ebp + 8]
00eb3e25 call 0xe45126
00eb3e2a mov esi eax
00eb3e2c pop ecx
00eb3e2d test esi esi
00eb3e2f jne 0xeb3e38
00eb3e31 mov eax dword ptr [ebp + 0x10]
00eb3e34 and dword ptr [eax] esi
00eb3e36 jmp 0xeb3e73
00eb3e38 mov eax dword ptr [esi]
00eb3e3a mov ecx esi
00eb3e3c call dword ptr [eax + 4]
00eb3e3f mov ecx dword ptr [ebp + 0x10]
00eb3e42 cmp dword ptr [ecx] eax
00eb3e44 jb 0xeb3e6a
00eb3e46 cmp dword ptr [ebp + 0xc] 0
00eb3e4a je 0xeb3e6a
00eb3e4c push eax
00eb3e4d mov eax dword ptr [esi]
00eb3e4f mov ecx esi
00eb3e51 call dword ptr [eax + 0x18]
00eb3e54 push eax
00eb3e55 push dword ptr [ebp + 0xc]
00eb3e58 call 0xe54575
00eb3e5d push esi
00eb3e5e call 0xe451f3
00eb3e63 add esp 0x10
00eb3e66 mov al 1
00eb3e68 jmp 0xeb3e75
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
