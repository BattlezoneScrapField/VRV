# FUN_00ebbe28 (0xdbe28)

- Ticket: T-338
- RVA: `0xdbe28` / VA: `0xebbe28`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 18 instructions
- Body SHA256: `7d539da03649fae68603cd6cf0bd237fc92ef28ae236f8a803d07b8751e5977d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdbe28.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbe28.txt`

<!-- procedure-contracts: 0xdbe28 -->

## Observed static contract
- Direct callees observed: 0x156c38 (FUN_00f36c38)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebbe51, 0xebbe48, 0xf36c38

## Supported behavioral claims
This body a 18-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x156c38 (FUN_00f36c38). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdbe28; no runtime behavior is claimed.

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
00ebbe28 push esi
00ebbe29 mov esi ecx
00ebbe2b mov ecx dword ptr [esi + 0x38]
00ebbe2e mov eax dword ptr [ecx]
00ebbe30 call dword ptr [eax + 0x18]
00ebbe33 test al al
00ebbe35 je 0xebbe51
00ebbe37 mov ecx dword ptr [esi + 0x34]
00ebbe3a cmp dword ptr [ecx + 0x440] 0x1d
00ebbe41 jne 0xebbe48
00ebbe43 call 0xf36c38
00ebbe48 mov dword ptr [esi + 0x24] 3
00ebbe4f pop esi
00ebbe50 ret
00ebbe51 mov ecx dword ptr [esi + 0x38]
00ebbe54 pop esi
00ebbe55 mov eax dword ptr [ecx]
00ebbe57 jmp dword ptr [eax + 0x1c]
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
