# FUN_0101babc (0x23babc)

- Ticket: T-625
- RVA: `0x23babc` / VA: `0x101babc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 20 instructions
- Body SHA256: `78742f038ec40efef82fdfff8ef3c00a912b3b08356551ca3b4c6d950c2c115e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-625-0x23babc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23babc.txt`

<!-- procedure-contracts: 0x23babc -->

## Observed static contract
- Direct callees observed: 0x2400d1 (FUN_010200d1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1186a78, 0x10200d1

## Supported behavioral claims
A 20-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x2400d1 (FUN_010200d1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23babc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
0101babc push ebp
0101babd mov ebp esp
0101babf push esi
0101bac0 mov esi dword ptr [ebp + 8]
0101bac3 push edi
0101bac4 mov edi ecx
0101bac6 mov ecx esi
0101bac8 push 0x1186a78
0101bacd mov edx dword ptr [esi]
0101bacf push 4
0101bad1 lea eax [edi + 0x810]
0101bad7 push eax
0101bad8 call dword ptr [edx + 0x30]
0101badb push esi
0101badc mov ecx edi
0101bade call 0x10200d1
0101bae3 pop edi
0101bae4 pop esi
0101bae5 pop ebp
0101bae6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t625.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t625.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-625` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
