# FUN_00fbda27 (0x1dda27)

- Ticket: T-607
- RVA: `0x1dda27` / VA: `0xfbda27`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1011 bytes, decoded 1011 bytes, 282 instructions
- Body SHA256: `88c2adadf68bc3ac31e661edde660c56d289093b4f3f60e9e3789c44c02117ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dda27.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dda27.txt`

<!-- procedure-contracts: 0x1dda27 -->

## Observed static contract
- Direct callees observed: 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x32d6a8 (FUN_0110d6a8), 0x2924d2 (FUN_010724d2), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (1 total): 0x1dfd24 (FUN_00fbfcc6)
- Branch census: `{"calls_direct": 23, "calls_indirect": 5, "jumps_conditional": 14, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:77, push:71, call:28, lea:22, pop:18, cmp:9, add:9, jmp:7, xor:6, je:6, test:6, jne:5
- SSE/FPU mnemonics: movsd
- Stack memory operands: 30
- Image immediates referenced: 0x123c034, 0x1133958, 0x10724d2, 0xfbdaf3, 0x10724d2, 0x11b2840, 0xdf0844, 0xf9f1e2

## Supported behavioral claims
A 282-instruction body over 1011 retained bytes with 1 observed direct caller. Mnemonic profile: mov:77, push:71, call:28, lea:22, pop:18, cmp:9, add:9, jmp:7, xor:6, je:6, test:6, jne:5. Branch census: {"calls_direct": 23, "calls_indirect": 5, "jumps_conditional": 14, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x32d6a8 (FUN_0110d6a8), 0x2924d2 (FUN_010724d2). Direct callers (sample): 0x1dfd24 (FUN_00fbfcc6). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1dda27; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 282 instructions)
```asm
00fbda27 push ebp
00fbda28 mov ebp esp
00fbda2a sub esp 0x54
00fbda2d mov eax dword ptr [0x123c034]
00fbda32 xor eax ebp
00fbda34 mov dword ptr [ebp - 4] eax
00fbda37 push ebx
00fbda38 push esi
00fbda39 push edi
00fbda3a push 0xa
00fbda3c mov ebx ecx
00fbda3e lea edi [ebp - 0x2c]
00fbda41 pop ecx
00fbda42 xor eax eax
00fbda44 mov dword ptr [ebp - 0x4c] ebx
00fbda47 rep stosd dword ptr es:[edi] eax
00fbda49 movzx eax byte ptr [ebx + 0x4a]
00fbda4d mov esi edx
00fbda4f push 0x1f
00fbda51 pop ecx
00fbda52 cmp eax ecx
00fbda54 cmova eax ecx
00fbda57 push eax
00fbda58 lea eax [ebx + 0x4b]
00fbda5b push eax
00fbda5c lea eax [ebp - 0x2c]
00fbda5f push 0x28
00fbda61 push eax
00fbda62 call dword ptr [0x1133958]
00fbda68 add esp 0xc
00fbda6b mov ecx esi
00fbda6d push 1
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
