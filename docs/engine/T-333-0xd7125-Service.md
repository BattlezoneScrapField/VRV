# Service (0xd7125)

- Ticket: T-333
- RVA: `0xd7125` / VA: `0xeb7125`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 21 instructions
- Body SHA256: `94b32e6832efec3228335da57e18a6a4e1691a76f625209db224d2b64c8e30ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd7125.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7125.txt`

<!-- procedure-contracts: 0xd7125 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, and:3, push:2, call:2, sub:1, test:1, je:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb7161, 0xf353de

## Supported behavioral claims
This body a 21-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, and:3, push:2, call:2, sub:1, test:1, je:1, lea:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd7125; no runtime behavior is claimed.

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
00eb7125 push ebp
00eb7126 mov ebp esp
00eb7128 mov ecx dword ptr [ebp + 8]
00eb712b sub esp 0x18
00eb712e call 0xdeb37d
00eb7133 test eax eax
00eb7135 je 0xeb7161
00eb7137 mov ecx dword ptr [ebp + 0x10]
00eb713a and dword ptr [ebp - 8] 0
00eb713e and dword ptr [ebp - 0xc] 0
00eb7142 and dword ptr [ebp - 4] 0
00eb7146 mov dword ptr [ebp - 0x18] ecx
00eb7149 mov ecx dword ptr [ebp + 0xc]
00eb714c mov dword ptr [ebp - 0x10] ecx
00eb714f lea ecx [ebp - 0x18]
00eb7152 push ecx
00eb7153 mov ecx eax
00eb7155 mov dword ptr [ebp - 0x14] 0x1d
00eb715c call 0xf353de
00eb7161 leave
00eb7162 ret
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
