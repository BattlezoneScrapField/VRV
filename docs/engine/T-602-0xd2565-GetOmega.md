# GetOmega (0xd2565)

- Ticket: T-602
- RVA: `0xd2565` / VA: `0xeb2565`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 21 instructions
- Body SHA256: `9dc9fecb4e0fbca6b077d901936de8e3c5bea11adf5bcb8883897385fc7000f5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2565.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2565.txt`

<!-- procedure-contracts: 0xd2565 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, and:3, push:1, call:1, test:1, jne:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb2583, 0xeb259d

## Supported behavioral claims
A 21-instruction body over 60 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, and:3, push:1, call:1, test:1, jne:1, jmp:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2565; no runtime behavior is claimed.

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
00eb2565 push ebp
00eb2566 mov ebp esp
00eb2568 mov ecx dword ptr [ebp + 0xc]
00eb256b call 0xdeb37d
00eb2570 mov ecx dword ptr [ebp + 8]
00eb2573 mov edx eax
00eb2575 test edx edx
00eb2577 jne 0xeb2583
00eb2579 and dword ptr [ecx] eax
00eb257b and dword ptr [ecx + 4] eax
00eb257e and dword ptr [ecx + 8] eax
00eb2581 jmp 0xeb259d
00eb2583 mov eax dword ptr [edx + 0x32c]
00eb2589 mov dword ptr [ecx] eax
00eb258b mov eax dword ptr [edx + 0x330]
00eb2591 mov dword ptr [ecx + 4] eax
00eb2594 mov eax dword ptr [edx + 0x334]
00eb259a mov dword ptr [ecx + 8] eax
00eb259d mov eax ecx
00eb259f pop ebp
00eb25a0 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
