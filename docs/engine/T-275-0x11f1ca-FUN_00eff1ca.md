# FUN_00eff1ca (0x11f1ca)

- Ticket: T-275
- RVA: `0x11f1ca` / VA: `0xeff1ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 123 bytes, decoded 123 bytes, 45 instructions
- Body SHA256: `5217dc4f7a67d886a9f033fe5268b8c48332ad58044811e047227fc08ab2bf9c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-275-0x11f1ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11f1ca.txt`

<!-- procedure-contracts: 0x11f1ca -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x318e2d (FUN_010f8e2d), 0x318e53 (FUN_010f8e53), 0x20b477 (FUN_00feb477), 0x20b057 (FUN_00feb057), 0x318e7e (FUN_010f8e7e), 0x18787 (FUN_00df8787), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x123820 (FUN_00f0368d)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, call:8, push:6, lea:3, stosd:3, xor:2, cmp:2, test:1, je:1, jmp:1, jb:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x111ff91, 0xe53a29, 0x1198f7c, 0x10f8e2d, 0xeff23f, 0x10f8e53, 0xfeb477, 0xfeb057

## Supported behavioral claims
This body a 45-instruction body over 123 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, call:8, push:6, lea:3, stosd:3, xor:2, cmp:2, test:1. Branch census: {"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x318e2d (FUN_010f8e2d), 0x318e53 (FUN_010f8e53), 0x20b477 (FUN_00feb477), 0x20b057 (FUN_00feb057), 0x318e7e (FUN_010f8e7e). Direct callers (sample): 0x123820 (FUN_00f0368d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11f1ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00eff1ca push 0x14
00eff1cc mov eax 0x111ff91
00eff1d1 call 0xe53a29
00eff1d6 mov ecx 0x1198f7c
00eff1db call 0x10f8e2d
00eff1e0 mov ebx eax
00eff1e2 test ebx ebx
00eff1e4 je 0xeff23f
00eff1e6 mov ecx ebx
00eff1e8 call 0x10f8e53
00eff1ed xor eax eax
00eff1ef lea edi [ebp - 0x1c]
00eff1f2 stosd dword ptr es:[edi] eax
00eff1f3 stosd dword ptr es:[edi] eax
00eff1f4 stosd dword ptr es:[edi] eax
00eff1f5 xor edi edi
00eff1f7 mov dword ptr [ebp - 0x1c] edi
00eff1fa mov dword ptr [ebp - 0x18] edi
00eff1fd mov dword ptr [ebp - 0x14] edi
00eff200 mov dword ptr [ebp - 4] edi
00eff203 call 0xfeb477
00eff208 lea eax [ebp - 0x1c]
00eff20b push eax
00eff20c push ecx
00eff20d call 0xfeb057
00eff212 mov esi dword ptr [ebp - 0x1c]
00eff215 jmp 0xeff232
00eff217 push ecx
00eff218 mov eax esp
00eff21a mov dword ptr [eax] edi
00eff21c mov eax esi
00eff21e cmp dword ptr [esi + 0x14] 0x10
```

## Acceptance
The per-RVA result in [acceptance-t275.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t275.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-275` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
