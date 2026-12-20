# FUN_00e44cca (0x64cca)

- Ticket: T-600
- RVA: `0x64cca` / VA: `0xe44cca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 349 bytes, decoded 349 bytes, 110 instructions
- Body SHA256: `db0bc19aadb66c6cb703e71e6ea76febfa15870f65f65a23c403c92e94ad4490`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-600-0x64cca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x64cca.txt`

<!-- procedure-contracts: 0x64cca -->

## Observed static contract
- Direct callees observed: 0x32d683 (FUN_0110d683), 0x64275 (FUN_00e44275), 0x32d683 (FUN_0110d683), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x65348 (FUN_00e452ec), 0x654f9 (FUN_00e452ec)
- Branch census: `{"calls_direct": 5, "calls_indirect": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:44, mov:19, lea:13, call:13, add:6, test:3, pop:3, xor:2, je:2, sub:1, jmp:1, jns:1
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0x1133758, 0x113394c, 0x1133920, 0xe44d95, 0xe44d90, 0x11336f8, 0x1135204

## Supported behavioral claims
A 110-instruction body over 349 retained bytes with 2 observed direct callers. Mnemonic profile: push:44, mov:19, lea:13, call:13, add:6, test:3, pop:3, xor:2, je:2, sub:1, jmp:1, jns:1. Branch census: {"calls_direct": 5, "calls_indirect": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32d683 (FUN_0110d683), 0x64275 (FUN_00e44275), 0x32d683 (FUN_0110d683), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x65348 (FUN_00e452ec), 0x654f9 (FUN_00e452ec). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x64cca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 110 instructions)
```asm
00e44cca push ebp
00e44ccb mov ebp esp
00e44ccd sub esp 0x314
00e44cd3 mov eax dword ptr [0x123c034]
00e44cd8 xor eax ebp
00e44cda mov dword ptr [ebp - 4] eax
00e44cdd mov eax dword ptr [ebp + 8]
00e44ce0 push ebx
00e44ce1 push esi
00e44ce2 push edi
00e44ce3 mov ebx 0x104
00e44ce8 push ebx
00e44ce9 push eax
00e44cea lea eax [ebp - 0x310]
00e44cf0 push eax
00e44cf1 call dword ptr [0x1133758]
00e44cf7 mov esi dword ptr [0x113394c]
00e44cfd mov edi 0x1261db0
00e44d02 push edi
00e44d03 call esi
00e44d05 push eax
00e44d06 push edi
00e44d07 mov edi dword ptr [0x1133920]
00e44d0d lea eax [ebp - 0x310]
00e44d13 push eax
00e44d14 call edi
00e44d16 add esp 0x1c
00e44d19 test eax eax
00e44d1b je 0xe44d95
00e44d1d mov ebx 0x1261fb8
00e44d22 push ebx
00e44d23 call esi
```

## Acceptance
The per-RVA result in [acceptance-t600.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t600.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-600` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
