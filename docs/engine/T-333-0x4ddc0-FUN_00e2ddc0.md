# FUN_00e2ddc0 (0x4ddc0)

- Ticket: T-333
- RVA: `0x4ddc0` / VA: `0xe2ddc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 26 instructions
- Body SHA256: `a2d1159c3d7f839b0bf2dbf56eff5024c767620d8f40a7d0317259dc61646041`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x4ddc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ddc0.txt`

<!-- procedure-contracts: 0x4ddc0 -->

## Observed static contract
- Direct callees observed: 0x4ddc0 (FUN_00e2ddc0), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0x4dc45 (FUN_00e2dc00), 0x4ddd8 (FUN_00e2ddc0)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:7, mov:7, pop:4, cmp:2, call:2, jne:1, add:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2ddf2, 0xe2ddc0, 0xe52e8d, 0xe2ddd3

## Supported behavioral claims
This body a 26-instruction body over 57 retained bytes with 2 observed direct callers. Mnemonic profile: push:7, mov:7, pop:4, cmp:2, call:2, jne:1, add:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x4ddc0 (FUN_00e2ddc0), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x4dc45 (FUN_00e2dc00), 0x4ddd8 (FUN_00e2ddc0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ddc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e2ddc0 push ebp
00e2ddc1 mov ebp esp
00e2ddc3 push ebx
00e2ddc4 push esi
00e2ddc5 push edi
00e2ddc6 mov edi dword ptr [ebp + 8]
00e2ddc9 mov ebx ecx
00e2ddcb mov esi edi
00e2ddcd cmp byte ptr [edi + 0xd] 0
00e2ddd1 jne 0xe2ddf2
00e2ddd3 push dword ptr [esi + 8]
00e2ddd6 mov ecx ebx
00e2ddd8 call 0xe2ddc0
00e2dddd mov esi dword ptr [esi]
00e2dddf push 0x14
00e2dde1 push edi
00e2dde2 call 0xe52e8d
00e2dde7 add esp 8
00e2ddea mov edi esi
00e2ddec cmp byte ptr [esi + 0xd] 0
00e2ddf0 je 0xe2ddd3
00e2ddf2 pop edi
00e2ddf3 pop esi
00e2ddf4 pop ebx
00e2ddf5 pop ebp
00e2ddf6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
