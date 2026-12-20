# GetPilotOdf (0xd2365)

- Ticket: T-602
- RVA: `0xd2365` / VA: `0xeb2365`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 17 instructions
- Body SHA256: `b349345f39731381b73d6e3c0211f8f8a14a4e01cd9d462e1a2b849193e73a2b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2365.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2365.txt`

<!-- procedure-contracts: 0xd2365 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:4, call:2, test:2, je:2, pop:2, ret:2, push:1, add:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb2387, 0xeb2387

## Supported behavioral claims
A 17-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:2, test:2, je:2, pop:2, ret:2, push:1, add:1, xor:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2365; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00eb2365 push ebp
00eb2366 mov ebp esp
00eb2368 mov ecx dword ptr [ebp + 8]
00eb236b call 0xf36c88
00eb2370 test eax eax
00eb2372 je 0xeb2387
00eb2374 mov edx dword ptr [eax]
00eb2376 mov ecx eax
00eb2378 call dword ptr [edx + 0x18c]
00eb237e test eax eax
00eb2380 je 0xeb2387
00eb2382 add eax 0x68
00eb2385 pop ebp
00eb2386 ret
00eb2387 xor eax eax
00eb2389 pop ebp
00eb238a ret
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
