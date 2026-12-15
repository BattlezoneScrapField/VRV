# FUN_00e7cfa8 (0x9cfa8)

- Ticket: T-264
- RVA: `0x9cfa8` / VA: `0xe7cfa8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 47 instructions
- Body SHA256: `e46c622c2756a9540b77f96b7d0d6cbdf000f90352d70ef080157eace7737f99`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-264-0x9cfa8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9cfa8.txt`

<!-- procedure-contracts: 0x9cfa8 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:8, jumps_direct:2, returns:1
- Direct callees observed: 0x9ce0d (FUN_00e7ce0d), 0x9d0ce (FUN_00e7d0ce), 0x9d0e6 (FUN_00e7d0e6)
- Direct callers observed (16 total, sample): 0x9d35b (FUN_00e7d314), 0x9d494 (FUN_00e7d482), 0x9d4f6 (FUN_00e7d482), 0x9d582 (FUN_00e7d482), 0x9d593 (FUN_00e7d482), 0x9d5b7 (FUN_00e7d482)
- Mnemonic profile (top): push:8, mov:7, test:4, cmp:4, jne:4, call:3, add:3, pop:3, jmp:2, je:2, js:1, jle:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xe7ce0d, 0xe7d015, 0xe7cfcd, 0xe7d015, 0xe7d0ce, 0xe7d015, 0xe7cff9, 0xe7cff5

## Supported behavioral claims
This body a 47-instruction routine with 16 callers. It has 8 push, 7 mov, 4 test, 4 cmp, 4 jne, 3 call, 3 add, 3 pop; the census records 3 direct calls, 8 conditional jumps, 2 direct jumps, 1 returns. Resolved callees include 0x9ce0d (FUN_00e7ce0d), 0x9d0ce (FUN_00e7d0ce), 0x9d0e6 (FUN_00e7d0e6). The scout census records 47 decoded instructions over 114 body bytes.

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

## Disassembly excerpt (first 32 instructions of 47)
```asm
00e7cfa8 push ebp
00e7cfa9 mov ebp esp
00e7cfab push esi
00e7cfac mov esi ecx
00e7cfae call 0xe7ce0d
00e7cfb3 test eax eax
00e7cfb5 js 0xe7d015
00e7cfb7 cmp eax 1
00e7cfba jle 0xe7cfcd
00e7cfbc cmp eax 2
00e7cfbf jne 0xe7d015
00e7cfc1 push dword ptr [ebp + 8]
00e7cfc4 mov ecx esi
00e7cfc6 call 0xe7d0ce
00e7cfcb jmp 0xe7d015
00e7cfcd mov eax dword ptr [ebp + 8]
00e7cfd0 lea edx [esi + 0x46c]
00e7cfd6 mov ecx edx
00e7cfd8 push ebx
00e7cfd9 mov bl byte ptr [eax]
00e7cfdb cmp bl byte ptr [ecx]
00e7cfdd jne 0xe7cff9
00e7cfdf test bl bl
00e7cfe1 je 0xe7cff5
00e7cfe3 mov bl byte ptr [eax + 1]
00e7cfe6 cmp bl byte ptr [ecx + 1]
00e7cfe9 jne 0xe7cff9
00e7cfeb add eax 2
00e7cfee add ecx 2
00e7cff1 test bl bl
00e7cff3 jne 0xe7cfd9
00e7cff5 xor eax eax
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
