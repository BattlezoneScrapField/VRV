# FUN_00e00acd (0x20acd)

- Ticket: T-332
- RVA: `0x20acd` / VA: `0xe00acd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 33 instructions
- Body SHA256: `917db5f4a3601a6749268d4c4f5613988619343944e96ce3bb205a802cd07227`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x20acd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20acd.txt`

<!-- procedure-contracts: 0x20acd -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x20abf (FUN_00e00aab)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:8, pop:4, call:3, cmp:2, and:1, je:1, jne:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe00afb, 0xdeb26e, 0xe00ae6, 0xdeb26e, 0xe52e8d

## Supported behavioral claims
This body a 33-instruction body over 71 retained bytes with 1 observed direct callers. Mnemonic profile: mov:11, push:8, pop:4, call:3, cmp:2, and:1, je:1, jne:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x20abf (FUN_00e00aab). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20acd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00e00acd push edi
00e00ace mov edi ecx
00e00ad0 mov eax dword ptr [edi]
00e00ad2 mov ecx dword ptr [eax]
00e00ad4 mov dword ptr [eax] eax
00e00ad6 mov eax dword ptr [edi]
00e00ad8 mov dword ptr [eax + 4] eax
00e00adb and dword ptr [edi + 4] 0
00e00adf mov eax dword ptr [edi]
00e00ae1 cmp ecx eax
00e00ae3 je 0xe00afb
00e00ae5 push esi
00e00ae6 mov esi dword ptr [ecx]
00e00ae8 push 0xc
00e00aea push ecx
00e00aeb call 0xdeb26e
00e00af0 mov eax dword ptr [edi]
00e00af2 pop ecx
00e00af3 pop ecx
00e00af4 mov ecx esi
00e00af6 cmp esi eax
00e00af8 jne 0xe00ae6
00e00afa pop esi
00e00afb push 0xc
00e00afd push eax
00e00afe call 0xdeb26e
00e00b03 push 8
00e00b05 push edi
00e00b06 call 0xe52e8d
00e00b0b add esp 0x10
00e00b0e mov eax edi
00e00b10 pop edi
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
