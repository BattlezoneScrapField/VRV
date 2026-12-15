# FUN_00fb89fb (0x1d89fb)

- Ticket: T-269
- RVA: `0x1d89fb` / VA: `0xfb89fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 54 instructions
- Body SHA256: `b0e68dc7bd1fc3e6aabcaf5eaff9676eb740c453b0ce66b45f0af9bc701ffe38`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d89fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d89fb.txt`

<!-- procedure-contracts: 0x1d89fb -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x277ef (FUN_00e077ef), 0x7458d (memset)
- Direct callers observed (1 total): 0x1d8ab4 (FUN_00fb8a8e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:11, pop:5, call:4, and:3, test:2, je:2, lea:2, sub:2, jne:2, jmp:2, xor:2
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe52e9b, 0xfb8a36, 0xfb8a1d, 0xfb8a38, 0xe52e9b, 0xfb8a70, 0xe077ef, 0xfb8a58

## Supported behavioral claims
This body a 54-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:11, pop:5, call:4, and:3, test:2, je:2, lea:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x277ef (FUN_00e077ef), 0x7458d (memset). Direct callers (sample): 0x1d8ab4 (FUN_00fb8a8e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d89fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00fb89fb push ebp
00fb89fc mov ebp esp
00fb89fe push ecx
00fb89ff push ecx
00fb8a00 push 0x2000
00fb8a05 mov dword ptr [ebp - 8] ecx
00fb8a08 call 0xe52e9b
00fb8a0d mov dword ptr [ebp - 4] eax
00fb8a10 pop ecx
00fb8a11 test eax eax
00fb8a13 je 0xfb8a36
00fb8a15 mov edx 0x200
00fb8a1a lea ecx [eax + 8]
00fb8a1d and dword ptr [ecx - 8] 0
00fb8a21 and dword ptr [ecx - 4] 0
00fb8a25 and dword ptr [ecx] 0
00fb8a28 lea ecx [ecx + 0x10]
00fb8a2b mov byte ptr [ecx - 0xc] 0
00fb8a2f sub edx 1
00fb8a32 jne 0xfb8a1d
00fb8a34 jmp 0xfb8a38
00fb8a36 xor eax eax
00fb8a38 push esi
00fb8a39 push 0x10670
00fb8a3e mov dword ptr [0x129aa24] eax
00fb8a43 call 0xe52e9b
00fb8a48 mov esi eax
00fb8a4a mov dword ptr [ebp - 4] esi
00fb8a4d pop ecx
00fb8a4e test esi esi
00fb8a50 je 0xfb8a70
00fb8a52 push edi
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
