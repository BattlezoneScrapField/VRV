# FUN_00e99ddd (0xb9ddd)

- Ticket: T-315
- RVA: `0xb9ddd` / VA: `0xe99ddd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1071 bytes, decoded 1071 bytes, 298 instructions
- Body SHA256: `ad0ce8cb3c34a84f4487e254b1ffc6c433c0d3fe51ead8c76797ee379137eac7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0xb9ddd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb9ddd.txt`

<!-- procedure-contracts: 0xb9ddd -->

## Observed static contract
- Direct callees observed: 0xc9d6 (FUN_00dec9d6), 0x18af41 (FUN_00f6af41), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298), 0x173c65 (FUN_00f53c65), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298), 0x1f16ab (FUN_00fd16ab)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 17, "calls_indirect": 7, "jumps_conditional": 65, "jumps_direct": 13, "returns": 1}`
- Mnemonic profile: mov:88, cmp:37, je:32, test:25, call:24, push:18, jne:17, jmp:13, jle:6, pop:6, sub:5, add:5
- SSE/FPU mnemonics: none
- Stack memory operands: 34
- Image immediates referenced: 0xe99ef9, 0xe9a18f, 0xe9a09d, 0xe99fb4, 0xe99ef9, 0xe99ef9, 0xdec9d6, 0xe99ef9

## Supported behavioral claims
This body a 298-instruction body over 1071 retained bytes with 0 observed direct callers. Mnemonic profile: mov:88, cmp:37, je:32, test:25, call:24, push:18, jne:17, jmp:13. Branch census: {"calls_direct": 17, "calls_indirect": 7, "jumps_conditional": 65, "jumps_direct": 13, "returns": 1}. Resolved callees (sample): 0xc9d6 (FUN_00dec9d6), 0x18af41 (FUN_00f6af41), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298), 0x173c65 (FUN_00f53c65), 0x15cb50 (FUN_00f3cb50). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb9ddd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 298 instructions)
```asm
00e99ddd push ebp
00e99dde mov ebp esp
00e99de0 sub esp 0x14
00e99de3 push ebx
00e99de4 push esi
00e99de5 mov esi dword ptr [ebp + 8]
00e99de8 push edi
00e99de9 mov edi ecx
00e99deb test esi esi
00e99ded je 0xe99ef9
00e99df3 mov eax dword ptr [edi + 0x528]
00e99df9 sub eax 1
00e99dfc je 0xe9a18f
00e99e02 sub eax 0x10
00e99e05 je 0xe9a09d
00e99e0b sub eax 1
00e99e0e je 0xe99fb4
00e99e14 sub eax 1
00e99e17 jne 0xe99ef9
00e99e1d cmp esi edi
00e99e1f je 0xe99ef9
00e99e25 push esi
00e99e26 call 0xdec9d6
00e99e2b test al al
00e99e2d jne 0xe99ef9
00e99e33 test dword ptr [esi + 0x46c] 0x20000
00e99e3d je 0xe99ef9
00e99e43 xor ebx ebx
00e99e45 cmp dword ptr [edi + 0x49c] ebx
00e99e4b je 0xe99ef9
00e99e51 mov eax dword ptr [esi]
00e99e53 mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
