# FUN_00dfea8a (0x1ea8a)

- Ticket: T-336
- RVA: `0x1ea8a` / VA: `0xdfea8a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 24 instructions
- Body SHA256: `6296041a8bc5d0d42150b743b1e84cda6d8b8597eb08d88f8733d7204ff50988`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1ea8a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea8a.txt`

<!-- procedure-contracts: 0x1ea8a -->

## Observed static contract
- Direct callees observed: 0x1e27b (FUN_00dfe27b), 0xb4bb (FUN_00deb4bb)
- Direct callers observed (1 total): 0x1e91b (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:7, lea:2, call:2, pop:2, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11192e0, 0x123c034, 0xdfe27b, 0xdeb4bb

## Supported behavioral claims
This body a 24-instruction body over 68 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, lea:2, call:2, pop:2, xor:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e27b (FUN_00dfe27b), 0xb4bb (FUN_00deb4bb). Direct callers (sample): 0x1e91b (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea8a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00dfea8a push ebp
00dfea8b mov ebp esp
00dfea8d push -1
00dfea8f push 0x11192e0
00dfea94 mov eax dword ptr fs:[0]
00dfea9a push eax
00dfea9b push esi
00dfea9c mov eax dword ptr [0x123c034]
00dfeaa1 xor eax ebp
00dfeaa3 push eax
00dfeaa4 lea eax [ebp - 0xc]
00dfeaa7 mov dword ptr fs:[0] eax
00dfeaad mov esi ecx
00dfeaaf lea ecx [esi + 4]
00dfeab2 call 0xdfe27b
00dfeab7 push 8
00dfeab9 mov ecx esi
00dfeabb call 0xdeb4bb
00dfeac0 mov ecx dword ptr [ebp - 0xc]
00dfeac3 mov dword ptr fs:[0] ecx
00dfeaca pop ecx
00dfeacb pop esi
00dfeacc leave
00dfeacd ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
