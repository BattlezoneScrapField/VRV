# FUN_00dfcc5b (0x1cc5b)

- Ticket: T-528
- RVA: `0x1cc5b` / VA: `0xdfcc5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 13 instructions
- Body SHA256: `2c6e718d0fa04114f0ca8e0614e4d657ee7f564abd84fdbf0092e4d793252b06`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-528-0x1cc5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cc5b.txt`

<!-- procedure-contracts: 0x1cc5b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0x14f097 (FUN_00f2f069), 0x14f0f0 (FUN_00f2f069), 0x14f111 (FUN_00f2f069), 0x14f132 (FUN_00f2f069), 0x14f1fa (FUN_00f2f069), 0x14f25a (FUN_00f2f069)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:11, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 13-instruction body over 34 retained bytes with 6 observed direct callers. Mnemonic profile: mov:11, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x14f097 (FUN_00f2f069), 0x14f0f0 (FUN_00f2f069), 0x14f111 (FUN_00f2f069), 0x14f132 (FUN_00f2f069), 0x14f1fa (FUN_00f2f069), 0x14f25a (FUN_00f2f069). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cc5b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00dfcc5b xor eax eax
00dfcc5d mov dword ptr [ecx] eax
00dfcc5f mov dword ptr [ecx + 4] eax
00dfcc62 mov dword ptr [ecx + 8] eax
00dfcc65 mov dword ptr [ecx + 0xc] eax
00dfcc68 mov dword ptr [ecx + 0x10] eax
00dfcc6b mov dword ptr [ecx + 0x14] eax
00dfcc6e mov dword ptr [ecx + 0x18] eax
00dfcc71 mov dword ptr [ecx + 0x1c] eax
00dfcc74 mov dword ptr [ecx + 0x20] eax
00dfcc77 mov byte ptr [ecx + 0x24] al
00dfcc7a mov eax ecx
00dfcc7c ret
```

## Acceptance
The per-RVA result in [acceptance-t528.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t528.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-528` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
