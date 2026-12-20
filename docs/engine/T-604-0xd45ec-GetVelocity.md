# GetVelocity (0xd45ec)

- Ticket: T-604
- RVA: `0xd45ec` / VA: `0xeb45ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 26 instructions
- Body SHA256: `0b4470ce39f922fc3016722cfe252f78c41ddd8a79161987cd9057dc08d356db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd45ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd45ec.txt`

<!-- procedure-contracts: 0xd45ec -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:12, and:3, test:2, je:2, pop:2, ret:2, push:1, call:1, shr:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb462a, 0xeb462a

## Supported behavioral claims
A 26-instruction body over 78 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, and:3, test:2, je:2, pop:2, ret:2, push:1, call:1, shr:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd45ec; no runtime behavior is claimed.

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
00eb45ec push ebp
00eb45ed mov ebp esp
00eb45ef mov ecx dword ptr [ebp + 0xc]
00eb45f2 call 0xdeb37d
00eb45f7 mov edx eax
00eb45f9 test edx edx
00eb45fb je 0xeb462a
00eb45fd mov ecx dword ptr [edx + 0x2e8]
00eb4603 shr ecx 0x1a
00eb4606 test cl 1
00eb4609 je 0xeb462a
00eb460b mov eax dword ptr [ebp + 8]
00eb460e mov ecx dword ptr [edx + 0x320]
00eb4614 mov dword ptr [eax] ecx
00eb4616 mov ecx dword ptr [edx + 0x324]
00eb461c mov dword ptr [eax + 4] ecx
00eb461f mov ecx dword ptr [edx + 0x328]
00eb4625 mov dword ptr [eax + 8] ecx
00eb4628 pop ebp
00eb4629 ret
00eb462a mov eax dword ptr [ebp + 8]
00eb462d and dword ptr [eax] 0
00eb4630 and dword ptr [eax + 4] 0
00eb4634 and dword ptr [eax + 8] 0
00eb4638 pop ebp
00eb4639 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
