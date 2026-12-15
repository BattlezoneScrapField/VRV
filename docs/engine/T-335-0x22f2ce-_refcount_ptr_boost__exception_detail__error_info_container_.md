# ~refcount_ptr<boost::exception_detail::error_info_container> (0x22f2ce)

- Ticket: T-335
- RVA: `0x22f2ce` / VA: `0x100f2ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 17 instructions
- Body SHA256: `2c2a54a62b990fb4add8563beac3b9e63bfa9e43a49ebd9c1638abe56e34a1e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x22f2ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x22f2ce.txt`

<!-- procedure-contracts: 0x22f2ce -->

## Observed static contract
- Direct callees observed: 0x22f302 (FUN_0100f302)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1128511, 0x123c034, 0x100f302

## Supported behavioral claims
This body a 17-instruction body over 52 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x22f302 (FUN_0100f302). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x22f2ce; no runtime behavior is claimed.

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
0100f2ce push ebp
0100f2cf mov ebp esp
0100f2d1 push -1
0100f2d3 push 0x1128511
0100f2d8 mov eax dword ptr fs:[0]
0100f2de push eax
0100f2df mov eax dword ptr [0x123c034]
0100f2e4 xor eax ebp
0100f2e6 push eax
0100f2e7 lea eax [ebp - 0xc]
0100f2ea mov dword ptr fs:[0] eax
0100f2f0 call 0x100f302
0100f2f5 mov ecx dword ptr [ebp - 0xc]
0100f2f8 mov dword ptr fs:[0] ecx
0100f2ff pop ecx
0100f300 leave
0100f301 ret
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
