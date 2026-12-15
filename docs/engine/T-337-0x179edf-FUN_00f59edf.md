# FUN_00f59edf (0x179edf)

- Ticket: T-337
- RVA: `0x179edf` / VA: `0xf59edf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 19 instructions
- Body SHA256: `ec3fc28b40edaca997eb84d960805918014ef114ec9dfef01eeb5627a732d09d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x179edf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x179edf.txt`

<!-- procedure-contracts: 0x179edf -->

## Observed static contract
- Direct callees observed: 0x17abec (FUN_00f5abec)
- Direct callers observed (1 total): 0x17a83d (FUN_00f5a82c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:5, test:2, je:2, pop:2, ret:2, push:1, call:1, and:1, jne:1, cmp:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf5abec, 0xf59f0f, 0xf59f0b, 0xf59f07

## Supported behavioral claims
This body a 19-instruction body over 52 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, test:2, je:2, pop:2, ret:2, push:1, call:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0x17abec (FUN_00f5abec). Direct callers (sample): 0x17a83d (FUN_00f5a82c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x179edf; no runtime behavior is claimed.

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
00f59edf push esi
00f59ee0 mov esi ecx
00f59ee2 call 0xf5abec
00f59ee7 test eax eax
00f59ee9 je 0xf59f0f
00f59eeb mov ecx dword ptr [esi + 0x2e0]
00f59ef1 mov edx dword ptr [eax + 0x810]
00f59ef7 and ecx 0xfffff
00f59efd test edx edx
00f59eff jne 0xf59f0b
00f59f01 mov dword ptr [eax + 0x810] ecx
00f59f07 mov al 1
00f59f09 pop esi
00f59f0a ret
00f59f0b cmp edx ecx
00f59f0d je 0xf59f07
00f59f0f xor al al
00f59f11 pop esi
00f59f12 ret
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
