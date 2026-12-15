# FUN_00edead8 (0xfead8)

- Ticket: T-529
- RVA: `0xfead8` / VA: `0xedead8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 17 instructions
- Body SHA256: `9962cc0d540bd171ae58b3b5674c020c2de989d14417545692cb819b80fbf05d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-529-0xfead8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfead8.txt`

<!-- procedure-contracts: 0xfead8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0xff6a5 (FUN_00edf1b3), 0xff6de (FUN_00edf1b3), 0xffee6 (unnamed), 0x10135c (FUN_00ee129b), 0x1023d1 (FUN_00ee129b)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1}`
- Mnemonic profile: mov:8, sub:2, je:2, test:1, jne:1, and:1, or:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedeaed, 0xedeb16, 0xedeb16, 0xedea00

## Supported behavioral claims
A 17-instruction body over 67 retained bytes with 5 observed direct callers. Mnemonic profile: mov:8, sub:2, je:2, test:1, jne:1, and:1, or:1, jmp:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0xff6a5 (FUN_00edf1b3), 0xff6de (FUN_00edf1b3), 0xffee6 (unnamed), 0x10135c (FUN_00ee129b), 0x1023d1 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfead8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00edead8 mov eax dword ptr [0x12a2ec0]
00edeadd test dl dl
00edeadf mov dl cl
00edeae1 jne 0xedeaed
00edeae3 mov byte ptr [eax + 0xe] 1
00edeae7 mov byte ptr [eax + 0xcc2] cl
00edeaed mov byte ptr [eax + 0x20c1] dl
00edeaf3 mov eax dword ptr [0x126b344]
00edeaf8 and eax 0xfffeffff
00edeafd mov dword ptr [0x126b344] eax
00edeb02 sub ecx 1
00edeb05 je 0xedeb16
00edeb07 sub ecx 1
00edeb0a je 0xedeb16
00edeb0c or eax 0x10000
00edeb11 mov dword ptr [0x126b344] eax
00edeb16 jmp 0xedea00
```

## Acceptance
The per-RVA result in [acceptance-t529.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t529.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-529` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
