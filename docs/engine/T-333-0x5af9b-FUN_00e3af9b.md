# FUN_00e3af9b (0x5af9b)

- Ticket: T-333
- RVA: `0x5af9b` / VA: `0xe3af9b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 273 bytes, decoded 273 bytes, 103 instructions
- Body SHA256: `888bab1daae14e4735fc96bd9585583e6af10480caad7aff1ded08befcc3a2a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5af9b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5af9b.txt`

<!-- procedure-contracts: 0x5af9b -->

## Observed static contract
- Direct callees observed: 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e), 0x5b0ac (FUN_00e3b0ac), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x5af8b (FUN_00e3af62), 0x333d9e (FUN_01113c69), 0x338981 (FUN_011188e0)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:58, push:9, cmp:8, je:5, pop:5, call:4, jne:3, jmp:3, xor:2, sub:1, add:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xdeb9f9, 0xe3aff7, 0xe3aff7, 0xe3b03b, 0xe3afea, 0xe3b024, 0xe3b068

## Supported behavioral claims
This body a 103-instruction body over 273 retained bytes with 3 observed direct callers. Mnemonic profile: mov:58, push:9, cmp:8, je:5, pop:5, call:4, jne:3, jmp:3. Branch census: {"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e), 0x5b0ac (FUN_00e3b0ac), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x5af8b (FUN_00e3af62), 0x333d9e (FUN_01113c69), 0x338981 (FUN_011188e0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5af9b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 103 instructions)
```asm
00e3af9b push ebp
00e3af9c mov ebp esp
00e3af9e sub esp 0xc
00e3afa1 mov eax dword ptr [0x123c034]
00e3afa6 xor eax ebp
00e3afa8 mov dword ptr [ebp - 4] eax
00e3afab mov eax dword ptr [ebp + 8]
00e3afae push ebx
00e3afaf push esi
00e3afb0 push edi
00e3afb1 mov edi dword ptr [ebp + 0xc]
00e3afb4 push 4
00e3afb6 push edi
00e3afb7 push 0x811c9dc5
00e3afbc mov dword ptr [ebp - 8] ecx
00e3afbf mov dword ptr [ebp - 0xc] eax
00e3afc2 call 0xdeb9f9
00e3afc7 mov ecx dword ptr [ebp - 8]
00e3afca mov ebx eax
00e3afcc add esp 0xc
00e3afcf and ebx dword ptr [ecx + 0x18]
00e3afd2 mov eax dword ptr [ecx + 0xc]
00e3afd5 mov esi dword ptr [ecx + 4]
00e3afd8 cmp esi dword ptr [eax + ebx*8]
00e3afdb je 0xe3aff7
00e3afdd mov esi dword ptr [eax + ebx*8 + 4]
00e3afe1 mov esi dword ptr [esi]
00e3afe3 cmp esi dword ptr [eax + ebx*8]
00e3afe6 je 0xe3aff7
00e3afe8 mov edx dword ptr [edi]
00e3afea mov esi dword ptr [esi + 4]
00e3afed cmp edx dword ptr [esi + 8]
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
