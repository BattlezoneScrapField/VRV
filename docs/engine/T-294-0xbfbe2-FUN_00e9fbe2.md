# FUN_00e9fbe2 (0xbfbe2)

- Ticket: T-294
- RVA: `0xbfbe2` / VA: `0xe9fbe2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 383 bytes, decoded 383 bytes, 102 instructions
- Body SHA256: `25553dc6c64ffb768012cfc9584efb553e1d91c9062c8b15c513641e1306a1c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-294-0xbfbe2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfbe2.txt`

<!-- procedure-contracts: 0xbfbe2 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xc358a (FUN_00ea358a), 0xabb1 (FUN_00deabb1), 0x28ce5e (FUN_0106ce5e), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x149099 (FUN_00f29099)
- Direct callers observed (1 total): 0xbfa75 (unnamed)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:33, movss:14, push:13, call:9, and:4, lea:4, add:4, test:3, jmp:3, comiss:3, jne:2, xor:2
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 24
- Image immediates referenced: 0x111db50, 0xe539f5, 0xea358a, 0x11899a4, 0xe9fcfe, 0xdeabb1, 0x106ce5e, 0xe9fc58

## Supported behavioral claims
This body a 102-instruction body over 383 retained bytes with 1 observed direct callers. Mnemonic profile: mov:33, movss:14, push:13, call:9, and:4, lea:4, add:4, test:3. Branch census: {"calls_direct": 9, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xc358a (FUN_00ea358a), 0xabb1 (FUN_00deabb1), 0x28ce5e (FUN_0106ce5e), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xbfa75 (unnamed). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xbfbe2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 102 instructions)
```asm
00e9fbe2 push 0x28
00e9fbe4 mov eax 0x111db50
00e9fbe9 call 0xe539f5
00e9fbee mov esi ecx
00e9fbf0 mov dword ptr [ebp - 0x10] esi
00e9fbf3 mov ebx dword ptr [ebp + 0xc]
00e9fbf6 mov edi dword ptr [ebp + 8]
00e9fbf9 push 1
00e9fbfb push ebx
00e9fbfc push edi
00e9fbfd call 0xea358a
00e9fc02 and dword ptr [ebp - 4] 0
00e9fc06 and dword ptr [esi + 0x170] 0
00e9fc0d mov dword ptr [esi] 0x11899a4
00e9fc13 test ebx ebx
00e9fc15 jne 0xe9fcfe
00e9fc1b mov ecx edi
00e9fc1d call 0xdeabb1
00e9fc22 mov ecx dword ptr [edi + 0x2e8]
00e9fc28 lea edx [ebp - 0x34]
00e9fc2b push edx
00e9fc2c lea edx [ebp - 0x28]
00e9fc2f add eax 0x30
00e9fc32 push edx
00e9fc33 mov edx dword ptr [edi + 0x478]
00e9fc39 and ecx 0xf
00e9fc3c push eax
00e9fc3d call 0x106ce5e
00e9fc42 add esp 0xc
00e9fc45 test al al
00e9fc47 jne 0xe9fc58
00e9fc49 mov dword ptr [esi + 0x12c] 0x13
```

## Acceptance
The per-RVA result in [acceptance-t294.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t294.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-294` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
