# FUN_00faa06e (0x1ca06e)

- Ticket: T-438
- RVA: `0x1ca06e` / VA: `0xfaa06e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 27 instructions
- Body SHA256: `c7a12946d2cf72cd2847b250b9f5fe94fc151968f80e52eb4f1b6696475713e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-438-0x1ca06e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca06e.txt`

<!-- procedure-contracts: 0x1ca06e -->

## Observed static contract
- Direct callees observed: 0x318847 (FUN_010f8847)
- Direct callers observed (1 total): 0x1c9546 (FUN_00fa8c86)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:6, pop:5, cmp:4, mov:2, je:2, call:2, inc:2, xor:1, jne:1, jle:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfaa0ab, 0xfaa0a3, 0x1133928, 0xfaa0a2, 0x10f8847, 0xfaa081

## Supported behavioral claims
This body a 27-instruction body over 63 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, pop:5, cmp:4, mov:2, je:2, call:2, inc:2, xor:1, jne:1, jle:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x318847 (FUN_010f8847). Direct callers (sample): 0x1c9546 (FUN_00fa8c86). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ca06e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00faa06e cmp dword ptr [0x129a99c] 0
00faa075 push ebx
00faa076 mov ebx ecx
00faa078 je 0xfaa0ab
00faa07a push esi
00faa07b push edi
00faa07c push 0x61
00faa07e xor edi edi
00faa080 pop esi
00faa081 cmp byte ptr [esi + 0x129a13f] 0
00faa088 je 0xfaa0a3
00faa08a push ebx
00faa08b call dword ptr [0x1133928]
00faa091 pop ecx
00faa092 cmp esi eax
00faa094 jne 0xfaa0a2
00faa096 mov ecx dword ptr [0x129a99c]
00faa09c push edi
00faa09d call 0x10f8847
00faa0a2 inc edi
00faa0a3 inc esi
00faa0a4 cmp esi 0x7a
00faa0a7 jle 0xfaa081
00faa0a9 pop edi
00faa0aa pop esi
00faa0ab pop ebx
00faa0ac ret
```

## Acceptance
The per-RVA result in [acceptance-t438.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t438.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-438` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
