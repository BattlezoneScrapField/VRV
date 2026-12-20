# FUN_00e10aea (0x30aea)

- Ticket: T-645
- RVA: `0x30aea` / VA: `0xe10aea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 36 instructions
- Body SHA256: `070f6e63241eb1de1cd7113fdef7f4f74c1dcdd8468dd925c9d6bc98bfdfba8a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-645-0x30aea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x30aea.txt`

<!-- procedure-contracts: 0x30aea -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x20728c (FUN_00fe7256)
- Branch census: `{"jumps_conditional": 11, "returns": 2}`
- Mnemonic profile: cmp:9, mov:5, jne:4, je:3, and:2, ja:2, pop:2, ret:2, push:1, jbe:1, jae:1, sar:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf00000, 0xe10b49, 0xe10b49, 0xe10b49, 0xe10b26, 0xe10b49, 0xe10b49, 0xe10b38

## Supported behavioral claims
A 36-instruction body over 99 retained bytes with 1 observed direct caller. Mnemonic profile: cmp:9, mov:5, jne:4, je:3, and:2, ja:2, pop:2, ret:2, push:1, jbe:1, jae:1, sar:1. Branch census: {"jumps_conditional": 11, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x20728c (FUN_00fe7256). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x30aea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e10aea mov edx dword ptr [ecx + 4]
00e10aed push ebx
00e10aee and edx 0xf00000
00e10af4 jbe 0xe10b49
00e10af6 cmp edx 0xb00000
00e10afc jae 0xe10b49
00e10afe mov eax dword ptr [ecx + 4]
00e10b01 sar eax 0x18
00e10b04 dec eax
00e10b05 cmp eax 3
00e10b08 ja 0xe10b49
00e10b0a mov ebx 0xfffff
00e10b0f cmp edx 0x100000
00e10b15 jne 0xe10b26
00e10b17 cmp dword ptr [ecx] 0
00e10b1a je 0xe10b49
00e10b1c mov eax dword ptr [ecx + 4]
00e10b1f and eax ebx
00e10b21 cmp eax 4
00e10b24 ja 0xe10b49
00e10b26 cmp edx 0x700000
00e10b2c jne 0xe10b38
00e10b2e cmp dword ptr [ecx] 0
00e10b31 je 0xe10b49
00e10b33 test dword ptr [ecx + 4] ebx
00e10b36 jne 0xe10b49
00e10b38 cmp edx 0x300000
00e10b3e jne 0xe10b45
00e10b40 cmp dword ptr [ecx] 0
00e10b43 je 0xe10b49
00e10b45 mov al 1
00e10b47 pop ebx
```

## Acceptance
The per-RVA result in [acceptance-t645.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t645.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-645` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
