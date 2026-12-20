# Mine (0xd6ff7)

- Ticket: T-605
- RVA: `0xd6ff7` / VA: `0xeb6ff7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 27 instructions
- Body SHA256: `d01aadb702c51ccca650d5f754ca0be89203e156d1b99685cbf053863f900dc3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6ff7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6ff7.txt`

<!-- procedure-contracts: 0xd6ff7 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:3, call:3, and:3, test:2, je:2, sub:1, lea:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb703f, 0xe80d22, 0xeb703f, 0xf353de

## Supported behavioral claims
A 27-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:3, call:3, and:3, test:2, je:2, sub:1, lea:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6ff7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb6ff7 push ebp
00eb6ff8 mov ebp esp
00eb6ffa mov ecx dword ptr [ebp + 8]
00eb6ffd sub esp 0x18
00eb7000 push esi
00eb7001 call 0xdeb37d
00eb7006 mov esi eax
00eb7008 test esi esi
00eb700a je 0xeb703f
00eb700c mov ecx dword ptr [ebp + 0xc]
00eb700f call 0xe80d22
00eb7014 test eax eax
00eb7016 je 0xeb703f
00eb7018 mov ecx dword ptr [ebp + 0x10]
00eb701b and dword ptr [ebp - 8] 0
00eb701f and dword ptr [ebp - 0x10] 0
00eb7023 and dword ptr [ebp - 4] 0
00eb7027 mov dword ptr [ebp - 0xc] eax
00eb702a lea eax [ebp - 0x18]
00eb702d mov dword ptr [ebp - 0x18] ecx
00eb7030 mov ecx esi
00eb7032 push eax
00eb7033 mov dword ptr [ebp - 0x14] 0x1b
00eb703a call 0xf353de
00eb703f pop esi
00eb7040 leave
00eb7041 ret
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
