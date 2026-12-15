# FUN_00fad6b2 (0x1cd6b2)

- Ticket: T-331
- RVA: `0x1cd6b2` / VA: `0xfad6b2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 120 bytes, decoded 120 bytes, 40 instructions
- Body SHA256: `a085fe72ea8a5bfb33c2804cb30855226c0f5410ecb6b8912871fc8f480dcff3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cd6b2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cd6b2.txt`

<!-- procedure-contracts: 0x1cd6b2 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2)
- Direct callers observed (1 total): 0x1cd459 (FUN_00face1e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:8, pop:5, call:4, cmp:3, je:3, jne:1, test:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x110dd81, 0xfad724, 0xfad6df, 0xfad724, 0x11afac4, 0x1106e78, 0xfad720, 0x11006c3

## Supported behavioral claims
This body a 40-instruction body over 120 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:8, pop:5, call:4, cmp:3, je:3, jne:1, test:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2). Direct callers (sample): 0x1cd459 (FUN_00face1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cd6b2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fad6b2 push ecx
00fad6b3 push esi
00fad6b4 push edi
00fad6b5 mov esi edx
00fad6b7 push 0
00fad6b9 push 0x1261888
00fad6be mov edi dword ptr [esi + 0x98]
00fad6c4 call 0x110dd81
00fad6c9 pop ecx
00fad6ca pop ecx
00fad6cb cmp edi eax
00fad6cd je 0xfad724
00fad6cf cmp dword ptr [0xb6d8e24] edi
00fad6d5 jne 0xfad6df
00fad6d7 cmp esi dword ptr [0xb6d8e20]
00fad6dd je 0xfad724
00fad6df push 0
00fad6e1 push 0x11afac4
00fad6e6 mov dword ptr [0xb6d8e24] edi
00fad6ec mov dword ptr [0xb6d8e20] esi
00fad6f2 call 0x1106e78
00fad6f7 mov esi eax
00fad6f9 test esi esi
00fad6fb je 0xfad720
00fad6fd mov ecx esi
00fad6ff call 0x11006c3
00fad704 push 0
00fad706 mov ecx esi
00fad708 call 0x11007a2
00fad70d mov eax dword ptr [0x12a8e18]
00fad712 mov dword ptr [0xb673b20] esi
00fad718 mov eax dword ptr [eax + 0x78]
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
