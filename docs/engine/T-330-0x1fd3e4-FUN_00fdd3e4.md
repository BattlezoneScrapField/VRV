# FUN_00fdd3e4 (0x1fd3e4)

- Ticket: T-330
- RVA: `0x1fd3e4` / VA: `0xfdd3e4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1077 bytes, decoded 1077 bytes, 245 instructions
- Body SHA256: `7e368f1b5d47bda0bd806a56a65798c27840a4bbc2e953e1e4c2246f469398ce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fd3e4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fd3e4.txt`

<!-- procedure-contracts: 0x1fd3e4 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x7458d (memset), 0x16ac31 (FUN_00f4ac31), 0x32dd81 (FUN_0110dd81), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x1fd3cc (unnamed)
- Branch census: `{"calls_direct": 26, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:56, mov:56, movss:44, call:26, lea:19, add:15, pop:6, subss:4, divss:4, and:2, test:2, je:2
- SSE/FPU mnemonics: addss, divss, maxss, movss, subss
- Stack memory operands: 23
- Image immediates referenced: 0x1125b24, 0xe539f5, 0xfe4d32, 0x11b8a00, 0xe5458d, 0xf4b0a5, 0xe5458d, 0xf4ac31

## Supported behavioral claims
This body a 245-instruction body over 1077 retained bytes with 1 observed direct callers. Mnemonic profile: push:56, mov:56, movss:44, call:26, lea:19, add:15, pop:6, subss:4. Branch census: {"calls_direct": 26, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x7458d (memset), 0x16ac31 (FUN_00f4ac31). Direct callers (sample): 0x1fd3cc (unnamed). SSE/FPU mnemonics: addss, divss, maxss, movss, subss. These are static observations from the retained linear decode of 0x1fd3e4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 245 instructions)
```asm
00fdd3e4 push 4
00fdd3e6 mov eax 0x1125b24
00fdd3eb call 0xe539f5
00fdd3f0 mov ebx ecx
00fdd3f2 mov dword ptr [ebp - 0x10] ebx
00fdd3f5 push dword ptr [ebp + 0xc]
00fdd3f8 mov edi dword ptr [ebp + 8]
00fdd3fb push edi
00fdd3fc call 0xfe4d32
00fdd401 and dword ptr [ebp - 4] 0
00fdd405 lea esi [ebx + 0x730]
00fdd40b push 0x94
00fdd410 push 0
00fdd412 push esi
00fdd413 mov dword ptr [ebx] 0x11b8a00
00fdd419 call 0xe5458d
00fdd41e movss xmm0 dword ptr [edi + 0x730]
00fdd426 mov edx 0x1d3b8275
00fdd42b pop ecx
00fdd42c pop ecx
00fdd42d mov ecx dword ptr [ebx + 0xac]
00fdd433 movss dword ptr [esp] xmm0
00fdd438 push esi
00fdd439 push 0x31ac2fcb
00fdd43e call 0xf4b0a5
00fdd443 push 0x40
00fdd445 lea esi [ebx + 0x734]
00fdd44b push 0
00fdd44d push esi
00fdd44e call 0xe5458d
00fdd453 mov ecx dword ptr [ebx + 0xac]
00fdd459 lea eax [edi + 0x734]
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
