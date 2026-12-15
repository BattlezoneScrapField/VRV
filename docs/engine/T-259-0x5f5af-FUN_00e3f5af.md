# FUN_00e3f5af (0x5f5af)

- Ticket: T-259
- RVA: `0x5f5af` / VA: `0xe3f5af` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 278 bytes, decoded 278 bytes, 99 instructions
- Body SHA256: `fcd08e5d93df2c989222521fccb18664258e9bf86bfc8d23eeade9132d9d33c4`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-259-0x5f5af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5f5af.txt`

<!-- procedure-contracts: 0x5f5af -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:2, jumps_conditional:7, jumps_direct:2, returns:1
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x61517 (FUN_00e41517), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:41, push:13, call:6, pop:6, cmp:5, jne:5, lea:5, xor:3, and:2, test:2, je:2, jmp:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 28
- Image immediates referenced (sample): 0x123c034, 0xe3f6b8, 0x11a89d4, 0x1133924, 0x11335dc, 0xe3dd64, 0xe3f6b6, 0xe3f666

## Supported behavioral claims
This body a 99-instruction routine with 0 callers. It has 41 mov, 13 push, 6 call, 6 pop, 5 cmp, 5 jne, 5 lea, 3 xor; the census records 4 direct calls, 2 indirect calls, 7 conditional jumps, 2 direct jumps, 1 returns. Resolved callees include 0x5dd64 (FUN_00e3dd64), 0x61517 (FUN_00e41517), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie). The scout census records 99 decoded instructions over 278 body bytes.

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

## Disassembly excerpt (first 32 instructions of 99)
```asm
00e3f5af push ebp
00e3f5b0 mov ebp esp
00e3f5b2 sub esp 0x48
00e3f5b5 mov eax dword ptr [0x123c034]
00e3f5ba xor eax ebp
00e3f5bc mov dword ptr [ebp - 4] eax
00e3f5bf mov eax dword ptr [ebp + 0xc]
00e3f5c2 push ebx
00e3f5c3 mov ebx dword ptr [ebp + 8]
00e3f5c6 cmp dword ptr [eax + 0x24] 3
00e3f5ca jne 0xe3f6b8
00e3f5d0 mov eax dword ptr [eax + 0x20]
00e3f5d3 push esi
00e3f5d4 push edi
00e3f5d5 push 0x11a89d4
00e3f5da mov esi dword ptr [eax + 4]
00e3f5dd push esi
00e3f5de call dword ptr [0x1133924]
00e3f5e4 neg eax
00e3f5e6 push 0x30
00e3f5e8 sbb edi edi
00e3f5ea lea eax [ebp - 0x34]
00e3f5ed push 0
00e3f5ef push eax
00e3f5f0 and edi esi
00e3f5f2 call dword ptr [0x11335dc]
00e3f5f8 push 3
00e3f5fa pop eax
00e3f5fb mov dword ptr [ebp - 0x1c] eax
00e3f5fe mov ecx ebx
00e3f600 mov dword ptr [ebp - 0x10] eax
00e3f603 lea eax [ebp - 0x34]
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
