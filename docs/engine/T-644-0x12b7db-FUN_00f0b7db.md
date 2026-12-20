# FUN_00f0b7db (0x12b7db)

- Ticket: T-644
- RVA: `0x12b7db` / VA: `0xf0b7db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 15 instructions
- Body SHA256: `ef69074f8cff9bf69784a7a842f7393c77397a20e4eb79b476779da0a77083bd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-644-0x12b7db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12b7db.txt`

<!-- procedure-contracts: 0x12b7db -->

## Observed static contract
- Direct callees observed: 0x19080 (FUN_00df9080)
- Direct callers observed (1 total): 0xd220b (GetQueuedItem)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, test:1, js:1, cmp:1, jge:1, add:1, call:1, jmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf0b7fd, 0xf0b7fd, 0xdf9080, 0xf0b7ff

## Supported behavioral claims
A 15-instruction body over 40 retained bytes with 1 observed direct caller. Mnemonic profile: mov:3, push:2, test:1, js:1, cmp:1, jge:1, add:1, call:1, jmp:1, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x19080 (FUN_00df9080). Direct callers (sample): 0xd220b (GetQueuedItem). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12b7db; no runtime behavior is claimed.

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
00f0b7db push ebp
00f0b7dc mov ebp esp
00f0b7de mov eax dword ptr [ebp + 8]
00f0b7e1 test eax eax
00f0b7e3 js 0xf0b7fd
00f0b7e5 cmp eax dword ptr [ecx + 0x870]
00f0b7eb jge 0xf0b7fd
00f0b7ed push eax
00f0b7ee add ecx 0x860
00f0b7f4 call 0xdf9080
00f0b7f9 mov eax dword ptr [eax]
00f0b7fb jmp 0xf0b7ff
00f0b7fd xor eax eax
00f0b7ff pop ebp
00f0b800 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t644.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t644.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-644` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
