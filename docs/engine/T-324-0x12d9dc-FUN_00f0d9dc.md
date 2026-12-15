# FUN_00f0d9dc (0x12d9dc)

- Ticket: T-324
- RVA: `0x12d9dc` / VA: `0xf0d9dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 549 bytes, decoded 549 bytes, 138 instructions
- Body SHA256: `2c299f717d03fed175bd05cb0815716d0b8fe45577353abe5c8b6f6d45ea4e67`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x12d9dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12d9dc.txt`

<!-- procedure-contracts: 0x12d9dc -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x15d8b4 (FUN_00f3d8b4), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x224844 (FUN_01004844), 0x217b9b (FUN_00ff7b9b)
- Direct callers observed (1 total): 0x12dc65 (unnamed)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:33, push:31, call:13, movss:12, and:8, cmp:6, add:6, xor:4, je:4, jmp:4, inc:2, pop:2
- SSE/FPU mnemonics: divss, movss
- Stack memory operands: 17
- Image immediates referenced: 0x112065a, 0xe539f5, 0xf3d8b4, 0x119a19c, 0xf0da63, 0x119a11c, 0x1185e58, 0x11879b4

## Supported behavioral claims
This body a 138-instruction body over 549 retained bytes with 1 observed direct callers. Mnemonic profile: mov:33, push:31, call:13, movss:12, and:8, cmp:6, add:6, xor:4. Branch census: {"calls_direct": 13, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x15d8b4 (FUN_00f3d8b4), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32c613 (FUN_0110c613), 0x7458d (memset). Direct callers (sample): 0x12dc65 (unnamed). SSE/FPU mnemonics: divss, movss. These are static observations from the retained linear decode of 0x12d9dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 138 instructions)
```asm
00f0d9dc push 8
00f0d9de mov eax 0x112065a
00f0d9e3 call 0xe539f5
00f0d9e8 mov esi ecx
00f0d9ea mov dword ptr [ebp - 0x10] esi
00f0d9ed push dword ptr [ebp + 8]
00f0d9f0 call 0xf3d8b4
00f0d9f5 and dword ptr [ebp - 4] 0
00f0d9f9 xor ebx ebx
00f0d9fb mov eax dword ptr [0x12a23b0]
00f0da00 mov ecx 0x940
00f0da05 inc ebx
00f0da06 mov dword ptr [esi] 0x119a19c
00f0da0c cmp eax ecx
00f0da0e jae 0xf0da63
00f0da10 push eax
00f0da11 mov edi 0x119a11c
00f0da16 mov dword ptr [0xb642060] 0x1185e58
00f0da20 mov dword ptr [0xb642058] edi
00f0da26 mov dword ptr [0xb64205c] 0x21
00f0da30 mov dword ptr [0xb642064] ebx
00f0da36 mov byte ptr [0xb642069] bl
00f0da3c mov eax dword ptr [esi + 0x478]
00f0da42 push ecx
00f0da43 add eax 0x28
00f0da46 push eax
00f0da47 push 0x11879b4
00f0da4c push 0xb642054
00f0da51 call 0x110d6a8
00f0da56 add esp 0x14
00f0da59 mov ecx edi
00f0da5b push 0x22
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
