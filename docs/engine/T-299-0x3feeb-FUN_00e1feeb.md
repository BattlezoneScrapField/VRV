# FUN_00e1feeb (0x3feeb)

- Ticket: T-299
- RVA: `0x3feeb` / VA: `0xe1feeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 168 bytes, decoded 168 bytes, 69 instructions
- Body SHA256: `f60a6c1232f18a3011c90745aaf250712ed699d4deecddd39d2f93945f305400`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3feeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3feeb.txt`

<!-- procedure-contracts: 0x3feeb -->

## Observed static contract
- Direct callees observed: 0x1650f (FUN_00df650f), 0x3ffb9 (FUN_00e1ffb9), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x275c51 (FUN_01055c24)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:21, cmp:11, push:9, jne:4, je:4, xor:3, lea:3, call:3, pop:3, jae:2, jmp:2, cmovb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0xe1ff35, 0xe1ff1f, 0xe1ff2f, 0xe1ff2b, 0xe1ff15, 0xe1ff40, 0xe1ff5e

## Supported behavioral claims
This body a 69-instruction body over 168 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, cmp:11, push:9, jne:4, je:4, xor:3, lea:3, call:3. Branch census: {"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1650f (FUN_00df650f), 0x3ffb9 (FUN_00e1ffb9), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x275c51 (FUN_01055c24). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3feeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00e1feeb push ebp
00e1feec mov ebp esp
00e1feee push ecx
00e1feef push ecx
00e1fef0 mov eax dword ptr [0x123c034]
00e1fef5 xor eax ebp
00e1fef7 mov dword ptr [ebp - 4] eax
00e1fefa mov ecx dword ptr [0x63552a8]
00e1ff00 push ebx
00e1ff01 push esi
00e1ff02 push edi
00e1ff03 mov eax dword ptr [ecx + 4]
00e1ff06 mov ebx ecx
00e1ff08 mov edi dword ptr [ebp + 8]
00e1ff0b mov esi ecx
00e1ff0d cmp byte ptr [eax + 0xd] 0
00e1ff11 jne 0xe1ff35
00e1ff13 mov edx dword ptr [edi]
00e1ff15 cmp dword ptr [eax + 0x10] edx
00e1ff18 jae 0xe1ff1f
00e1ff1a mov eax dword ptr [eax + 8]
00e1ff1d jmp 0xe1ff2f
00e1ff1f cmp byte ptr [esi + 0xd] 0
00e1ff23 je 0xe1ff2b
00e1ff25 cmp edx dword ptr [eax + 0x10]
00e1ff28 cmovb esi eax
00e1ff2b mov ebx eax
00e1ff2d mov eax dword ptr [eax]
00e1ff2f cmp byte ptr [eax + 0xd] 0
00e1ff33 je 0xe1ff15
00e1ff35 cmp byte ptr [esi + 0xd] 0
00e1ff39 lea eax [ecx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
