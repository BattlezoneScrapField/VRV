# GetFront (0xda5fe)

- Ticket: T-605
- RVA: `0xda5fe` / VA: `0xeba5fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 25 instructions
- Body SHA256: `41f5d5f38e4c326ff269505bc6fe45b5e044b32488f1caf06095fd56d9b07fad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda5fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda5fe.txt`

<!-- procedure-contracts: 0xda5fe -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (1 total): 0xd633a (CameraObject)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:11, movss:6, pop:2, ret:2, push:1, call:1, test:1, jne:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeba63a, 0x1259644, 0x1259648, 0x125964c

## Supported behavioral claims
A 25-instruction body over 82 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, movss:6, pop:2, ret:2, push:1, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): 0xd633a (CameraObject). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xda5fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eba5fe push ebp
00eba5ff mov ebp esp
00eba601 mov ecx dword ptr [ebp + 8]
00eba604 call 0xdeb37d
00eba609 mov edx eax
00eba60b test edx edx
00eba60d jne 0xeba63a
00eba60f mov eax dword ptr [ebp + 0xc]
00eba612 movss xmm0 dword ptr [0x1259644]
00eba61a movss dword ptr [eax] xmm0
00eba61e movss xmm0 dword ptr [0x1259648]
00eba626 movss dword ptr [eax + 4] xmm0
00eba62b movss xmm0 dword ptr [0x125964c]
00eba633 movss dword ptr [eax + 8] xmm0
00eba638 pop ebp
00eba639 ret
00eba63a mov ecx dword ptr [ebp + 0xc]
00eba63d mov eax dword ptr [edx + 0x70]
00eba640 mov dword ptr [ecx] eax
00eba642 mov eax dword ptr [edx + 0x74]
00eba645 mov dword ptr [ecx + 4] eax
00eba648 mov eax dword ptr [edx + 0x78]
00eba64b mov dword ptr [ecx + 8] eax
00eba64e pop ebp
00eba64f ret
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
