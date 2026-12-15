# FUN_00fdf15f (0x1ff15f)

- Ticket: T-330
- RVA: `0x1ff15f` / VA: `0xfdf15f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 162 bytes, decoded 162 bytes, 44 instructions
- Body SHA256: `d5c7b9cdbe8a32dbdf755f2d68859a38afc6d244b853e34121bae11c91f7908e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1ff15f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ff15f.txt`

<!-- procedure-contracts: 0x1ff15f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1fda20 (FUN_00fdda20), 0x169692 (FUN_00f49692), 0x16aad6 (FUN_00f4aad6), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1ff147 (unnamed)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:10, call:6, lea:2, jne:2, pop:2, xor:1, add:1, test:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1125e08, 0xe539f5, 0xfdda20, 0x11b9350, 0xf49692, 0xfdf1cb, 0xfdf1cb, 0xf4aad6

## Supported behavioral claims
This body a 44-instruction body over 162 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:10, call:6, lea:2, jne:2, pop:2, xor:1, add:1. Branch census: {"calls_direct": 6, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1fda20 (FUN_00fdda20), 0x169692 (FUN_00f49692), 0x16aad6 (FUN_00f4aad6), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3). Direct callers (sample): 0x1ff147 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ff15f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00fdf15f push 4
00fdf161 mov eax 0x1125e08
00fdf166 call 0xe539f5
00fdf16b mov esi ecx
00fdf16d mov dword ptr [ebp - 0x10] esi
00fdf170 push dword ptr [ebp + 0xc]
00fdf173 mov edi dword ptr [ebp + 8]
00fdf176 push edi
00fdf177 call 0xfdda20
00fdf17c xor eax eax
00fdf17e lea ebx [esi + 0x7a0]
00fdf184 mov dword ptr [ebp - 4] eax
00fdf187 mov edx 0xf29c6a44
00fdf18c mov dword ptr [esi] 0x11b9350
00fdf192 mov dword ptr [ebx] eax
00fdf194 mov dword ptr [ebx + 4] eax
00fdf197 push dword ptr [edi + 0x7a0]
00fdf19d mov ecx dword ptr [esi + 0xac]
00fdf1a3 push ebx
00fdf1a4 push 0xfbdf7ea2
00fdf1a9 call 0xf49692
00fdf1ae add esp 0xc
00fdf1b1 test al al
00fdf1b3 jne 0xfdf1cb
00fdf1b5 mov eax dword ptr [edi + 0x7a0]
00fdf1bb cmp eax dword ptr [edi + 0x660]
00fdf1c1 jne 0xfdf1cb
00fdf1c3 mov eax dword ptr [esi + 0x660]
00fdf1c9 mov dword ptr [ebx] eax
00fdf1cb push dword ptr [edi + 0x7a4]
00fdf1d1 mov ecx dword ptr [esi + 0xac]
00fdf1d7 lea eax [esi + 0x7a4]
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
