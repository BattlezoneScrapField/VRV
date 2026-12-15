# FUN_00e47cff (0x67cff)

- Ticket: T-337
- RVA: `0x67cff` / VA: `0xe47cff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 77 bytes, decoded 77 bytes, 26 instructions
- Body SHA256: `2fa2bf18a924a2fd4b91bc156a6159325e36b81ebd8e4739148b54d9dd0beedd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x67cff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x67cff.txt`

<!-- procedure-contracts: 0x67cff -->

## Observed static contract
- Direct callees observed: 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af)
- Direct callers observed (2 total): 0xa9d2 (unnamed), 0x6570f (FUN_00e456dc)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, xor:1, cmp:1, je:1, jmp:1, test:1, jne:1, pop:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe47d0d, 0xe47d0f, 0xe47d29, 0x1191c2c, 0x11cdd14, 0x110f78a, 0x11cdcdc, 0x110f7af

## Supported behavioral claims
This body a 26-instruction body over 77 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, xor:1, cmp:1, je:1, jmp:1, test:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0xa9d2 (unnamed), 0x6570f (FUN_00e456dc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x67cff; no runtime behavior is claimed.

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
00e47cff push ebp
00e47d00 mov ebp esp
00e47d02 xor edx edx
00e47d04 cmp byte ptr [ecx] dl
00e47d06 je 0xe47d0d
00e47d08 mov eax dword ptr [ecx + 0xc]
00e47d0b jmp 0xe47d0f
00e47d0d mov eax edx
00e47d0f test eax eax
00e47d11 jne 0xe47d29
00e47d13 mov eax dword ptr [ebp + 8]
00e47d16 mov dword ptr [ecx + 8] edx
00e47d19 mov dword ptr [ecx + 4] edx
00e47d1c mov dword ptr [ecx + 0xc] edx
00e47d1f mov dword ptr [ecx + 0x10] eax
00e47d22 mov byte ptr [ecx] 1
00e47d25 pop ebp
00e47d26 ret 4
00e47d29 push 7
00e47d2b push 0x1191c2c
00e47d30 push 0x191
00e47d35 push 0x11cdd14
00e47d3a call 0x110f78a
00e47d3f add esp 0x10
00e47d42 push 0x11cdcdc
00e47d47 call 0x110f7af
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
