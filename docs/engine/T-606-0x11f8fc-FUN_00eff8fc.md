# FUN_00eff8fc (0x11f8fc)

- Ticket: T-606
- RVA: `0x11f8fc` / VA: `0xeff8fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1062 bytes, decoded 1062 bytes, 301 instructions
- Body SHA256: `3d5d2aaaaa29e4e84972043d0fb270348e085179c1695c6e5cb5ddf1e826d319`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x11f8fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11f8fc.txt`

<!-- procedure-contracts: 0x11f8fc -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x1880e (FUN_00df880e), 0x32f3ce (FUN_0110f3ce), 0x21f8b0 (FUN_00fff8b0), 0x11f08b (FUN_00eff08b), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72)
- Direct callers observed (1 total): 0x121521 (unnamed)
- Branch census: `{"calls_direct": 27, "calls_indirect": 2, "jumps_conditional": 36, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:74, push:53, call:29, cmp:28, je:18, lea:17, test:11, jne:11, add:9, pop:9, xor:7, jmp:7
- SSE/FPU mnemonics: none
- Stack memory operands: 46
- Image immediates referenced: 0x11200af, 0xe54530, 0x123c034, 0xeffcfc, 0xeffcfc, 0x1198cd8, 0xdf880e, 0x110f3ce

## Supported behavioral claims
A 301-instruction body over 1062 retained bytes with 1 observed direct caller. Mnemonic profile: mov:74, push:53, call:29, cmp:28, je:18, lea:17, test:11, jne:11, add:9, pop:9, xor:7, jmp:7. Branch census: {"calls_direct": 27, "calls_indirect": 2, "jumps_conditional": 36, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x1880e (FUN_00df880e), 0x32f3ce (FUN_0110f3ce), 0x21f8b0 (FUN_00fff8b0), 0x11f08b (FUN_00eff08b), 0x21db72 (FUN_00ffdb72). Direct callers (sample): 0x121521 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11f8fc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 301 instructions)
```asm
00eff8fc push ebp
00eff8fd mov ebp esp
00eff8ff push -1
00eff901 push 0x11200af
00eff906 mov eax dword ptr fs:[0]
00eff90c push eax
00eff90d mov eax 0x2154
00eff912 call 0xe54530
00eff917 mov eax dword ptr [0x123c034]
00eff91c xor eax ebp
00eff91e mov dword ptr [ebp - 0x10] eax
00eff921 push ebx
00eff922 push esi
00eff923 push edi
00eff924 push eax
00eff925 lea eax [ebp - 0xc]
00eff928 mov dword ptr fs:[0] eax
00eff92e mov ebx ecx
00eff930 test ebx ebx
00eff932 je 0xeffcfc
00eff938 cmp byte ptr [ebx] 0
00eff93b je 0xeffcfc
00eff941 or edi 0xffffffff
00eff944 xor esi esi
00eff946 mov dword ptr [ebp - 0x2158] edi
00eff94c push esi
00eff94d lea eax [ebp - 0x120]
00eff953 push 0x1198cd8
00eff958 push eax
00eff959 call 0xdf880e
00eff95e add esp 0xc
00eff961 lea edx [ebp - 0x120]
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
