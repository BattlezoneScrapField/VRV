# SetAnimation (0xd59f1)

- Ticket: T-604
- RVA: `0xd59f1` / VA: `0xeb59f1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 28 instructions
- Body SHA256: `757a0292ba922a1725734bae6d723a949b1f1195c40c67994051ed365ee192de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd59f1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd59f1.txt`

<!-- procedure-contracts: 0xd59f1 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, call:4, pop:4, test:2, je:2, fld:1, jmp:1, fldz:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf36c88, 0xeb5a30, 0x110dd81, 0x1099c50, 0xeb5a30, 0x1099cb0, 0xeb5a32

## Supported behavioral claims
A 28-instruction body over 68 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, call:4, pop:4, test:2, je:2, fld:1, jmp:1, fldz:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd59f1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eb59f1 push ebp
00eb59f2 mov ebp esp
00eb59f4 mov ecx dword ptr [ebp + 8]
00eb59f7 push esi
00eb59f8 call 0xf36c88
00eb59fd mov esi eax
00eb59ff test esi esi
00eb5a01 je 0xeb5a30
00eb5a03 push 0
00eb5a05 push dword ptr [ebp + 0xc]
00eb5a08 call 0x110dd81
00eb5a0d pop ecx
00eb5a0e pop ecx
00eb5a0f push eax
00eb5a10 mov ecx esi
00eb5a12 call 0x1099c50
00eb5a17 test al al
00eb5a19 je 0xeb5a30
00eb5a1b push dword ptr [ebp + 0x10]
00eb5a1e mov ecx esi
00eb5a20 call 0x1099cb0
00eb5a25 mov eax dword ptr [esi + 0x250]
00eb5a2b fld dword ptr [eax + 0x24]
00eb5a2e jmp 0xeb5a32
00eb5a30 fldz
00eb5a32 pop esi
00eb5a33 pop ebp
00eb5a34 ret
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
