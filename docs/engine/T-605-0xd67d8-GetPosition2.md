# GetPosition2 (0xd67d8)

- Ticket: T-605
- RVA: `0xd67d8` / VA: `0xeb67d8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 26 instructions
- Body SHA256: `bb4a3a6874f23d30b09d3d0ca2a7fa84e1e4340d589e07db7ba0769ff1793f09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd67d8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd67d8.txt`

<!-- procedure-contracts: 0xd67d8 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xd483e (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:11, movss:6, call:2, pop:2, ret:2, push:1, test:1, jne:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xf36c88, 0xeb6812, 0xdeabb1

## Supported behavioral claims
A 26-instruction body over 87 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, movss:6, call:2, pop:2, ret:2, push:1, test:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xd483e (BuildEmptyCraftNear). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd67d8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eb67d8 push ebp
00eb67d9 mov ebp esp
00eb67db mov ecx dword ptr [ebp + 8]
00eb67de call 0xf36c88
00eb67e3 test eax eax
00eb67e5 jne 0xeb6812
00eb67e7 mov eax dword ptr [ebp + 0xc]
00eb67ea movss xmm0 dword ptr [0xb6d908c]
00eb67f2 movss dword ptr [eax] xmm0
00eb67f6 movss xmm0 dword ptr [0xb6d9090]
00eb67fe movss dword ptr [eax + 4] xmm0
00eb6803 movss xmm0 dword ptr [0xb6d9094]
00eb680b movss dword ptr [eax + 8] xmm0
00eb6810 pop ebp
00eb6811 ret
00eb6812 mov ecx eax
00eb6814 call 0xdeabb1
00eb6819 mov edx dword ptr [ebp + 0xc]
00eb681c mov ecx dword ptr [eax + 0x30]
00eb681f mov dword ptr [edx] ecx
00eb6821 mov ecx dword ptr [eax + 0x34]
00eb6824 mov dword ptr [edx + 4] ecx
00eb6827 mov eax dword ptr [eax + 0x38]
00eb682a mov dword ptr [edx + 8] eax
00eb682d pop ebp
00eb682e ret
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
