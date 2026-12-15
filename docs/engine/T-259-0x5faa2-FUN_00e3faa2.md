# FUN_00e3faa2 (0x5faa2)

- Ticket: T-259
- RVA: `0x5faa2` / VA: `0xe3faa2` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 162 bytes, decoded 162 bytes, 61 instructions
- Body SHA256: `0163f701d18b628b5995783f868aeefd1722700b70f694d1781cb9ddcbdd2953`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-259-0x5faa2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5faa2.txt`

<!-- procedure-contracts: 0x5faa2 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:22, push:10, pop:5, lea:4, call:4, xor:3, cmp:3, jne:3, sub:1, add:1, test:1, je:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0x123c034, 0xe3fb37, 0x11335dc, 0xe3dd64, 0xe3fb35, 0xe3fb0f, 0xe3fb24, 0xe3fb35

## Supported behavioral claims
This body a 61-instruction routine with 0 callers. It has 22 mov, 10 push, 5 pop, 4 lea, 4 call, 3 xor, 3 cmp, 3 jne; the census records 3 direct calls, 1 indirect calls, 4 conditional jumps, 1 direct jumps, 1 returns. Resolved callees include 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie). The scout census records 61 decoded instructions over 162 body bytes.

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

## Disassembly excerpt (first 32 instructions of 61)
```asm
00e3faa2 push ebp
00e3faa3 mov ebp esp
00e3faa5 sub esp 0x30
00e3faa8 mov eax dword ptr [0x123c034]
00e3faad xor eax ebp
00e3faaf mov dword ptr [ebp - 4] eax
00e3fab2 mov eax dword ptr [ebp + 0xc]
00e3fab5 push esi
00e3fab6 mov esi dword ptr [ebp + 8]
00e3fab9 cmp dword ptr [eax + 0x24] 3
00e3fabd jne 0xe3fb37
00e3fabf mov eax dword ptr [eax + 0x20]
00e3fac2 push ebx
00e3fac3 push edi
00e3fac4 push 0x18
00e3fac6 mov edi dword ptr [eax + 4]
00e3fac9 xor ebx ebx
00e3facb lea eax [ebp - 0x1c]
00e3face push ebx
00e3facf push eax
00e3fad0 call dword ptr [0x11335dc]
00e3fad6 lea eax [ebp - 0x1c]
00e3fad9 mov dword ptr [ebp - 0x1c] 0xa
00e3fae0 push eax
00e3fae1 push 2
00e3fae3 pop edx
00e3fae4 mov ecx esi
00e3fae6 mov dword ptr [ebp - 0x18] edi
00e3fae9 mov dword ptr [ebp - 0x10] 0xb
00e3faf0 mov dword ptr [ebp - 0xc] edi
00e3faf3 call 0xe3dd64
00e3faf8 add esp 0x10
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
