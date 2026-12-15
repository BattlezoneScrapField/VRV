# FUN_0108cdf5 (0x2acdf5)

- Ticket: T-338
- RVA: `0x2acdf5` / VA: `0x108cdf5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 19 instructions
- Body SHA256: `c1a142793c9b18c3bc65635128cb81bb1778f14590502cbf68e575fe74da0f54`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x2acdf5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acdf5.txt`

<!-- procedure-contracts: 0x2acdf5 -->

## Observed static contract
- Direct callees observed: 0x2acc15 (FUN_0108cc15)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112bab8, 0x123c034, 0x11cbd58, 0x108cc15

## Supported behavioral claims
This body a 19-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2acc15 (FUN_0108cc15). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acdf5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
0108cdf5 push ebp
0108cdf6 mov ebp esp
0108cdf8 push -1
0108cdfa push 0x112bab8
0108cdff mov eax dword ptr fs:[0]
0108ce05 push eax
0108ce06 mov eax dword ptr [0x123c034]
0108ce0b xor eax ebp
0108ce0d push eax
0108ce0e lea eax [ebp - 0xc]
0108ce11 mov dword ptr fs:[0] eax
0108ce17 push 0x1a
0108ce19 push 0x11cbd58
0108ce1e call 0x108cc15
0108ce23 mov ecx dword ptr [ebp - 0xc]
0108ce26 mov dword ptr fs:[0] ecx
0108ce2d pop ecx
0108ce2e leave
0108ce2f ret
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
