# IsAliveAndPilot2 (0xd43bc)

- Ticket: T-338
- RVA: `0xd43bc` / VA: `0xeb43bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 31 instructions
- Body SHA256: `20b23a5297302970973491d5b7e2cd55df44cf4afe188ceed091756d2a701c56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd43bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd43bc.txt`

<!-- procedure-contracts: 0xd43bc -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:7, test:5, je:5, call:3, cmp:2, pop:2, ret:2, push:1, jmp:1, dec:1, ja:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb440b, 0xdeb37d, 0xeb440b, 0xeb43e6, 0xeb4405, 0xeb4407, 0xeb440b, 0xeb440b

## Supported behavioral claims
This body a 31-instruction body over 83 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, test:5, je:5, call:3, cmp:2, pop:2, ret:2, push:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd43bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00eb43bc push ebp
00eb43bd mov ebp esp
00eb43bf mov ecx dword ptr [ebp + 8]
00eb43c2 test ecx ecx
00eb43c4 je 0xeb440b
00eb43c6 call 0xdeb37d
00eb43cb mov ecx eax
00eb43cd test ecx ecx
00eb43cf je 0xeb440b
00eb43d1 test byte ptr [ecx + 0x2e8] 0xc0
00eb43d8 je 0xeb43e6
00eb43da mov edx dword ptr [ecx]
00eb43dc call dword ptr [edx + 0xd4]
00eb43e2 test al al
00eb43e4 jmp 0xeb4405
00eb43e6 mov eax dword ptr [ecx + 0x2ec]
00eb43ec dec eax
00eb43ed cmp eax 1
00eb43f0 ja 0xeb4407
00eb43f2 cmp dword ptr [ecx + 0x47c] 0
00eb43f9 je 0xeb440b
00eb43fb mov edx dword ptr [ecx]
00eb43fd call dword ptr [edx + 0x18c]
00eb4403 test eax eax
00eb4405 je 0xeb440b
00eb4407 mov al 1
00eb4409 pop ebp
00eb440a ret
00eb440b xor al al
00eb440d pop ebp
00eb440e ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
