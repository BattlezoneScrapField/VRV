# SetVelocity (0xd845d)

- Ticket: T-605
- RVA: `0xd845d` / VA: `0xeb845d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 23 instructions
- Body SHA256: `2bbef1eab76c699d1795f79d782663daabc98f2805753201d56aa500c184e7be`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd845d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd845d.txt`

<!-- procedure-contracts: 0xd845d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x10aca (FUN_00df0aca)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:5, call:3, test:2, je:2, pop:2, shr:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb8495, 0xeb8495, 0xdf0aca

## Supported behavioral claims
A 23-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:5, call:3, test:2, je:2, pop:2, shr:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x10aca (FUN_00df0aca). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd845d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eb845d push ebp
00eb845e mov ebp esp
00eb8460 mov ecx dword ptr [ebp + 8]
00eb8463 push esi
00eb8464 call 0xdeb37d
00eb8469 mov esi eax
00eb846b test esi esi
00eb846d je 0xeb8495
00eb846f mov ecx dword ptr [esi + 0x2e8]
00eb8475 shr ecx 0x1a
00eb8478 test cl 1
00eb847b je 0xeb8495
00eb847d push dword ptr [ebp + 0xc]
00eb8480 mov ecx esi
00eb8482 call 0xdf0aca
00eb8487 mov eax dword ptr [esi]
00eb8489 mov ecx esi
00eb848b push 0
00eb848d push 0
00eb848f call dword ptr [eax + 0x124]
00eb8495 pop esi
00eb8496 pop ebp
00eb8497 ret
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
