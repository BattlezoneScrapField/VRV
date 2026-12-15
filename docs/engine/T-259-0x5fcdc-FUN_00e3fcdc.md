# FUN_00e3fcdc (0x5fcdc)

- Ticket: T-259
- RVA: `0x5fcdc` / VA: `0xe3fcdc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 56 instructions
- Body SHA256: `0b0cf7b90d0e9ce6373a4fc17c33476187098301ce0a8f48f560c19be372386f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-259-0x5fcdc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5fcdc.txt`

<!-- procedure-contracts: 0x5fcdc -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:20, push:10, pop:5, call:4, xor:3, lea:3, and:2, sub:1, cmp:1, jne:1, inc:1, add:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 14
- Image immediates referenced (sample): 0x123c034, 0xe3fd57, 0x11335dc, 0xe3dd64, 0xe3fd55, 0xe3de5e, 0xe52e4c

## Supported behavioral claims
This body a 56-instruction routine with 0 callers. It has 20 mov, 10 push, 5 pop, 4 call, 3 xor, 3 lea, 2 and, 1 sub; the census records 3 direct calls, 1 indirect calls, 2 conditional jumps, 1 returns. Resolved callees include 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie). The scout census records 56 decoded instructions over 136 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x5eb73 reaches 0x5dd64, 0x5f5af reaches 0x5dd64, 0x5f844 reaches 0x5dd64, 0x5faa2 reaches 0x5dd64, 0x5fcdc reaches 0x5dd64, 0x6008d reaches 0x5dd64. 0x5b2e2 is the largest body at 218 instructions; 0x5dd64 has the most callers (32). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 56)
```asm
00e3fcdc push ebp
00e3fcdd mov ebp esp
00e3fcdf sub esp 0x24
00e3fce2 mov eax dword ptr [0x123c034]
00e3fce7 xor eax ebp
00e3fce9 mov dword ptr [ebp - 4] eax
00e3fcec mov eax dword ptr [ebp + 0xc]
00e3fcef push edi
00e3fcf0 mov edi dword ptr [ebp + 8]
00e3fcf3 cmp dword ptr [eax + 0x24] 4
00e3fcf7 jne 0xe3fd57
00e3fcf9 mov eax dword ptr [eax + 0x20]
00e3fcfc push ebx
00e3fcfd push esi
00e3fcfe push 0xc
00e3fd00 mov esi dword ptr [eax + 8]
00e3fd03 lea eax [ebp - 0x10]
00e3fd06 pop ebx
00e3fd07 push ebx
00e3fd08 push 0
00e3fd0a push eax
00e3fd0b call dword ptr [0x11335dc]
00e3fd11 mov dword ptr [ebp - 0x10] ebx
00e3fd14 lea eax [ebp - 0x10]
00e3fd17 xor ebx ebx
00e3fd19 mov dword ptr [ebp - 0xc] esi
00e3fd1c inc ebx
00e3fd1d mov ecx edi
00e3fd1f push eax
00e3fd20 mov edx ebx
00e3fd22 call 0xe3dd64
00e3fd27 add esp 0x10
```

## Acceptance
The per-RVA result in [T-259 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t259.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t259.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
