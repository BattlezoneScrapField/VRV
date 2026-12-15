# FUN_01081beb (0x2a1beb)

- Ticket: T-336
- RVA: `0x2a1beb` / VA: `0x1081beb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 38 instructions
- Body SHA256: `1058bf1c7d0e1a84511a4a8b37dec2274be8986ad32efbbb15cceb0853e7b1d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2a1beb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a1beb.txt`

<!-- procedure-contracts: 0x2a1beb -->

## Observed static contract
- Direct callees observed: 0x73e60 (FUN_00e53e60), 0x2a1afb (FUN_01081afb)
- Direct callers observed (1 total): 0x29a84e (FUN_0107a81e)
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:12, call:5, push:4, inc:3, test:2, lea:2, movsd:2, sub:1, jne:1, je:1, cmp:1, jbe:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 5
- Image immediates referenced: 0x1133140, 0x1081c58, 0x1245da0, 0x1133640, 0x1081c2a, 0x1245da0, 0x1245da0, 0x1081c0f

## Supported behavioral claims
This body a 38-instruction body over 127 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, call:5, push:4, inc:3, test:2, lea:2, movsd:2, sub:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x73e60 (FUN_00e53e60), 0x2a1afb (FUN_01081afb). Direct callers (sample): 0x29a84e (FUN_0107a81e). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x2a1beb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
01081beb push ebp
01081bec mov ebp esp
01081bee sub esp 0xc
01081bf1 mov eax 0x6369324
01081bf6 mov dword ptr [ebp - 4] eax
01081bf9 push eax
01081bfa call dword ptr [0x1133140]
01081c00 mov eax dword ptr [0x13dc024]
01081c05 test eax eax
01081c07 jne 0x1081c58
01081c09 inc eax
01081c0a mov dword ptr [0x1245da0] eax
01081c0f push eax
01081c10 call dword ptr [0x1133640]
01081c16 test eax eax
01081c18 je 0x1081c2a
01081c1a mov eax dword ptr [0x1245da0]
01081c1f inc eax
01081c20 mov dword ptr [0x1245da0] eax
01081c25 cmp eax 0xa
01081c28 jbe 0x1081c0f
01081c2a lea eax [ebp - 0xc]
01081c2d push eax
01081c2e call dword ptr [0x1133208]
01081c34 mov edx dword ptr [ebp - 8]
01081c37 mov ecx dword ptr [ebp - 0xc]
01081c3a call 0xe53e60
01081c3f movsd xmm1 qword ptr [0x11fd3e0]
01081c47 divsd xmm1 xmm0
01081c4b mov eax dword ptr [0x13dc024]
01081c50 movsd qword ptr [0x1245d98] xmm1
01081c58 inc eax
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
