# FUN_00f5fcc6 (0x17fcc6)

- Ticket: T-336
- RVA: `0x17fcc6` / VA: `0xf5fcc6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 103 bytes, decoded 103 bytes, 35 instructions
- Body SHA256: `9717e265b9df7a1cb7b8eb0d4c4ecdfce76d17f2462f27d3f5497d1572ca1bf3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x17fcc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17fcc6.txt`

<!-- procedure-contracts: 0x17fcc6 -->

## Observed static contract
- Direct callees observed: 0x182771 (FUN_00f62771), 0x1b3102 (FUN_00f93102)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1}`
- Mnemonic profile: push:11, mov:8, and:3, pop:3, test:2, je:2, call:2, movzx:2, add:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf5fd25, 0xf62771, 0xf5fd23, 0xf93102, 0xf115c1

## Supported behavioral claims
This body a 35-instruction body over 103 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:8, and:3, pop:3, test:2, je:2, call:2, movzx:2. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1}. Resolved callees (sample): 0x182771 (FUN_00f62771), 0x1b3102 (FUN_00f93102). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17fcc6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00f5fcc6 push esi
00f5fcc7 mov esi ecx
00f5fcc9 mov ecx dword ptr [esi + 0x49c]
00f5fccf test ecx ecx
00f5fcd1 je 0xf5fd25
00f5fcd3 push ebx
00f5fcd4 push edi
00f5fcd5 mov edi dword ptr [esi + 0x478]
00f5fcdb mov ebx dword ptr [edi + 0x2758]
00f5fce1 push ebx
00f5fce2 push esi
00f5fce3 call 0xf62771
00f5fce8 test al al
00f5fcea je 0xf5fd23
00f5fcec movzx eax byte ptr [edi + 0x275d]
00f5fcf3 mov edx esi
00f5fcf5 push eax
00f5fcf6 movzx eax byte ptr [edi + 0x2760]
00f5fcfd push eax
00f5fcfe mov eax dword ptr [esi + 0x2e0]
00f5fd04 push 4
00f5fd06 push ecx
00f5fd07 and dword ptr [esp] 0
00f5fd0b and eax 0xfffff
00f5fd10 mov ecx dword ptr [esi + 0x2e8]
00f5fd16 push ebx
00f5fd17 push eax
00f5fd18 and ecx 0xf
00f5fd1b call 0xf93102
00f5fd20 add esp 0x18
00f5fd23 pop edi
00f5fd24 pop ebx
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
