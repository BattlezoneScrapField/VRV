# FUN_00fdff3d (0x1fff3d)

- Ticket: T-322
- RVA: `0x1fff3d` / VA: `0xfdff3d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 520 bytes, decoded 520 bytes, 124 instructions
- Body SHA256: `2f835bb70d8f2a973ba0fe9b427582299870f022d89ee4d3786789afd3444d2d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-322-0x1fff3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fff3d.txt`

<!-- procedure-contracts: 0x1fff3d -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16aa9f (FUN_00f4aa9f), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x1fff25 (unnamed)
- Branch census: `{"calls_direct": 13, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:34, push:29, call:14, movss:13, lea:9, add:7, jne:4, test:2, cmp:2, and:1, pop:1, xor:1
- SSE/FPU mnemonics: cvtps2pd, maxss, movsd, movss
- Stack memory operands: 11
- Image immediates referenced: 0x1125e9c, 0xe539f5, 0xfe4d32, 0x11b951c, 0xf4b0a5, 0xf4b0a5, 0x11fd04c, 0xf4b0a5

## Supported behavioral claims
This body a 124-instruction body over 520 retained bytes with 1 observed direct callers. Mnemonic profile: mov:34, push:29, call:14, movss:13, lea:9, add:7, jne:4, test:2. Branch census: {"calls_direct": 13, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16aa9f (FUN_00f4aa9f). Direct callers (sample): 0x1fff25 (unnamed). SSE/FPU mnemonics: cvtps2pd, maxss, movsd, movss. These are static observations from the retained linear decode of 0x1fff3d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 124 instructions)
```asm
00fdff3d push 4
00fdff3f mov eax 0x1125e9c
00fdff44 call 0xe539f5
00fdff49 mov ebx ecx
00fdff4b mov dword ptr [ebp - 0x10] ebx
00fdff4e push dword ptr [ebp + 0xc]
00fdff51 push dword ptr [ebp + 8]
00fdff54 call 0xfe4d32
00fdff59 and dword ptr [ebp - 4] 0
00fdff5d lea edx [ebx + 0x730]
00fdff63 push 9
00fdff65 pop ecx
00fdff66 mov edi edx
00fdff68 mov dword ptr [ebx] 0x11b951c
00fdff6e xor eax eax
00fdff70 rep stosd dword ptr es:[edi] eax
00fdff72 mov edi dword ptr [ebp + 8]
00fdff75 push ecx
00fdff76 mov ecx dword ptr [ebx + 0xac]
00fdff7c movss xmm0 dword ptr [edi + 0x730]
00fdff84 movss dword ptr [esp] xmm0
00fdff89 push edx
00fdff8a push 0x35d89b56
00fdff8f mov edx 0xc2530621
00fdff94 call 0xf4b0a5
00fdff99 movss xmm0 dword ptr [edi + 0x734]
00fdffa1 lea esi [ebx + 0x734]
00fdffa7 mov ecx dword ptr [ebx + 0xac]
00fdffad add esp 8
00fdffb0 mov edx 0xc2530621
00fdffb5 movss dword ptr [esp] xmm0
00fdffba push esi
```

## Acceptance
The per-RVA result in [acceptance-t322.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t322.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-322` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
