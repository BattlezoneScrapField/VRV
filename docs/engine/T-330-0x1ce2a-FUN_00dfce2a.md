# FUN_00dfce2a (0x1ce2a)

- Ticket: T-330
- RVA: `0x1ce2a` / VA: `0xdfce2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 259 bytes, decoded 259 bytes, 83 instructions
- Body SHA256: `4747255af074c4884009e1c089747b64b36e0ae08046f0676042f2cba204025b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1ce2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ce2a.txt`

<!-- procedure-contracts: 0x1ce2a -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1cf2d (FUN_00dfcf2d), 0xd3d5 (FUN_00ded3d5), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1cdec (FUN_00dfcd32), 0x1ce14 (FUN_00dfce04)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 13, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:36, cmp:13, jne:7, je:6, push:5, call:5, jmp:5, and:2, pop:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x11196c0, 0xe539f5, 0xdfcf18, 0xdfcf18, 0xdfcf2d, 0xdfcf23, 0xdfceb6, 0xdfceae

## Supported behavioral claims
This body a 83-instruction body over 259 retained bytes with 2 observed direct callers. Mnemonic profile: mov:36, cmp:13, jne:7, je:6, push:5, call:5, jmp:5, and:2. Branch census: {"calls_direct": 5, "jumps_conditional": 13, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1cf2d (FUN_00dfcf2d), 0xd3d5 (FUN_00ded3d5), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3). Direct callers (sample): 0x1cdec (FUN_00dfcd32), 0x1ce14 (FUN_00dfce04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ce2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 83 instructions)
```asm
00dfce2a push 0
00dfce2c mov eax 0x11196c0
00dfce31 call 0xe539f5
00dfce36 mov esi dword ptr [0x1503fd4]
00dfce3c mov eax dword ptr [ebp + 0xc]
00dfce3f mov edi dword ptr [ebp + 8]
00dfce42 cmp eax dword ptr [esi]
00dfce44 jne 0xdfcf18
00dfce4a cmp dword ptr [ebp + 0x10] esi
00dfce4d jne 0xdfcf18
00dfce53 and dword ptr [ebp - 4] 0
00dfce57 push dword ptr [esi + 4]
00dfce5a call 0xdfcf2d
00dfce5f mov ecx dword ptr [0x1503fd4]
00dfce65 mov dword ptr [ecx + 4] esi
00dfce68 mov ecx dword ptr [0x1503fd4]
00dfce6e mov dword ptr [ecx] esi
00dfce70 mov ecx dword ptr [0x1503fd4]
00dfce76 mov dword ptr [ecx + 8] esi
00dfce79 mov ecx dword ptr [0x1503fd4]
00dfce7f and dword ptr [0x1503fd8] 0
00dfce86 mov ecx dword ptr [ecx]
00dfce88 mov dword ptr [edi] ecx
00dfce8a jmp 0xdfcf23
00dfce8f lea ebx [eax + 8]
00dfce92 mov ecx eax
00dfce94 mov edx dword ptr [ebx]
00dfce96 cmp byte ptr [edx + 0xd] 0
00dfce9a je 0xdfceb6
00dfce9c mov edx dword ptr [eax + 4]
00dfce9f jmp 0xdfceae
00dfcea1 cmp eax dword ptr [edx + 8]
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
