# FUN_00f3cde4 (0x15cde4)

- Ticket: T-335
- RVA: `0x15cde4` / VA: `0xf3cde4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 35 instructions
- Body SHA256: `493f09fc24b6f5b4981435270090b4d5035fbda37040ff5e5106d2b620eb3b20`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x15cde4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15cde4.txt`

<!-- procedure-contracts: 0x15cde4 -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (42 total): 0x1311a3 (unnamed), 0x1311af (unnamed), 0x196ef4 (unnamed), 0x196efe (unnamed), 0x196f0b (unnamed), 0x196f18 (unnamed), 0x196f25 (unnamed), 0x196f32 (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, add:4, cmp:3, xor:2, je:2, call:2, pop:2, imul:1, jmp:1, jne:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123c034, 0xf3ce0b, 0xf3ce0f, 0xf3ce04, 0xf3ce28, 0x11335fc, 0xe52e4c

## Supported behavioral claims
This body a 35-instruction body over 82 retained bytes with 42 observed direct callers. Mnemonic profile: push:7, mov:6, add:4, cmp:3, xor:2, je:2, call:2, pop:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1311a3 (unnamed), 0x1311af (unnamed), 0x196ef4 (unnamed), 0x196efe (unnamed), 0x196f0b (unnamed), 0x196f18 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15cde4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00f3cde4 push ebp
00f3cde5 mov ebp esp
00f3cde7 push ecx
00f3cde8 mov eax dword ptr [0x123c034]
00f3cded xor eax ebp
00f3cdef mov dword ptr [ebp - 4] eax
00f3cdf2 push esi
00f3cdf3 push edi
00f3cdf4 imul edi ecx 0xc
00f3cdf7 add edi 0x1573e78
00f3cdfd mov esi dword ptr [edi + 4]
00f3ce00 mov ecx dword ptr [edi]
00f3ce02 jmp 0xf3ce0b
00f3ce04 cmp dword ptr [ecx] edx
00f3ce06 je 0xf3ce0f
00f3ce08 add ecx 4
00f3ce0b cmp ecx esi
00f3ce0d jne 0xf3ce04
00f3ce0f cmp ecx esi
00f3ce11 je 0xf3ce28
00f3ce13 lea eax [ecx + 4]
00f3ce16 sub esi eax
00f3ce18 push esi
00f3ce19 push eax
00f3ce1a push ecx
00f3ce1b call dword ptr [0x11335fc]
00f3ce21 add esp 0xc
00f3ce24 add dword ptr [edi + 4] -4
00f3ce28 mov ecx dword ptr [ebp - 4]
00f3ce2b pop edi
00f3ce2c xor ecx ebp
00f3ce2e pop esi
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
