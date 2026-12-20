# DefaultAllies (0xd87ca)

- Ticket: T-605
- RVA: `0xd87ca` / VA: `0xeb87ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 30 instructions
- Body SHA256: `a2e8a1ca516ca96b8b3895d19b54325ad76522a76db868a2cc2098c692796606`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd87ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd87ca.txt`

<!-- procedure-contracts: 0xd87ca -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x119158 (unnamed)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: cmp:6, inc:4, mov:4, xor:3, ja:3, jmp:2, jl:2, push:1, jne:1, bts:1, btr:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb87dc, 0xeb87de, 0xeb87f2, 0xeb8800, 0xeb87fd, 0xeb8800, 0xeb87e1, 0xeb87ce

## Supported behavioral claims
A 30-instruction body over 68 retained bytes with 1 observed direct caller. Mnemonic profile: cmp:6, inc:4, mov:4, xor:3, ja:3, jmp:2, jl:2, push:1, jne:1, bts:1, btr:1, pop:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x119158 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd87ca; no runtime behavior is claimed.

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
00eb87ca xor edx edx
00eb87cc inc edx
00eb87cd push esi
00eb87ce cmp edx 0xf
00eb87d1 ja 0xeb87dc
00eb87d3 mov esi dword ptr [edx*4 + 0x126d940]
00eb87da jmp 0xeb87de
00eb87dc xor esi esi
00eb87de xor ecx ecx
00eb87e0 inc ecx
00eb87e1 cmp edx ecx
00eb87e3 jne 0xeb87f2
00eb87e5 cmp ecx 0xf
00eb87e8 ja 0xeb8800
00eb87ea mov eax dword ptr [esi + 0x14]
00eb87ed bts eax ecx
00eb87f0 jmp 0xeb87fd
00eb87f2 cmp ecx 0xf
00eb87f5 ja 0xeb8800
00eb87f7 mov eax dword ptr [esi + 0x14]
00eb87fa btr eax ecx
00eb87fd mov dword ptr [esi + 0x14] eax
00eb8800 inc ecx
00eb8801 cmp ecx 0x10
00eb8804 jl 0xeb87e1
00eb8806 inc edx
00eb8807 cmp edx 0x10
00eb880a jl 0xeb87ce
00eb880c pop esi
00eb880d ret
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
