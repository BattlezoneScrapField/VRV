# IsOdf (0xd8b0a)

- Ticket: T-605
- RVA: `0xd8b0a` / VA: `0xeb8b0a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 541 bytes, decoded 541 bytes, 165 instructions
- Body SHA256: `3f72807a199d8f4a03e6cb55f507e30cb004938d3b8020582bdd42fc8323a337`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8b0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8b0a.txt`

<!-- procedure-contracts: 0xd8b0a -->

## Observed static contract
- Direct callees observed: 0xd95b (FUN_00ded95b), 0x6502c (FUN_00e4502c), 0x156c88 (FUN_00f36c88), 0xd98f8 (FUN_00eb98f8), 0xd97b8 (FUN_00eb97b8), 0xd98f8 (FUN_00eb98f8), 0xd98f8 (FUN_00eb98f8), 0xd98f8 (FUN_00eb98f8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 17, "calls_indirect": 2, "jumps_conditional": 28, "jumps_direct": 11, "returns": 1}`
- Mnemonic profile: mov:32, je:22, push:21, call:19, test:18, jmp:11, add:6, pop:6, sub:5, cmp:5, lea:5, xor:3
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0xeb8b52, 0x118d800, 0xded95b, 0xe4502c, 0xeb8d1a, 0xf36c88, 0xeb8d16

## Supported behavioral claims
A 165-instruction body over 541 retained bytes with 0 observed direct callers. Mnemonic profile: mov:32, je:22, push:21, call:19, test:18, jmp:11, add:6, pop:6, sub:5, cmp:5, lea:5, xor:3. Branch census: {"calls_direct": 17, "calls_indirect": 2, "jumps_conditional": 28, "jumps_direct": 11, "returns": 1}. Resolved callees (sample): 0xd95b (FUN_00ded95b), 0x6502c (FUN_00e4502c), 0x156c88 (FUN_00f36c88), 0xd98f8 (FUN_00eb98f8), 0xd97b8 (FUN_00eb97b8), 0xd98f8 (FUN_00eb98f8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8b0a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 165 instructions)
```asm
00eb8b0a push ebp
00eb8b0b mov ebp esp
00eb8b0d sub esp 0x10c
00eb8b13 mov eax dword ptr [0x123c034]
00eb8b18 xor eax ebp
00eb8b1a mov dword ptr [ebp - 4] eax
00eb8b1d mov ecx dword ptr [ebp + 8]
00eb8b20 push esi
00eb8b21 mov esi dword ptr [ebp + 0xc]
00eb8b24 cmp ecx 0xdeadbeef
00eb8b2a jne 0xeb8b52
00eb8b2c push esi
00eb8b2d lea eax [ebp - 0x108]
00eb8b33 push 0x118d800
00eb8b38 push eax
00eb8b39 call 0xded95b
00eb8b3e lea eax [ebp - 0x108]
00eb8b44 push eax
00eb8b45 call 0xe4502c
00eb8b4a add esp 0x10
00eb8b4d jmp 0xeb8d1a
00eb8b52 push ebx
00eb8b53 push edi
00eb8b54 call 0xf36c88
00eb8b59 mov ebx eax
00eb8b5b test ebx ebx
00eb8b5d je 0xeb8d16
00eb8b63 mov eax dword ptr [ebx + 0x478]
00eb8b69 movsx edi byte ptr [esi]
00eb8b6c add eax 0x28
00eb8b6f mov dword ptr [ebp - 0x10c] eax
00eb8b75 cmp edi 4
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
