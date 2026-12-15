# AddLocalAmmo (0xd2d15)

- Ticket: T-333
- RVA: `0xd2d15` / VA: `0xeb2d15`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `c7cfb694ba20c8e4de040903b7bd8c1d56cb245c66559f5f6c69c2d6049cf78f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd2d15.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2d15.txt`

<!-- procedure-contracts: 0xd2d15 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, test:4, je:4, push:2, call:2, pop:2, cmp:1, ja:1, movss:1, jmp:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0xeb2d51, 0xeb2d51, 0xf36c88, 0xeb2d51, 0xeb2d51, 0xf14818, 0xeb2d51, 0xfe4b02

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, test:4, je:4, push:2, call:2, pop:2, cmp:1, ja:1. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd2d15; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eb2d15 push ebp
00eb2d16 mov ebp esp
00eb2d18 mov ecx dword ptr [ebp + 8]
00eb2d1b test ecx ecx
00eb2d1d je 0xeb2d51
00eb2d1f cmp dword ptr [ebp + 0x10] 4
00eb2d23 ja 0xeb2d51
00eb2d25 call 0xf36c88
00eb2d2a test eax eax
00eb2d2c je 0xeb2d51
00eb2d2e mov ecx dword ptr [eax + 0x4b8]
00eb2d34 test ecx ecx
00eb2d36 je 0xeb2d51
00eb2d38 push dword ptr [ebp + 0x10]
00eb2d3b call 0xf14818
00eb2d40 test eax eax
00eb2d42 je 0xeb2d51
00eb2d44 movss xmm1 dword ptr [ebp + 0xc]
00eb2d49 mov ecx eax
00eb2d4b pop ebp
00eb2d4c jmp 0xfe4b02
00eb2d51 pop ebp
00eb2d52 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
