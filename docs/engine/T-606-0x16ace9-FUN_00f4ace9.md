# FUN_00f4ace9 (0x16ace9)

- Ticket: T-606
- RVA: `0x16ace9` / VA: `0xf4ace9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 549 bytes, decoded 549 bytes, 166 instructions
- Body SHA256: `0aba106fbd8258bb4be034475f28d841e91bdee7b2e0a185c82a12752013748d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x16ace9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16ace9.txt`

<!-- procedure-contracts: 0x16ace9 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x16979a (FUN_00f4979a), 0x1e460 (FUN_00dfe460), 0x16a22a (FUN_00f4a22a), 0x217b9b (FUN_00ff7b9b), 0x217b9b (FUN_00ff7b9b), 0x120ed (FUN_00df20ed), 0x120ed (FUN_00df20ed)
- Direct callers observed (58 total): 0x4279d (FUN_00e22782), 0x432cc (FUN_00e23278), 0x43439 (FUN_00e23278), 0x4423d (FUN_00e241ed), 0x44252 (FUN_00e241ed), 0x44c15 (unnamed), 0x4537c (FUN_00e251f6), 0xbb44e (FUN_00e9b2ce)
- Branch census: `{"calls_direct": 15, "calls_indirect": 3, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:49, push:29, call:18, lea:18, je:11, cmp:11, test:8, pop:6, cmovae:6, add:3, jne:2, xor:2
- SSE/FPU mnemonics: none
- Stack memory operands: 59
- Image immediates referenced: 0x112249e, 0xe53a29, 0xf4979a, 0xf4adfd, 0xf4adf6, 0xdfe460, 0xf4adf6, 0xf4adf6

## Supported behavioral claims
A 166-instruction body over 549 retained bytes with 58 observed direct callers. Mnemonic profile: mov:49, push:29, call:18, lea:18, je:11, cmp:11, test:8, pop:6, cmovae:6, add:3, jne:2, xor:2. Branch census: {"calls_direct": 15, "calls_indirect": 3, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x16979a (FUN_00f4979a), 0x1e460 (FUN_00dfe460), 0x16a22a (FUN_00f4a22a), 0x217b9b (FUN_00ff7b9b), 0x217b9b (FUN_00ff7b9b). Direct callers (sample): 0x4279d (FUN_00e22782), 0x432cc (FUN_00e23278), 0x43439 (FUN_00e23278), 0x4423d (FUN_00e241ed), 0x44252 (FUN_00e241ed), 0x44c15 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16ace9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 166 instructions)
```asm
00f4ace9 push 0x50
00f4aceb mov eax 0x112249e
00f4acf0 call 0xe53a29
00f4acf5 mov eax edx
00f4acf7 mov dword ptr [ebp - 0x5c] eax
00f4acfa mov ebx ecx
00f4acfc mov esi dword ptr [ebp + 8]
00f4acff mov edi dword ptr [ebp + 0xc]
00f4ad02 push esi
00f4ad03 call 0xf4979a
00f4ad08 pop ecx
00f4ad09 test eax eax
00f4ad0b je 0xf4adfd
00f4ad11 test edi edi
00f4ad13 je 0xf4adf6
00f4ad19 mov edx dword ptr [ebp - 0x5c]
00f4ad1c push eax
00f4ad1d push ecx
00f4ad1e push esi
00f4ad1f mov ecx ebx
00f4ad21 call 0xdfe460
00f4ad26 add esp 0xc
00f4ad29 mov dword ptr [edi] eax
00f4ad2b test eax eax
00f4ad2d je 0xf4adf6
00f4ad33 mov edx dword ptr [eax]
00f4ad35 mov ecx eax
00f4ad37 call dword ptr [edx + 0x10]
00f4ad3a test al al
00f4ad3c jne 0xf4adf6
00f4ad42 push 0xf
00f4ad44 xor eax eax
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
