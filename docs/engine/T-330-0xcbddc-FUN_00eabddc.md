# FUN_00eabddc (0xcbddc)

- Ticket: T-330
- RVA: `0xcbddc` / VA: `0xeabddc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 647 bytes, decoded 647 bytes, 153 instructions
- Body SHA256: `cf3dbf56c7512613936ec6cd2705e88f8bff42202a9384d5736f5ea896a50181`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xcbddc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbddc.txt`

<!-- procedure-contracts: 0xcbddc -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x15699b (FUN_00f3699b), 0x271d6b (FUN_01051d6b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xae8bb (FUN_00e8e66f)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 10, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:29, mulss:19, movss:16, push:12, and:7, subss:7, movaps:7, jmp:6, test:5, addss:5, jne:4, call:4
- SSE/FPU mnemonics: addss, comiss, maxss, minss, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0xeabe45, 0x118b5b8, 0x118b598, 0x118b568, 0x110d6a8, 0xeac055, 0xeabe58

## Supported behavioral claims
This body a 153-instruction body over 647 retained bytes with 1 observed direct callers. Mnemonic profile: mov:29, mulss:19, movss:16, push:12, and:7, subss:7, movaps:7, jmp:6. Branch census: {"calls_direct": 4, "jumps_conditional": 10, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x15699b (FUN_00f3699b), 0x271d6b (FUN_01051d6b), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xae8bb (FUN_00e8e66f). SSE/FPU mnemonics: addss, comiss, maxss, minss, movss, mulss, subss. These are static observations from the retained linear decode of 0xcbddc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 153 instructions)
```asm
00eabddc push ebp
00eabddd mov ebp esp
00eabddf sub esp 0x10
00eabde2 mov eax dword ptr [0x123c034]
00eabde7 xor eax ebp
00eabde9 mov dword ptr [ebp - 4] eax
00eabdec push esi
00eabded push edi
00eabdee mov edi ecx
00eabdf0 mov esi dword ptr [edi + 0x14]
00eabdf3 test esi esi
00eabdf5 jne 0xeabe45
00eabdf7 push edi
00eabdf8 push 0x118b5b8
00eabdfd push 0xb642054
00eabe02 mov dword ptr [0xb642060] 0x118b598
00eabe0c mov dword ptr [0xb642058] 0x118b568
00eabe16 mov dword ptr [0xb64205c] 0x2a
00eabe20 mov dword ptr [0xb642064] 2
00eabe2a mov byte ptr [0xb642069] 1
00eabe31 call 0x110d6a8
00eabe36 add esp 0xc
00eabe39 mov dword ptr [edi + 0x18] 1
00eabe40 jmp 0xeac055
00eabe45 cmp dword ptr [esi + 0x458] 3
00eabe4c jne 0xeabe58
00eabe4e mov ecx esi
00eabe50 call 0xf3699b
00eabe55 mov esi dword ptr [edi + 0x14]
00eabe58 cmp dword ptr [esi + 0x440] 0
00eabe5f je 0xeabe39
00eabe61 mov eax dword ptr [esi + 0x2e8]
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
