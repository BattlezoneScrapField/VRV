# FUN_00f3c9ff (0x15c9ff)

- Ticket: T-336
- RVA: `0x15c9ff` / VA: `0xf3c9ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 337 bytes, decoded 337 bytes, 136 instructions
- Body SHA256: `7afa0817a910a9d9c0a7124f630f6fe6eb795ceb645ed111884aa49771d27aba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x15c9ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15c9ff.txt`

<!-- procedure-contracts: 0x15c9ff -->

## Observed static contract
- Direct callees observed: 0x15cbd9 (FUN_00f3cbd9), 0x32dd5e (FUN_0110dd5e), 0x32dd5e (FUN_0110dd5e)
- Direct callers observed (6 total): 0x133076 (FUN_00f13058), 0x1469a7 (FUN_00f2693b), 0x14a8d1 (FUN_00f2a8b3), 0x175996 (FUN_00f55976), 0x17c316 (FUN_00f5c2f8), 0x249a32 (FUN_010299f7)
- Branch census: `{"calls_direct": 3, "calls_indirect": 10, "jumps_conditional": 15, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:44, push:29, call:13, je:12, test:10, pop:8, lea:4, cmp:3, xor:2, jmp:2, add:2, sub:2
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0xf3cb14, 0xf3ca2a, 0xf3ca2d, 0xf3ca40, 0xf3ca53, 0xf3ca66, 0xf3ca79, 0xf3ca8c

## Supported behavioral claims
This body a 136-instruction body over 337 retained bytes with 6 observed direct callers. Mnemonic profile: mov:44, push:29, call:13, je:12, test:10, pop:8, lea:4, cmp:3. Branch census: {"calls_direct": 3, "calls_indirect": 10, "jumps_conditional": 15, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x15cbd9 (FUN_00f3cbd9), 0x32dd5e (FUN_0110dd5e), 0x32dd5e (FUN_0110dd5e). Direct callers (sample): 0x133076 (FUN_00f13058), 0x1469a7 (FUN_00f2693b), 0x14a8d1 (FUN_00f2a8b3), 0x175996 (FUN_00f55976), 0x17c316 (FUN_00f5c2f8), 0x249a32 (FUN_010299f7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15c9ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 136 instructions)
```asm
00f3c9ff push ebp
00f3ca00 mov ebp esp
00f3ca02 cmp byte ptr [ebp + 0xc] 0
00f3ca06 push esi
00f3ca07 push edi
00f3ca08 mov edi ecx
00f3ca0a je 0xf3cb14
00f3ca10 mov ecx dword ptr [edi + 0x1c28]
00f3ca16 push ebx
00f3ca17 xor ebx ebx
00f3ca19 test ecx ecx
00f3ca1b je 0xf3ca2a
00f3ca1d mov eax dword ptr [ecx]
00f3ca1f push ebx
00f3ca20 push dword ptr [ebp + 8]
00f3ca23 call dword ptr [eax + 0x24]
00f3ca26 mov esi eax
00f3ca28 jmp 0xf3ca2d
00f3ca2a mov esi dword ptr [ebp + 8]
00f3ca2d mov ecx dword ptr [edi + 0x1c68]
00f3ca33 test ecx ecx
00f3ca35 je 0xf3ca40
00f3ca37 mov eax dword ptr [ecx]
00f3ca39 push ebx
00f3ca3a push esi
00f3ca3b call dword ptr [eax + 0x24]
00f3ca3e mov esi eax
00f3ca40 mov ecx dword ptr [edi + 0x1c6c]
00f3ca46 test ecx ecx
00f3ca48 je 0xf3ca53
00f3ca4a mov eax dword ptr [ecx]
00f3ca4c push ebx
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
