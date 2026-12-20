# FUN_00fc7c2b (0x1e7c2b)

- Ticket: T-598
- RVA: `0x1e7c2b` / VA: `0xfc7c2b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 39 instructions
- Body SHA256: `f8602b3e15c4494b4d6308296a68b7bffbc96fc6aca7aa619e962a1f08c6a820`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-598-0x1e7c2b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7c2b.txt`

<!-- procedure-contracts: 0x1e7c2b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1ccf6a (FUN_00face1e), 0x1ce0a5 (FUN_00fae072)
- Branch census: `{"jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, cmp:4, jne:4, push:3, jmp:3, test:3, add:3, pop:3, je:2, xor:2, lea:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc7c71, 0xfc7c40, 0xfc7c65, 0xfc7c61, 0xfc7c65, 0xfc7c45, 0xfc7c6a, 0xfc7c7e

## Supported behavioral claims
A 39-instruction body over 87 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, cmp:4, jne:4, push:3, jmp:3, test:3, add:3, pop:3, je:2, xor:2, lea:1, jb:1. Branch census: {"jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1ccf6a (FUN_00face1e), 0x1ce0a5 (FUN_00fae072). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7c2b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00fc7c2b mov eax dword ptr [ecx + 0x18]
00fc7c2e push ebx
00fc7c2f push esi
00fc7c30 push edi
00fc7c31 jmp 0xfc7c71
00fc7c33 mov edi dword ptr [eax]
00fc7c35 lea edx [edi + 8]
00fc7c38 cmp dword ptr [edx + 0x14] 0x10
00fc7c3c jb 0xfc7c40
00fc7c3e mov edx dword ptr [edx]
00fc7c40 mov esi 0x129a8a0
00fc7c45 mov bl byte ptr [esi]
00fc7c47 cmp bl byte ptr [edx]
00fc7c49 jne 0xfc7c65
00fc7c4b test bl bl
00fc7c4d je 0xfc7c61
00fc7c4f mov bl byte ptr [esi + 1]
00fc7c52 cmp bl byte ptr [edx + 1]
00fc7c55 jne 0xfc7c65
00fc7c57 add esi 2
00fc7c5a add edx 2
00fc7c5d test bl bl
00fc7c5f jne 0xfc7c45
00fc7c61 xor edx edx
00fc7c63 jmp 0xfc7c6a
00fc7c65 sbb edx edx
00fc7c67 or edx 1
00fc7c6a test edx edx
00fc7c6c je 0xfc7c7e
00fc7c6e add eax 4
00fc7c71 cmp eax dword ptr [ecx + 0x1c]
00fc7c74 jne 0xfc7c33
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
