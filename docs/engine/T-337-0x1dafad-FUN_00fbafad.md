# FUN_00fbafad (0x1dafad)

- Ticket: T-337
- RVA: `0x1dafad` / VA: `0xfbafad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 211 bytes, decoded 211 bytes, 70 instructions
- Body SHA256: `de848db315de5cec5abe496d6874b63d4b060428341bb04588366b9e3cc74e90`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dafad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dafad.txt`

<!-- procedure-contracts: 0x1dafad -->

## Observed static contract
- Direct callees observed: 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x72ea4 (free), 0x1e0315 (FUN_00fc0315)
- Direct callers observed (1 total): 0x1dd48f (FUN_00fbd482)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:21, mov:16, pop:9, call:6, lea:3, test:3, je:3, xor:2, imul:2, add:2, or:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x112490a, 0x123c034, 0xfbb014, 0xe07857, 0xe5366c, 0xe0c4d0, 0xfbb052, 0xf9c5d5

## Supported behavioral claims
This body a 70-instruction body over 211 retained bytes with 1 observed direct callers. Mnemonic profile: push:21, mov:16, pop:9, call:6, lea:3, test:3, je:3, xor:2. Branch census: {"calls_direct": 6, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x72ea4 (free), 0x1e0315 (FUN_00fc0315). Direct callers (sample): 0x1dd48f (FUN_00fbd482). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dafad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00fbafad push ebp
00fbafae mov ebp esp
00fbafb0 push -1
00fbafb2 push 0x112490a
00fbafb7 mov eax dword ptr fs:[0]
00fbafbd push eax
00fbafbe push ebx
00fbafbf push esi
00fbafc0 push edi
00fbafc1 mov eax dword ptr [0x123c034]
00fbafc6 xor eax ebp
00fbafc8 push eax
00fbafc9 lea eax [ebp - 0xc]
00fbafcc mov dword ptr fs:[0] eax
00fbafd2 mov edi ecx
00fbafd4 mov eax dword ptr [edi + 0x1f0]
00fbafda xor ebx ebx
00fbafdc test eax eax
00fbafde je 0xfbb014
00fbafe0 push 0xe07857
00fbafe5 lea esi [eax - 0x10]
00fbafe8 mov dword ptr [ebp - 4] ebx
00fbafeb push dword ptr [esi]
00fbafed push 0x3e010
00fbaff2 push eax
00fbaff3 call 0xe5366c
00fbaff8 imul eax dword ptr [esi] 0x3e010
00fbaffe add eax 0x10
00fbb001 push eax
00fbb002 push esi
00fbb003 call 0xe0c4d0
00fbb008 or dword ptr [ebp - 4] 0xffffffff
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
