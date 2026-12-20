# SetTeamNum (0xd880e)

- Ticket: T-605
- RVA: `0xd880e` / VA: `0xeb880e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 169 bytes, decoded 169 bytes, 47 instructions
- Body SHA256: `d99c0278e6614467cc8b89d8acb16c67e5ccea5b243afa254e169e14c51164c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd880e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd880e.txt`

<!-- procedure-contracts: 0xd880e -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x32d6a8 (FUN_0110d6a8), 0x217b9b (FUN_00ff7b9b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:12, call:4, je:4, and:3, pop:3, test:2, cmp:2, add:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xf36c88, 0xeb88b4, 0xeb88a7, 0xeb88a7, 0xeb88a7, 0x118d834, 0x118d850, 0x118d808

## Supported behavioral claims
A 47-instruction body over 169 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:12, call:4, je:4, and:3, pop:3, test:2, cmp:2, add:1, jmp:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x32d6a8 (FUN_0110d6a8), 0x217b9b (FUN_00ff7b9b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd880e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00eb880e push ebp
00eb880f mov ebp esp
00eb8811 mov ecx dword ptr [ebp + 8]
00eb8814 push esi
00eb8815 call 0xf36c88
00eb881a mov esi eax
00eb881c test esi esi
00eb881e je 0xeb88b4
00eb8824 cmp byte ptr [0x129aa0e] 0
00eb882b je 0xeb88a7
00eb882d mov eax dword ptr [esi + 0x2e8]
00eb8833 test al 0xc0
00eb8835 je 0xeb88a7
00eb8837 and eax 0xf
00eb883a cmp dword ptr [ebp + 0xc] eax
00eb883d je 0xeb88a7
00eb883f push ebx
00eb8840 push dword ptr [ebp + 0xc]
00eb8843 mov dword ptr [0xb642060] 0x118d834
00eb884d mov ebx 0x118d850
00eb8852 mov dword ptr [0xb642058] 0x118d808
00eb885c mov dword ptr [0xb64205c] 0x6f5
00eb8866 mov dword ptr [0xb642064] 1
00eb8870 mov byte ptr [0xb642069] 1
00eb8877 mov eax dword ptr [esi + 0x2e8]
00eb887d and eax 0xf
00eb8880 push eax
00eb8881 push ebx
00eb8882 push 0xb642054
00eb8887 call 0x110d6a8
00eb888c push dword ptr [ebp + 0xc]
00eb888f mov eax dword ptr [esi + 0x2e8]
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
