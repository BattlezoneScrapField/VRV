# FUN_00e1f1ab (0x3f1ab)

- Ticket: T-337
- RVA: `0x3f1ab` / VA: `0xe1f1ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 23 instructions
- Body SHA256: `83deced0a955446f4bd8dcf9cf2b8f6eae9d496f9f6e94aaa7398d38c4848c15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x3f1ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3f1ab.txt`

<!-- procedure-contracts: 0x3f1ab -->

## Observed static contract
- Direct callees observed: 0x3f246 (FUN_00e1f246)
- Direct callers observed (1 total): 0x3ef81 (FUN_00e1eeaf)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, test:2, and:1, xor:1, jne:1, jmp:1, je:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe1f1be, 0xe1f1c0, 0xe1f1c9, 0xe1f246

## Supported behavioral claims
This body a 23-instruction body over 50 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:5, test:2, and:1, xor:1, jne:1, jmp:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3f246 (FUN_00e1f246). Direct callers (sample): 0x3ef81 (FUN_00e1eeaf). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3f1ab; no runtime behavior is claimed.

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
00e1f1ab push ebp
00e1f1ac mov ebp esp
00e1f1ae and esp 0xfffffff8
00e1f1b1 mov ecx dword ptr [ebp + 0x14]
00e1f1b4 xor eax eax
00e1f1b6 test ecx ecx
00e1f1b8 jne 0xe1f1be
00e1f1ba mov ecx eax
00e1f1bc jmp 0xe1f1c0
00e1f1be mov ecx dword ptr [ecx]
00e1f1c0 mov edx dword ptr [ebp + 8]
00e1f1c3 test edx edx
00e1f1c5 je 0xe1f1c9
00e1f1c7 mov eax dword ptr [edx]
00e1f1c9 push dword ptr [ebp + 0x1c]
00e1f1cc push ecx
00e1f1cd push dword ptr [ebp + 0x10]
00e1f1d0 push eax
00e1f1d1 call 0xe1f246
00e1f1d6 add esp 0x10
00e1f1d9 mov esp ebp
00e1f1db pop ebp
00e1f1dc ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
