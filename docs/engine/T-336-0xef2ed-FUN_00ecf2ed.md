# FUN_00ecf2ed (0xef2ed)

- Ticket: T-336
- RVA: `0xef2ed` / VA: `0xecf2ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 161 bytes, decoded 161 bytes, 62 instructions
- Body SHA256: `ebbd1c64062eb6a32bc9e9393277cf982069bececffb7319af06e83ecef51488`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xef2ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef2ed.txt`

<!-- procedure-contracts: 0xef2ed -->

## Observed static contract
- Direct callees observed: 0xf5a61 (FUN_00ed5a61)
- Direct callers observed (3 total): 0xf16c7 (FUN_00ed16be), 0xf3752 (FUN_00ed3723), 0xf375e (FUN_00ed3723)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:20, push:11, call:5, test:4, jne:4, pop:4, jmp:3, cmp:3, js:2, or:2, jl:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xecf309, 0xecf387, 0xecf331, 0xecf32a, 0xed5a61, 0xecf387, 0xecf387, 0xecf370

## Supported behavioral claims
This body a 62-instruction body over 161 retained bytes with 3 observed direct callers. Mnemonic profile: mov:20, push:11, call:5, test:4, jne:4, pop:4, jmp:3, cmp:3. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xf5a61 (FUN_00ed5a61). Direct callers (sample): 0xf16c7 (FUN_00ed16be), 0xf3752 (FUN_00ed3723), 0xf375e (FUN_00ed3723). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef2ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00ecf2ed push ebp
00ecf2ee mov ebp esp
00ecf2f0 push ecx
00ecf2f1 push ebx
00ecf2f2 push esi
00ecf2f3 mov esi ecx
00ecf2f5 mov ecx dword ptr [esi + 0x10]
00ecf2f8 test ecx ecx
00ecf2fa jne 0xecf309
00ecf2fc mov eax dword ptr [esi + 0x1c]
00ecf2ff test eax eax
00ecf301 js 0xecf387
00ecf307 jmp 0xecf331
00ecf309 cmp dword ptr [esi + 0x18] 0
00ecf30d jl 0xecf32a
00ecf30f mov bl byte ptr [ebp + 8]
00ecf312 mov ecx dword ptr [esi + 0x18]
00ecf315 mov dl bl
00ecf317 call 0xed5a61
00ecf31c test bl bl
00ecf31e jne 0xecf387
00ecf320 and dword ptr [esi + 0x10] 0
00ecf324 or dword ptr [esi + 0x18] 0xffffffff
00ecf328 jmp 0xecf387
00ecf32a mov eax dword ptr [esi + 0x1c]
00ecf32d test eax eax
00ecf32f js 0xecf370
00ecf331 mov eax dword ptr [eax*4 + 0x14b4520]
00ecf338 xor ebx ebx
00ecf33a push ebx
00ecf33b push ebx
00ecf33c push eax
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
