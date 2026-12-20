# FUN_00efded8 (0x11ded8)

- Ticket: T-606
- RVA: `0x11ded8` / VA: `0xefded8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 598 bytes, decoded 598 bytes, 178 instructions
- Body SHA256: `507c3aa306faa36d48326f94a1dd38b5c6c02dccee78916e0bf711486cdc6cad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x11ded8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11ded8.txt`

<!-- procedure-contracts: 0x11ded8 -->

## Observed static contract
- Direct callees observed: 0x21dfa2 (FUN_00ffdfa2), 0x21e08b (FUN_00ffe08b), 0x32d6a8 (FUN_0110d6a8), 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c), 0xe692 (FUN_00dee692), 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c)
- Direct callers observed (8 total): 0xafb46 (FUN_00e8f9dc), 0xafb57 (FUN_00e8f9dc), 0xafb68 (FUN_00e8f9dc), 0xb1381 (FUN_00e9129b), 0x122947 (FUN_00f028e0), 0x1237c8 (FUN_00f0368d), 0x1c84d9 (FUN_00fa835c), 0x1c86bc (FUN_00fa8531)
- Branch census: `{"calls_direct": 9, "calls_indirect": 9, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: push:47, mov:38, call:18, add:12, test:11, pop:11, jne:7, je:5, xor:4, jmp:4, inc:3, cmp:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 7
- Image immediates referenced: 0xefdf21, 0xffdfa2, 0x11970d4, 0xffe08b, 0xefdf27, 0xefe088, 0x11970e4, 0x1133cd0

## Supported behavioral claims
A 178-instruction body over 598 retained bytes with 8 observed direct callers. Mnemonic profile: push:47, mov:38, call:18, add:12, test:11, pop:11, jne:7, je:5, xor:4, jmp:4, inc:3, cmp:3. Branch census: {"calls_direct": 9, "calls_indirect": 9, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x21dfa2 (FUN_00ffdfa2), 0x21e08b (FUN_00ffe08b), 0x32d6a8 (FUN_0110d6a8), 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c), 0xe692 (FUN_00dee692). Direct callers (sample): 0xafb46 (FUN_00e8f9dc), 0xafb57 (FUN_00e8f9dc), 0xafb68 (FUN_00e8f9dc), 0xb1381 (FUN_00e9129b), 0x122947 (FUN_00f028e0), 0x1237c8 (FUN_00f0368d). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x11ded8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 178 instructions)
```asm
00efded8 push ebp
00efded9 mov ebp esp
00efdedb and esp 0xfffffff8
00efdede mov eax dword ptr [0x126c384]
00efdee3 sub esp 0xc
00efdee6 push ebx
00efdee7 xor ebx ebx
00efdee9 push esi
00efdeea inc ebx
00efdeeb push edi
00efdeec mov edi ecx
00efdeee test eax eax
00efdef0 jne 0xefdf21
00efdef2 call 0xffdfa2
00efdef7 push 0x11970d4
00efdefc mov ecx eax
00efdefe mov dword ptr [0x126c384] eax
00efdf03 call 0xffe08b
00efdf08 movzx ecx byte ptr [0x126c37a]
00efdf0f test al al
00efdf11 mov eax dword ptr [0x126c384]
00efdf16 cmovne ecx ebx
00efdf19 mov byte ptr [0x126c37a] cl
00efdf1f jmp 0xefdf27
00efdf21 mov cl byte ptr [0x126c37a]
00efdf27 mov ebx dword ptr [0x65ee494]
00efdf2d mov esi 0xb6d9c98
00efdf32 mov edx dword ptr [0x65ee498]
00efdf38 mov dword ptr [esp + 0x14] ebx
00efdf3c mov dword ptr [esp + 0x10] edx
00efdf40 test cl cl
00efdf42 je 0xefe088
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
