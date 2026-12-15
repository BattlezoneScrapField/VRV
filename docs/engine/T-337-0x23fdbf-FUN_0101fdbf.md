# FUN_0101fdbf (0x23fdbf)

- Ticket: T-337
- RVA: `0x23fdbf` / VA: `0x101fdbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 217 bytes, decoded 217 bytes, 37 instructions
- Body SHA256: `e0994a2e187d24db9ad23cfe144c38304d97bd2ed58deb417dff63a9d5be9a3a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x23fdbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23fdbf.txt`

<!-- procedure-contracts: 0x23fdbf -->

## Observed static contract
- Direct callees observed: 0x23b62c (FUN_0101b62c), 0x7458d (memset)
- Direct callers observed (1 total): 0x697d (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:9, and:5, call:2, add:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11c1cf0, 0x101b62c, 0x11c1d00, 0xe5458d

## Supported behavioral claims
This body a 37-instruction body over 217 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:9, and:5, call:2, add:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x23b62c (FUN_0101b62c), 0x7458d (memset). Direct callers (sample): 0x697d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23fdbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
0101fdbf push ebp
0101fdc0 mov ebp esp
0101fdc2 push ecx
0101fdc3 push esi
0101fdc4 push ecx
0101fdc5 push 0x11c1cf0
0101fdca mov esi 0x1877410
0101fdcf push 0x4d414753
0101fdd4 mov ecx esi
0101fdd6 call 0x101b62c
0101fddb push 0x48
0101fddd push 0
0101fddf push 0x1877ae0
0101fde4 mov dword ptr [0x1877410] 0x11c1d00
0101fdee call 0xe5458d
0101fdf3 and dword ptr [0x1877b00] 0
0101fdfa add esp 0xc
0101fdfd and dword ptr [0x1877b08] 0
0101fe04 mov eax esi
0101fe06 and dword ptr [0x1877b04] 0
0101fe0d and dword ptr [0x1877b0c] 0
0101fe14 and dword ptr [0x1877b18] 0
0101fe1b mov dword ptr [0x1877a24] 0x41200000
0101fe25 mov dword ptr [0x1877a2c] 0x7149f2ca
0101fe2f mov dword ptr [0x1877a30] 0x42480000
0101fe39 mov dword ptr [0x1877ae0] 0x3f000000
0101fe43 mov dword ptr [0x1877ae4] 0x41a00000
0101fe4d mov dword ptr [0x1877ae8] 0x41f00000
0101fe57 mov dword ptr [0x1877af0] 0x40400000
0101fe61 mov dword ptr [0x1877aec] 0x42c80000
0101fe6b mov dword ptr [0x1877af4] 0x41200000
0101fe75 mov dword ptr [0x1877b1c] 0xbf800000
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
