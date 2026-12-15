# FUN_00ebbf65 (0xdbf65)

- Ticket: T-331
- RVA: `0xdbf65` / VA: `0xebbf65`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 972 bytes, decoded 972 bytes, 240 instructions
- Body SHA256: `b55aa7898cd0f9b05ed7b63ee3eab63a840fb8b06404567bae3e76318ffcb88c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xdbf65.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbf65.txt`

<!-- procedure-contracts: 0xdbf65 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0xa614c (FUN_00e8614c), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x17d882 (FUN_00f5d882), 0x17d8c0 (FUN_00f5d8c0), 0x17d8e9 (FUN_00f5d8e9), 0xdc331 (FUN_00ebc331)
- Direct callers observed (1 total): 0xdc3db (FUN_00ebc3ad)
- Branch census: `{"calls_direct": 12, "calls_indirect": 5, "jumps_conditional": 28, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:47, movss:36, call:17, push:16, test:13, je:11, mulss:11, pop:10, comiss:8, subss:8, xor:7, jne:7
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, movsd, movss, mulss, subss
- Stack memory operands: 48
- Image immediates referenced: 0xe54530, 0x123c034, 0xebbfa8, 0xebbfb7, 0xebbfb7, 0xebbfb7, 0xebbfbe, 0xebc31c

## Supported behavioral claims
This body a 240-instruction body over 972 retained bytes with 1 observed direct callers. Mnemonic profile: mov:47, movss:36, call:17, push:16, test:13, je:11, mulss:11, pop:10. Branch census: {"calls_direct": 12, "calls_indirect": 5, "jumps_conditional": 28, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0xa614c (FUN_00e8614c), 0xc9d6 (FUN_00dec9d6), 0xabb1 (FUN_00deabb1), 0x17d882 (FUN_00f5d882), 0x17d8c0 (FUN_00f5d8c0). Direct callers (sample): 0xdc3db (FUN_00ebc3ad). SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xdbf65; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 240 instructions)
```asm
00ebbf65 push ebp
00ebbf66 mov ebp esp
00ebbf68 and esp 0xfffffff8
00ebbf6b mov eax 0x4044
00ebbf70 call 0xe54530
00ebbf75 mov eax dword ptr [0x123c034]
00ebbf7a xor eax esp
00ebbf7c mov dword ptr [esp + 0x4040] eax
00ebbf83 push ebx
00ebbf84 push esi
00ebbf85 push edi
00ebbf86 mov edi ecx
00ebbf88 mov dword ptr [esp + 0x38] edi
00ebbf8c cmp dword ptr [edi + 0x20] 3
00ebbf90 je 0xebbfa8
00ebbf92 cmp dword ptr [edi + 0x20] 8
00ebbf96 jne 0xebbfb7
00ebbf98 mov eax dword ptr [edi + 0x38]
00ebbf9b test eax eax
00ebbf9d je 0xebbfb7
00ebbf9f cmp dword ptr [eax + 0x11c] 6
00ebbfa6 jne 0xebbfb7
00ebbfa8 mov ecx dword ptr [edi + 0x34]
00ebbfab mov eax dword ptr [ecx]
00ebbfad call dword ptr [eax + 0x100]
00ebbfb3 test al al
00ebbfb5 jne 0xebbfbe
00ebbfb7 xor eax eax
00ebbfb9 jmp 0xebc31c
00ebbfbe mov ebx dword ptr [edi + 0x34]
00ebbfc1 lea ecx [esp + 0x40]
00ebbfc5 xorps xmm0 xmm0
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
