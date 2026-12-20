# FUN_00faec70 (0x1cec70)

- Ticket: T-606
- RVA: `0x1cec70` / VA: `0xfaec70`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 380 bytes, decoded 380 bytes, 112 instructions
- Body SHA256: `36b933b2edc53f805d9867607e7ea9e84c0e9c95c317da7ad7cde58c6fe3b256`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cec70.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cec70.txt`

<!-- procedure-contracts: 0x1cec70 -->

## Observed static contract
- Direct callees observed: 0x1cedec (FUN_00faedec), 0x33344a (FUN_0111344a), 0x217b9b (FUN_00ff7b9b), 0x1d7eff (FUN_00fb7eff), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8)
- Direct callers observed (4 total): 0x1cdf7b (FUN_00fadf3a), 0x1cf924 (FUN_00faf8e3), 0x1d29d8 (FUN_00fb2949), 0x1d593c (FUN_00fb58b6)
- Branch census: `{"calls_direct": 16, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:27, mov:23, call:16, pop:8, cmp:6, add:5, xor:4, test:3, je:3, inc:3, jl:3, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfaedec, 0x111344a, 0xfaecb4, 0x11af730, 0xff7b9b, 0xfaecec, 0xfb7eff, 0xfaecec

## Supported behavioral claims
A 112-instruction body over 380 retained bytes with 4 observed direct callers. Mnemonic profile: push:27, mov:23, call:16, pop:8, cmp:6, add:5, xor:4, test:3, je:3, inc:3, jl:3, jmp:2. Branch census: {"calls_direct": 16, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1cedec (FUN_00faedec), 0x33344a (FUN_0111344a), 0x217b9b (FUN_00ff7b9b), 0x1d7eff (FUN_00fb7eff), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1cdf7b (FUN_00fadf3a), 0x1cf924 (FUN_00faf8e3), 0x1d29d8 (FUN_00fb2949), 0x1d593c (FUN_00fb58b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cec70; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 112 instructions)
```asm
00faec70 push ebp
00faec71 mov ebp esp
00faec73 push ecx
00faec74 push ebx
00faec75 push esi
00faec76 push edi
00faec77 mov byte ptr [ebp - 1] cl
00faec7a mov byte ptr [0x129b086] 1
00faec81 mov byte ptr [0x129a617] 0
00faec88 call 0xfaedec
00faec8d xor esi esi
00faec8f mov edi dword ptr [esi*4 + 0x129b910]
00faec96 push edi
00faec97 call 0x111344a
00faec9c pop ecx
00faec9d test eax eax
00faec9f jne 0xfaecb4
00faeca1 push edi
00faeca2 push esi
00faeca3 push 0x11af730
00faeca8 push 1
00faecaa call 0xff7b9b
00faecaf add esp 0x10
00faecb2 jmp 0xfaecec
00faecb4 or dword ptr [eax + 0x18] 1
00faecb8 mov ecx esi
00faecba call 0xfb7eff
00faecbf mov ebx eax
00faecc1 cmp esi 0x14
00faecc4 je 0xfaecec
00faecc6 cmp byte ptr [esi + 0x129bf10] 0
00faeccd je 0xfaecd6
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
