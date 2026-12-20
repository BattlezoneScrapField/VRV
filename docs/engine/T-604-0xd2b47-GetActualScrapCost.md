# GetActualScrapCost (0xd2b47)

- Ticket: T-604
- RVA: `0xd2b47` / VA: `0xeb2b47`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `646ed7366aada349b787625ce8fa8900772694fd071c877ab7321d813fb106ea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2b47.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2b47.txt`

<!-- procedure-contracts: 0xd2b47 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, pop:2, ret:2, push:1, call:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb2b58

## Supported behavioral claims
A 12-instruction body over 31 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, ret:2, push:1, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2b47; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb2b47 push ebp
00eb2b48 mov ebp esp
00eb2b4a mov ecx dword ptr [ebp + 8]
00eb2b4d call 0xf36c88
00eb2b52 test eax eax
00eb2b54 jne 0xeb2b58
00eb2b56 pop ebp
00eb2b57 ret
00eb2b58 mov eax dword ptr [eax + 0x478]
00eb2b5e mov eax dword ptr [eax + 0x660]
00eb2b64 pop ebp
00eb2b65 ret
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
