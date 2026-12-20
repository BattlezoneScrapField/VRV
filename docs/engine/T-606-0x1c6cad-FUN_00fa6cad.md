# FUN_00fa6cad (0x1c6cad)

- Ticket: T-606
- RVA: `0x1c6cad` / VA: `0xfa6cad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 19 instructions
- Body SHA256: `f0e405baafdf391357f539c101af567800d01f98836a761cc4f59f94c8bad1c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c6cad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6cad.txt`

<!-- procedure-contracts: 0x1c6cad -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1bd9cc (FUN_00f9d989), 0x1bdbf8 (FUN_00f9dbb9), 0x1c3bba (FUN_00fa3b51), 0x1c3edd (FUN_00fa3d3f)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, cmp:3, xor:2, push:1, jbe:1, je:1, inc:1, jb:1, pop:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfa6cc5, 0xfa6ccb, 0xfa6cba, 0xfa6cc7

## Supported behavioral claims
A 19-instruction body over 43 retained bytes with 4 observed direct callers. Mnemonic profile: mov:6, cmp:3, xor:2, push:1, jbe:1, je:1, inc:1, jb:1, pop:1, ret:1, jmp:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1bd9cc (FUN_00f9d989), 0x1bdbf8 (FUN_00f9dbb9), 0x1c3bba (FUN_00fa3b51), 0x1c3edd (FUN_00fa3d3f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6cad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00fa6cad push ebp
00fa6cae mov ebp esp
00fa6cb0 xor eax eax
00fa6cb2 cmp dword ptr [ecx + 0x40] eax
00fa6cb5 jbe 0xfa6cc5
00fa6cb7 mov dl byte ptr [ebp + 8]
00fa6cba cmp byte ptr [eax + ecx] dl
00fa6cbd je 0xfa6ccb
00fa6cbf inc eax
00fa6cc0 cmp eax dword ptr [ecx + 0x40]
00fa6cc3 jb 0xfa6cba
00fa6cc5 xor al al
00fa6cc7 pop ebp
00fa6cc8 ret 8
00fa6ccb mov cl byte ptr [eax + ecx + 0x20]
00fa6ccf mov eax dword ptr [ebp + 0xc]
00fa6cd2 mov byte ptr [eax] cl
00fa6cd4 mov al 1
00fa6cd6 jmp 0xfa6cc7
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
