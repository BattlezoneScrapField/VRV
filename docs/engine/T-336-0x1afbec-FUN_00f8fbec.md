# FUN_00f8fbec (0x1afbec)

- Ticket: T-336
- RVA: `0x1afbec` / VA: `0xf8fbec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 27 instructions
- Body SHA256: `87080a8819d28435487b53a51e906c6d84de2e796cc19f9d743663f63c50f35e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1afbec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1afbec.txt`

<!-- procedure-contracts: 0x1afbec -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1afc34 (FUN_00f8fc34)
- Direct callers observed (1 total): 0x1aff0e (FUN_00f8fe66)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:4, call:2, jne:2, cmp:2, jmp:1, shr:1, test:1, je:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xf8fc28, 0xf8fc25, 0xf8fc25, 0x124a494, 0xf8fc34, 0xf8fc07

## Supported behavioral claims
This body a 27-instruction body over 72 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:4, pop:4, call:2, jne:2, cmp:2, jmp:1, shr:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1afc34 (FUN_00f8fc34). Direct callers (sample): 0x1aff0e (FUN_00f8fe66). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1afbec; no runtime behavior is claimed.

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
00f8fbec mov ecx dword ptr [0x1290dcc]
00f8fbf2 push ebx
00f8fbf3 push esi
00f8fbf4 push edi
00f8fbf5 call 0xdeb37d
00f8fbfa mov edi dword ptr [0x126d8c4]
00f8fc00 mov ebx eax
00f8fc02 mov esi dword ptr [edi + 4]
00f8fc05 jmp 0xf8fc28
00f8fc07 mov eax dword ptr [ecx + 0x46c]
00f8fc0d shr eax 1
00f8fc0f test al 1
00f8fc11 jne 0xf8fc25
00f8fc13 cmp ecx ebx
00f8fc15 je 0xf8fc25
00f8fc17 push dword ptr [0x124a494]
00f8fc1d xor dl dl
00f8fc1f call 0xf8fc34
00f8fc24 pop ecx
00f8fc25 mov esi dword ptr [esi + 4]
00f8fc28 mov ecx dword ptr [esi + 0xc]
00f8fc2b cmp ecx dword ptr [edi + 0xc]
00f8fc2e jne 0xf8fc07
00f8fc30 pop edi
00f8fc31 pop esi
00f8fc32 pop ebx
00f8fc33 ret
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
