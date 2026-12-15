# FUN_00ffdbc8 (0x21dbc8)

- Ticket: T-350
- RVA: `0x21dbc8` / VA: `0xffdbc8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 566 bytes, decoded 566 bytes, 154 instructions
- Body SHA256: `34943a9a4ae2fd94b567bc6e56eee77028cb8737615af0862ce41ea272d46e63`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-350-0x21dbc8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21dbc8.txt`

<!-- procedure-contracts: 0x21dbc8 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:8, jumps_conditional:11, jumps_direct:4, returns:1
- Direct callees observed: 0x73ae0 (__alloca_probe_16), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total, sample): 0x21db9a (FUN_00ffdb9a)
- Mnemonic profile (top): push:40, mov:35, pop:15, call:14, je:9, test:8, add:7, xor:6, lea:5, jmp:4, inc:3, cmp:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x123c034, 0x1133200, 0xffdd4a, 0xe53ae0, 0xffdd4a, 0xffdd0a, 0x1133938, 0x1133934

## Supported behavioral claims
This body a 154-instruction routine with 1 caller. It has 40 push, 35 mov, 15 pop, 14 call, 9 je, 8 test, 7 add, 6 xor; the census records 6 direct calls, 8 indirect calls, 11 conditional jumps, 4 direct jumps, 1 returns. Resolved callees include 0x73ae0 (__alloca_probe_16), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). The scout census records 154 decoded instructions over 566 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x21cf79 reaches 0x21d941. 0x21ee19 is the largest body at 297 instructions; 0x21f53a has the most callers (36). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 154)
```asm
00ffdbc8 push ebp
00ffdbc9 mov ebp esp
00ffdbcb sub esp 0x10
00ffdbce mov eax dword ptr [0x123c034]
00ffdbd3 xor eax ebp
00ffdbd5 mov dword ptr [ebp - 4] eax
00ffdbd8 push ebx
00ffdbd9 push esi
00ffdbda push edi
00ffdbdb mov edi dword ptr [0x1133200]
00ffdbe1 lea eax [ebp - 8]
00ffdbe4 push eax
00ffdbe5 xor ebx ebx
00ffdbe7 lea eax [ebp - 0xc]
00ffdbea push ebx
00ffdbeb push eax
00ffdbec push 8
00ffdbee mov dword ptr [ebp - 0xc] ebx
00ffdbf1 mov dword ptr [ebp - 8] ebx
00ffdbf4 call edi
00ffdbf6 test eax eax
00ffdbf8 je 0xffdd4a
00ffdbfe mov eax dword ptr [ebp - 8]
00ffdc01 add eax eax
00ffdc03 call 0xe53ae0
00ffdc08 mov esi esp
00ffdc0a lea eax [ebp - 8]
00ffdc0d push eax
00ffdc0e push esi
00ffdc0f lea eax [ebp - 0xc]
00ffdc12 push eax
00ffdc13 push 8
```

## Acceptance
The per-RVA result in [T-350 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t350.json) binds this
page, the capture, the exact body and an author self-review.
`python tools/check_t350.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance, and an independent review remains required.
All twelve pages share one boundary gate run at the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
