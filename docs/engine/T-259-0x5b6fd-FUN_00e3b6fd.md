# FUN_00e3b6fd (0x5b6fd)

- Ticket: T-259
- RVA: `0x5b6fd` / VA: `0xe3b6fd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 176 bytes, decoded 176 bytes, 81 instructions
- Body SHA256: `7e024af380cef6a834cd22097646a31dd503b68a9a04fdc63b321b449c137877`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-259-0x5b6fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5b6fd.txt`

<!-- procedure-contracts: 0x5b6fd -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:6, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x22242b (FUN_0100242b), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:27, mov:19, call:8, xor:6, lea:4, test:4, js:4, pop:3, sub:1, add:1, inc:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0x123c034, 0xe3b79c, 0x11335dc, 0xe3b79c, 0xe3b79c, 0xe3b79c, 0x100242b, 0xe3b79e

## Supported behavioral claims
This body a 81-instruction routine with 0 callers. It has 27 push, 19 mov, 8 call, 6 xor, 4 lea, 4 test, 4 js, 3 pop; the census records 2 direct calls, 6 indirect calls, 4 conditional jumps, 1 direct jumps, 1 returns. Resolved callees include 0x22242b (FUN_0100242b), 0x72e4c (__security_check_cookie). The scout census records 81 decoded instructions over 176 body bytes.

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

## Disassembly excerpt (first 32 instructions of 81)
```asm
00e3b6fd push ebp
00e3b6fe mov ebp esp
00e3b700 sub esp 0x14
00e3b703 mov eax dword ptr [0x123c034]
00e3b708 xor eax ebp
00e3b70a mov dword ptr [ebp - 4] eax
00e3b70d push ebx
00e3b70e push esi
00e3b70f mov esi ecx
00e3b711 push edi
00e3b712 mov eax dword ptr [esi + 8]
00e3b715 push eax
00e3b716 mov edx dword ptr [eax]
00e3b718 call dword ptr [edx + 0x48]
00e3b71b mov eax dword ptr [esi + 8]
00e3b71e lea edx [ebp - 0xc]
00e3b721 push 2
00e3b723 push edx
00e3b724 lea edx [ebp - 0x14]
00e3b727 xor edi edi
00e3b729 mov ecx dword ptr [eax]
00e3b72b push edx
00e3b72c lea edx [ebp - 8]
00e3b72f push edx
00e3b730 lea edx [ebp - 0x10]
00e3b733 push edx
00e3b734 push edi
00e3b735 push edi
00e3b736 push eax
00e3b737 call dword ptr [ecx + 0x2c]
00e3b73a test eax eax
00e3b73c js 0xe3b79c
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
