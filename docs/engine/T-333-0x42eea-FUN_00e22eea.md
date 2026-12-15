# FUN_00e22eea (0x42eea)

- Ticket: T-333
- RVA: `0x42eea` / VA: `0xe22eea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 400 bytes, decoded 400 bytes, 148 instructions
- Body SHA256: `490089cf1846d22de61ca8cba6b593d63f31e959606369dfcf01b699ce1b836c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x42eea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x42eea.txt`

<!-- procedure-contracts: 0x42eea -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0xadf8 (FUN_00deadf8), 0xadf8 (FUN_00deadf8), 0x182b74 (FUN_00f62b74), 0x182aed (FUN_00f62aed), 0xadf8 (FUN_00deadf8), 0xb26e (FUN_00deb26e), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x430bc (FUN_00e2307a)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:59, cmp:12, push:10, lea:10, call:8, je:7, test:6, xor:4, jne:4, inc:4, stosd:3, jmp:3
- SSE/FPU mnemonics: none
- Stack memory operands: 43
- Image immediates referenced: 0x111ae9f, 0xe53a29, 0xe22f22, 0xe22f24, 0xe22fa6, 0xe22f3e, 0xdeadf8, 0xe22f50

## Supported behavioral claims
This body a 148-instruction body over 400 retained bytes with 1 observed direct callers. Mnemonic profile: mov:59, cmp:12, push:10, lea:10, call:8, je:7, test:6, xor:4. Branch census: {"calls_direct": 8, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0xadf8 (FUN_00deadf8), 0xadf8 (FUN_00deadf8), 0x182b74 (FUN_00f62b74), 0x182aed (FUN_00f62aed), 0xadf8 (FUN_00deadf8). Direct callers (sample): 0x430bc (FUN_00e2307a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x42eea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 148 instructions)
```asm
00e22eea push 0x30
00e22eec mov eax 0x111ae9f
00e22ef1 call 0xe53a29
00e22ef6 mov dword ptr [ebp - 0x28] ecx
00e22ef9 xor eax eax
00e22efb lea edi [ebp - 0x1c]
00e22efe stosd dword ptr es:[edi] eax
00e22eff xor ebx ebx
00e22f01 stosd dword ptr es:[edi] eax
00e22f02 stosd dword ptr es:[edi] eax
00e22f03 mov edi ebx
00e22f05 mov dword ptr [ebp - 0x18] ebx
00e22f08 mov dword ptr [ebp - 0x1c] edi
00e22f0b mov dword ptr [ebp - 0x14] ebx
00e22f0e mov dword ptr [ebp - 4] ebx
00e22f11 mov esi dword ptr [ecx + 0xc]
00e22f14 cmp esi 0xf
00e22f17 ja 0xe22f22
00e22f19 mov esi dword ptr [esi*4 + 0x126d940]
00e22f20 jmp 0xe22f24
00e22f22 mov esi ebx
00e22f24 test esi esi
00e22f26 je 0xe22fa6
00e22f28 mov eax dword ptr [esi + 0x24]
00e22f2b mov dword ptr [ebp - 0x20] eax
00e22f2e test eax eax
00e22f30 je 0xe22f3e
00e22f32 lea eax [ebp - 0x20]
00e22f35 push eax
00e22f36 lea ecx [ebp - 0x1c]
00e22f39 call 0xdeadf8
00e22f3e or dword ptr [ebp - 0x24] 0xffffffff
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
