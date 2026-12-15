# FUN_00f9d7fe (0x1bd7fe)

- Ticket: T-328
- RVA: `0x1bd7fe` / VA: `0xf9d7fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 30 instructions
- Body SHA256: `f602c74cecc1fdcef4bd38cf95fd43067141b1b13b88a392d51cb0adaf777ade`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x1bd7fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bd7fe.txt`

<!-- procedure-contracts: 0x1bd7fe -->

## Observed static contract
- Direct callees observed: 0x1bef36 (FUN_00f9ef36), 0x1bee8c (FUN_00f9ee8c), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, pop:5, push:3, call:3, cmp:2, je:2, test:1, js:1, imul:1, xor:1, jmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf9ef36, 0xf9ee8c, 0xf9d840, 0xf9d840, 0x123da00, 0xf9d852, 0xf9daa0, 0xf9f1e2

## Supported behavioral claims
This body a 30-instruction body over 87 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, pop:5, push:3, call:3, cmp:2, je:2, test:1, js:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1bef36 (FUN_00f9ef36), 0x1bee8c (FUN_00f9ee8c), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bd7fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00f9d7fe push ebp
00f9d7ff mov ebp esp
00f9d801 mov ecx dword ptr [ebp + 8]
00f9d804 push esi
00f9d805 call 0xf9ef36
00f9d80a mov ecx dword ptr [ebp + 8]
00f9d80d mov esi eax
00f9d80f call 0xf9ee8c
00f9d814 cmp esi 0x100
00f9d81a je 0xf9d840
00f9d81c test eax eax
00f9d81e js 0xf9d840
00f9d820 cmp dword ptr [0x123da00] eax
00f9d826 je 0xf9d852
00f9d828 imul ecx eax 0xf70
00f9d82e xor dl dl
00f9d830 mov eax dword ptr [0x129aa54]
00f9d835 mov cl byte ptr [ecx + eax + 0x11]
00f9d839 pop esi
00f9d83a pop ebp
00f9d83b jmp 0xf9daa0
00f9d840 push ecx
00f9d841 mov ecx dword ptr [0xb65d1c4]
00f9d847 mov eax esp
00f9d849 and dword ptr [eax] 0
00f9d84c call 0xf9f1e2
00f9d851 pop ecx
00f9d852 pop esi
00f9d853 pop ebp
00f9d854 ret
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
