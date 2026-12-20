# FUN_00f3cc6c (0x15cc6c)

- Ticket: T-606
- RVA: `0x15cc6c` / VA: `0xf3cc6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 123 bytes, decoded 123 bytes, 35 instructions
- Body SHA256: `e63599ec0fad21aadb699d8650758033ce7751043337b0c901faf66454588b37`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x15cc6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15cc6c.txt`

<!-- procedure-contracts: 0x15cc6c -->

## Observed static contract
- Direct callees observed: 0x1f2733 (FUN_00fd2733), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (45 total): 0x1e490 (FUN_00dfe460), 0x2085e (FUN_00e00843), 0x2086e (FUN_00e00843), 0x2087e (FUN_00e00843), 0x20902 (FUN_00e00843), 0xa3178 (FUN_00e83170), 0xa6813 (FUN_00e86773), 0xac69d (FUN_00e8c68a)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:12, push:5, test:3, call:3, jmp:3, xor:2, jne:2, pop:2, je:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf3cc82, 0xfd2733, 0xf3cc8b, 0x123dc5d, 0xf3cc93, 0xf3cce4, 0xf3cce2, 0x119fc50

## Supported behavioral claims
A 35-instruction body over 123 retained bytes with 45 observed direct callers. Mnemonic profile: mov:12, push:5, test:3, call:3, jmp:3, xor:2, jne:2, pop:2, je:1, add:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1f2733 (FUN_00fd2733), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1e490 (FUN_00dfe460), 0x2085e (FUN_00e00843), 0x2086e (FUN_00e00843), 0x2087e (FUN_00e00843), 0x20902 (FUN_00e00843), 0xa3178 (FUN_00e83170). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15cc6c; no runtime behavior is claimed.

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
00f3cc6c push esi
00f3cc6d push edi
00f3cc6e mov edi ecx
00f3cc70 test edi edi
00f3cc72 je 0xf3cc82
00f3cc74 mov edx 0xf153e306
00f3cc79 call 0xfd2733
00f3cc7e mov esi eax
00f3cc80 jmp 0xf3cc8b
00f3cc82 mov byte ptr [0x123dc5d] 1
00f3cc89 xor esi esi
00f3cc8b test esi esi
00f3cc8d jne 0xf3cc93
00f3cc8f xor eax eax
00f3cc91 jmp 0xf3cce4
00f3cc93 mov eax dword ptr [esi]
00f3cc95 mov ecx esi
00f3cc97 call dword ptr [eax + 0x10]
00f3cc9a test al al
00f3cc9c jne 0xf3cce2
00f3cc9e push edi
00f3cc9f push 0x119fc50
00f3cca4 push 0xb642054
00f3cca9 mov dword ptr [0xb642060] 0x119fc30
00f3ccb3 mov dword ptr [0xb642058] 0x119fc00
00f3ccbd mov dword ptr [0xb64205c] 0x8e4
00f3ccc7 mov dword ptr [0xb642064] 1
00f3ccd1 mov byte ptr [0xb642069] 1
00f3ccd8 call 0x110d6a8
00f3ccdd add esp 0xc
00f3cce0 jmp 0xf3cc8f
00f3cce2 mov eax esi
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
