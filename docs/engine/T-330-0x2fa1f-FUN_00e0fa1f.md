# FUN_00e0fa1f (0x2fa1f)

- Ticket: T-330
- RVA: `0x2fa1f` / VA: `0xe0fa1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 29 instructions
- Body SHA256: `739f71d6ef6af2142788390213a5467d198f6525c8a157d844d078770f52c23c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2fa1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fa1f.txt`

<!-- procedure-contracts: 0x2fa1f -->

## Observed static contract
- Direct callees observed: 0x2faec (FUN_00e0faec)
- Direct callers observed (1 total): 0x2f9bc (FUN_00e0f919)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:7, pop:4, cmp:2, lea:2, and:1, sub:1, je:1, call:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe0fa51, 0xe0faec, 0xe0fa37

## Supported behavioral claims
This body a 29-instruction body over 57 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, pop:4, cmp:2, lea:2, and:1, sub:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x2faec (FUN_00e0faec). Direct callers (sample): 0x2f9bc (FUN_00e0f919). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fa1f; no runtime behavior is claimed.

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
00e0fa1f push ebp
00e0fa20 mov ebp esp
00e0fa22 and esp 0xfffffff8
00e0fa25 sub esp 0xc
00e0fa28 push ebx
00e0fa29 mov ebx ecx
00e0fa2b push esi
00e0fa2c push edi
00e0fa2d mov eax dword ptr [ebx + 4]
00e0fa30 cmp dword ptr [eax] eax
00e0fa32 je 0xe0fa51
00e0fa34 mov edi dword ptr [eax + 4]
00e0fa37 mov esi dword ptr [ebx + 4]
00e0fa3a mov ecx ebx
00e0fa3c mov esi dword ptr [esi]
00e0fa3e push esi
00e0fa3f lea eax [esi + 8]
00e0fa42 push eax
00e0fa43 lea eax [esp + 0x18]
00e0fa47 push eax
00e0fa48 call 0xe0faec
00e0fa4d cmp esi edi
00e0fa4f jne 0xe0fa37
00e0fa51 pop edi
00e0fa52 pop esi
00e0fa53 pop ebx
00e0fa54 mov esp ebp
00e0fa56 pop ebp
00e0fa57 ret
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
