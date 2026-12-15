# FUN_00ed7d6f (0xf7d6f)

- Ticket: T-274
- RVA: `0xf7d6f` / VA: `0xed7d6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1093 bytes, decoded 1093 bytes, 228 instructions
- Body SHA256: `ac055d846c85f99323985c3ea769cea0c4ee9750d0c38e42815705191a21774c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-274-0xf7d6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf7d6f.txt`

<!-- procedure-contracts: 0xf7d6f -->

## Observed static contract
- Direct callees observed: 0xf8928 (FUN_00ed8928), 0x1554c (FUN_00df554c), 0xf74b1 (FUN_00ed74b1), 0xf8928 (FUN_00ed8928), 0x271d6b (FUN_01051d6b), 0x1554c (FUN_00df554c), 0xf8b55 (FUN_00ed8b55), 0xf81b5 (FUN_00ed81b5)
- Direct callers observed (1 total): 0xf7471 (FUN_00ed745c)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:39, movss:31, mulss:21, addss:21, push:19, movaps:18, lea:15, call:10, xor:6, add:5, pop:5, je:5
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 93
- Image immediates referenced: 0x123c034, 0xed8928, 0x1010101, 0xdf554c, 0xed74b1, 0xed8928, 0x11fd588, 0xed8190

## Supported behavioral claims
This body a 228-instruction body over 1093 retained bytes with 1 observed direct callers. Mnemonic profile: mov:39, movss:31, mulss:21, addss:21, push:19, movaps:18, lea:15, call:10. Branch census: {"calls_direct": 10, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xf8928 (FUN_00ed8928), 0x1554c (FUN_00df554c), 0xf74b1 (FUN_00ed74b1), 0xf8928 (FUN_00ed8928), 0x271d6b (FUN_01051d6b), 0x1554c (FUN_00df554c). Direct callers (sample): 0xf7471 (FUN_00ed745c). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xf7d6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 228 instructions)
```asm
00ed7d6f push ebx
00ed7d70 mov ebx esp
00ed7d72 push ecx
00ed7d73 push ecx
00ed7d74 and esp 0xfffffff0
00ed7d77 add esp 4
00ed7d7a push ebp
00ed7d7b mov ebp dword ptr [ebx + 4]
00ed7d7e mov dword ptr [esp + 4] ebp
00ed7d82 mov ebp esp
00ed7d84 sub esp 0x198
00ed7d8a mov eax dword ptr [0x123c034]
00ed7d8f xor eax ebp
00ed7d91 mov dword ptr [ebp - 4] eax
00ed7d94 xor eax eax
00ed7d96 mov dword ptr [ebp - 0xe0] ecx
00ed7d9c push esi
00ed7d9d mov dword ptr [ebp - 0xb8] eax
00ed7da3 xorps xmm0 xmm0
00ed7da6 push edi
00ed7da7 lea eax [ebp - 0x150]
00ed7dad movss dword ptr [ebp - 0xd8] xmm2
00ed7db5 push eax
00ed7db6 mov ecx edx
00ed7db8 mov dword ptr [ebp - 0xb4] edx
00ed7dbe movss dword ptr [ebp - 0xac] xmm0
00ed7dc6 call 0xed8928
00ed7dcb push 8
00ed7dcd mov eax 0x1010101
00ed7dd2 lea edi [ebp - 0x24]
00ed7dd5 pop ecx
00ed7dd6 rep stosd dword ptr es:[edi] eax
```

## Acceptance
The per-RVA result in [acceptance-t274.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t274.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-274` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
