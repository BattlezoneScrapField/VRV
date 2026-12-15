# FUN_00e3bc2b (0x5bc2b)

- Ticket: T-337
- RVA: `0x5bc2b` / VA: `0xe3bc2b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 18 instructions
- Body SHA256: `37e3b099f8b37b063720fa1b220344339ab10e4df00522b21fc0f819a4738cf0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x5bc2b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5bc2b.txt`

<!-- procedure-contracts: 0x5bc2b -->

## Observed static contract
- Direct callees observed: 0x5cecc (FUN_00e3cecc)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, cmp:1, je:1, movzx:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xe3bc58, 0xe3cecc

## Supported behavioral claims
This body a 18-instruction body over 47 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:5, cmp:1, je:1, movzx:1, call:1, add:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x5cecc (FUN_00e3cecc). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5bc2b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e3bc2b push ebp
00e3bc2c mov ebp esp
00e3bc2e mov eax dword ptr [ebp + 8]
00e3bc31 mov ecx dword ptr [eax + 0x68]
00e3bc34 cmp dword ptr [ecx] 0
00e3bc37 je 0xe3bc58
00e3bc39 movzx eax word ptr [ecx + 0x18]
00e3bc3d mov edx dword ptr [ebp + 0xc]
00e3bc40 mov ecx dword ptr [ecx + 0x1c]
00e3bc43 push eax
00e3bc44 push dword ptr [ebp + 0x1c]
00e3bc47 push dword ptr [ebp + 0x18]
00e3bc4a push dword ptr [ebp + 0x14]
00e3bc4d push dword ptr [ebp + 0x10]
00e3bc50 call 0xe3cecc
00e3bc55 add esp 0x14
00e3bc58 pop ebp
00e3bc59 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
