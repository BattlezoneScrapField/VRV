# FUN_00f10aaa (0x130aaa)

- Ticket: T-302
- RVA: `0x130aaa` / VA: `0xf10aaa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 832 bytes, decoded 832 bytes, 200 instructions
- Body SHA256: `1278a45794e83d6d86df280819179688c337ab5c6826ee442a5ad3dd3b78ce95`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-302-0x130aaa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x130aaa.txt`

<!-- procedure-contracts: 0x130aaa -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1613a3 (FUN_00f413a3), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x7458d (memset), 0x16ac31 (FUN_00f4ac31)
- Direct callers observed (1 total): 0x130a92 (unnamed)
- Branch census: `{"calls_direct": 25, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:59, mov:50, call:25, movss:20, lea:18, add:8, pop:6, maxss:3, cmp:3, movzx:2, jl:2, and:1
- SSE/FPU mnemonics: maxss, minss, movss
- Stack memory operands: 14
- Image immediates referenced: 0x11209a3, 0xe539f5, 0xf413a3, 0x119b140, 0xe5458d, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body a 200-instruction body over 832 retained bytes with 1 observed direct callers. Mnemonic profile: push:59, mov:50, call:25, movss:20, lea:18, add:8, pop:6, maxss:3. Branch census: {"calls_direct": 25, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1613a3 (FUN_00f413a3), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x130a92 (unnamed). SSE/FPU mnemonics: maxss, minss, movss. These are static observations from the retained linear decode of 0x130aaa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 200 instructions)
```asm
00f10aaa push 4
00f10aac mov eax 0x11209a3
00f10ab1 call 0xe539f5
00f10ab6 mov ebx ecx
00f10ab8 mov dword ptr [ebp - 0x10] ebx
00f10abb push dword ptr [ebp + 0xc]
00f10abe mov edi dword ptr [ebp + 8]
00f10ac1 push edi
00f10ac2 call 0xf413a3
00f10ac7 and dword ptr [ebp - 4] 0
00f10acb lea esi [ebx + 0x4510]
00f10ad1 push 0xb8
00f10ad6 push 0
00f10ad8 push esi
00f10ad9 mov dword ptr [ebx] 0x119b140
00f10adf call 0xe5458d
00f10ae4 movss xmm0 dword ptr [edi + 0x4510]
00f10aec pop ecx
00f10aed pop ecx
00f10aee mov ecx dword ptr [ebx + 0xac]
00f10af4 movss dword ptr [esp] xmm0
00f10af9 push esi
00f10afa mov esi 0x1795a14f
00f10aff push 0x8e777d3e
00f10b04 mov edx esi
00f10b06 call 0xf4b0a5
00f10b0b mov eax dword ptr [ebp + 8]
00f10b0e lea edi [ebx + 0x4514]
00f10b14 mov ecx dword ptr [ebx + 0xac]
00f10b1a add esp 8
00f10b1d mov edx esi
00f10b1f movss xmm0 dword ptr [eax + 0x4514]
```

## Acceptance
The per-RVA result in [acceptance-t302.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t302.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-302` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
