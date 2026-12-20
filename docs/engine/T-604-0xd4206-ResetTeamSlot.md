# ResetTeamSlot (0xd4206)

- Ticket: T-604
- RVA: `0xd4206` / VA: `0xeb4206`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 19 instructions
- Body SHA256: `9f64604c57367a4d04671880d7d45d9ba830e0e16199313529a8e27075425a60`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4206.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4206.txt`

<!-- procedure-contracts: 0xd4206 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, test:2, je:2, push:1, call:1, and:1, cmp:1, jge:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb4240, 0xeb4240, 0xeb4240

## Supported behavioral claims
A 19-instruction body over 60 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, test:2, je:2, push:1, call:1, and:1, cmp:1, jge:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4206; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb4206 push ebp
00eb4207 mov ebp esp
00eb4209 mov ecx dword ptr [ebp + 8]
00eb420c call 0xdeb37d
00eb4211 mov edx eax
00eb4213 test edx edx
00eb4215 je 0xeb4240
00eb4217 mov ecx dword ptr [edx + 0x2e8]
00eb421d and ecx 0xf
00eb4220 mov ecx dword ptr [ecx*4 + 0x126d940]
00eb4227 test ecx ecx
00eb4229 je 0xeb4240
00eb422b mov eax dword ptr [edx + 0x478]
00eb4231 mov eax dword ptr [eax + 0x16d0]
00eb4237 cmp eax 0xf
00eb423a jge 0xeb4240
00eb423c mov dword ptr [ecx + eax*4 + 0x20] edx
00eb4240 pop ebp
00eb4241 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
