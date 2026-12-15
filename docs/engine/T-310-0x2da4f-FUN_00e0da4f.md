# FUN_00e0da4f (0x2da4f)

- Ticket: T-310
- RVA: `0x2da4f` / VA: `0xe0da4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 252 bytes, decoded 252 bytes, 95 instructions
- Body SHA256: `ffc7cc36a3790ea5a4fdfb9520827e0e0075f3201c3cacb9cbf5aa2e8b8fbe57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-310-0x2da4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2da4f.txt`

<!-- procedure-contracts: 0x2da4f -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x2df70 (FUN_00e0df70), 0x2debc (FUN_00e0debc), 0x2df70 (FUN_00e0df70), 0x2b17f (FUN_00e0b17f), 0x72e8d (FUN_00e52e8d), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x1e6a2c (FUN_00fc693d)
- Branch census: `{"calls_direct": 7, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:40, push:9, call:9, pop:6, jne:5, xor:4, movsd:4, lea:3, test:3, cmp:3, xorps:1, rep stosd:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 26
- Image immediates referenced: 0x111a06b, 0xe53a29, 0xe0df70, 0xe0dae2, 0xe0dab1, 0xe0dad9, 0xe0debc, 0xe0dae2

## Supported behavioral claims
This body a 95-instruction body over 252 retained bytes with 1 observed direct callers. Mnemonic profile: mov:40, push:9, call:9, pop:6, jne:5, xor:4, movsd:4, lea:3. Branch census: {"calls_direct": 7, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x2df70 (FUN_00e0df70), 0x2debc (FUN_00e0debc), 0x2df70 (FUN_00e0df70), 0x2b17f (FUN_00e0b17f), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x1e6a2c (FUN_00fc693d). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x2da4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 95 instructions)
```asm
00e0da4f push 0x30
00e0da51 mov eax 0x111a06b
00e0da56 call 0xe53a29
00e0da5b mov dword ptr [ebp - 0x34] ecx
00e0da5e mov esi dword ptr [ebp + 8]
00e0da61 lea edi [ebp - 0x30]
00e0da64 push 8
00e0da66 xor eax eax
00e0da68 xorps xmm0 xmm0
00e0da6b pop ecx
00e0da6c rep stosd dword ptr es:[edi] eax
00e0da6e mov edi dword ptr [ebp - 0x34]
00e0da71 movups xmmword ptr [ebp - 0x2c] xmm0
00e0da75 mov dword ptr [ebp - 0x1c] 0x100
00e0da7c mov eax dword ptr [edi + 0x18]
00e0da7f mov dword ptr [ebp - 0x30] eax
00e0da82 xor ebx ebx
00e0da84 mov dword ptr [ebp - 4] ebx
00e0da87 mov dword ptr [ebp - 0x38] edi
00e0da8a lea eax [ebp - 0x30]
00e0da8d mov dword ptr [ebp - 0x18] ebx
00e0da90 mov dword ptr [ebp - 0x14] ebx
00e0da93 mov dword ptr [ebp - 0x3c] eax
00e0da96 mov ecx esi
00e0da98 mov byte ptr [ebp - 4] 2
00e0da9c call 0xe0df70
00e0daa1 mov ecx dword ptr [ebp - 0x18]
00e0daa4 test ecx ecx
00e0daa6 jne 0xe0dae2
00e0daa8 mov eax dword ptr [esi]
00e0daaa cmp byte ptr [eax] cl
00e0daac jne 0xe0dab1
```

## Acceptance
The per-RVA result in [acceptance-t310.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t310.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-310` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
