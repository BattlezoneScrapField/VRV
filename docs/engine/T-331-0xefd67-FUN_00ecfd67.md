# FUN_00ecfd67 (0xefd67)

- Ticket: T-331
- RVA: `0xefd67` / VA: `0xecfd67`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 149 bytes, decoded 149 bytes, 44 instructions
- Body SHA256: `04c345660e293893457f4ebc74c88112f6214959bc79b0dbab324f6cd04a008b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xefd67.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefd67.txt`

<!-- procedure-contracts: 0xefd67 -->

## Observed static contract
- Direct callees observed: 0xefdfc (FUN_00ecfdfc), 0x10825 (FUN_00df0825), 0x338053 (FUN_01118053), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xefd57 (FUN_00ecfd15)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:15, mov:6, lea:6, call:5, add:3, xor:2, sub:1, test:1, je:1, jmp:1, pop:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0xecfdb8, 0xecfdfc, 0x11912e4, 0xdf0825, 0xecfdd4, 0x11912ec, 0x1133958

## Supported behavioral claims
This body a 44-instruction body over 149 retained bytes with 1 observed direct callers. Mnemonic profile: push:15, mov:6, lea:6, call:5, add:3, xor:2, sub:1, test:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xefdfc (FUN_00ecfdfc), 0x10825 (FUN_00df0825), 0x338053 (FUN_01118053), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xefd57 (FUN_00ecfd15). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xefd67; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00ecfd67 push ebp
00ecfd68 mov ebp esp
00ecfd6a sub esp 0x8c
00ecfd70 mov eax dword ptr [0x123c034]
00ecfd75 xor eax ebp
00ecfd77 mov dword ptr [ebp - 4] eax
00ecfd7a push esi
00ecfd7b mov esi ecx
00ecfd7d mov ecx dword ptr [esi + 4]
00ecfd80 test ecx ecx
00ecfd82 je 0xecfdb8
00ecfd84 lea eax [ebp - 0x88]
00ecfd8a push eax
00ecfd8b lea edx [ebp - 0x8c]
00ecfd91 call 0xecfdfc
00ecfd96 push dword ptr [ebp - 0x88]
00ecfd9c lea eax [ebp - 0x84]
00ecfda2 push dword ptr [ebp - 0x8c]
00ecfda8 push 0x11912e4
00ecfdad push eax
00ecfdae call 0xdf0825
00ecfdb3 add esp 0x14
00ecfdb6 jmp 0xecfdd4
00ecfdb8 push -1
00ecfdba push 0x11912ec
00ecfdbf lea eax [ebp - 0x84]
00ecfdc5 push 0x80
00ecfdca push eax
00ecfdcb call dword ptr [0x1133958]
00ecfdd1 add esp 0x10
00ecfdd4 push dword ptr [esi + 0x14]
00ecfdd7 lea eax [ebp - 0x84]
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
