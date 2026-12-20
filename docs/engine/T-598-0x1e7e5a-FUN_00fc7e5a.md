# FUN_00fc7e5a (0x1e7e5a)

- Ticket: T-598
- RVA: `0x1e7e5a` / VA: `0xfc7e5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 23 instructions
- Body SHA256: `fd37785e173ad20f138ac8f4405ba9c6a8f524ab93ed50f8812eb9f45e1efbb2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-598-0x1e7e5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7e5a.txt`

<!-- procedure-contracts: 0x1e7e5a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1e82cb (FUN_00fc8219), 0x1e84eb (FUN_00fc841c)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:17, xor:2, lea:1, cmp:1, jb:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x117ac78, 0xfc7e90

## Supported behavioral claims
A 23-instruction body over 111 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, xor:2, lea:1, cmp:1, jb:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e82cb (FUN_00fc8219), 0x1e84eb (FUN_00fc841c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7e5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fc7e5a mov eax dword ptr [0x117ac78]
00fc7e5f xor edx edx
00fc7e61 mov dword ptr [ecx + 0xd0] eax
00fc7e67 lea eax [ecx + 0xac]
00fc7e6d mov dword ptr [ecx + 0x98] edx
00fc7e73 mov dword ptr [ecx + 0xa0] edx
00fc7e79 mov dword ptr [ecx + 0xa4] edx
00fc7e7f mov dword ptr [ecx + 0xa8] edx
00fc7e85 cmp dword ptr [eax + 0x14] 0x10
00fc7e89 mov dword ptr [eax + 0x10] edx
00fc7e8c jb 0xfc7e90
00fc7e8e mov eax dword ptr [eax]
00fc7e90 mov byte ptr [eax] dl
00fc7e92 xor eax eax
00fc7e94 mov dword ptr [ecx + 0xc4] eax
00fc7e9a mov dword ptr [ecx + 0x9c] edx
00fc7ea0 mov word ptr [ecx + 0xf4] dx
00fc7ea7 mov byte ptr [ecx + 0xc8] dl
00fc7ead mov word ptr [ecx + 0xd4] dx
00fc7eb4 mov word ptr [ecx + 0xd7] dx
00fc7ebb mov byte ptr [ecx + 0xd9] dl
00fc7ec1 mov byte ptr [ecx + 0xd6] 5
00fc7ec8 ret
```

## Acceptance
The per-RVA result in [acceptance-t598.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t598.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-598` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
