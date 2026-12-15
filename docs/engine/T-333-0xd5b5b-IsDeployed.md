# IsDeployed (0xd5b5b)

- Ticket: T-333
- RVA: `0xd5b5b` / VA: `0xeb5b5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 20 instructions
- Body SHA256: `d008a9922fd34819c32a905eb9fd8963b7b4cf29035ceb7bdf1ed5230c615cc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd5b5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5b5b.txt`

<!-- procedure-contracts: 0xd5b5b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, test:2, je:2, pop:2, cmp:1, sete:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb5b87, 0xeb5b87, 0xeb5b89

## Supported behavioral claims
This body a 20-instruction body over 49 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, test:2, je:2, pop:2, cmp:1, sete:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5b5b; no runtime behavior is claimed.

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
00eb5b5b push ebp
00eb5b5c mov ebp esp
00eb5b5e mov ecx dword ptr [ebp + 8]
00eb5b61 push esi
00eb5b62 call 0xdeb37d
00eb5b67 mov esi eax
00eb5b69 test esi esi
00eb5b6b je 0xeb5b87
00eb5b6d mov edx dword ptr [esi]
00eb5b6f mov ecx esi
00eb5b71 call dword ptr [edx + 0xcc]
00eb5b77 test al al
00eb5b79 je 0xeb5b87
00eb5b7b cmp dword ptr [esi + 0x590] 2
00eb5b82 sete al
00eb5b85 jmp 0xeb5b89
00eb5b87 xor al al
00eb5b89 pop esi
00eb5b8a pop ebp
00eb5b8b ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
