# GetTap (0xd2de3)

- Ticket: T-604
- RVA: `0xd2de3` / VA: `0xeb2de3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 33 instructions
- Body SHA256: `ce42bf069bc701c45f3612692e2d0187b521910e18457e141497f2f50fc36fc9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2de3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2de3.txt`

<!-- procedure-contracts: 0xd2de3 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, test:4, je:4, push:3, call:3, pop:3, jmp:2, cmp:1, ja:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb2e30, 0xeb2e30, 0xf36c88, 0xeb2e30, 0xeb2e19, 0xeb2e32, 0xeb2e30, 0xeb2e32

## Supported behavioral claims
A 33-instruction body over 83 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, test:4, je:4, push:3, call:3, pop:3, jmp:2, cmp:1, ja:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2de3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00eb2de3 push ebp
00eb2de4 mov ebp esp
00eb2de6 mov ecx dword ptr [ebp + 8]
00eb2de9 push esi
00eb2dea push edi
00eb2deb mov edi dword ptr [ebp + 0xc]
00eb2dee test ecx ecx
00eb2df0 je 0xeb2e30
00eb2df2 cmp edi 7
00eb2df5 ja 0xeb2e30
00eb2df7 call 0xf36c88
00eb2dfc mov esi eax
00eb2dfe test esi esi
00eb2e00 je 0xeb2e30
00eb2e02 mov edx dword ptr [esi]
00eb2e04 mov ecx esi
00eb2e06 call dword ptr [edx + 0xe0]
00eb2e0c test al al
00eb2e0e je 0xeb2e19
00eb2e10 mov eax dword ptr [esi + edi*4 + 0x82c]
00eb2e17 jmp 0xeb2e32
00eb2e19 mov eax dword ptr [esi]
00eb2e1b mov ecx esi
00eb2e1d call dword ptr [eax + 0xfc]
00eb2e23 test al al
00eb2e25 je 0xeb2e30
00eb2e27 mov eax dword ptr [esi + edi*4 + 0x970]
00eb2e2e jmp 0xeb2e32
00eb2e30 xor eax eax
00eb2e32 pop edi
00eb2e33 pop esi
00eb2e34 pop ebp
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
