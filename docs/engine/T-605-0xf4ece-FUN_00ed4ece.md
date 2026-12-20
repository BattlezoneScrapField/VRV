# FUN_00ed4ece (0xf4ece)

- Ticket: T-605
- RVA: `0xf4ece` / VA: `0xed4ece`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 61 instructions
- Body SHA256: `4cdd214919258edfeeb3e53bd8508eef56cffc173088c8b3ca6ed1d3ac97cdac`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf4ece.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf4ece.txt`

<!-- procedure-contracts: 0xf4ece -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (6 total): 0xee456 (FUN_00ece436), 0xf405c (FUN_00ed3fe0), 0xf41af (FUN_00ed4174), 0xf5f22 (FUN_00ed5ee3), 0xf61ee (FUN_00ed6148), 0xf62ce (FUN_00ed62ab)
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:13, test:5, call:5, xor:4, je:3, pop:3, jmp:2, jne:2, lea:1, jns:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0xed4eeb, 0xed4f42, 0x1191a5c, 0x119156c, 0x1191544, 0x110d6a8, 0xed4f74

## Supported behavioral claims
A 61-instruction body over 182 retained bytes with 6 observed direct callers. Mnemonic profile: mov:17, push:13, test:5, call:5, xor:4, je:3, pop:3, jmp:2, jne:2, lea:1, jns:1, add:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xee456 (FUN_00ece436), 0xf405c (FUN_00ed3fe0), 0xf41af (FUN_00ed4174), 0xf5f22 (FUN_00ed5ee3), 0xf61ee (FUN_00ed6148), 0xf62ce (FUN_00ed62ab). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf4ece; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00ed4ece push ebp
00ed4ecf mov ebp esp
00ed4ed1 push ecx
00ed4ed2 push ecx
00ed4ed3 mov eax dword ptr [0x123c034]
00ed4ed8 xor eax ebp
00ed4eda mov dword ptr [ebp - 4] eax
00ed4edd push esi
00ed4ede mov esi dword ptr [ebp + 8]
00ed4ee1 push edi
00ed4ee2 mov edi ecx
00ed4ee4 test esi esi
00ed4ee6 je 0xed4eeb
00ed4ee8 mov byte ptr [esi] 0
00ed4eeb mov eax dword ptr [edi]
00ed4eed lea ecx [ebp - 8]
00ed4ef0 push ecx
00ed4ef1 push edi
00ed4ef2 call dword ptr [eax + 0x24]
00ed4ef5 test eax eax
00ed4ef7 jns 0xed4f42
00ed4ef9 push eax
00ed4efa push 0x1191a5c
00ed4eff push 0xb642054
00ed4f04 mov dword ptr [0xb642060] 0x119156c
00ed4f0e mov dword ptr [0xb642058] 0x1191544
00ed4f18 mov dword ptr [0xb64205c] 0x350
00ed4f22 mov dword ptr [0xb642064] 1
00ed4f2c mov byte ptr [0xb642069] 1
00ed4f33 call 0x110d6a8
00ed4f38 add esp 0xc
00ed4f3b mov eax 0x80004005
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
