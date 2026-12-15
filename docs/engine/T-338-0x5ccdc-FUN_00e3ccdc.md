# FUN_00e3ccdc (0x5ccdc)

- Ticket: T-338
- RVA: `0x5ccdc` / VA: `0xe3ccdc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 36 instructions
- Body SHA256: `659e97f5fce62ceb979d30ce1ee20971af5aba8addcf87f179e4f34b4caf8f9e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x5ccdc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ccdc.txt`

<!-- procedure-contracts: 0x5ccdc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x5bca0 (FUN_00e3bc85)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:8, mov:6, cmp:4, je:3, add:3, pop:3, xor:2, inc:2, lea:1, call:1, jl:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe3cd14, 0xe3cd14, 0x11335f8, 0xe3cd20, 0xe3ccef

## Supported behavioral claims
This body a 36-instruction body over 75 retained bytes with 1 observed direct callers. Mnemonic profile: push:8, mov:6, cmp:4, je:3, add:3, pop:3, xor:2, inc:2. Branch census: {"calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5bca0 (FUN_00e3bc85). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5ccdc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e3ccdc push ebp
00e3ccdd mov ebp esp
00e3ccdf push ecx
00e3cce0 push ebx
00e3cce1 push esi
00e3cce2 push edi
00e3cce3 xor edi edi
00e3cce5 lea esi [ecx + 4]
00e3cce8 xor eax eax
00e3ccea mov ebx edx
00e3ccec mov dword ptr [ebp - 4] eax
00e3ccef cmp dword ptr [esi - 4] 0
00e3ccf3 je 0xe3cd14
00e3ccf5 cmp dword ptr [esi + 4] 0
00e3ccf9 je 0xe3cd14
00e3ccfb push 4
00e3ccfd push esi
00e3ccfe push ebx
00e3ccff call dword ptr [0x11335f8]
00e3cd05 add esp 0xc
00e3cd08 add ebx 4
00e3cd0b inc edi
00e3cd0c cmp edi dword ptr [ebp + 8]
00e3cd0f je 0xe3cd20
00e3cd11 mov eax dword ptr [ebp - 4]
00e3cd14 inc eax
00e3cd15 add esi 0x24
00e3cd18 mov dword ptr [ebp - 4] eax
00e3cd1b cmp eax 8
00e3cd1e jl 0xe3ccef
00e3cd20 mov eax edi
00e3cd22 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
