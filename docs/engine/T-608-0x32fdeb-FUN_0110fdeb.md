# FUN_0110fdeb (0x32fdeb)

- Ticket: T-608
- RVA: `0x32fdeb` / VA: `0x110fdeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 240 bytes, decoded 240 bytes, 80 instructions
- Body SHA256: `7ae840036bf0c27e0da0ca2c76543ee11a755ecec2457c19c3cc936202bd3664`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x32fdeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32fdeb.txt`

<!-- procedure-contracts: 0x32fdeb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (12 total): 0x1d18c0 (FUN_00fb17ad), 0x1d1aa7 (FUN_00fb17ad), 0x1ee063 (FUN_00fcdf7f), 0x1ee1a5 (FUN_00fce0b3), 0x1ef983 (FUN_00fcf93e), 0x1ef9fe (FUN_00fcf9b8), 0x1f00e3 (FUN_00fd005c), 0x1f0218 (FUN_00fd013f)
- Branch census: `{"jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:22, xor:12, movzx:10, shr:8, sub:6, push:4, pop:4, test:3, je:3, jne:3, inc:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x110fe25, 0x1182fc0, 0x110fe0d, 0x110feb8, 0x11827c0, 0x11843c0, 0x11833c0, 0x1182bc0

## Supported behavioral claims
A 80-instruction body over 240 retained bytes with 12 observed direct callers. Mnemonic profile: mov:22, xor:12, movzx:10, shr:8, sub:6, push:4, pop:4, test:3, je:3, jne:3, inc:2, and:1. Branch census: {"jumps_conditional": 6, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1d18c0 (FUN_00fb17ad), 0x1d1aa7 (FUN_00fb17ad), 0x1ee063 (FUN_00fcdf7f), 0x1ee1a5 (FUN_00fce0b3), 0x1ef983 (FUN_00fcf93e), 0x1ef9fe (FUN_00fcf9b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x32fdeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
0110fdeb push ebp
0110fdec mov ebp esp
0110fdee push ebx
0110fdef mov ebx dword ptr [ebp + 8]
0110fdf2 push esi
0110fdf3 push edi
0110fdf4 mov esi ebx
0110fdf6 mov edi edx
0110fdf8 mov edx dword ptr [ecx]
0110fdfa mov ecx dword ptr [ebp + 0xc]
0110fdfd sub esi ecx
0110fdff and esi 0xfffffff8
0110fe02 sub ebx esi
0110fe04 sub ebx ecx
0110fe06 mov dword ptr [ebp + 8] ebx
0110fe09 test ecx ecx
0110fe0b je 0x110fe25
0110fe0d movzx eax byte ptr [edi]
0110fe10 xor eax edx
0110fe12 shr edx 8
0110fe15 movzx eax al
0110fe18 xor edx dword ptr [eax*4 + 0x1182fc0]
0110fe1f inc edi
0110fe20 sub ecx 1
0110fe23 jne 0x110fe0d
0110fe25 shr esi 3
0110fe28 test esi esi
0110fe2a je 0x110feb8
0110fe30 xor edx dword ptr [edi]
0110fe32 mov eax edx
0110fe34 mov dword ptr [ebp + 0xc] edx
0110fe37 shr eax 8
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
