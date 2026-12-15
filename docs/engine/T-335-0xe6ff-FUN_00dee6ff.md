# FUN_00dee6ff (0xe6ff)

- Ticket: T-335
- RVA: `0xe6ff` / VA: `0xdee6ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 36 instructions
- Body SHA256: `ceaf8f83226034f8770dda42915386cb8023ff6413e373d357ea350dbccd10be`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xe6ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe6ff.txt`

<!-- procedure-contracts: 0xe6ff -->

## Observed static contract
- Direct callees observed: 0xe881 (FUN_00dee881), 0xe881 (FUN_00dee881), 0xe881 (FUN_00dee881)
- Direct callers observed (8 total): 0xb91d2 (FUN_00e990e7), 0xbdfc9 (FUN_00e9deed), 0x138d4e (FUN_00f18c63), 0x148342 (FUN_00f28266), 0x14c520 (unnamed), 0x178169 (FUN_00f58069), 0x17a161 (FUN_00f5a061), 0x27f405 (FUN_0105f2a0)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:8, mov:7, movups:5, movss:4, call:3, pop:3, lea:2, and:1, add:1, subps:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 5
- Image immediates referenced: 0xdee881, 0xdee881, 0xdee881

## Supported behavioral claims
This body a 36-instruction body over 135 retained bytes with 8 observed direct callers. Mnemonic profile: push:8, mov:7, movups:5, movss:4, call:3, pop:3, lea:2, and:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0xe881 (FUN_00dee881), 0xe881 (FUN_00dee881), 0xe881 (FUN_00dee881). Direct callers (sample): 0xb91d2 (FUN_00e990e7), 0xbdfc9 (FUN_00e9deed), 0x138d4e (FUN_00f18c63), 0x148342 (FUN_00f28266), 0x14c520 (unnamed), 0x178169 (FUN_00f58069). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xe6ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00dee6ff push ebp
00dee700 mov ebp esp
00dee702 and esp 0xfffffff8
00dee705 push ecx
00dee706 push ecx
00dee707 push esi
00dee708 push edi
00dee709 push dword ptr [ebp + 8]
00dee70c mov edi ecx
00dee70e lea esi [edi + 0x6d8]
00dee714 mov byte ptr [edi + 0x699] 0
00dee71b mov ecx esi
00dee71d call 0xdee881
00dee722 push dword ptr [ebp + 0xc]
00dee725 lea ecx [edi + 0x6e8]
00dee72b call 0xdee881
00dee730 push dword ptr [ebp + 0x10]
00dee733 mov ecx edi
00dee735 add ecx 0x6f8
00dee73b call 0xdee881
00dee740 movss xmm0 dword ptr [ebp + 0x14]
00dee745 mov eax edi
00dee747 movss dword ptr [eax + 0x740] xmm0
00dee74f movss xmm0 dword ptr [ebp + 0x18]
00dee754 movss dword ptr [eax + 0x744] xmm0
00dee75c movups xmm1 xmmword ptr [esi]
00dee75f movups xmmword ptr [eax + 0x710] xmm1
00dee766 movups xmm0 xmmword ptr [edi + 0x6e8]
00dee76d pop edi
00dee76e pop esi
00dee76f movups xmmword ptr [eax + 0x720] xmm0
00dee776 subps xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
