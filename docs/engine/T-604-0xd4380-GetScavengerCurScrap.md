# GetScavengerCurScrap (0xd4380)

- Ticket: T-604
- RVA: `0xd4380` / VA: `0xeb4380`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 20 instructions
- Body SHA256: `381af244338cb0f79b56b8d1aa8e8638cd939165df8f3595f05cbc75a9d03e50`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4380.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4380.txt`

<!-- procedure-contracts: 0xd4380 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 3}`
- Mnemonic profile: mov:5, pop:3, ret:3, cmp:2, jne:2, push:1, call:1, test:1, je:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb43b7, 0xeb43a6, 0xeb43b7

## Supported behavioral claims
A 20-instruction body over 60 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, pop:3, ret:3, cmp:2, jne:2, push:1, call:1, test:1, je:1, or:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 3}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4380; no runtime behavior is claimed.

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
00eb4380 push ebp
00eb4381 mov ebp esp
00eb4383 mov ecx dword ptr [ebp + 8]
00eb4386 call 0xdeb37d
00eb438b test eax eax
00eb438d je 0xeb43b7
00eb438f mov ecx dword ptr [eax + 0x478]
00eb4395 cmp dword ptr [ecx + 0x20] 0x53434156
00eb439c jne 0xeb43a6
00eb439e mov eax dword ptr [eax + 0xa00]
00eb43a4 pop ebp
00eb43a5 ret
00eb43a6 cmp dword ptr [ecx + 0x20] 0x53435648
00eb43ad jne 0xeb43b7
00eb43af mov eax dword ptr [eax + 0x930]
00eb43b5 pop ebp
00eb43b6 ret
00eb43b7 or eax 0xffffffff
00eb43ba pop ebp
00eb43bb ret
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
