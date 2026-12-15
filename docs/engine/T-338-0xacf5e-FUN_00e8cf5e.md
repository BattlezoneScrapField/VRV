# FUN_00e8cf5e (0xacf5e)

- Ticket: T-338
- RVA: `0xacf5e` / VA: `0xe8cf5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 213 bytes, decoded 213 bytes, 82 instructions
- Body SHA256: `ce8775e29070a02bb5335fbeacbb19a8f2e4c211694e28bc6dac5bf4682c030a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xacf5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xacf5e.txt`

<!-- procedure-contracts: 0xacf5e -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 8, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:29, mov:22, call:9, lea:8, pop:4, stosd:3, cmp:2, jl:2, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xe8cfc7, 0x1185e00, 0xe8cfcc, 0xe8d024, 0x1185e00, 0xec72a7

## Supported behavioral claims
This body a 82-instruction body over 213 retained bytes with 0 observed direct callers. Mnemonic profile: push:29, mov:22, call:9, lea:8, pop:4, stosd:3, cmp:2, jl:2. Branch census: {"calls_direct": 1, "calls_indirect": 8, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xacf5e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
00e8cf5e push ebp
00e8cf5f mov ebp esp
00e8cf61 push ebx
00e8cf62 push esi
00e8cf63 mov esi dword ptr [ebp + 8]
00e8cf66 mov ebx ecx
00e8cf68 push edi
00e8cf69 mov edi 0x1185e00
00e8cf6e mov ecx esi
00e8cf70 push edi
00e8cf71 mov edx dword ptr [esi]
00e8cf73 lea eax [ebx + 0x174]
00e8cf79 push 4
00e8cf7b push eax
00e8cf7c call dword ptr [edx + 0x88]
00e8cf82 mov edx dword ptr [esi]
00e8cf84 lea eax [ebx + 0x1b0]
00e8cf8a push edi
00e8cf8b push 4
00e8cf8d push eax
00e8cf8e mov ecx esi
00e8cf90 call dword ptr [edx + 0x94]
00e8cf96 mov edx dword ptr [esi]
00e8cf98 lea eax [ebx + 0x1b4]
00e8cf9e push edi
00e8cf9f push 0xc
00e8cfa1 push eax
00e8cfa2 mov ecx esi
00e8cfa4 call dword ptr [edx + 0x7c]
00e8cfa7 cmp dword ptr [esi + 4] 0x46a
00e8cfae lea edi [ebx + 0x1c0]
00e8cfb4 jl 0xe8cfc7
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
