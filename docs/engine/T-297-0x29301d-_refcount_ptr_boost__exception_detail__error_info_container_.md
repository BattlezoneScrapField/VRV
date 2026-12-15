# ~refcount_ptr<boost::exception_detail::error_info_container> (0x29301d)

- Ticket: T-297
- RVA: `0x29301d` / VA: `0x107301d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 17 instructions
- Body SHA256: `c26ea605acc29e0ab8ee25c6bd31e23c95d8a6a8bfd6c84808788e1f8b88682d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-297-0x29301d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29301d.txt`

<!-- procedure-contracts: 0x29301d -->

## Observed static contract
- Direct callees observed: 0x2925e4 (FUN_010725e4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112a856, 0x123c034, 0x10725e4

## Supported behavioral claims
This body a 17-instruction body over 52 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2925e4 (FUN_010725e4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29301d; no runtime behavior is claimed.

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
0107301d push ebp
0107301e mov ebp esp
01073020 push -1
01073022 push 0x112a856
01073027 mov eax dword ptr fs:[0]
0107302d push eax
0107302e mov eax dword ptr [0x123c034]
01073033 xor eax ebp
01073035 push eax
01073036 lea eax [ebp - 0xc]
01073039 mov dword ptr fs:[0] eax
0107303f call 0x10725e4
01073044 mov ecx dword ptr [ebp - 0xc]
01073047 mov dword ptr fs:[0] ecx
0107304e pop ecx
0107304f leave
01073050 ret
```

## Acceptance
The per-RVA result in [acceptance-t297.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t297.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-297` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
