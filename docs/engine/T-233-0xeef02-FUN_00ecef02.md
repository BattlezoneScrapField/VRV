# FUN_00ecef02 (0xeef02)

- Ticket: T-233
- RVA: `0xeef02` / VA: `0xecef02` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 313 bytes, decoded 313 bytes, 96 instructions
- Body SHA256: `362a83687da14726ef0a070cbb30a985baf359641ade36216e466184d3a338ec`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xeef02.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeef02.txt`

<!-- procedure-contracts: 0xeef02 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:4, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x6502c (FUN_00e4502c), 0x6502c (FUN_00e4502c), 0x217b9b (FUN_00ff7b9b), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x32dd81 (FUN_0110dd81), 0x1235e (FUN_00df235e), 0x72e4c (__security_check_cookie)
- Direct callers observed (7 total, sample): 0xaf66d (FUN_00e8f338), 0xe095f (FUN_00ec0866), 0xeeefa (FUN_00eceee3), 0xef099 (unnamed), 0xef0c2 (AudioMessage), 0x1ab80a (FUN_00f8b6be)
- Mnemonic profile (top): push:29, mov:21, call:12, lea:6, add:5, pop:5, xor:4, test:4, jne:2, je:2, jmp:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x123c034, 0x1133958, 0xe4502c, 0xecef78, 0x11335f0, 0xecef78, 0x1190e9c, 0x1133900

## Supported behavioral claims
This body a 96-instruction routine with seven callers and a 0x11c-byte frame. It calls through indirect slots [0x1133958], [0x11335f0] and [0x1133900], calls 0x6502c twice and 0x32c613, tests al/eax and reaches 0x217b9b and 0x7458d with 12 call instructions. The scout census records 96 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 96)
```asm
00ecef02 push ebp
00ecef03 mov ebp esp
00ecef05 sub esp 0x11c
00ecef0b mov eax dword ptr [0x123c034]
00ecef10 xor eax ebp
00ecef12 mov dword ptr [ebp - 8] eax
00ecef15 push esi
00ecef16 push edi
00ecef17 push -1
00ecef19 mov edi ecx
00ecef1b mov byte ptr [ebp - 0x115] dl
00ecef21 push edi
00ecef22 mov esi 0x108
00ecef27 lea eax [ebp - 0x114]
00ecef2d push esi
00ecef2e push eax
00ecef2f call dword ptr [0x1133958]
00ecef35 lea eax [ebp - 0x114]
00ecef3b push eax
00ecef3c call 0xe4502c
00ecef41 add esp 0x14
00ecef44 test al al
00ecef46 jne 0xecef78
00ecef48 lea eax [ebp - 0x114]
00ecef4e push 0x2e
00ecef50 push eax
00ecef51 call dword ptr [0x11335f0]
00ecef57 pop ecx
00ecef58 pop ecx
00ecef59 test eax eax
00ecef5b je 0xecef78
00ecef5d push -1
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
