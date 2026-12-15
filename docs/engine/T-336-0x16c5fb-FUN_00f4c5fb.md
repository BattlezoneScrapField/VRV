# FUN_00f4c5fb (0x16c5fb)

- Ticket: T-336
- RVA: `0x16c5fb` / VA: `0xf4c5fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 293 bytes, decoded 293 bytes, 109 instructions
- Body SHA256: `f5c297c467e7e707189fe9663dbed1216924883f934ff98c904ae904952015f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x16c5fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16c5fb.txt`

<!-- procedure-contracts: 0x16c5fb -->

## Observed static contract
- Direct callees observed: 0x13f25a (FUN_00f1f25a), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 11, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:40, mov:31, call:13, lea:11, cmp:3, pop:3, xor:2, jl:1, je:1, sub:1, ja:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0x1185e00, 0xf4c631, 0xf4c707, 0xf4c6f3, 0xf1f25a, 0xe52e4c

## Supported behavioral claims
This body a 109-instruction body over 293 retained bytes with 0 observed direct callers. Mnemonic profile: push:40, mov:31, call:13, lea:11, cmp:3, pop:3, xor:2, jl:1. Branch census: {"calls_direct": 2, "calls_indirect": 11, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x13f25a (FUN_00f1f25a), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16c5fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 109 instructions)
```asm
00f4c5fb push ebp
00f4c5fc mov ebp esp
00f4c5fe push ecx
00f4c5ff push ecx
00f4c600 mov eax dword ptr [0x123c034]
00f4c605 xor eax ebp
00f4c607 mov dword ptr [ebp - 4] eax
00f4c60a push ebx
00f4c60b push esi
00f4c60c mov esi dword ptr [ebp + 8]
00f4c60f mov ebx 0x1185e00
00f4c614 push edi
00f4c615 mov edi ecx
00f4c617 cmp dword ptr [esi + 4] 0x42a
00f4c61e jl 0xf4c631
00f4c620 mov edx dword ptr [esi]
00f4c622 lea eax [edi + 0x590]
00f4c628 push ebx
00f4c629 push 4
00f4c62b push eax
00f4c62c mov ecx esi
00f4c62e call dword ptr [edx + 0x60]
00f4c631 cmp dword ptr [esi + 8] 0
00f4c635 je 0xf4c707
00f4c63b mov edx dword ptr [esi]
00f4c63d lea eax [edi + 0x85c]
00f4c643 push ebx
00f4c644 push 4
00f4c646 push eax
00f4c647 mov ecx esi
00f4c649 call dword ptr [edx + 0x60]
00f4c64c mov edx dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
