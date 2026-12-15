# FUN_00e7eda9 (0x9eda9)

- Ticket: T-266
- RVA: `0x9eda9` / VA: `0xe7eda9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 26 instructions
- Body SHA256: `a347c7eb0b1ddc3e17e4c4dcba68b78e042fe296c71f3f63f66eaab8faed30ef`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-266-0x9eda9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9eda9.txt`

<!-- procedure-contracts: 0x9eda9 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x739be (__EH_epilog3), 0x73069 (FUN_00e53069), 0x9ee54 (FUN_00e7ee54), 0x733c5 (_atexit), 0x7301f (FUN_00e5301f)
- Direct callers observed (1 total, sample): 0xfd73e (FUN_00edd71c)
- Mnemonic profile (top): mov:6, call:6, push:4, pop:3, cmp:2, jg:1, ret:1, jne:1, and:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0x111cb5c, 0xe539f5, 0xe7edd5, 0xe539be, 0xe53069, 0xe7edca, 0xe7ee54, 0x112e5c0

## Supported behavioral claims
This body a 26-instruction routine with 1 caller. It has 6 mov, 6 call, 4 push, 3 pop, 2 cmp, 1 jg, 1 ret, 1 jne; the census records 6 direct calls, 2 conditional jumps, 1 direct jumps, 1 returns. Resolved callees include 0x739f5 (__EH_prolog3), 0x739be (__EH_epilog3), 0x73069 (FUN_00e53069), 0x9ee54 (FUN_00e7ee54), 0x733c5 (_atexit), 0x7301f (FUN_00e5301f). The scout census records 26 decoded instructions over 94 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9e3c6 reaches 0x9e445, 0xa325a reaches 0xa12fd. 0xa325a is the largest body at 123 instructions; 0xa126f has the most callers (20). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 26)
```asm
00e7eda9 push 0
00e7edab mov eax 0x111cb5c
00e7edb0 call 0xe539f5
00e7edb5 mov eax dword ptr fs:[0x2c]
00e7edbb mov ecx dword ptr [eax]
00e7edbd mov eax dword ptr [0xb6d9078]
00e7edc2 cmp eax dword ptr [ecx + 4]
00e7edc8 jg 0xe7edd5
00e7edca mov eax 0xb6d907c
00e7edcf call 0xe539be
00e7edd4 ret
00e7edd5 mov esi 0xb6d9078
00e7edda push esi
00e7eddb call 0xe53069
00e7ede0 cmp dword ptr [0xb6d9078] -1
00e7ede7 pop ecx
00e7ede8 jne 0xe7edca
00e7edea and dword ptr [ebp - 4] 0
00e7edee call 0xe7ee54
00e7edf3 push 0x112e5c0
00e7edf8 call 0xe533c5
00e7edfd push esi
00e7edfe call 0xe5301f
00e7ee03 pop ecx
00e7ee04 pop ecx
00e7ee05 jmp 0xe7edca
```

## Acceptance
The per-RVA result in [T-266 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t266.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t266.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
