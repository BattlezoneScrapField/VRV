# FUN_00fb8b6f (0x1d8b6f)

- Ticket: T-562
- RVA: `0x1d8b6f` / VA: `0xfb8b6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 32 instructions
- Body SHA256: `8e8dac4167189432871b5c6edae3fa04389737778a376e243677657c71dd5b9f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-562-0x1d8b6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8b6f.txt`

<!-- procedure-contracts: 0x1d8b6f -->

## Observed static contract
- Direct callees observed: 0x32dcc9 (FUN_0110dcc9)
- Direct callers observed (2 total): 0x1d8afd (FUN_00fb8ae7), 0x1e1fdb (FUN_00fc1e27)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, xor:3, movzx:3, test:2, cmp:2, add:2, je:1, jbe:1, call:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfb8bb1, 0xfb8bb1, 0x110dcc9, 0xfb8bb3

## Supported behavioral claims
A 32-instruction body over 72 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, xor:3, movzx:3, test:2, cmp:2, add:2, je:1, jbe:1, call:1, inc:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dcc9 (FUN_0110dcc9). Direct callers (sample): 0x1d8afd (FUN_00fb8ae7), 0x1e1fdb (FUN_00fc1e27). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8b6f; no runtime behavior is claimed.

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
00fb8b6f push ebp
00fb8b70 mov ebp esp
00fb8b72 push esi
00fb8b73 mov esi dword ptr [ebp + 8]
00fb8b76 xor eax eax
00fb8b78 push edi
00fb8b79 movzx edi word ptr [ecx + 1]
00fb8b7d mov word ptr [esi] ax
00fb8b80 test di di
00fb8b83 je 0xfb8bb1
00fb8b85 cmp edx 3
00fb8b88 jbe 0xfb8bb1
00fb8b8a push ecx
00fb8b8b add edx -3
00fb8b8e add ecx 3
00fb8b91 call 0x110dcc9
00fb8b96 xor edx edx
00fb8b98 inc edx
00fb8b99 test ax ax
00fb8b9c pop ecx
00fb8b9d movzx ecx ax
00fb8ba0 cmovne edx ecx
00fb8ba3 movzx eax dx
00fb8ba6 cmp di ax
00fb8ba9 mov word ptr [esi] ax
00fb8bac sete al
00fb8baf jmp 0xfb8bb3
00fb8bb1 xor al al
00fb8bb3 pop edi
00fb8bb4 pop esi
00fb8bb5 pop ebp
00fb8bb6 ret
```

## Acceptance
The per-RVA result in [acceptance-t562.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t562.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-562` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
