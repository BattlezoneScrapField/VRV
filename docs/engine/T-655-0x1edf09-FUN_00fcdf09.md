# FUN_00fcdf09 (0x1edf09)

- Ticket: T-655
- RVA: `0x1edf09` / VA: `0xfcdf09`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 27 instructions
- Body SHA256: `e3d3b31545a610703c2712f25e1f215e0b498767bba0d71a1d90e74b623dcfd9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-655-0x1edf09.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edf09.txt`

<!-- procedure-contracts: 0x1edf09 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x219c8b (FUN_00ff9bd7)
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, test:3, je:3, xor:3, push:2, cmp:2, pop:2, shl:1, add:1, jne:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcdf46, 0xfcdf3d, 0xfcdf3d, 0xfcdf4b, 0xfcdf1e, 0xfcdf48

## Supported behavioral claims
A 27-instruction body over 70 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, test:3, je:3, xor:3, push:2, cmp:2, pop:2, shl:1, add:1, jne:1, inc:1, jl:1. Branch census: {"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x219c8b (FUN_00ff9bd7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edf09; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fcdf09 push esi
00fcdf0a push edi
00fcdf0b mov edi edx
00fcdf0d mov esi ecx
00fcdf0f test edi edi
00fcdf11 je 0xfcdf46
00fcdf13 shl esi 0xe
00fcdf16 add esi 0xb684c00
00fcdf1c xor edx edx
00fcdf1e mov ecx dword ptr [esi + edx*4]
00fcdf21 test ecx ecx
00fcdf23 je 0xfcdf3d
00fcdf25 cmp dword ptr [ecx + 0x2ec] 0x10
00fcdf2c jne 0xfcdf3d
00fcdf2e mov eax dword ptr [ecx + 0x2e0]
00fcdf34 xor eax edi
00fcdf36 test eax 0xfffff
00fcdf3b je 0xfcdf4b
00fcdf3d inc edx
00fcdf3e cmp edx 0x1000
00fcdf44 jl 0xfcdf1e
00fcdf46 xor eax eax
00fcdf48 pop edi
00fcdf49 pop esi
00fcdf4a ret
00fcdf4b mov eax ecx
00fcdf4d jmp 0xfcdf48
```

## Acceptance
The per-RVA result in [acceptance-t655.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t655.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-655` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
