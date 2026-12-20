# FUN_00fca9fc (0x1ea9fc)

- Ticket: T-607
- RVA: `0x1ea9fc` / VA: `0xfca9fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 465 bytes, decoded 465 bytes, 123 instructions
- Body SHA256: `2c4b502fb0cf66e0252850b5095337fc2a8380748aa0ca4f2bacc466de10cc31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ea9fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea9fc.txt`

<!-- procedure-contracts: 0x1ea9fc -->

## Observed static contract
- Direct callees observed: 0x21db72 (FUN_00ffdb72), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2), 0x32d6a8 (FUN_0110d6a8), 0x1c4269 (FUN_00fa4269), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x1c479b (FUN_00fa4269), 0x1cfbf1 (FUN_00fafb15), 0x1e9fb8 (FUN_00fc9e6a)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 12, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:38, push:15, cmp:12, xor:9, call:7, pop:7, add:5, je:4, jne:3, and:3, inc:3, jl:3
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xfcaa2e, 0xfcaa2e, 0xfcabbf, 0xfcabbf, 0xfcaa67, 0xfcabbc, 0x11b5a1c

## Supported behavioral claims
A 123-instruction body over 465 retained bytes with 3 observed direct callers. Mnemonic profile: mov:38, push:15, cmp:12, xor:9, call:7, pop:7, add:5, je:4, jne:3, and:3, inc:3, jl:3. Branch census: {"calls_direct": 7, "jumps_conditional": 12, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21db72 (FUN_00ffdb72), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2), 0x32d6a8 (FUN_0110d6a8), 0x1c4269 (FUN_00fa4269). Direct callers (sample): 0x1c479b (FUN_00fa4269), 0x1cfbf1 (FUN_00fafb15), 0x1e9fb8 (FUN_00fc9e6a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea9fc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 123 instructions)
```asm
00fca9fc push ebp
00fca9fd mov ebp esp
00fca9ff sub esp 0x18
00fcaa02 mov eax dword ptr [0x123c034]
00fcaa07 xor eax ebp
00fcaa09 mov dword ptr [ebp - 4] eax
00fcaa0c cmp byte ptr [0xb674486] 0
00fcaa13 push esi
00fcaa14 push edi
00fcaa15 jne 0xfcaa2e
00fcaa17 cmp byte ptr [0xb674487] 0
00fcaa1e jne 0xfcaa2e
00fcaa20 xor al al
00fcaa22 and dword ptr [0xb674bb0] 0
00fcaa29 jmp 0xfcabbf
00fcaa2e xor eax eax
00fcaa30 inc eax
00fcaa31 cmp byte ptr [0x129aa0d] 0
00fcaa38 je 0xfcabbf
00fcaa3e mov eax dword ptr [0x12a8e18]
00fcaa43 xor edx edx
00fcaa45 mov ecx dword ptr [0xb674bb0]
00fcaa4b mov esi 0x3e8
00fcaa50 mov edi dword ptr [eax + 0x78]
00fcaa53 mov eax edi
00fcaa55 sub eax ecx
00fcaa57 div esi
00fcaa59 mov esi eax
00fcaa5b test ecx ecx
00fcaa5d jne 0xfcaa67
00fcaa5f mov dword ptr [0xb674bb0] edi
00fcaa65 xor esi esi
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
