# FUN_00f6ae2a (0x18ae2a)

- Ticket: T-541
- RVA: `0x18ae2a` / VA: `0xf6ae2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 20 instructions
- Body SHA256: `ec5e1fc3a2cab1a85d10c475ac4a3925f5a517487e4c0ae9f3a9717e476bb380`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-541-0x18ae2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ae2a.txt`

<!-- procedure-contracts: 0x18ae2a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xc4ad6 (unnamed), 0x18a132 (unnamed), 0x18a446 (FUN_00f6a323), 0x18a6ac (FUN_00f6a691)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: je:5, mov:4, test:3, cmp:2, call:2, push:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf6ae49, 0xf6ae6b, 0xf6ae6b, 0xf6ae6b, 0xf6ae65, 0xf6ae6b

## Supported behavioral claims
A 20-instruction body over 69 retained bytes with 4 observed direct callers. Mnemonic profile: je:5, mov:4, test:3, cmp:2, call:2, push:1, jmp:1, pop:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc4ad6 (unnamed), 0x18a132 (unnamed), 0x18a446 (FUN_00f6a323), 0x18a6ac (FUN_00f6a691). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ae2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00f6ae2a push ebp
00f6ae2b mov ebp esp
00f6ae2d mov al byte ptr [ebp + 8]
00f6ae30 test al al
00f6ae32 je 0xf6ae49
00f6ae34 cmp dword ptr [ecx + 0x944] 0
00f6ae3b je 0xf6ae6b
00f6ae3d test dword ptr [ecx + 0x2e8] 0x1000
00f6ae47 je 0xf6ae6b
00f6ae49 cmp byte ptr [ecx + 0x948] al
00f6ae4f je 0xf6ae6b
00f6ae51 mov edx dword ptr [ecx]
00f6ae53 mov byte ptr [ecx + 0x948] al
00f6ae59 test al al
00f6ae5b je 0xf6ae65
00f6ae5d call dword ptr [edx + 0x244]
00f6ae63 jmp 0xf6ae6b
00f6ae65 call dword ptr [edx + 0x248]
00f6ae6b pop ebp
00f6ae6c ret 4
```

## Acceptance
The per-RVA result in [acceptance-t541.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t541.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-541` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
