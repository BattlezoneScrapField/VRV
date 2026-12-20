# FUN_00fa52db (0x1c52db)

- Ticket: T-606
- RVA: `0x1c52db` / VA: `0xfa52db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 19 instructions
- Body SHA256: `c0a25c8e17bd87c26c4a19a90082f2171240de29d0f1460c544d07ddbf4ab41b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c52db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c52db.txt`

<!-- procedure-contracts: 0x1c52db -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1c3060 (FUN_00fa2cd0)
- Branch census: `{"jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:4, test:3, cmp:2, je:1, js:1, jge:1, push:1, imul:1, setne:1, xor:1, cmovne:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa5319, 0xfa5319, 0xfa5319

## Supported behavioral claims
A 19-instruction body over 63 retained bytes with 1 observed direct caller. Mnemonic profile: mov:4, test:3, cmp:2, je:1, js:1, jge:1, push:1, imul:1, setne:1, xor:1, cmovne:1, pop:1. Branch census: {"jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c3060 (FUN_00fa2cd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c52db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00fa52db cmp byte ptr [0x129aa0d] 0
00fa52e2 je 0xfa5319
00fa52e4 test edx edx
00fa52e6 js 0xfa5319
00fa52e8 cmp edx dword ptr [0x129aa58]
00fa52ee jge 0xfa5319
00fa52f0 mov cl byte ptr [ecx + 4]
00fa52f3 push esi
00fa52f4 imul esi edx 0xf70
00fa52fa test cl cl
00fa52fc mov edx dword ptr [0x129aa54]
00fa5302 setne al
00fa5305 mov byte ptr [esi + edx + 0x3a] al
00fa5309 xor eax eax
00fa530b test cl cl
00fa530d cmovne eax dword ptr [0x129aa08]
00fa5314 mov dword ptr [esi + edx + 0x5c] eax
00fa5318 pop esi
00fa5319 ret
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
