# FUN_00fddaee (0x1fdaee)

- Ticket: T-338
- RVA: `0x1fdaee` / VA: `0xfddaee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 25 instructions
- Body SHA256: `7e58e3f2b1e91cd7bf21d44ca0aca32e8acf3b3363352af43d8abe4a6fcde78f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fdaee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fdaee.txt`

<!-- procedure-contracts: 0x1fdaee -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x1fb70b (FUN_00fdb70b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, cmp:2, lea:2, call:2, xor:1, jle:1, inc:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfddb1c, 0xff9bd7, 0xfddb06, 0xfdb70b

## Supported behavioral claims
This body a 25-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, cmp:2, lea:2, call:2, xor:1, jle:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x1fb70b (FUN_00fdb70b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fdaee; no runtime behavior is claimed.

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
00fddaee push ebp
00fddaef mov ebp esp
00fddaf1 push esi
00fddaf2 mov esi ecx
00fddaf4 push edi
00fddaf5 xor edi edi
00fddaf7 cmp dword ptr [esi + 0x4e4] edi
00fddafd jle 0xfddb1c
00fddaff push ebx
00fddb00 lea ebx [esi + 0x4e8]
00fddb06 mov ecx dword ptr [ebx]
00fddb08 call 0xff9bd7
00fddb0d mov dword ptr [ebx] eax
00fddb0f inc edi
00fddb10 lea ebx [ebx + 4]
00fddb13 cmp edi dword ptr [esi + 0x4e4]
00fddb19 jl 0xfddb06
00fddb1b pop ebx
00fddb1c push dword ptr [ebp + 8]
00fddb1f mov ecx esi
00fddb21 call 0xfdb70b
00fddb26 pop edi
00fddb27 pop esi
00fddb28 pop ebp
00fddb29 ret 4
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
