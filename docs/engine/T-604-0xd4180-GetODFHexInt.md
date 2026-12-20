# GetODFHexInt (0xd4180)

- Ticket: T-604
- RVA: `0xd4180` / VA: `0xeb4180`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `63381ac0a4c5570194544ac6687c0e685cdbb6cac8a18b8f5bb10cd77782278e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4180.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4180.txt`

<!-- procedure-contracts: 0xd4180 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a77f (FUN_00f4a77f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:4, call:4, pop:4, add:2, movzx:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x110dd81, 0x110dd81, 0x110dd81, 0xf4a77f

## Supported behavioral claims
A 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:4, call:4, pop:4, add:2, movzx:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a77f (FUN_00f4a77f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4180; no runtime behavior is claimed.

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
00eb4180 push ebp
00eb4181 mov ebp esp
00eb4183 push esi
00eb4184 push dword ptr [ebp + 0x18]
00eb4187 push dword ptr [ebp + 0x14]
00eb418a push 0
00eb418c push dword ptr [ebp + 0x10]
00eb418f call 0x110dd81
00eb4194 pop ecx
00eb4195 pop ecx
00eb4196 push eax
00eb4197 push 0
00eb4199 push dword ptr [ebp + 0xc]
00eb419c call 0x110dd81
00eb41a1 push 0
00eb41a3 push dword ptr [ebp + 8]
00eb41a6 mov esi eax
00eb41a8 call 0x110dd81
00eb41ad add esp 0x10
00eb41b0 mov edx esi
00eb41b2 mov ecx eax
00eb41b4 call 0xf4a77f
00eb41b9 add esp 0xc
00eb41bc movzx eax al
00eb41bf pop esi
00eb41c0 pop ebp
00eb41c1 ret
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
