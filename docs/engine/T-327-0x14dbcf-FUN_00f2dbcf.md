# FUN_00f2dbcf (0x14dbcf)

- Ticket: T-327
- RVA: `0x14dbcf` / VA: `0xf2dbcf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 55 instructions
- Body SHA256: `d9f222fa124bd0aa1036b20fdd3d5d4b8b02f9e887fc68d6e4368f5734e1a3b9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x14dbcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14dbcf.txt`

<!-- procedure-contracts: 0x14dbcf -->

## Observed static contract
- Direct callees observed: 0x14e76b (FUN_00f2e76b), 0x32dd5e (FUN_0110dd5e), 0x1740c9 (FUN_00f540c9)
- Direct callers observed (1 total): 0x175c78 (FUN_00f55c5a)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:15, push:14, call:5, pop:4, cmp:3, je:3, xor:2, test:2, inc:2, jl:2, lea:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xf2dc29, 0xf2e76b, 0xf2dc01, 0xf2dbe8, 0xf2dbe6, 0xf2dc29, 0x110dd5e, 0xf540c9

## Supported behavioral claims
This body a 55-instruction body over 125 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:14, call:5, pop:4, cmp:3, je:3, xor:2, test:2. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x14e76b (FUN_00f2e76b), 0x32dd5e (FUN_0110dd5e), 0x1740c9 (FUN_00f540c9). Direct callers (sample): 0x175c78 (FUN_00f55c5a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14dbcf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00f2dbcf push ebp
00f2dbd0 mov ebp esp
00f2dbd2 push ecx
00f2dbd3 cmp byte ptr [ebp + 0xc] 0
00f2dbd7 mov eax ecx
00f2dbd9 push esi
00f2dbda mov esi dword ptr [ebp + 8]
00f2dbdd mov dword ptr [ebp - 4] eax
00f2dbe0 je 0xf2dc29
00f2dbe2 push ebx
00f2dbe3 push edi
00f2dbe4 xor edi edi
00f2dbe6 xor ebx ebx
00f2dbe8 push ebx
00f2dbe9 push edi
00f2dbea mov ecx eax
00f2dbec call 0xf2e76b
00f2dbf1 mov ecx eax
00f2dbf3 test ecx ecx
00f2dbf5 je 0xf2dc01
00f2dbf7 mov eax dword ptr [ecx]
00f2dbf9 push 0
00f2dbfb push esi
00f2dbfc call dword ptr [eax + 0x24]
00f2dbff mov esi eax
00f2dc01 mov eax dword ptr [ebp - 4]
00f2dc04 inc ebx
00f2dc05 cmp ebx 0xa
00f2dc08 jl 0xf2dbe8
00f2dc0a inc edi
00f2dc0b cmp edi 0xa
00f2dc0e jl 0xf2dbe6
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
