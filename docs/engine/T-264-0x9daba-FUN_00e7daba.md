# FUN_00e7daba (0x9daba)

- Ticket: T-264
- RVA: `0x9daba` / VA: `0xe7daba` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 46 instructions
- Body SHA256: `6526aa0f9fa923d864ab3bbcffd76c8356350161ae2e9a10308e94107987b692`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-264-0x9daba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9daba.txt`

<!-- procedure-contracts: 0x9daba -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x9cf3d (FUN_00e7cf3d), 0x32dd81 (FUN_0110dd81), 0x68ca4 (FUN_00e48ca4), 0x9d0e6 (FUN_00e7d0e6), 0x69a39 (FUN_00e49a39), 0x9d0e6 (FUN_00e7d0e6), 0x9dbe7 (FUN_00e7dbe7)
- Direct callers observed (1 total, sample): 0x9d8c5 (FUN_00e7d86e)
- Mnemonic profile (top): push:12, mov:12, call:7, pop:5, add:3, test:2, jne:2, lea:2, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe7cf3d, 0x110dd81, 0xe48ca4, 0xe7db0b, 0x11789e8, 0xe7d0e6, 0xe49a39, 0xe7db33

## Supported behavioral claims
This body a 46-instruction routine with 1 caller. It has 12 push, 12 mov, 7 call, 5 pop, 3 add, 2 test, 2 jne, 2 lea; the census records 7 direct calls, 2 conditional jumps, 1 returns. Resolved callees include 0x9cf3d (FUN_00e7cf3d), 0x32dd81 (FUN_0110dd81), 0x68ca4 (FUN_00e48ca4), 0x9d0e6 (FUN_00e7d0e6), 0x69a39 (FUN_00e49a39), 0x9d0e6 (FUN_00e7d0e6) and others. The scout census records 46 decoded instructions over 136 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9d395 reaches 0x9cf3d, 0x9d666, 0x9d724, 0x9d90d, 0x9d666 reaches 0x9cf72, 0x9cfa8, 0x9d724 reaches 0x9cfa8, 0x9d90d reaches 0x9cf3d, 0x9cf72, 0x9cfa8, 0x9daba reaches 0x9cf3d, 0x9db42 reaches 0x9cf3d, 0x9cfa8. 0x9d13d is the largest body at 147 instructions; 0x9cfa8 has the most callers (16). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 46)
```asm
00e7daba push ebp
00e7dabb mov ebp esp
00e7dabd push esi
00e7dabe mov esi ecx
00e7dac0 push edi
00e7dac1 mov ecx dword ptr [esi + 0x168]
00e7dac7 call 0xe7cf3d
00e7dacc mov eax dword ptr [esi + 0x168]
00e7dad2 add eax 0x46c
00e7dad7 push 0
00e7dad9 push eax
00e7dada call 0x110dd81
00e7dadf pop ecx
00e7dae0 pop ecx
00e7dae1 mov ecx dword ptr [ebp + 8]
00e7dae4 push eax
00e7dae5 call 0xe48ca4
00e7daea mov edi eax
00e7daec test edi edi
00e7daee jne 0xe7db0b
00e7daf0 mov edx dword ptr [esi + 0x168]
00e7daf6 lea ecx [edx + 0x46c]
00e7dafc push ecx
00e7dafd push 0x11789e8
00e7db02 push edx
00e7db03 call 0xe7d0e6
00e7db08 add esp 0xc
00e7db0b mov ecx edi
00e7db0d call 0xe49a39
00e7db12 mov edi eax
00e7db14 test edi edi
00e7db16 jne 0xe7db33
```

## Acceptance
The per-RVA result in [T-264 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t264.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t264.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
