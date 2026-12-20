# FUN_00ed4cb4 (0xf4cb4)

- Ticket: T-657
- RVA: `0xf4cb4` / VA: `0xed4cb4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 26 instructions
- Body SHA256: `540940c19e39ffa50856f31f3ecf6a6ded7bb47ac3e666b30f84687520b5586c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-657-0xf4cb4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf4cb4.txt`

<!-- procedure-contracts: 0xf4cb4 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xf2df9 (FUN_00ed2dc6)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:7, pop:2, xor:1, lea:1, test:1, je:1, call:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f7da, 0x123c034, 0xed4ce8

## Supported behavioral claims
A 26-instruction body over 66 retained bytes with 1 observed direct caller. Mnemonic profile: mov:9, push:7, pop:2, xor:1, lea:1, test:1, je:1, call:1, and:1, leave:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xf2df9 (FUN_00ed2dc6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf4cb4; no runtime behavior is claimed.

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
00ed4cb4 push ebp
00ed4cb5 mov ebp esp
00ed4cb7 push -1
00ed4cb9 push 0x111f7da
00ed4cbe mov eax dword ptr fs:[0]
00ed4cc4 push eax
00ed4cc5 push esi
00ed4cc6 mov eax dword ptr [0x123c034]
00ed4ccb xor eax ebp
00ed4ccd push eax
00ed4cce lea eax [ebp - 0xc]
00ed4cd1 mov dword ptr fs:[0] eax
00ed4cd7 mov esi ecx
00ed4cd9 mov edx dword ptr [esi]
00ed4cdb test edx edx
00ed4cdd je 0xed4ce8
00ed4cdf mov eax dword ptr [edx]
00ed4ce1 push edx
00ed4ce2 call dword ptr [eax + 8]
00ed4ce5 and dword ptr [esi] 0
00ed4ce8 mov ecx dword ptr [ebp - 0xc]
00ed4ceb mov dword ptr fs:[0] ecx
00ed4cf2 pop ecx
00ed4cf3 pop esi
00ed4cf4 leave
00ed4cf5 ret
```

## Acceptance
The per-RVA result in [acceptance-t657.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t657.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-657` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
