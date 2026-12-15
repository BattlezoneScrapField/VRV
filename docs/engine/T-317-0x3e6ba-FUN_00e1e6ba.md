# FUN_00e1e6ba (0x3e6ba)

- Ticket: T-317
- RVA: `0x3e6ba` / VA: `0xe1e6ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 41 instructions
- Body SHA256: `481b55b622627efc73d1f7ca7a5eaddbb8945e0b416db228744324bedfb7604c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x3e6ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e6ba.txt`

<!-- procedure-contracts: 0x3e6ba -->

## Observed static contract
- Direct callees observed: 0xc1c1 (FUN_00dec1c1), 0x72e4c (__security_check_cookie)
- Direct callers observed (6 total): 0x254089 (FUN_01034035), 0x25649d (FUN_010362c8), 0x25652e (FUN_010362c8), 0x2568c5 (FUN_01036706), 0x2573be (FUN_0103705a), 0x25d607 (FUN_0103d431)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:17, push:3, xor:3, test:3, je:3, lea:2, call:2, dec:2, sub:1, add:1, and:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0xdec1c1, 0xe1e703, 0xe1e703, 0xe1e703, 0xe52e4c

## Supported behavioral claims
This body a 41-instruction body over 98 retained bytes with 6 observed direct callers. Mnemonic profile: mov:17, push:3, xor:3, test:3, je:3, lea:2, call:2, dec:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xc1c1 (FUN_00dec1c1), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x254089 (FUN_01034035), 0x25649d (FUN_010362c8), 0x25652e (FUN_010362c8), 0x2568c5 (FUN_01036706), 0x2573be (FUN_0103705a), 0x25d607 (FUN_0103d431). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3e6ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00e1e6ba push ebp
00e1e6bb mov ebp esp
00e1e6bd sub esp 0x1c
00e1e6c0 mov eax dword ptr [0x123c034]
00e1e6c5 xor eax ebp
00e1e6c7 mov dword ptr [ebp - 4] eax
00e1e6ca mov eax dword ptr [ecx + 0x10]
00e1e6cd add eax dword ptr [ecx + 0xc]
00e1e6d0 mov dword ptr [ebp - 0x14] eax
00e1e6d3 mov eax dword ptr [ecx]
00e1e6d5 lea ecx [ebp - 0x10]
00e1e6d8 push esi
00e1e6d9 mov dword ptr [ebp - 0x1c] eax
00e1e6dc xor esi esi
00e1e6de lea eax [ebp - 0x1c]
00e1e6e1 mov dword ptr [ebp - 0x18] esi
00e1e6e4 push eax
00e1e6e5 call 0xdec1c1
00e1e6ea mov edx dword ptr [ebp - 8]
00e1e6ed mov eax dword ptr [ebp - 0x10]
00e1e6f0 dec edx
00e1e6f1 test eax eax
00e1e6f3 je 0xe1e703
00e1e6f5 mov eax dword ptr [eax]
00e1e6f7 test eax eax
00e1e6f9 je 0xe1e703
00e1e6fb mov eax dword ptr [eax]
00e1e6fd test eax eax
00e1e6ff je 0xe1e703
00e1e701 mov esi dword ptr [eax]
00e1e703 mov ecx dword ptr [esi + 8]
00e1e706 mov eax dword ptr [esi + 4]
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
