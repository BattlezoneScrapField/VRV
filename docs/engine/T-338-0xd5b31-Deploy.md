# Deploy (0xd5b31)

- Ticket: T-338
- RVA: `0xd5b31` / VA: `0xeb5b31`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 17 instructions
- Body SHA256: `1d9b6884961974a9b58e8c03dc69e057aff2f29ee750beee708efd9149c53e98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd5b31.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5b31.txt`

<!-- procedure-contracts: 0xd5b31 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb5b58, 0xeb5b58

## Supported behavioral claims
This body a 17-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5b31; no runtime behavior is claimed.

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
00eb5b31 push ebp
00eb5b32 mov ebp esp
00eb5b34 mov ecx dword ptr [ebp + 8]
00eb5b37 push esi
00eb5b38 call 0xdeb37d
00eb5b3d mov esi eax
00eb5b3f test esi esi
00eb5b41 je 0xeb5b58
00eb5b43 mov edx dword ptr [esi]
00eb5b45 mov ecx esi
00eb5b47 call dword ptr [edx + 0xcc]
00eb5b4d test al al
00eb5b4f je 0xeb5b58
00eb5b51 mov byte ptr [esi + 0x721] 1
00eb5b58 pop esi
00eb5b59 pop ebp
00eb5b5a ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
