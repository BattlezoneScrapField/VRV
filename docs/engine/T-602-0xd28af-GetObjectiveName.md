# GetObjectiveName (0xd28af)

- Ticket: T-602
- RVA: `0xd28af` / VA: `0xeb28af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 27 instructions
- Body SHA256: `6d007299eedd949810253bc2b946bd355fecff3decfd895ab99cc868880f102b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd28af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd28af.txt`

<!-- procedure-contracts: 0xd28af -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:5, call:3, pop:3, add:2, test:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe5458d, 0xf36c88, 0xeb28e7, 0x1133958

## Supported behavioral claims
A 27-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:5, call:3, pop:3, add:2, test:1, je:1, lea:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd28af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb28af push ebp
00eb28b0 mov ebp esp
00eb28b2 push esi
00eb28b3 push edi
00eb28b4 mov edi 0x100
00eb28b9 mov esi 0xb6d9a18
00eb28be push edi
00eb28bf push 0
00eb28c1 push esi
00eb28c2 call 0xe5458d
00eb28c7 mov ecx dword ptr [ebp + 8]
00eb28ca add esp 0xc
00eb28cd call 0xf36c88
00eb28d2 test eax eax
00eb28d4 je 0xeb28e7
00eb28d6 push -1
00eb28d8 lea ecx [eax + 4]
00eb28db push ecx
00eb28dc push edi
00eb28dd push esi
00eb28de call dword ptr [0x1133958]
00eb28e4 add esp 0x10
00eb28e7 pop edi
00eb28e8 mov eax esi
00eb28ea pop esi
00eb28eb pop ebp
00eb28ec ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
