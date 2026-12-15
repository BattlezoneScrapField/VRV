# FUN_00e9fde6 (0xbfde6)

- Ticket: T-338
- RVA: `0xbfde6` / VA: `0xe9fde6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 60 instructions
- Body SHA256: `c13e624ce76d302bfa30804761ed2e16db4c99883e50027c2ab449ff20bf173a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbfde6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfde6.txt`

<!-- procedure-contracts: 0xbfde6 -->

## Observed static contract
- Direct callees observed: 0xe17b4 (FUN_00ec17b4), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x15699b (FUN_00f3699b), 0x156a15 (FUN_00f36a15)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 6, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:13, push:10, pop:9, sub:6, je:6, call:6, jmp:5, xor:4, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9fe72, 0xe9fe6a, 0xe9fe63, 0xe9fe4b, 0xe9fe33, 0xe9fe1b, 0xec17b4, 0xe9fe74

## Supported behavioral claims
This body a 60-instruction body over 147 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, push:10, pop:9, sub:6, je:6, call:6, jmp:5, xor:4. Branch census: {"calls_direct": 6, "jumps_conditional": 6, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xe17b4 (FUN_00ec17b4), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x15699b (FUN_00f3699b), 0x156a15 (FUN_00f36a15). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfde6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00e9fde6 push ebp
00e9fde7 mov ebp esp
00e9fde9 mov eax dword ptr [ebp + 8]
00e9fdec push esi
00e9fded mov esi ecx
00e9fdef sub eax 0
00e9fdf2 je 0xe9fe72
00e9fdf4 push 9
00e9fdf6 pop ecx
00e9fdf7 sub eax ecx
00e9fdf9 je 0xe9fe6a
00e9fdfb sub eax 1
00e9fdfe je 0xe9fe63
00e9fe00 sub eax 1
00e9fe03 je 0xe9fe4b
00e9fe05 sub eax 8
00e9fe08 je 0xe9fe33
00e9fe0a sub eax 0x10
00e9fe0d je 0xe9fe1b
00e9fe0f push dword ptr [ebp + 8]
00e9fe12 mov ecx esi
00e9fe14 call 0xec17b4
00e9fe19 jmp 0xe9fe74
00e9fe1b push ecx
00e9fe1c mov ecx dword ptr [esi + 0x34]
00e9fe1f xor dl dl
00e9fe21 push 0xa
00e9fe23 call 0xec0866
00e9fe28 pop ecx
00e9fe29 pop ecx
00e9fe2a mov dword ptr [esi + 0x24] 3
00e9fe31 jmp 0xe9fe66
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
