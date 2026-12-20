# AddMaxScrap (0xd3062)

- Ticket: T-604
- RVA: `0xd3062` / VA: `0xeb3062`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 18 instructions
- Body SHA256: `12c7352ac004fa3d85dd33efe1cd8bc00d530dc5e940ec6503cb1494604fa6b3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3062.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3062.txt`

<!-- procedure-contracts: 0xd3062 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, cmp:2, push:1, ja:1, jmp:1, xor:1, test:1, je:1, add:1, jle:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb3076, 0xeb3078, 0xeb308b, 0xeb308b

## Supported behavioral claims
A 18-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, cmp:2, push:1, ja:1, jmp:1, xor:1, test:1, je:1, add:1, jle:1, pop:1, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3062; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eb3062 push ebp
00eb3063 mov ebp esp
00eb3065 mov ecx dword ptr [ebp + 8]
00eb3068 cmp ecx 0xf
00eb306b ja 0xeb3076
00eb306d mov ecx dword ptr [ecx*4 + 0x126d940]
00eb3074 jmp 0xeb3078
00eb3076 xor ecx ecx
00eb3078 test ecx ecx
00eb307a je 0xeb308b
00eb307c mov eax dword ptr [ebp + 0xc]
00eb307f add dword ptr [ecx + 4] eax
00eb3082 mov eax dword ptr [ecx + 4]
00eb3085 cmp dword ptr [ecx] eax
00eb3087 jle 0xeb308b
00eb3089 mov dword ptr [ecx] eax
00eb308b pop ebp
00eb308c ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
