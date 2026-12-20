# FUN_010fff7d (0x31ff7d)

- Ticket: T-640
- RVA: `0x31ff7d` / VA: `0x10fff7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `35fee8bdccf15b4165072f2287cb43c93d97283a80b32940b4a0101d1e1b8275`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-640-0x31ff7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31ff7d.txt`

<!-- procedure-contracts: 0x31ff7d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x315b18 (FUN_010f5b08), 0x31cbaf (FUN_010fca59)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: call:2, test:1, mov:1, push:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10fff8f, 0x10fff92

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 2 observed direct callers. Mnemonic profile: call:2, test:1, mov:1, push:1, je:1, jmp:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x315b18 (FUN_010f5b08), 0x31cbaf (FUN_010fca59). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31ff7d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
010fff7d test byte ptr [ecx + 0x118] 0x10
010fff84 mov eax dword ptr [ecx]
010fff86 push 1
010fff88 je 0x10fff8f
010fff8a call dword ptr [eax + 0x38]
010fff8d jmp 0x10fff92
010fff8f call dword ptr [eax + 0x34]
010fff92 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t640.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t640.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-640` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
