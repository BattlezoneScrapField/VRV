# FUN_00f61dac (0x181dac)

- Ticket: T-329
- RVA: `0x181dac` / VA: `0xf61dac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 43 instructions
- Body SHA256: `acd61d4830436452a2d6fcbbb1f800086c826803d83b2ea10e43fa112dafa8de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x181dac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x181dac.txt`

<!-- procedure-contracts: 0x181dac -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (4 total): 0x20c8d (unnamed), 0x20ca5 (unnamed), 0x1826bf (FUN_00f626b3), 0x1826d7 (FUN_00f626b3)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:10, mov:10, pop:5, add:4, test:3, js:2, shl:2, rep movsd:2, jns:1, call:1, lea:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf61dd6, 0x1248650, 0xe5458d, 0xf61def, 0xf61e07

## Supported behavioral claims
This body a 43-instruction body over 101 retained bytes with 4 observed direct callers. Mnemonic profile: push:10, mov:10, pop:5, add:4, test:3, js:2, shl:2, rep movsd:2. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): 0x20c8d (unnamed), 0x20ca5 (unnamed), 0x1826bf (FUN_00f626b3), 0x1826d7 (FUN_00f626b3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x181dac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00f61dac push ebp
00f61dad mov ebp esp
00f61daf push ecx
00f61db0 push ebx
00f61db1 mov ebx dword ptr [ebp + 8]
00f61db4 mov edx ecx
00f61db6 mov dword ptr [ebp - 4] edx
00f61db9 push esi
00f61dba push edi
00f61dbb test ebx ebx
00f61dbd jns 0xf61dd6
00f61dbf push 0xc0
00f61dc4 push 0
00f61dc6 push 0x1248650
00f61dcb call 0xe5458d
00f61dd0 mov edx dword ptr [ebp - 4]
00f61dd3 add esp 0xc
00f61dd6 mov eax dword ptr [edx + 4]
00f61dd9 test eax eax
00f61ddb js 0xf61def
00f61ddd shl eax 6
00f61de0 lea edi [edx + 8]
00f61de3 push 0x10
00f61de5 add edi eax
00f61de7 mov esi 0x126d940
00f61dec pop ecx
00f61ded rep movsd dword ptr es:[edi] dword ptr [esi]
00f61def test ebx ebx
00f61df1 js 0xf61e07
00f61df3 mov esi ebx
00f61df5 mov edi 0x126d940
00f61dfa shl esi 6
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
