# DoesODFExist (0xd4463)

- Ticket: T-604
- RVA: `0xd4463` / VA: `0xeb4463`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 32 instructions
- Body SHA256: `fac718735af3c53028001de2ce8470dc575d81cb0ee489a828106452bb5d9610`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4463.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4463.txt`

<!-- procedure-contracts: 0xd4463 -->

## Observed static contract
- Direct callees observed: 0x10863 (FUN_00df0863), 0x6502c (FUN_00e4502c), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:6, lea:3, call:3, sub:2, xor:2, inc:1, test:1, jne:1, pop:1, cmp:1, ja:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0xeb447f, 0xeb44b2, 0x118d800, 0xdf0863, 0xe4502c, 0xe52e4c

## Supported behavioral claims
A 32-instruction body over 91 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:6, lea:3, call:3, sub:2, xor:2, inc:1, test:1, jne:1, pop:1, cmp:1, ja:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x10863 (FUN_00df0863), 0x6502c (FUN_00e4502c), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4463; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eb4463 push ebp
00eb4464 mov ebp esp
00eb4466 sub esp 0x10c
00eb446c mov eax dword ptr [0x123c034]
00eb4471 xor eax ebp
00eb4473 mov dword ptr [ebp - 4] eax
00eb4476 mov edx dword ptr [ebp + 8]
00eb4479 mov ecx edx
00eb447b push esi
00eb447c lea esi [ecx + 1]
00eb447f mov al byte ptr [ecx]
00eb4481 inc ecx
00eb4482 test al al
00eb4484 jne 0xeb447f
00eb4486 sub ecx esi
00eb4488 pop esi
00eb4489 cmp ecx 0x100
00eb448f ja 0xeb44b2
00eb4491 push edx
00eb4492 lea eax [ebp - 0x10c]
00eb4498 push 0x118d800
00eb449d push eax
00eb449e call 0xdf0863
00eb44a3 lea eax [ebp - 0x10c]
00eb44a9 push eax
00eb44aa call 0xe4502c
00eb44af add esp 0x10
00eb44b2 mov ecx dword ptr [ebp - 4]
00eb44b5 xor ecx ebp
00eb44b7 call 0xe52e4c
00eb44bc leave
00eb44bd ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
