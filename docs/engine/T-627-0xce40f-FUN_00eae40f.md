# FUN_00eae40f (0xce40f)

- Ticket: T-627
- RVA: `0xce40f` / VA: `0xeae40f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 14 instructions
- Body SHA256: `c9ce653eb9586e5325139a289251e2154f2b5a7a4be8ddb1916849c596ad3278`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-627-0xce40f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce40f.txt`

<!-- procedure-contracts: 0xce40f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xce49c (FUN_00eae490), 0xce4ed (~ExternalContextBase)
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: sub:5, je:4, jmp:3, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeae429, 0xeae434, 0xeae42f, 0xeae42a, 0xeadf09, 0xeae001, 0xeae0f1

## Supported behavioral claims
A 14-instruction body over 42 retained bytes with 2 observed direct callers. Mnemonic profile: sub:5, je:4, jmp:3, mov:1, ret:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xce49c (FUN_00eae490), 0xce4ed (~ExternalContextBase). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce40f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eae40f mov eax dword ptr [ecx + 0x30]
00eae412 sub eax 1
00eae415 je 0xeae429
00eae417 sub eax 1
00eae41a je 0xeae434
00eae41c sub eax 1
00eae41f je 0xeae42f
00eae421 sub eax 1
00eae424 je 0xeae42a
00eae426 sub eax 1
00eae429 ret
00eae42a jmp 0xeadf09
00eae42f jmp 0xeae001
00eae434 jmp 0xeae0f1
```

## Acceptance
The per-RVA result in [acceptance-t627.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t627.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-627` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
