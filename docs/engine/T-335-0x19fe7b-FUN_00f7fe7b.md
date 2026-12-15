# FUN_00f7fe7b (0x19fe7b)

- Ticket: T-335
- RVA: `0x19fe7b` / VA: `0xf7fe7b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 196 bytes, decoded 196 bytes, 56 instructions
- Body SHA256: `0593191990468f381b9e116e684c37e48520f78e745cb085e5744a64535b80b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x19fe7b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19fe7b.txt`

<!-- procedure-contracts: 0x19fe7b -->

## Observed static contract
- Direct callees observed: 0x19ef7b (FUN_00f7ef7b), 0x3339b4 (FUN_011139b4), 0x196e5f (FUN_00f76e5f), 0x19d438 (FUN_00f7d438), 0x19ec97 (FUN_00f7ec97), 0x14ef5c (FUN_00f2ef5c), 0x1ca09 (FUN_00dfca09), 0x19fd01 (FUN_00f7fd01)
- Direct callers observed (2 total): 0x196979 (FUN_00f768c1), 0x19fd91 (FUN_00f7fd01)
- Branch census: `{"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, call:12, push:8, cmp:5, je:5, test:2, movss:2, pop:2, and:1, jg:1, jns:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0xf7ff3b, 0xf7ef7b, 0xf7ff03, 0x124a284, 0x11139b4, 0xf7ff03, 0xf7ff03, 0xf7ff03

## Supported behavioral claims
This body a 56-instruction body over 196 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, call:12, push:8, cmp:5, je:5, test:2, movss:2, pop:2. Branch census: {"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x19ef7b (FUN_00f7ef7b), 0x3339b4 (FUN_011139b4), 0x196e5f (FUN_00f76e5f), 0x19d438 (FUN_00f7d438), 0x19ec97 (FUN_00f7ec97), 0x14ef5c (FUN_00f2ef5c). Direct callers (sample): 0x196979 (FUN_00f768c1), 0x19fd91 (FUN_00f7fd01). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x19fe7b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00f7fe7b push ebp
00f7fe7c mov ebp esp
00f7fe7e and esp 0xfffffff8
00f7fe81 cmp dword ptr [0x126d8c8] 0
00f7fe88 je 0xf7ff3b
00f7fe8e call 0xf7ef7b
00f7fe93 cmp dword ptr [0x128773c] 0
00f7fe9a jg 0xf7ff03
00f7fe9c mov ecx 0x124a284
00f7fea1 call 0x11139b4
00f7fea6 test eax eax
00f7fea8 jns 0xf7ff03
00f7feaa mov eax dword ptr [0x126ed70]
00f7feaf cmp eax 0x17
00f7feb2 je 0xf7ff03
00f7feb4 cmp eax 0x18
00f7feb7 je 0xf7ff03
00f7feb9 cmp eax 0x1a
00f7febc je 0xf7ff03
00f7febe call 0xf76e5f
00f7fec3 mov ecx dword ptr [0x127027c]
00f7fec9 push 1
00f7fecb mov eax dword ptr [ecx]
00f7fecd call dword ptr [eax + 0x38]
00f7fed0 mov ecx dword ptr [0x127024c]
00f7fed6 push 1
00f7fed8 mov eax dword ptr [ecx]
00f7feda call dword ptr [eax + 0x34]
00f7fedd mov ecx dword ptr [0x1270278]
00f7fee3 push 1
00f7fee5 mov eax dword ptr [ecx]
00f7fee7 call dword ptr [eax + 0x38]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
