# IFace_GetSelectedItem (0x9f847)

- Ticket: T-602
- RVA: `0x9f847` / VA: `0xe7f847`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 28 instructions
- Body SHA256: `407527d1c2355d0438201fb6a01100252bd1e7ee4186e5732c6989709162fcf7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f847.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f847.txt`

<!-- procedure-contracts: 0x9f847 -->

## Observed static contract
- Direct callees observed: 0x318e2d (FUN_010f8e2d), 0x318f71 (FUN_010f8f71)
- Direct callers observed (1 total): 0xb1144 (FUN_00e90e04)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: push:7, mov:5, call:3, je:2, cmp:2, leave:2, ret:2, test:1, and:1, lea:1, add:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x10f8e2d, 0xe7f882, 0x10f8f71, 0xe7f882, 0x1133958, 0xe7f88e

## Supported behavioral claims
A 28-instruction body over 73 retained bytes with 1 observed direct caller. Mnemonic profile: push:7, mov:5, call:3, je:2, cmp:2, leave:2, ret:2, test:1, and:1, lea:1, add:1, jle:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0x318e2d (FUN_010f8e2d), 0x318f71 (FUN_010f8f71). Direct callers (sample): 0xb1144 (FUN_00e90e04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f847; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00e7f847 push ebp
00e7f848 mov ebp esp
00e7f84a push ecx
00e7f84b mov ecx dword ptr [ebp + 8]
00e7f84e call 0x10f8e2d
00e7f853 test eax eax
00e7f855 je 0xe7f882
00e7f857 and dword ptr [ebp - 4] 0
00e7f85b lea ecx [ebp - 4]
00e7f85e push ecx
00e7f85f mov ecx eax
00e7f861 call 0x10f8f71
00e7f866 cmp dword ptr [ebp - 4] 0
00e7f86a je 0xe7f882
00e7f86c push -1
00e7f86e push dword ptr [ebp - 4]
00e7f871 push dword ptr [ebp + 0x10]
00e7f874 push dword ptr [ebp + 0xc]
00e7f877 call dword ptr [0x1133958]
00e7f87d add esp 0x10
00e7f880 leave
00e7f881 ret
00e7f882 cmp dword ptr [ebp + 0x10] 0
00e7f886 jle 0xe7f88e
00e7f888 mov eax dword ptr [ebp + 0xc]
00e7f88b mov byte ptr [eax] 0
00e7f88e leave
00e7f88f ret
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
