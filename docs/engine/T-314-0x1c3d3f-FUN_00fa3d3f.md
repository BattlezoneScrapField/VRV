# FUN_00fa3d3f (0x1c3d3f)

- Ticket: T-314
- RVA: `0x1c3d3f` / VA: `0xfa3d3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1322 bytes, decoded 1322 bytes, 370 instructions
- Body SHA256: `16a67e9f16775e5733f4cf3bc58f17e0aa79b587bd24935182d4171864617269`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1c3d3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c3d3f.txt`

<!-- procedure-contracts: 0x1c3d3f -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x74575 (memcpy), 0x1e01ff (FUN_00fc01ff), 0x1e01ff (FUN_00fc01ff), 0x1c6cad (FUN_00fa6cad), 0x1bcc5f (FUN_00f9cc5f), 0x182705 (FUN_00f62705), 0x182705 (FUN_00f62705)
- Direct callers observed (1 total): 0x1c2d0a (FUN_00fa2cd0)
- Branch census: `{"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 55, "jumps_direct": 13, "returns": 1}`
- Mnemonic profile: mov:76, push:34, lea:34, cmp:25, jne:25, je:22, inc:21, sub:19, call:19, test:14, jmp:13, xor:11
- SSE/FPU mnemonics: movss
- Stack memory operands: 62
- Image immediates referenced: 0x123c034, 0xfa3d79, 0x123d9fc, 0xfa3d7e, 0xfc0187, 0xfa425a, 0x123da00, 0xfa425a

## Supported behavioral claims
This body a 370-instruction body over 1322 retained bytes with 1 observed direct callers. Mnemonic profile: mov:76, push:34, lea:34, cmp:25, jne:25, je:22, inc:21, sub:19. Branch census: {"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 55, "jumps_direct": 13, "returns": 1}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187), 0x74575 (memcpy), 0x1e01ff (FUN_00fc01ff), 0x1e01ff (FUN_00fc01ff), 0x1c6cad (FUN_00fa6cad), 0x1bcc5f (FUN_00f9cc5f). Direct callers (sample): 0x1c2d0a (FUN_00fa2cd0). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x1c3d3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 370 instructions)
```asm
00fa3d3f push ebp
00fa3d40 mov ebp esp
00fa3d42 sub esp 0x264
00fa3d48 mov eax dword ptr [0x123c034]
00fa3d4d xor eax ebp
00fa3d4f mov dword ptr [ebp - 4] eax
00fa3d52 push ebx
00fa3d53 push esi
00fa3d54 push edi
00fa3d55 mov edi ecx
00fa3d57 mov ebx 0xfa
00fa3d5c mov cl byte ptr [edi + 4]
00fa3d5f mov al byte ptr [edi + 5]
00fa3d62 mov byte ptr [ebp - 0x258] cl
00fa3d68 mov byte ptr [ebp - 0x24d] al
00fa3d6e cmp cl bl
00fa3d70 jne 0xfa3d79
00fa3d72 mov eax dword ptr [0x123d9fc]
00fa3d77 jmp 0xfa3d7e
00fa3d79 call 0xfc0187
00fa3d7e mov dword ptr [ebp - 0x254] eax
00fa3d84 test eax eax
00fa3d86 js 0xfa425a
00fa3d8c cmp dword ptr [0x123da00] 0
00fa3d93 jl 0xfa425a
00fa3d99 mov ecx ebx
00fa3d9b lea eax [ebp - 0x118]
00fa3da1 mov byte ptr [eax] 0
00fa3da4 inc eax
00fa3da5 sub ecx 1
00fa3da8 jne 0xfa3da1
00fa3daa mov esi 0x12c
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
