# GetHandle (0xda00c)

- Ticket: T-605
- RVA: `0xda00c` / VA: `0xeba00c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `050f56a50779eb85c3c319649d518b6bad9cce995627bf530124fdee5d7fec73`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda00c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda00c.txt`

<!-- procedure-contracts: 0xda00c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:2, jmp:2, cmp:2, pop:2, and:1, je:1, jne:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeba034, 0xeba040, 0xeba01e, 0xeba03d

## Supported behavioral claims
A 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:2, jmp:2, cmp:2, pop:2, and:1, je:1, jne:1, xor:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda00c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00eba00c push ebp
00eba00d mov ebp esp
00eba00f mov ecx dword ptr [0x126d8c4]
00eba015 push esi
00eba016 mov eax dword ptr [ecx + 4]
00eba019 mov edx dword ptr [ecx + 0xc]
00eba01c jmp 0xeba034
00eba01e mov esi dword ptr [ecx + 0x2e0]
00eba024 mov ecx esi
00eba026 and ecx 0xfffff
00eba02c cmp ecx dword ptr [ebp + 8]
00eba02f je 0xeba040
00eba031 mov eax dword ptr [eax + 4]
00eba034 mov ecx dword ptr [eax + 0xc]
00eba037 cmp ecx edx
00eba039 jne 0xeba01e
00eba03b xor eax eax
00eba03d pop esi
00eba03e pop ebp
00eba03f ret
00eba040 mov eax esi
00eba042 jmp 0xeba03d
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
