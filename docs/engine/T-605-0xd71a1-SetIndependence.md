# SetIndependence (0xd71a1)

- Ticket: T-605
- RVA: `0xd71a1` / VA: `0xeb71a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 20 instructions
- Body SHA256: `5bc95cf98f4919d42850166c982934ce87e9d30c3d158d1efbcbaefb168d1b4b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd71a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd71a1.txt`

<!-- procedure-contracts: 0xd71a1 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (3 total): 0xd6ec3 (Retreat), 0xd6ed8 (Retreat), 0xd6eed (Patrol)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:7, test:3, je:3, push:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb71cd, 0xeb71cc, 0xeb71cc

## Supported behavioral claims
A 20-instruction body over 46 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, test:3, je:3, push:2, call:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): 0xd6ec3 (Retreat), 0xd6ed8 (Retreat), 0xd6eed (Patrol). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd71a1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb71a1 push ebp
00eb71a2 mov ebp esp
00eb71a4 mov ecx dword ptr [ebp + 8]
00eb71a7 call 0xdeb37d
00eb71ac test eax eax
00eb71ae je 0xeb71cd
00eb71b0 push esi
00eb71b1 mov esi dword ptr [eax + 0x47c]
00eb71b7 test esi esi
00eb71b9 je 0xeb71cc
00eb71bb mov eax dword ptr [esi]
00eb71bd mov ecx esi
00eb71bf call dword ptr [eax + 0x24]
00eb71c2 test al al
00eb71c4 je 0xeb71cc
00eb71c6 mov eax dword ptr [ebp + 0xc]
00eb71c9 mov dword ptr [esi + 0x1c] eax
00eb71cc pop esi
00eb71cd pop ebp
00eb71ce ret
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
