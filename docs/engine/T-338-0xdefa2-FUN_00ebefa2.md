# FUN_00ebefa2 (0xdefa2)

- Ticket: T-338
- RVA: `0xdefa2` / VA: `0xebefa2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 30 instructions
- Body SHA256: `9f54cfeb793eea0d9cafc4c5a44b23aa1e2db9292fb5fcb17558065546ad58db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdefa2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdefa2.txt`

<!-- procedure-contracts: 0xdefa2 -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xec72a7

## Supported behavioral claims
This body a 30-instruction body over 68 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdefa2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00ebefa2 push ebp
00ebefa3 mov ebp esp
00ebefa5 push ebx
00ebefa6 push esi
00ebefa7 mov esi dword ptr [ebp + 8]
00ebefaa mov ebx 0x1185e00
00ebefaf push edi
00ebefb0 mov edi ecx
00ebefb2 mov ecx esi
00ebefb4 push ebx
00ebefb5 mov edx dword ptr [esi]
00ebefb7 push 1
00ebefb9 lea eax [edi + 0x164]
00ebefbf push eax
00ebefc0 call dword ptr [edx + 0xa4]
00ebefc6 mov edx dword ptr [esi]
00ebefc8 lea eax [edi + 0x158]
00ebefce push ebx
00ebefcf push 0xc
00ebefd1 push eax
00ebefd2 mov ecx esi
00ebefd4 call dword ptr [edx + 0x7c]
00ebefd7 push esi
00ebefd8 mov ecx edi
00ebefda call 0xec72a7
00ebefdf pop edi
00ebefe0 pop esi
00ebefe1 pop ebx
00ebefe2 pop ebp
00ebefe3 ret 4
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
