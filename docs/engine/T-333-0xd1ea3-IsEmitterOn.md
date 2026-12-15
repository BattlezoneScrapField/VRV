# IsEmitterOn (0xd1ea3)

- Ticket: T-333
- RVA: `0xd1ea3` / VA: `0xeb1ea3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 19 instructions
- Body SHA256: `7d3d0b61e5bf8911f32ea9a97e3c79389b1980b29c7d9a6663d68f651c36090d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd1ea3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1ea3.txt`

<!-- procedure-contracts: 0xd1ea3 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, test:2, xor:2, pop:2, ret:2, push:1, call:1, jne:1, inc:1, lea:1, shl:1, setne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb1eb8

## Supported behavioral claims
This body a 19-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, test:2, xor:2, pop:2, ret:2, push:1, call:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1ea3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb1ea3 push ebp
00eb1ea4 mov ebp esp
00eb1ea6 mov ecx dword ptr [ebp + 8]
00eb1ea9 call 0xf36c88
00eb1eae mov edx eax
00eb1eb0 test edx edx
00eb1eb2 jne 0xeb1eb8
00eb1eb4 xor al al
00eb1eb6 pop ebp
00eb1eb7 ret
00eb1eb8 mov ecx dword ptr [ebp + 0xc]
00eb1ebb xor eax eax
00eb1ebd inc eax
00eb1ebe lea ecx [ecx - 1]
00eb1ec1 shl eax cl
00eb1ec3 test dword ptr [edx + 0x4b0] eax
00eb1ec9 setne al
00eb1ecc pop ebp
00eb1ecd ret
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
