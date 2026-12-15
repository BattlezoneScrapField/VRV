# FUN_00eab0ca (0xcb0ca)

- Ticket: T-548
- RVA: `0xcb0ca` / VA: `0xeab0ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 28 instructions
- Body SHA256: `c9c093235477b09a0df04961febd92e1c8b20871d2380dd4edb5520cc98f56b0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-548-0xcb0ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb0ca.txt`

<!-- procedure-contracts: 0xcb0ca -->

## Observed static contract
- Direct callees observed: 0xbee3 (FUN_00debee3), 0xc3657 (FUN_00ea3657)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:9, call:4, pop:3, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdebee3, 0x118a4b8, 0x118b014, 0xea3657

## Supported behavioral claims
A 28-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:9, call:4, pop:3, lea:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xbee3 (FUN_00debee3), 0xc3657 (FUN_00ea3657). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb0ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eab0ca push ebp
00eab0cb mov ebp esp
00eab0cd push esi
00eab0ce mov esi dword ptr [ebp + 8]
00eab0d1 push edi
00eab0d2 mov edi ecx
00eab0d4 mov ecx esi
00eab0d6 push dword ptr [edi + 0x170]
00eab0dc call 0xdebee3
00eab0e1 mov edx dword ptr [esi]
00eab0e3 mov ecx esi
00eab0e5 push 0x118a4b8
00eab0ea push eax
00eab0eb call dword ptr [edx + 0xd8]
00eab0f1 mov edx dword ptr [esi]
00eab0f3 lea eax [edi + 0x174]
00eab0f9 push 0x118b014
00eab0fe push 4
00eab100 push eax
00eab101 mov ecx esi
00eab103 call dword ptr [edx + 0x3c]
00eab106 push esi
00eab107 mov ecx edi
00eab109 call 0xea3657
00eab10e pop edi
00eab10f pop esi
00eab110 pop ebp
00eab111 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t548.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t548.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-548` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
