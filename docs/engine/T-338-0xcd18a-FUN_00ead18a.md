# FUN_00ead18a (0xcd18a)

- Ticket: T-338
- RVA: `0xcd18a` / VA: `0xead18a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 22 instructions
- Body SHA256: `52f0514449d8f434c0c801c6f852e08d58699eb7682e869fc05f9969a508f468`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcd18a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd18a.txt`

<!-- procedure-contracts: 0xcd18a -->

## Observed static contract
- Direct callees observed: 0xcd109 (FUN_00ead109), 0xcd133 (FUN_00ead133)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, pop:5, push:3, cmp:2, call:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xead1b0, 0xead109, 0xead133, 0xead1b9, 0xead0d8

## Supported behavioral claims
This body a 22-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, pop:5, push:3, cmp:2, call:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcd109 (FUN_00ead109), 0xcd133 (FUN_00ead133). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd18a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00ead18a push esi
00ead18b push edi
00ead18c mov esi ecx
00ead18e push 8
00ead190 pop edi
00ead191 cmp dword ptr [esi + 0x34] edi
00ead194 je 0xead1b0
00ead196 call 0xead109
00ead19b mov eax dword ptr [esi + 0x34]
00ead19e mov ecx esi
00ead1a0 mov dword ptr [esi + 0x30] eax
00ead1a3 mov dword ptr [esi + 0x34] edi
00ead1a6 call 0xead133
00ead1ab cmp dword ptr [esi + 0x34] edi
00ead1ae jne 0xead1b9
00ead1b0 pop edi
00ead1b1 mov ecx esi
00ead1b3 pop esi
00ead1b4 jmp 0xead0d8
00ead1b9 pop edi
00ead1ba pop esi
00ead1bb ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
