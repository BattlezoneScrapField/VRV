# FUN_00fdfd44 (0x1ffd44)

- Ticket: T-438
- RVA: `0x1ffd44` / VA: `0xfdfd44`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 23 instructions
- Body SHA256: `1a9dae8635bf467e99e4517ce78c95e7aeab6c8f58e8a838059211af6987bbc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-438-0x1ffd44.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ffd44.txt`

<!-- procedure-contracts: 0x1ffd44 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1f10d9 (FUN_00fd10d9)
- Direct callers observed (2 total): 0x1ff93a (FUN_00fdf8c8), 0x1ff967 (FUN_00fdf8c8)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:2, jne:2, call:2, jmp:2, pop:2, cmp:1, test:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfdfd89, 0xf36c88, 0xfd10d9, 0xfdfd81, 0xfdfd8f, 0xfdfd8f

## Supported behavioral claims
This body a 23-instruction body over 86 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:2, jne:2, call:2, jmp:2, pop:2, cmp:1, test:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1f10d9 (FUN_00fd10d9). Direct callers (sample): 0x1ff93a (FUN_00fdf8c8), 0x1ff967 (FUN_00fdf8c8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ffd44; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fdfd44 push esi
00fdfd45 mov esi ecx
00fdfd47 push edi
00fdfd48 cmp dword ptr [esi + 0x4bc] 0
00fdfd4f mov edi dword ptr [esi + 0x4a0]
00fdfd55 jne 0xfdfd89
00fdfd57 mov ecx dword ptr [esi + 0x430]
00fdfd5d mov ecx dword ptr [ecx + 0x570]
00fdfd63 call 0xf36c88
00fdfd68 mov ecx eax
00fdfd6a call 0xfd10d9
00fdfd6f mov dword ptr [esi + 0x4c0] eax
00fdfd75 test eax eax
00fdfd77 jne 0xfdfd81
00fdfd79 mov eax dword ptr [edi + 0x660]
00fdfd7f jmp 0xfdfd8f
00fdfd81 mov eax dword ptr [edi + 0x74c]
00fdfd87 jmp 0xfdfd8f
00fdfd89 mov eax dword ptr [edi + 0x750]
00fdfd8f pop edi
00fdfd90 mov dword ptr [esi + 0x434] eax
00fdfd96 pop esi
00fdfd97 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t438.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t438.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-438` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
