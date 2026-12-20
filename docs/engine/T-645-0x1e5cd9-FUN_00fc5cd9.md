# FUN_00fc5cd9 (0x1e5cd9)

- Ticket: T-645
- RVA: `0x1e5cd9` / VA: `0xfc5cd9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 37 instructions
- Body SHA256: `41bea0bfc25a4587cefe209c937cf7eccb0b50713903ac36b4b9d0cd6ee05fa1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-645-0x1e5cd9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5cd9.txt`

<!-- procedure-contracts: 0x1e5cd9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1c7772 (unnamed)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:12, push:5, pop:5, cmp:2, je:2, lea:2, sub:2, rep movsd:2, call:2, jne:1, test:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc5d3a, 0xfc5d3a, 0xfc5d0b

## Supported behavioral claims
A 37-instruction body over 101 retained bytes with 1 observed direct caller. Mnemonic profile: mov:12, push:5, pop:5, cmp:2, je:2, lea:2, sub:2, rep movsd:2, call:2, jne:1, test:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c7772 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5cd9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00fc5cd9 push ebx
00fc5cda mov ebx ecx
00fc5cdc push esi
00fc5cdd push edi
00fc5cde cmp dword ptr [ebx + 0x28] 2
00fc5ce2 jne 0xfc5d3a
00fc5ce4 mov edx dword ptr [ebx + 0x1c]
00fc5ce7 test edx edx
00fc5ce9 je 0xfc5d3a
00fc5ceb cmp byte ptr [ebx + 0x52] 0
00fc5cef je 0xfc5d0b
00fc5cf1 mov eax dword ptr [edx]
00fc5cf3 lea esi [ebx + 0x63c]
00fc5cf9 sub esp 0x14
00fc5cfc push 5
00fc5cfe pop ecx
00fc5cff mov edi esp
00fc5d01 rep movsd dword ptr es:[edi] dword ptr [esi]
00fc5d03 mov ecx edx
00fc5d05 call dword ptr [eax + 0x74]
00fc5d08 mov edx dword ptr [ebx + 0x1c]
00fc5d0b mov eax dword ptr [edx]
00fc5d0d lea esi [ebx + 0x628]
00fc5d13 sub esp 0x14
00fc5d16 push 5
00fc5d18 pop ecx
00fc5d19 mov edi esp
00fc5d1b rep movsd dword ptr es:[edi] dword ptr [esi]
00fc5d1d mov ecx edx
00fc5d1f call dword ptr [eax + 0x74]
00fc5d22 mov dword ptr [ebx + 0x2c] 4
00fc5d29 mov byte ptr [0x129a173] 1
```

## Acceptance
The per-RVA result in [acceptance-t645.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t645.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-645` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
