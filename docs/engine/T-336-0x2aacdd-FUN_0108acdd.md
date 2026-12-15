# FUN_0108acdd (0x2aacdd)

- Ticket: T-336
- RVA: `0x2aacdd` / VA: `0x108acdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 21 instructions
- Body SHA256: `7ba294146b8fb12d983ca5a233874b479262a461a3a1f278dec2f8ee9caeaf79`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2aacdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aacdd.txt`

<!-- procedure-contracts: 0x2aacdd -->

## Observed static contract
- Direct callees observed: 0x74575 (memcpy)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:2, cmp:1, cmovle:1, neg:1, sbb:1, and:1, jle:1, lea:1, call:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x108ad0f, 0xe54575

## Supported behavioral claims
This body a 21-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:2, cmp:1, cmovle:1, neg:1, sbb:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x74575 (memcpy). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aacdd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
0108acdd push ebx
0108acde mov ebx dword ptr [esp + 8]
0108ace2 mov eax 0xff
0108ace7 cmp dword ptr [esp + 0xc] eax
0108aceb push esi
0108acec cmovle eax dword ptr [esp + 0x10]
0108acf1 mov esi ecx
0108acf3 neg ebx
0108acf5 sbb ebx ebx
0108acf7 and ebx eax
0108acf9 jle 0x108ad0f
0108acfb push ebx
0108acfc push dword ptr [esp + 0x10]
0108ad00 lea eax [esi + 0x128]
0108ad06 push eax
0108ad07 call 0xe54575
0108ad0c add esp 0xc
0108ad0f mov byte ptr [esi + 0x228] bl
0108ad15 pop esi
0108ad16 pop ebx
0108ad17 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
