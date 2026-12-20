# FUN_00fc2a1f (0x1e2a1f)

- Ticket: T-595
- RVA: `0x1e2a1f` / VA: `0xfc2a1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 42 instructions
- Body SHA256: `186eacccf026e8365236c160bae7df362d86961add0dc73b1d6e9ea933038008`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-595-0x1e2a1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e2a1f.txt`

<!-- procedure-contracts: 0x1e2a1f -->

## Observed static contract
- Direct callees observed: 0x2997cb (FUN_010797cb), 0x299ee2 (FUN_01079ee2)
- Direct callers observed (1 total): 0x1e49a9 (FUN_00fc445d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:9, pop:4, cmp:3, je:2, call:2, jne:2, test:1, sub:1, rep movsd:1, movzx:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc2a89, 0xfc2a89, 0x10797cb, 0xfc2a89, 0xfc2a89, 0x1185748, 0x123da0c, 0x1079ee2

## Supported behavioral claims
A 42-instruction body over 112 retained bytes with 1 observed direct caller. Mnemonic profile: mov:13, push:9, pop:4, cmp:3, je:2, call:2, jne:2, test:1, sub:1, rep movsd:1, movzx:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2997cb (FUN_010797cb), 0x299ee2 (FUN_01079ee2). Direct callers (sample): 0x1e49a9 (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e2a1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00fc2a1f push ebx
00fc2a20 mov ebx ecx
00fc2a22 push esi
00fc2a23 push edi
00fc2a24 cmp dword ptr [ebx + 0x24] 0
00fc2a28 je 0xfc2a89
00fc2a2a cmp dword ptr [ebx + 0x670] 0
00fc2a31 je 0xfc2a89
00fc2a33 mov ecx dword ptr [ebx + 0x20]
00fc2a36 call 0x10797cb
00fc2a3b test ax ax
00fc2a3e jne 0xfc2a89
00fc2a40 mov eax dword ptr [ebx + 0x66c]
00fc2a46 mov edx dword ptr [eax]
00fc2a48 cmp byte ptr [edx + 0xc] 0
00fc2a4c jne 0xfc2a89
00fc2a4e sub esp 0x18
00fc2a51 mov byte ptr [edx + 0xc] 1
00fc2a55 mov eax dword ptr [0x12a8e18]
00fc2a5a mov esi 0x1185748
00fc2a5f push 5
00fc2a61 mov eax dword ptr [eax + 0x78]
00fc2a64 pop ecx
00fc2a65 mov edi esp
00fc2a67 mov dword ptr [edx + 0x10] eax
00fc2a6a rep movsd dword ptr es:[edi] dword ptr [esi]
00fc2a6c push ecx
00fc2a6d push ecx
00fc2a6e movzx ecx word ptr [0x123da0c]
00fc2a75 push ecx
00fc2a76 push ecx
00fc2a77 mov ecx dword ptr [edx + 0x14]
```

## Acceptance
The per-RVA result in [acceptance-t595.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t595.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-595` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
