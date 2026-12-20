# GetHandle (0xda7c2)

- Ticket: T-605
- RVA: `0xda7c2` / VA: `0xeba7c2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 51 instructions
- Body SHA256: `080be8f5e7c1bf49773ee6ef902946ea690331eef5ff38e3bf0d7e1e87e54139`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda7c2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda7c2.txt`

<!-- procedure-contracts: 0xda7c2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xaf577 (FUN_00e8f338)
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:15, cmp:5, jne:5, pop:5, push:4, je:4, test:4, xor:2, add:2, ret:2, jmp:1, sbb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeba81b, 0xeba806, 0xeba802, 0xeba806, 0xeba7e6, 0xeba80b, 0xeba819, 0xeba7dd

## Supported behavioral claims
A 51-instruction body over 115 retained bytes with 1 observed direct caller. Mnemonic profile: mov:15, cmp:5, jne:5, pop:5, push:4, je:4, test:4, xor:2, add:2, ret:2, jmp:1, sbb:1. Branch census: {"jumps_conditional": 9, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xaf577 (FUN_00e8f338). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda7c2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00eba7c2 push ebp
00eba7c3 mov ebp esp
00eba7c5 mov ecx dword ptr [0x126d8c4]
00eba7cb xor edx edx
00eba7cd push esi
00eba7ce mov eax dword ptr [ecx + 4]
00eba7d1 mov esi dword ptr [ecx + 0xc]
00eba7d4 mov ecx dword ptr [eax + 0xc]
00eba7d7 cmp ecx esi
00eba7d9 je 0xeba81b
00eba7db push ebx
00eba7dc push edi
00eba7dd mov edi dword ptr [ebp + 8]
00eba7e0 mov ecx dword ptr [ecx + 0x480]
00eba7e6 mov bl byte ptr [ecx]
00eba7e8 cmp bl byte ptr [edi]
00eba7ea jne 0xeba806
00eba7ec test bl bl
00eba7ee je 0xeba802
00eba7f0 mov bl byte ptr [ecx + 1]
00eba7f3 cmp bl byte ptr [edi + 1]
00eba7f6 jne 0xeba806
00eba7f8 add ecx 2
00eba7fb add edi 2
00eba7fe test bl bl
00eba800 jne 0xeba7e6
00eba802 mov ecx edx
00eba804 jmp 0xeba80b
00eba806 sbb ecx ecx
00eba808 or ecx 1
00eba80b test ecx ecx
00eba80d je 0xeba819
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
