# FUN_00e7eed4 (0x9eed4)

- Ticket: T-267
- RVA: `0x9eed4` / VA: `0xe7eed4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 52 instructions
- Body SHA256: `b8794e5a6d49e721451d46dab1c6f141a7bb1767851cb453b95f37cf136ba0b6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-267-0x9eed4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9eed4.txt`

<!-- procedure-contracts: 0x9eed4 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:2, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x9f68f (FUN_00e7f68f), 0x7458d (memset), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x9ef93 (FUN_00e7ef48)
- Mnemonic profile (top): push:19, mov:12, call:5, xor:4, test:2, js:2, lea:2, pop:2, sub:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0xe7f68f, 0xe7ef3a, 0xe7ef3a, 0xe5458d, 0xe52e4c

## Supported behavioral claims
This body a 52-instruction routine with 1 caller. It has 19 push, 12 mov, 5 call, 4 xor, 2 test, 2 js, 2 lea, 2 pop; the census records 3 direct calls, 2 indirect calls, 2 conditional jumps, 1 returns. Resolved callees include 0x9f68f (FUN_00e7f68f), 0x7458d (memset), 0x72e4c (__security_check_cookie). The scout census records 52 decoded instructions over 116 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9cc51 reaches 0x9d0e6, 0x9ce0d reaches 0x9cc51, 0x9d0e6, 0x9cf20 reaches 0x9ce0d, 0x9d01a reaches 0x9d0e6, 0x9d0b3 reaches 0x9d0e6, 0x9d0ce reaches 0x9d0e6. 0x9bee0 is the largest body at 255 instructions; 0x9d0e6 has the most callers (27). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 52)
```asm
00e7eed4 push ebp
00e7eed5 mov ebp esp
00e7eed7 sub esp 0xc
00e7eeda mov eax dword ptr [0x123c034]
00e7eedf xor eax ebp
00e7eee1 mov dword ptr [ebp - 4] eax
00e7eee4 push esi
00e7eee5 mov esi ecx
00e7eee7 xor edx edx
00e7eee9 push edi
00e7eeea xor edi edi
00e7eeec mov dword ptr [ebp - 0xc] edi
00e7eeef mov ecx dword ptr [esi + 0x60]
00e7eef2 mov dword ptr [ebp - 8] edi
00e7eef5 call 0xe7f68f
00e7eefa test eax eax
00e7eefc js 0xe7ef3a
00e7eefe mov eax dword ptr [esi + 0x60]
00e7ef01 lea edx [ebp - 8]
00e7ef04 push edi
00e7ef05 push edi
00e7ef06 push edi
00e7ef07 mov ecx dword ptr [eax]
00e7ef09 push edx
00e7ef0a lea edx [ebp - 0xc]
00e7ef0d push edx
00e7ef0e push dword ptr [esi + 0x4c]
00e7ef11 push edi
00e7ef12 push eax
00e7ef13 call dword ptr [ecx + 0x2c]
00e7ef16 test eax eax
00e7ef18 js 0xe7ef3a
```

## Acceptance
The per-RVA result in [T-267 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t267.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t267.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
