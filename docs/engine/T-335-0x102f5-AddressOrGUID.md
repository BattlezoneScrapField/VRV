# AddressOrGUID (0x102f5)

- Ticket: T-335
- RVA: `0x102f5` / VA: `0xdf02f5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `b8052d0ffc7635b15cc3fb4cc2da32f374aee62ab0cbb7455f7f4a4397718421`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x102f5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x102f5.txt`

<!-- procedure-contracts: 0x102f5 -->

## Observed static contract
- Direct callees observed: 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572)
- Direct callers observed (6 total): 0x1e3868 (FUN_00fc383f), 0x1e427c (FUN_00fc4184), 0x1e43ed (FUN_00fc43c4), 0x1e440c (FUN_00fc43c4), 0x1e442b (FUN_00fc43c4), 0x2a2f08 (unnamed)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:10, push:4, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1072597, 0x1072501, 0x1246a3c, 0x1072572

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 6 observed direct callers. Mnemonic profile: mov:10, push:4, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572). Direct callers (sample): 0x1e3868 (FUN_00fc383f), 0x1e427c (FUN_00fc4184), 0x1e43ed (FUN_00fc43c4), 0x1e440c (FUN_00fc43c4), 0x1e442b (FUN_00fc43c4), 0x2a2f08 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x102f5; no runtime behavior is claimed.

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
00df02f5 push ebp
00df02f6 mov ebp esp
00df02f8 push esi
00df02f9 push edi
00df02fa mov edi ecx
00df02fc call 0x1072597
00df0301 lea ecx [edi + 0x10]
00df0304 call 0x1072501
00df0309 mov edx dword ptr [ebp + 8]
00df030c lea ecx [edi + 0x10]
00df030f push 0x1246a3c
00df0314 mov eax dword ptr [edx]
00df0316 mov dword ptr [edi] eax
00df0318 mov eax dword ptr [edx + 4]
00df031b mov dword ptr [edi + 4] eax
00df031e mov ax word ptr [edx + 8]
00df0322 mov word ptr [edi + 8] ax
00df0326 call 0x1072572
00df032b mov eax edi
00df032d pop edi
00df032e pop esi
00df032f pop ebp
00df0330 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
