# FUN_00fbde1a (0x1dde1a)

- Ticket: T-607
- RVA: `0x1dde1a` / VA: `0xfbde1a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 445 bytes, decoded 445 bytes, 116 instructions
- Body SHA256: `6e4c44e1fd09017d22bad5c79432d14f38c40e43589525aa39bd0b96bc434d6e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dde1a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dde1a.txt`

<!-- procedure-contracts: 0x1dde1a -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x32d6a8 (FUN_0110d6a8), 0x2789e (FUN_00e0789e), 0x27a9b (FUN_00e07a9b), 0x27a9b (FUN_00e07a9b), 0x1bc756 (FUN_00f9c756), 0x1bc6bb (FUN_00f9c6bb), 0x1bc756 (FUN_00f9c756)
- Direct callers observed (2 total): 0x1ec5b2 (FUN_00fcc451), 0x1ec6a0 (FUN_00fcc451)
- Branch census: `{"calls_direct": 16, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:34, push:17, call:16, lea:12, cmp:7, jne:4, imul:4, xor:3, test:3, add:3, pop:3, js:2
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0xe54530, 0x123c034, 0xfbdfc8, 0xfbdfc8, 0xfbdfc8, 0xfbdfc8, 0xfbdfc8, 0x123da00

## Supported behavioral claims
A 116-instruction body over 445 retained bytes with 2 observed direct callers. Mnemonic profile: mov:34, push:17, call:16, lea:12, cmp:7, jne:4, imul:4, xor:3, test:3, add:3, pop:3, js:2. Branch census: {"calls_direct": 16, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x32d6a8 (FUN_0110d6a8), 0x2789e (FUN_00e0789e), 0x27a9b (FUN_00e07a9b), 0x27a9b (FUN_00e07a9b), 0x1bc756 (FUN_00f9c756). Direct callers (sample): 0x1ec5b2 (FUN_00fcc451), 0x1ec6a0 (FUN_00fcc451). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dde1a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 116 instructions)
```asm
00fbde1a push ebp
00fbde1b mov ebp esp
00fbde1d mov eax 0xa024
00fbde22 call 0xe54530
00fbde27 mov eax dword ptr [0x123c034]
00fbde2c xor eax ebp
00fbde2e mov dword ptr [ebp - 4] eax
00fbde31 push ebx
00fbde32 push esi
00fbde33 mov esi ecx
00fbde35 mov ebx edx
00fbde37 mov dword ptr [ebp - 0xa020] ebx
00fbde3d mov dword ptr [ebp - 0xa01c] esi
00fbde43 push edi
00fbde44 test esi esi
00fbde46 js 0xfbdfc8
00fbde4c mov eax dword ptr [0x129aa58]
00fbde51 cmp esi eax
00fbde53 jge 0xfbdfc8
00fbde59 test ebx ebx
00fbde5b js 0xfbdfc8
00fbde61 cmp ebx eax
00fbde63 jge 0xfbdfc8
00fbde69 cmp esi ebx
00fbde6b je 0xfbdfc8
00fbde71 mov eax dword ptr [0x123da00]
00fbde76 xor dl dl
00fbde78 cmp eax esi
00fbde7a jne 0xfbde80
00fbde7c mov eax ebx
00fbde7e jmp 0xfbde86
00fbde80 cmp eax ebx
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
