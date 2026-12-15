# FUN_00fae88a (0x1ce88a)

- Ticket: T-329
- RVA: `0x1ce88a` / VA: `0xfae88a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 280 bytes, decoded 280 bytes, 84 instructions
- Body SHA256: `5384af8e0c136bbf948a9974fd2555783a091089abb01ab0d25027a354dd231d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ce88a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ce88a.txt`

<!-- procedure-contracts: 0x1ce88a -->

## Observed static contract
- Direct callees observed: 0x1ce9a2 (FUN_00fae9a2), 0x122af4 (FUN_00f02af4), 0x1ca0ad (FUN_00faa0ad), 0x1cb230 (FUN_00fab230)
- Direct callers observed (6 total): 0x1c70db (FUN_00fa7005), 0x1c9e52 (FUN_00fa9df9), 0x1cc434 (FUN_00fac29f), 0x1cc44f (FUN_00fac29f), 0x1cdb7d (FUN_00fadac6), 0x1cdf08 (FUN_00fadd80)
- Branch census: `{"calls_direct": 4, "calls_indirect": 11, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:24, call:15, push:11, je:8, cmp:7, test:5, jne:3, xor:3, jmp:3, inc:2, setne:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfae9a0, 0xfae9a0, 0xfae9a0, 0xfae9a2, 0xfae949, 0xfae90c, 0x11af7fc, 0xf02af4

## Supported behavioral claims
This body a 84-instruction body over 280 retained bytes with 6 observed direct callers. Mnemonic profile: mov:24, call:15, push:11, je:8, cmp:7, test:5, jne:3, xor:3. Branch census: {"calls_direct": 4, "calls_indirect": 11, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1ce9a2 (FUN_00fae9a2), 0x122af4 (FUN_00f02af4), 0x1ca0ad (FUN_00faa0ad), 0x1cb230 (FUN_00fab230). Direct callers (sample): 0x1c70db (FUN_00fa7005), 0x1c9e52 (FUN_00fa9df9), 0x1cc434 (FUN_00fac29f), 0x1cc44f (FUN_00fac29f), 0x1cdb7d (FUN_00fadac6), 0x1cdf08 (FUN_00fadd80). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ce88a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00fae88a cmp dword ptr [0x129a980] 0
00fae891 push esi
00fae892 mov esi ecx
00fae894 je 0xfae9a0
00fae89a cmp byte ptr [0x129a615] 0
00fae8a1 jne 0xfae9a0
00fae8a7 cmp byte ptr [0x12a229a] 0
00fae8ae je 0xfae9a0
00fae8b4 call 0xfae9a2
00fae8b9 mov ecx dword ptr [0x129a980]
00fae8bf mov eax dword ptr [ecx]
00fae8c1 test esi esi
00fae8c3 je 0xfae949
00fae8c9 xor esi esi
00fae8cb inc esi
00fae8cc push esi
00fae8cd call dword ptr [eax + 0x34]
00fae8d0 cmp byte ptr [0x129aa0d] 0
00fae8d7 jne 0xfae90c
00fae8d9 xor edx edx
00fae8db mov ecx 0x11af7fc
00fae8e0 call 0xf02af4
00fae8e5 cmp byte ptr [0x129aa0d] 0
00fae8ec jne 0xfae90c
00fae8ee mov ecx dword ptr [0x129a96c]
00fae8f4 push esi
00fae8f5 mov eax dword ptr [ecx]
00fae8f7 call dword ptr [eax + 0x38]
00fae8fa mov ecx dword ptr [0x129a940]
00fae900 test ecx ecx
00fae902 je 0xfae928
00fae904 mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
