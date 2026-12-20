# FUN_00ed3dde (0xf3dde)

- Ticket: T-605
- RVA: `0xf3dde` / VA: `0xed3dde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 303 bytes, decoded 303 bytes, 81 instructions
- Body SHA256: `a20b89d9f6b0445c911b3caf1e229bc49219cde1d12f7ff476679460b11101a9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf3dde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf3dde.txt`

<!-- procedure-contracts: 0xf3dde -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0xf423d (FUN_00ed4174)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: push:23, mov:21, jmp:5, call:5, je:4, test:4, lea:4, cmp:3, jne:3, xor:2, pop:2, add:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed3dfc, 0xed3e0a, 0xed3df9, 0xed3ea9, 0x113364c, 0xed3e71, 0x1191b24, 0x1191544

## Supported behavioral claims
A 81-instruction body over 303 retained bytes with 1 observed direct caller. Mnemonic profile: push:23, mov:21, jmp:5, call:5, je:4, test:4, lea:4, cmp:3, jne:3, xor:2, pop:2, add:2. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xf423d (FUN_00ed4174). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf3dde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 81 instructions)
```asm
00ed3dde push ebx
00ed3ddf push esi
00ed3de0 mov esi ecx
00ed3de2 cmp byte ptr [esi + 0x80] 0
00ed3de9 je 0xed3dfc
00ed3deb mov eax dword ptr [esi + 0x84]
00ed3df1 mov dword ptr [esi + 0x88] eax
00ed3df7 xor eax eax
00ed3df9 pop esi
00ed3dfa pop ebx
00ed3dfb ret
00ed3dfc mov ecx dword ptr [esi + 4]
00ed3dff test ecx ecx
00ed3e01 jne 0xed3e0a
00ed3e03 mov eax 0x800401f0
00ed3e08 jmp 0xed3df9
00ed3e0a xor ebx ebx
00ed3e0c inc ebx
00ed3e0d push 0
00ed3e0f cmp dword ptr [esi + 0x7c] ebx
00ed3e12 jne 0xed3ea9
00ed3e18 mov eax dword ptr [esi + 0x28]
00ed3e1b add eax 4
00ed3e1e push eax
00ed3e1f push ecx
00ed3e20 call dword ptr [0x113364c]
00ed3e26 cmp eax -1
00ed3e29 jne 0xed3e71
00ed3e2b mov esi 0x80004005
00ed3e30 mov dword ptr [0xb64205c] 0x63f
00ed3e3a push esi
00ed3e3b push 0x1191b24
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
