# FUN_00ebd1bd (0xdd1bd)

- Ticket: T-332
- RVA: `0xdd1bd` / VA: `0xebd1bd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 25 instructions
- Body SHA256: `04cc6ad12190ebf237bdae4be33703d0ede57875d10634c09a29e1a95b0a3f20`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdd1bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd1bd.txt`

<!-- procedure-contracts: 0xdd1bd -->

## Observed static contract
- Direct callees observed: 0xdd064 (FUN_00ebd064), 0xdcf73 (FUN_00ebcf73), 0xdd02b (FUN_00ebd02b), 0xdd064 (FUN_00ebd064)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, call:4, je:3, cmp:2, sub:2, jne:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebd206, 0xebd064, 0xebd206, 0xebd1f4, 0xebd1fd, 0xebcf73, 0xebd1fd, 0xebd02b

## Supported behavioral claims
This body a 25-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, call:4, je:3, cmp:2, sub:2, jne:1, jmp:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xdd064 (FUN_00ebd064), 0xdcf73 (FUN_00ebcf73), 0xdd02b (FUN_00ebd02b), 0xdd064 (FUN_00ebd064). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdd1bd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ebd1bd push esi
00ebd1be mov esi ecx
00ebd1c0 cmp dword ptr [esi + 0x11c] 0x13
00ebd1c7 je 0xebd206
00ebd1c9 push 2
00ebd1cb call 0xebd064
00ebd1d0 cmp dword ptr [esi + 0x12c] 0x13
00ebd1d7 je 0xebd206
00ebd1d9 mov eax dword ptr [esi + 0x11c]
00ebd1df sub eax 1
00ebd1e2 je 0xebd1f4
00ebd1e4 sub eax 7
00ebd1e7 jne 0xebd1fd
00ebd1e9 push 3
00ebd1eb mov ecx esi
00ebd1ed call 0xebcf73
00ebd1f2 jmp 0xebd1fd
00ebd1f4 push 3
00ebd1f6 mov ecx esi
00ebd1f8 call 0xebd02b
00ebd1fd push 4
00ebd1ff mov ecx esi
00ebd201 call 0xebd064
00ebd206 pop esi
00ebd207 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
