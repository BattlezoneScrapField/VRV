# FUN_00ed8c4a (0xf8c4a)

- Ticket: T-603
- RVA: `0xf8c4a` / VA: `0xed8c4a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 265 bytes, decoded 265 bytes, 93 instructions
- Body SHA256: `a2a8a18ca639c873b768b4577ab7ae25da85c45f1ef0ca5e9a71525a264a6a43`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-603-0xf8c4a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8c4a.txt`

<!-- procedure-contracts: 0xf8c4a -->

## Observed static contract
- Direct callees observed: 0xf8e57 (FUN_00ed8e57), 0x1e5dcb (FUN_00fc5dcb), 0x2d6a20 (FUN_010b6a20)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: push:35, call:15, mov:8, je:5, cmp:5, jne:4, jmp:4, pop:4, xor:3, test:3, sub:2, movzx:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xed8cae, 0xed8c9d, 0xed8caa, 0xed8ca4, 0xed8c8b, 0xed8c9d, 0x11334bc, 0xed8d4b

## Supported behavioral claims
A 93-instruction body over 265 retained bytes with 0 observed direct callers. Mnemonic profile: push:35, call:15, mov:8, je:5, cmp:5, jne:4, jmp:4, pop:4, xor:3, test:3, sub:2, movzx:1. Branch census: {"calls_direct": 3, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xf8e57 (FUN_00ed8e57), 0x1e5dcb (FUN_00fc5dcb), 0x2d6a20 (FUN_010b6a20). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf8c4a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 93 instructions)
```asm
00ed8c4a push ebp
00ed8c4b mov ebp esp
00ed8c4d mov eax dword ptr [ebp + 0xc]
00ed8c50 mov ecx dword ptr [ebp + 0x14]
00ed8c53 push esi
00ed8c54 mov esi dword ptr [ebp + 8]
00ed8c57 sub eax 0x110
00ed8c5c je 0xed8cae
00ed8c5e sub eax 1
00ed8c61 jne 0xed8c9d
00ed8c63 movzx eax word ptr [ebp + 0x10]
00ed8c67 cmp eax 2
00ed8c6a je 0xed8caa
00ed8c6c cmp eax 3
00ed8c6f je 0xed8ca4
00ed8c71 cmp eax 4
00ed8c74 je 0xed8c8b
00ed8c76 lea ecx [eax - 5]
00ed8c79 cmp ecx 1
00ed8c7c ja 0xed8c9d
00ed8c7e push eax
00ed8c7f push esi
00ed8c80 call dword ptr [0x11334bc]
00ed8c86 jmp 0xed8d4b
00ed8c8b push 0
00ed8c8d push 4
00ed8c8f push esi
00ed8c90 call dword ptr [0x11334c4]
00ed8c96 push eax
00ed8c97 call dword ptr [0x11334b8]
00ed8c9d xor eax eax
00ed8c9f jmp 0xed8d4e
```

## Acceptance
The per-RVA result in [acceptance-t603.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t603.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-603` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
