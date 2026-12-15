# FUN_00e2efe0 (0x4efe0)

- Ticket: T-336
- RVA: `0x4efe0` / VA: `0xe2efe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 708 bytes, decoded 708 bytes, 278 instructions
- Body SHA256: `8dc1fd7fb8182d3d2795be0809d7adb9cd22a8bc753291f33279ba1f0ccd40e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x4efe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4efe0.txt`

<!-- procedure-contracts: 0x4efe0 -->

## Observed static contract
- Direct callees observed: 0x7457b (memmove), 0x4eea0 (FUN_00e2eea0), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove)
- Direct callers observed (2 total): 0x4ef6d (FUN_00e2ef20), 0x4ef84 (FUN_00e2ef20)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 23, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:109, push:32, cmp:25, add:22, sub:18, lea:17, call:8, jmp:8, jge:6, nop:6, je:5, jne:5
- SSE/FPU mnemonics: none
- Stack memory operands: 74
- Image immediates referenced: 0xe2f095, 0xe2f082, 0xe2f082, 0xe2f04c, 0xe5457b, 0xe2f075, 0xe2f073, 0xe2f060

## Supported behavioral claims
This body a 278-instruction body over 708 retained bytes with 2 observed direct callers. Mnemonic profile: mov:109, push:32, cmp:25, add:22, sub:18, lea:17, call:8, jmp:8. Branch census: {"calls_direct": 8, "jumps_conditional": 23, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x7457b (memmove), 0x4eea0 (FUN_00e2eea0), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove). Direct callers (sample): 0x4ef6d (FUN_00e2ef20), 0x4ef84 (FUN_00e2ef20). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4efe0; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 278 instructions)
```asm
00e2efe0 push ebp
00e2efe1 mov ebp esp
00e2efe3 sub esp 0x28
00e2efe6 push ebx
00e2efe7 mov ebx dword ptr [ebp + 8]
00e2efea mov eax ecx
00e2efec mov dword ptr [ebp - 0x24] edx
00e2efef mov dword ptr [ebp - 0x20] eax
00e2eff2 mov dword ptr [ebp - 0x1c] ebx
00e2eff5 mov dword ptr [ebp - 4] ecx
00e2eff8 push esi
00e2eff9 push edi
00e2effa mov edi dword ptr [ebp + 0xc]
00e2effd mov dword ptr [ebp - 0x18] edi
00e2f000 cmp ebx 0x20
00e2f003 jle 0xe2f095
00e2f009 add ebx -0x21
00e2f00c shr ebx 5
00e2f00f inc ebx
00e2f010 mov dword ptr [ebp - 0xc] ebx
00e2f013 lea eax [ecx + 0x80]
00e2f019 mov dword ptr [ebp - 0x10] eax
00e2f01c cmp ecx eax
00e2f01e je 0xe2f082
00e2f020 lea esi [ecx + 4]
00e2f023 cmp esi eax
00e2f025 je 0xe2f082
00e2f027 mov ebx dword ptr [esi]
00e2f029 mov edi esi
00e2f02b mov eax dword ptr [ecx]
00e2f02d mov edx dword ptr [ebx]
00e2f02f cmp edx dword ptr [eax]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
