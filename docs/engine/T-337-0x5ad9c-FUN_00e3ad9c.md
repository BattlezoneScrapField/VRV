# FUN_00e3ad9c (0x5ad9c)

- Ticket: T-337
- RVA: `0x5ad9c` / VA: `0xe3ad9c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 54 instructions
- Body SHA256: `32b3027c6d49ea537cc656d80c225ed5b85994f003fb06076b71abf14afdf341`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x5ad9c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ad9c.txt`

<!-- procedure-contracts: 0x5ad9c -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x32f97b (FUN_0110f94e)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:15, push:6, je:6, test:6, and:6, jmp:3, pop:3, add:2, call:2, cmp:1, xor:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe3ada9, 0xe3adab, 0xe3ae1f, 0xe3ae13, 0xe3add1, 0xe3add4, 0xe3ade3, 0xe3ade6

## Supported behavioral claims
This body a 54-instruction body over 133 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:6, je:6, test:6, and:6, jmp:3, pop:3, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x32f97b (FUN_0110f94e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5ad9c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00e3ad9c push esi
00e3ad9d mov esi ecx
00e3ad9f cmp byte ptr [esi] 0
00e3ada2 je 0xe3ada9
00e3ada4 mov eax dword ptr [esi + 0xc]
00e3ada7 jmp 0xe3adab
00e3ada9 xor eax eax
00e3adab test eax eax
00e3adad je 0xe3ae1f
00e3adaf mov eax dword ptr [esi + 4]
00e3adb2 test eax eax
00e3adb4 je 0xe3ae13
00e3adb6 push ebx
00e3adb7 push edi
00e3adb8 mov ebx dword ptr [eax + 8]
00e3adbb mov edi dword ptr [eax]
00e3adbd mov eax dword ptr [esi + 0x10]
00e3adc0 add eax edi
00e3adc2 mov edx dword ptr [eax + 4]
00e3adc5 mov ecx dword ptr [eax + 8]
00e3adc8 test edx edx
00e3adca je 0xe3add1
00e3adcc mov dword ptr [edx + 8] ecx
00e3adcf jmp 0xe3add4
00e3add1 mov dword ptr [esi + 4] ecx
00e3add4 mov edx dword ptr [eax + 8]
00e3add7 mov ecx dword ptr [eax + 4]
00e3adda test edx edx
00e3addc je 0xe3ade3
00e3adde mov dword ptr [edx + 4] ecx
00e3ade1 jmp 0xe3ade6
00e3ade3 mov dword ptr [esi + 8] ecx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
