# FUN_00eacb63 (0xccb63)

- Ticket: T-338
- RVA: `0xccb63` / VA: `0xeacb63`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 25 instructions
- Body SHA256: `d3b7c468276dea4f5e2511d348f68b05d8e58c3e85355c0f179b904b1ae0175f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xccb63.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xccb63.txt`

<!-- procedure-contracts: 0xccb63 -->

## Observed static contract
- Direct callees observed: 0xa4fe7 (FUN_00e84fe7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:10, cmp:2, pop:2, ret:2, and:2, push:1, xor:1, call:1, test:1, je:1, jl:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe84fe7, 0xeacb8e, 0xeacb8e, 0xeacba2

## Supported behavioral claims
This body a 25-instruction body over 85 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, cmp:2, pop:2, ret:2, and:2, push:1, xor:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0xa4fe7 (FUN_00e84fe7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xccb63; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eacb63 push esi
00eacb64 mov esi ecx
00eacb66 xor edx edx
00eacb68 mov ecx dword ptr [esi + 0x14]
00eacb6b call 0xe84fe7
00eacb70 test eax eax
00eacb72 je 0xeacb8e
00eacb74 mov edx dword ptr [esi + 0x14]
00eacb77 mov eax dword ptr [edx + 0x930]
00eacb7d cmp eax dword ptr [edx + 0x934]
00eacb83 jl 0xeacb8e
00eacb85 mov dword ptr [esi + 0x34] 3
00eacb8c pop esi
00eacb8d ret
00eacb8e mov eax dword ptr [0x12a8e18]
00eacb93 mov eax dword ptr [eax + 0x60]
00eacb96 cmp eax dword ptr [esi + 0x44]
00eacb99 jle 0xeacba2
00eacb9b mov dword ptr [esi + 0x34] 1
00eacba2 mov eax dword ptr [esi + 0x14]
00eacba5 and dword ptr [eax + 0x710] 0
00eacbac mov eax dword ptr [esi + 0x14]
00eacbaf pop esi
00eacbb0 and dword ptr [eax + 0x71c] 0
00eacbb7 ret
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
