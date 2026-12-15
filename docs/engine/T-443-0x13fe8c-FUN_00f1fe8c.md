# FUN_00f1fe8c (0x13fe8c)

- Ticket: T-443
- RVA: `0x13fe8c` / VA: `0xf1fe8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 403 bytes, decoded 403 bytes, 122 instructions
- Body SHA256: `92536ec3e48ad447fbeb57e1cfd74d9c7e696432f95012a645287d59765dbd73`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-443-0x13fe8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13fe8c.txt`

<!-- procedure-contracts: 0x13fe8c -->

## Observed static contract
- Direct callees observed: 0x1aade5 (FUN_00f8ade5), 0x1aae2c (FUN_00f8ae2c), 0x1aae90 (FUN_00f8ae90), 0x1aae2c (FUN_00f8ae2c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 17, "jumps_direct": 22, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: jmp:23, push:18, mov:14, je:12, sub:12, shl:11, or:10, pop:6, call:4, cmp:3, jg:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf1ff5c, 0xf1ff4d, 0xf1ff01, 0xf1ff55, 0xf1ff55, 0xf1fef7, 0xf1feed, 0xf1fede

## Supported behavioral claims
This body a 122-instruction body over 403 retained bytes with 0 observed direct callers. Mnemonic profile: jmp:23, push:18, mov:14, je:12, sub:12, shl:11, or:10, pop:6, call:4, cmp:3, jg:2, jne:2. Branch census: {"calls_direct": 4, "jumps_conditional": 17, "jumps_direct": 22, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1aade5 (FUN_00f8ade5), 0x1aae2c (FUN_00f8ae2c), 0x1aae90 (FUN_00f8ae90), 0x1aae2c (FUN_00f8ae2c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13fe8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 122 instructions)
```asm
00f1fe8c push ebp
00f1fe8d mov ebp esp
00f1fe8f mov eax dword ptr [ebp + 0xc]
00f1fe92 cmp eax 0x20
00f1fe95 jg 0xf1ff5c
00f1fe9b je 0xf1ff4d
00f1fea1 cmp eax 0xc
00f1fea4 jg 0xf1ff01
00f1fea6 je 0xf1ff55
00f1feac sub eax 1
00f1feaf je 0xf1ff55
00f1feb5 sub eax 1
00f1feb8 je 0xf1fef7
00f1feba sub eax 5
00f1febd je 0xf1feed
00f1febf sub eax 1
00f1fec2 je 0xf1fede
00f1fec4 sub eax 1
00f1fec7 je 0xf1ff55
00f1fecd dec eax
00f1fece sub eax 1
00f1fed1 jne 0xf20019
00f1fed7 push 0x15
00f1fed9 jmp 0xf20013
00f1fede push ecx
00f1fedf push 0x13
00f1fee1 pop edx
00f1fee2 call 0xf8ade5
00f1fee7 pop ecx
00f1fee8 jmp 0xf20019
00f1feed push dword ptr [0x126d8c8]
00f1fef3 push 0x12
```

## Acceptance
The per-RVA result in [acceptance-t443.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t443.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-443` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
