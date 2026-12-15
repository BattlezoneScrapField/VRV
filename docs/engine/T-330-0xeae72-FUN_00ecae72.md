# FUN_00ecae72 (0xeae72)

- Ticket: T-330
- RVA: `0xeae72` / VA: `0xecae72`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 29 instructions
- Body SHA256: `e8b58119bc4ed2415be965fb3bd4809ec280a391a99e7fefae861345e30d82e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xeae72.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeae72.txt`

<!-- procedure-contracts: 0xeae72 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1552bd (FUN_00f352bd), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeadf0 (FUN_00ecadf0), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x21b2d0 (FUN_00ffb133)
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:10, call:7, push:6, xor:1, test:1, je:1, add:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111f3f5, 0xe539f5, 0xf352bd, 0x110c613, 0xecaeb7, 0xe5458d, 0xecadf0, 0xe539be

## Supported behavioral claims
This body a 29-instruction body over 85 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, call:7, push:6, xor:1, test:1, je:1, add:1, or:1. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1552bd (FUN_00f352bd), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeadf0 (FUN_00ecadf0), 0x739be (__EH_epilog3). Direct callers (sample): 0x21b2d0 (FUN_00ffb133). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeae72; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00ecae72 push 4
00ecae74 mov eax 0x111f3f5
00ecae79 call 0xe539f5
00ecae7e call 0xf352bd
00ecae83 mov ebx 0xf8
00ecae88 mov ecx 0x14b3d48
00ecae8d push ebx
00ecae8e mov edi eax
00ecae90 call 0x110c613
00ecae95 mov esi eax
00ecae97 mov dword ptr [ebp - 0x10] esi
00ecae9a xor ecx ecx
00ecae9c mov dword ptr [ebp - 4] ecx
00ecae9f test esi esi
00ecaea1 je 0xecaeb7
00ecaea3 push ebx
00ecaea4 push ecx
00ecaea5 push esi
00ecaea6 call 0xe5458d
00ecaeab add esp 0xc
00ecaeae mov ecx esi
00ecaeb0 call 0xecadf0
00ecaeb5 mov ecx eax
00ecaeb7 or dword ptr [ebp - 4] 0xffffffff
00ecaebb mov eax dword ptr [ecx]
00ecaebd push edi
00ecaebe call dword ptr [eax + 0x18]
00ecaec1 call 0xe539be
00ecaec6 ret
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
