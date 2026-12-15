# FUN_00eadf1f (0xcdf1f)

- Ticket: T-332
- RVA: `0xcdf1f` / VA: `0xeadf1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 172 bytes, decoded 172 bytes, 52 instructions
- Body SHA256: `19ac3c16c9e3702b56365d6e27d563cff73bdaf0e50659e1a14da8a68cdd4fa0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcdf1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcdf1f.txt`

<!-- procedure-contracts: 0xcdf1f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa5298 (FUN_00e85298), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcd939 (FUN_00ead939), 0x739be (__EH_epilog3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:9, call:8, test:3, movss:2, je:2, comiss:1, ja:1, pop:1, jne:1, xor:1, add:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 2
- Image immediates referenced: 0x111e6e1, 0xe539f5, 0x11fd1d4, 0xeadfbe, 0x11fd754, 0xe85298, 0xeadfbe, 0xdec9d6

## Supported behavioral claims
This body a 52-instruction body over 172 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, push:9, call:8, test:3, movss:2, je:2, comiss:1, ja:1. Branch census: {"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xa5298 (FUN_00e85298), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x32c613 (FUN_0110c613), 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xcdf1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00eadf1f push 4
00eadf21 mov eax 0x111e6e1
00eadf26 call 0xe539f5
00eadf2b mov esi ecx
00eadf2d mov ecx dword ptr [esi + 0x14]
00eadf30 movss xmm0 dword ptr [ecx + 0x55c]
00eadf38 comiss xmm0 dword ptr [0x11fd1d4]
00eadf3f ja 0xeadfbe
00eadf41 movss xmm3 dword ptr [0x11fd754]
00eadf49 mov edx 0x52444550
00eadf4e push ecx
00eadf4f call 0xe85298
00eadf54 mov edi eax
00eadf56 pop ecx
00eadf57 test edi edi
00eadf59 je 0xeadfbe
00eadf5b push dword ptr [esi + 0x14]
00eadf5e mov ecx edi
00eadf60 call 0xdec9d6
00eadf65 test al al
00eadf67 jne 0xeadfbe
00eadf69 mov ecx edi
00eadf6b call 0xdeabb1
00eadf70 push 0x180
00eadf75 mov ecx dword ptr [eax + 0x30]
00eadf78 mov dword ptr [esi + 0x38] ecx
00eadf7b mov ecx dword ptr [eax + 0x34]
00eadf7e mov dword ptr [esi + 0x3c] ecx
00eadf81 mov ecx 0x14b3068
00eadf86 mov eax dword ptr [eax + 0x38]
00eadf89 mov dword ptr [esi + 0x40] eax
00eadf8c call 0x110c613
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
