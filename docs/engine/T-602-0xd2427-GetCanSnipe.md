# GetCanSnipe (0xd2427)

- Ticket: T-602
- RVA: `0xd2427` / VA: `0xeb2427`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 14 instructions
- Body SHA256: `1c5c564dd9b6d8eca4e1f89a4ce6fea2dab35a9fa55a2f1fe0894be6192029e8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2427.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2427.txt`

<!-- procedure-contracts: 0xd2427 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1, shr:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb243a

## Supported behavioral claims
A 14-instruction body over 32 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1, shr:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2427; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb2427 push ebp
00eb2428 mov ebp esp
00eb242a mov ecx dword ptr [ebp + 8]
00eb242d call 0xdeb37d
00eb2432 test eax eax
00eb2434 jne 0xeb243a
00eb2436 xor al al
00eb2438 pop ebp
00eb2439 ret
00eb243a mov eax dword ptr [eax + 0x2e8]
00eb2440 shr eax 0xf
00eb2443 and al 1
00eb2445 pop ebp
00eb2446 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
