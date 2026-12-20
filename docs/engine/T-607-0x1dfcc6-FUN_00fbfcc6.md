# FUN_00fbfcc6 (0x1dfcc6)

- Ticket: T-607
- RVA: `0x1dfcc6` / VA: `0xfbfcc6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1211 bytes, decoded 1211 bytes, 389 instructions
- Body SHA256: `881bf9fa555973c8881d726e55e874920d2d75e33349d86119a85606de021163`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dfcc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dfcc6.txt`

<!-- procedure-contracts: 0x1dfcc6 -->

## Observed static contract
- Direct callees observed: 0x1dda27 (FUN_00fbda27), 0x1de434 (FUN_00fbe434), 0x2924d2 (FUN_010724d2), 0xf21fb (FUN_00ed21fb), 0x1df064 (FUN_00fbf064), 0x1df047 (FUN_00fbf047), 0x1df192 (FUN_00fbf192), 0x1e01b5 (FUN_00fc01b5)
- Direct callers observed (1 total): 0x1c2d52 (FUN_00fa2cd0)
- Branch census: `{"calls_direct": 24, "calls_indirect": 4, "jumps_conditional": 24, "returns": 1}`
- Mnemonic profile: mov:156, push:51, call:28, add:26, lea:24, cmp:15, movsd:12, xor:11, test:10, pop:7, movzx:7, je:7
- SSE/FPU mnemonics: movsd
- Stack memory operands: 48
- Image immediates referenced: 0x123c034, 0xfbfd0b, 0xfbfd0b, 0xfc0172, 0xfbda27, 0xfc0172, 0x1133958, 0xfbfe19

## Supported behavioral claims
A 389-instruction body over 1211 retained bytes with 1 observed direct caller. Mnemonic profile: mov:156, push:51, call:28, add:26, lea:24, cmp:15, movsd:12, xor:11, test:10, pop:7, movzx:7, je:7. Branch census: {"calls_direct": 24, "calls_indirect": 4, "jumps_conditional": 24, "returns": 1}. Resolved callees (sample): 0x1dda27 (FUN_00fbda27), 0x1de434 (FUN_00fbe434), 0x2924d2 (FUN_010724d2), 0xf21fb (FUN_00ed21fb), 0x1df064 (FUN_00fbf064), 0x1df047 (FUN_00fbf047). Direct callers (sample): 0x1c2d52 (FUN_00fa2cd0). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1dfcc6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 389 instructions)
```asm
00fbfcc6 push ebp
00fbfcc7 mov ebp esp
00fbfcc9 sub esp 0x58
00fbfccc mov eax dword ptr [0x123c034]
00fbfcd1 xor eax ebp
00fbfcd3 mov dword ptr [ebp - 8] eax
00fbfcd6 mov eax dword ptr [ebp + 8]
00fbfcd9 push ebx
00fbfcda mov ebx edx
00fbfcdc mov dword ptr [ebp - 0x3c] edx
00fbfcdf mov dword ptr [ebp - 0x34] eax
00fbfce2 mov edx ecx
00fbfce4 mov dword ptr [ebp - 0x48] edx
00fbfce7 push esi
00fbfce8 push edi
00fbfce9 test ebx ebx
00fbfceb js 0xfbfd0b
00fbfced cmp ebx dword ptr [0x129aa58]
00fbfcf3 jge 0xfbfd0b
00fbfcf5 mov eax dword ptr [0x129aa54]
00fbfcfa imul ecx ebx 0xf70
00fbfd00 cmp byte ptr [ecx + eax + 0x3b] 0
00fbfd05 jne 0xfc0172
00fbfd0b lea eax [edx + 0x34]
00fbfd0e sub esp 0x10
00fbfd11 mov edx dword ptr [ebp - 0x34]
00fbfd14 mov esi eax
00fbfd16 mov edi esp
00fbfd18 mov dword ptr [ebp - 0x40] eax
00fbfd1b movsd dword ptr es:[edi] dword ptr [esi]
00fbfd1c movsd dword ptr es:[edi] dword ptr [esi]
00fbfd1d movsd dword ptr es:[edi] dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
