# RemovePilotAI (0xd6b95)

- Ticket: T-605
- RVA: `0xd6b95` / VA: `0xeb6b95`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 21 instructions
- Body SHA256: `20636ca923f21018bbd238ad5fe44bf51e835a97594af4e4e36472ac224f84e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6b95.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6b95.txt`

<!-- procedure-contracts: 0xd6b95 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (1 total): 0xd48b8 (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, pop:4, push:2, call:2, test:2, je:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb6bc1, 0xeb6bc1

## Supported behavioral claims
A 21-instruction body over 47 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, pop:4, push:2, call:2, test:2, je:2, jmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): 0xd48b8 (BuildEmptyCraftNear). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6b95; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb6b95 push ebp
00eb6b96 mov ebp esp
00eb6b98 mov ecx dword ptr [ebp + 8]
00eb6b9b push esi
00eb6b9c call 0xdeb37d
00eb6ba1 mov esi eax
00eb6ba3 test esi esi
00eb6ba5 je 0xeb6bc1
00eb6ba7 mov edx dword ptr [esi]
00eb6ba9 mov ecx esi
00eb6bab call dword ptr [edx + 0xcc]
00eb6bb1 test al al
00eb6bb3 je 0xeb6bc1
00eb6bb5 mov eax dword ptr [esi]
00eb6bb7 mov ecx esi
00eb6bb9 pop esi
00eb6bba pop ebp
00eb6bbb jmp dword ptr [eax + 0x200]
00eb6bc1 pop esi
00eb6bc2 pop ebp
00eb6bc3 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
