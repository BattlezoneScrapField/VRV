# GetVarItemStr (0xd5e52)

- Ticket: T-605
- RVA: `0xd5e52` / VA: `0xeb5e52`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 18 instructions
- Body SHA256: `130efad16d6a1f94833afa5cd09d3f96c7cad2dd866d2f14a2b58d96ea5bc401`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5e52.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5e52.txt`

<!-- procedure-contracts: 0xd5e52 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:4, call:2, cmp:2, pop:2, ret:2, push:1, test:1, je:1, jne:1, jb:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11135b6, 0xeb5e78, 0xeb5e78, 0x11141ea, 0xeb5e7a

## Supported behavioral claims
A 18-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:2, cmp:2, pop:2, ret:2, push:1, test:1, je:1, jne:1, jb:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5e52; no runtime behavior is claimed.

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
00eb5e52 push ebp
00eb5e53 mov ebp esp
00eb5e55 mov ecx dword ptr [ebp + 8]
00eb5e58 call 0x11135b6
00eb5e5d test eax eax
00eb5e5f je 0xeb5e78
00eb5e61 cmp dword ptr [eax + 0x1c] 1
00eb5e65 jne 0xeb5e78
00eb5e67 mov ecx eax
00eb5e69 call 0x11141ea
00eb5e6e cmp dword ptr [eax + 0x14] 0x10
00eb5e72 jb 0xeb5e7a
00eb5e74 mov eax dword ptr [eax]
00eb5e76 pop ebp
00eb5e77 ret
00eb5e78 xor eax eax
00eb5e7a pop ebp
00eb5e7b ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
