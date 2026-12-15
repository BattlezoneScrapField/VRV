# FUN_00e7e6db (0x9e6db)

- Ticket: T-327
- RVA: `0x9e6db` / VA: `0xe7e6db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1192 bytes, decoded 1192 bytes, 371 instructions
- Body SHA256: `c08f6d7386284aaf85b3cf914eb5d031ad036728cb95689763762048639d5102`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x9e6db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9e6db.txt`

<!-- procedure-contracts: 0x9e6db -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x9ce0d (FUN_00e7ce0d), 0x9ce0d (FUN_00e7ce0d), 0x32c613 (FUN_0110c613), 0x69974 (FUN_00e49974), 0x69b2d (FUN_00e49b2d), 0x74593 (strchr), 0x69b2d (FUN_00e49b2d)
- Direct callers observed (1 total): 0x9ecca (FUN_00e7ec68)
- Branch census: `{"calls_direct": 16, "calls_indirect": 19, "jumps_conditional": 33, "jumps_direct": 19, "returns": 1}`
- Mnemonic profile: mov:49, push:48, call:35, cmp:29, pop:28, mulss:20, jmp:19, je:15, movss:13, fstp:12, cmove:12, movd:11
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 76
- Image immediates referenced: 0x111cb06, 0xe539f5, 0xe7ce0d, 0xe7e705, 0xe7e717, 0xe7ce0d, 0xe7eb50, 0x110c613

## Supported behavioral claims
This body a 371-instruction body over 1192 retained bytes with 1 observed direct callers. Mnemonic profile: mov:49, push:48, call:35, cmp:29, pop:28, mulss:20, jmp:19, je:15. Branch census: {"calls_direct": 16, "calls_indirect": 19, "jumps_conditional": 33, "jumps_direct": 19, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x9ce0d (FUN_00e7ce0d), 0x9ce0d (FUN_00e7ce0d), 0x32c613 (FUN_0110c613), 0x69974 (FUN_00e49974), 0x69b2d (FUN_00e49b2d). Direct callers (sample): 0x9ecca (FUN_00e7ec68). SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0x9e6db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 371 instructions)
```asm
00e7e6db push 0x14
00e7e6dd mov eax 0x111cb06
00e7e6e2 call 0xe539f5
00e7e6e7 mov ebx dword ptr [ebp + 8]
00e7e6ea mov ecx ebx
00e7e6ec mov byte ptr [ebp - 0xd] 0x2b
00e7e6f0 call 0xe7ce0d
00e7e6f5 lea edi [ebx + 0x46c]
00e7e6fb mov al byte ptr [edi]
00e7e6fd cmp al 0x2d
00e7e6ff je 0xe7e705
00e7e701 cmp al 0x2b
00e7e703 jne 0xe7e717
00e7e705 mov ecx ebx
00e7e707 mov byte ptr [ebp - 0xd] al
00e7e70a call 0xe7ce0d
00e7e70f test eax eax
00e7e711 jne 0xe7eb50
00e7e717 push 0x14
00e7e719 mov ecx 0x1263398
00e7e71e call 0x110c613
00e7e723 mov dword ptr [ebp - 0x20] eax
00e7e726 xor ebx ebx
00e7e728 mov dword ptr [ebp - 4] ebx
00e7e72b test eax eax
00e7e72d je 0xe7e73b
00e7e72f mov ecx eax
00e7e731 call 0xe49974
00e7e736 mov dword ptr [ebp - 0x14] eax
00e7e739 jmp 0xe7e73e
00e7e73b mov dword ptr [ebp - 0x14] ebx
00e7e73e or dword ptr [ebp - 4] 0xffffffff
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
