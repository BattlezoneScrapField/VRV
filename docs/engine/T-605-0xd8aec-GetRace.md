# GetRace (0xd8aec)

- Ticket: T-605
- RVA: `0xd8aec` / VA: `0xeb8aec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 13 instructions
- Body SHA256: `46e0d4a83e3db8ea77d12dd5a255c7cbaf12e2792e170d7022e181da8351eacb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8aec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8aec.txt`

<!-- procedure-contracts: 0xd8aec -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb8aff

## Supported behavioral claims
A 13-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8aec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb8aec push ebp
00eb8aed mov ebp esp
00eb8aef mov ecx dword ptr [ebp + 8]
00eb8af2 call 0xf36c88
00eb8af7 test eax eax
00eb8af9 jne 0xeb8aff
00eb8afb xor al al
00eb8afd pop ebp
00eb8afe ret
00eb8aff mov eax dword ptr [eax + 0x478]
00eb8b05 mov al byte ptr [eax + 0x28]
00eb8b08 pop ebp
00eb8b09 ret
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
