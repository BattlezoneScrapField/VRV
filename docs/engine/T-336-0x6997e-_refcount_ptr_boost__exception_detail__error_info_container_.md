# ~refcount_ptr<boost::exception_detail::error_info_container> (0x6997e)

- Ticket: T-336
- RVA: `0x6997e` / VA: `0xe4997e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 17 instructions
- Body SHA256: `726ced93554e0e9b7a6cf782a9091d3a37623e24d8c40d3d26ee22d6bc928241`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x6997e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6997e.txt`

<!-- procedure-contracts: 0x6997e -->

## Observed static contract
- Direct callees observed: 0x699b2 (FUN_00e499b2)
- Direct callers observed (1 total): 0x5b129 (FUN_00e3b123)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111bce6, 0x123c034, 0xe499b2

## Supported behavioral claims
This body a 17-instruction body over 52 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x699b2 (FUN_00e499b2). Direct callers (sample): 0x5b129 (FUN_00e3b123). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6997e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00e4997e push ebp
00e4997f mov ebp esp
00e49981 push -1
00e49983 push 0x111bce6
00e49988 mov eax dword ptr fs:[0]
00e4998e push eax
00e4998f mov eax dword ptr [0x123c034]
00e49994 xor eax ebp
00e49996 push eax
00e49997 lea eax [ebp - 0xc]
00e4999a mov dword ptr fs:[0] eax
00e499a0 call 0xe499b2
00e499a5 mov ecx dword ptr [ebp - 0xc]
00e499a8 mov dword ptr fs:[0] ecx
00e499af pop ecx
00e499b0 leave
00e499b1 ret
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
