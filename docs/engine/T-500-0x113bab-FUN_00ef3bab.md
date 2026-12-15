# FUN_00ef3bab (0x113bab)

- Ticket: T-500
- RVA: `0x113bab` / VA: `0xef3bab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 285 bytes, decoded 285 bytes, 66 instructions
- Body SHA256: `6671481379675ec6994b082afb242bcdf3b1a328f406d6e16c89bca963e24c18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-500-0x113bab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x113bab.txt`

<!-- procedure-contracts: 0x113bab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0x113344 (FUN_00ef331c), 0x1133fc (FUN_00ef331c), 0x11354f (FUN_00ef3527), 0x1135f5 (FUN_00ef3527), 0x113e96 (FUN_00ef3e6b), 0x113f41 (FUN_00ef3e6b), 0x114098 (FUN_00ef406e), 0x114169 (FUN_00ef406e)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:15, mulss:11, mov:9, movaps:6, subss:4, push:3, addss:3, jmp:2, and:2, test:1, jns:1, lea:1
- SSE/FPU mnemonics: addss, maxss, movss, mulss, subss
- Stack memory operands: 6
- Image immediates referenced: 0xef3bd5, 0xef3bee, 0xef3c09, 0x11fd638, 0xef3cad, 0x11fd330, 0x11fd0a0, 0x11fd1d4

## Supported behavioral claims
A 66-instruction body over 285 retained bytes with 8 observed direct callers. Mnemonic profile: movss:15, mulss:11, mov:9, movaps:6, subss:4, push:3, addss:3, jmp:2, and:2, test:1, jns:1, lea:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x113344 (FUN_00ef331c), 0x1133fc (FUN_00ef331c), 0x11354f (FUN_00ef3527), 0x1135f5 (FUN_00ef3527), 0x113e96 (FUN_00ef3e6b), 0x113f41 (FUN_00ef3e6b). SSE/FPU mnemonics: addss, maxss, movss, mulss, subss. These are static observations from the retained linear decode of 0x113bab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00ef3bab push ebp
00ef3bac mov ebp esp
00ef3bae push ecx
00ef3baf push esi
00ef3bb0 mov esi ecx
00ef3bb2 movaps xmm6 xmm0
00ef3bb5 movss dword ptr [0xb65b3e8] xmm6
00ef3bbd mov dword ptr [0xb6432ac] esi
00ef3bc3 test esi esi
00ef3bc5 jns 0xef3bd5
00ef3bc7 mov eax dword ptr [edx + 0xc]
00ef3bca movss xmm3 dword ptr [eax + 4]
00ef3bcf movss xmm4 dword ptr [eax]
00ef3bd3 jmp 0xef3bee
00ef3bd5 mov ecx dword ptr [edx + 8]
00ef3bd8 mov edx dword ptr [edx + 0xc]
00ef3bdb lea eax [ecx - 1]
00ef3bde cmp esi eax
00ef3be0 jl 0xef3c09
00ef3be2 movss xmm3 dword ptr [edx + ecx*8 - 4]
00ef3be8 movss xmm4 dword ptr [edx + ecx*8 - 8]
00ef3bee and dword ptr [0xb65b400] 0
00ef3bf5 and dword ptr [0xb65b404] 0
00ef3bfc movss xmm5 dword ptr [0x11fd638]
00ef3c04 jmp 0xef3cad
00ef3c09 movss xmm4 dword ptr [edx + esi*8 + 8]
00ef3c0f mov eax 0x5f375a86
00ef3c14 subss xmm4 dword ptr [edx + esi*8]
00ef3c19 movss xmm3 dword ptr [edx + esi*8 + 0xc]
00ef3c1f subss xmm3 dword ptr [edx + esi*8 + 4]
00ef3c25 movss xmm5 dword ptr [0x11fd330]
00ef3c2d movaps xmm1 xmm5
```

## Acceptance
The per-RVA result in [acceptance-t500.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t500.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-500` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
