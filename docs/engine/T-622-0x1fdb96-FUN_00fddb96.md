# FUN_00fddb96 (0x1fdb96)

- Ticket: T-622
- RVA: `0x1fdb96` / VA: `0xfddb96`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 40 instructions
- Body SHA256: `c84078f5947a9a9e1e676b88e030893567b1020454fc26fb909c531a1719ca99`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-622-0x1fdb96.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fdb96.txt`

<!-- procedure-contracts: 0x1fdb96 -->

## Observed static contract
- Direct callees observed: 0x1fb594 (FUN_00fdb594)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, test:1, jle:1, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b8c24, 0xfddbd3, 0x11b8c30, 0x11a40c0, 0xfdb594

## Supported behavioral claims
A 40-instruction body over 97 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, test:1, jle:1, shl:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1fb594 (FUN_00fdb594). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fdb96; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fddb96 push ebp
00fddb97 mov ebp esp
00fddb99 push ebx
00fddb9a push esi
00fddb9b push edi
00fddb9c mov edi dword ptr [ebp + 8]
00fddb9f mov ebx ecx
00fddba1 push 0x11b8c24
00fddba6 push 4
00fddba8 mov ecx edi
00fddbaa mov eax dword ptr [edi]
00fddbac lea esi [ebx + 0x4e4]
00fddbb2 push esi
00fddbb3 call dword ptr [eax + 0x3c]
00fddbb6 mov eax dword ptr [esi]
00fddbb8 test eax eax
00fddbba jle 0xfddbd3
00fddbbc mov edx dword ptr [edi]
00fddbbe mov ecx edi
00fddbc0 push 0x11b8c30
00fddbc5 shl eax 2
00fddbc8 push eax
00fddbc9 lea eax [ebx + 0x4e8]
00fddbcf push eax
00fddbd0 call dword ptr [edx + 0x3c]
00fddbd3 mov edx dword ptr [edi]
00fddbd5 lea eax [ebx + 0x568]
00fddbdb push 0x11a40c0
00fddbe0 push 1
00fddbe2 push eax
00fddbe3 mov ecx edi
00fddbe5 call dword ptr [edx + 0x4c]
```

## Acceptance
The per-RVA result in [acceptance-t622.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t622.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-622` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
