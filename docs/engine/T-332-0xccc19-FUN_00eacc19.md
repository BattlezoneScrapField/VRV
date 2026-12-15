# FUN_00eacc19 (0xccc19)

- Ticket: T-332
- RVA: `0xccc19` / VA: `0xeacc19`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 172 bytes, decoded 172 bytes, 52 instructions
- Body SHA256: `d77340e101353fc41ad24155f39f0a71342ecf9eb7bf4c660ffc6abc1088eb3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xccc19.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xccc19.txt`

<!-- procedure-contracts: 0xccc19 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa5298 (FUN_00e85298), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcc633 (FUN_00eac633), 0x739be (__EH_epilog3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:9, call:8, test:3, movss:2, je:2, comiss:1, ja:1, pop:1, jne:1, xor:1, add:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 2
- Image immediates referenced: 0x111e583, 0xe539f5, 0x11fd1d4, 0xeaccb8, 0x11fd754, 0xe85298, 0xeaccb8, 0xdec9d6

## Supported behavioral claims
This body a 52-instruction body over 172 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, push:9, call:8, test:3, movss:2, je:2, comiss:1, ja:1. Branch census: {"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xa5298 (FUN_00e85298), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x32c613 (FUN_0110c613), 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xccc19; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00eacc19 push 4
00eacc1b mov eax 0x111e583
00eacc20 call 0xe539f5
00eacc25 mov esi ecx
00eacc27 mov ecx dword ptr [esi + 0x14]
00eacc2a movss xmm0 dword ptr [ecx + 0x55c]
00eacc32 comiss xmm0 dword ptr [0x11fd1d4]
00eacc39 ja 0xeaccb8
00eacc3b movss xmm3 dword ptr [0x11fd754]
00eacc43 mov edx 0x52444550
00eacc48 push ecx
00eacc49 call 0xe85298
00eacc4e mov edi eax
00eacc50 pop ecx
00eacc51 test edi edi
00eacc53 je 0xeaccb8
00eacc55 push dword ptr [esi + 0x14]
00eacc58 mov ecx edi
00eacc5a call 0xdec9d6
00eacc5f test al al
00eacc61 jne 0xeaccb8
00eacc63 mov ecx edi
00eacc65 call 0xdeabb1
00eacc6a push 0x180
00eacc6f mov ecx dword ptr [eax + 0x30]
00eacc72 mov dword ptr [esi + 0x38] ecx
00eacc75 mov ecx dword ptr [eax + 0x34]
00eacc78 mov dword ptr [esi + 0x3c] ecx
00eacc7b mov ecx 0x14ae908
00eacc80 mov eax dword ptr [eax + 0x38]
00eacc83 mov dword ptr [esi + 0x40] eax
00eacc86 call 0x110c613
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
