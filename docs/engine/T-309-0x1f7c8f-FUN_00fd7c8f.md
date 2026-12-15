# FUN_00fd7c8f (0x1f7c8f)

- Ticket: T-309
- RVA: `0x1f7c8f` / VA: `0xfd7c8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1101 bytes, decoded 1101 bytes, 330 instructions
- Body SHA256: `bc05460f4a2962abda490cb2d0a2779f6e7e1011bc9f1e071222cc2ea91f5495`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1f7c8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f7c8f.txt`

<!-- procedure-contracts: 0x1f7c8f -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1f6e60 (FUN_00fd6e60), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16aa9f (FUN_00f4aa9f), 0x72e9b (FUN_00e52e9b)
- Direct callers observed (1 total): 0x1f7c57 (unnamed)
- Branch census: `{"calls_direct": 35, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: push:85, mov:79, call:35, lea:25, movss:21, pop:20, add:18, test:7, je:6, cmp:4, jmp:4, xor:3
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 57
- Image immediates referenced: 0x112556f, 0xe53a29, 0xfd6e60, 0x11b78ec, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xfd7d5d

## Supported behavioral claims
This body a 330-instruction body over 1101 retained bytes with 1 observed direct callers. Mnemonic profile: push:85, mov:79, call:35, lea:25, movss:21, pop:20, add:18, test:7. Branch census: {"calls_direct": 35, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x1f6e60 (FUN_00fd6e60), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x1f7c57 (unnamed). SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0x1f7c8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 330 instructions)
```asm
00fd7c8f push 0x64
00fd7c91 mov eax 0x112556f
00fd7c96 call 0xe53a29
00fd7c9b mov ebx ecx
00fd7c9d mov dword ptr [ebp - 0x68] ebx
00fd7ca0 mov eax dword ptr [ebp + 0xc]
00fd7ca3 mov esi dword ptr [ebp + 8]
00fd7ca6 push eax
00fd7ca7 push esi
00fd7ca8 mov dword ptr [ebp - 0x70] ebx
00fd7cab mov dword ptr [ebp - 0x60] esi
00fd7cae call 0xfd6e60
00fd7cb3 and dword ptr [ebp - 4] 0
00fd7cb7 lea edx [ebx + 0x7a0]
00fd7cbd push 6
00fd7cbf pop ecx
00fd7cc0 mov edi edx
00fd7cc2 mov dword ptr [ebx] 0x11b78ec
00fd7cc8 xor eax eax
00fd7cca rep stosd dword ptr es:[edi] eax
00fd7ccc movss xmm0 dword ptr [esi + 0x7a0]
00fd7cd4 mov edi 0x69f1f195
00fd7cd9 push ecx
00fd7cda mov ecx dword ptr [ebx + 0xac]
00fd7ce0 movss dword ptr [esp] xmm0
00fd7ce5 push edx
00fd7ce6 push 0x367b2a0e
00fd7ceb mov edx edi
00fd7ced call 0xf4b0a5
00fd7cf2 movss xmm0 dword ptr [esi + 0x7a4]
00fd7cfa lea eax [ebx + 0x7a4]
00fd7d00 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
