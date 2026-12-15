# FUN_00eabd6a (0xcbd6a)

- Ticket: T-336
- RVA: `0xcbd6a` / VA: `0xeabd6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 9 instructions
- Body SHA256: `cd0f1ae2a2556d0a87de3162f4f4775c8055f30b656a0e77326206e62b2c0e4c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcbd6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbd6a.txt`

<!-- procedure-contracts: 0xcbd6a -->

## Observed static contract
- Direct callees observed: 0xca5a1 (FUN_00eaa5a1)
- Direct callers observed (2 total): 0xcb888 (FUN_00eab85b), 0xcb89d (FUN_00eab89d)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, call:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeaa5a1, 0x118b340

## Supported behavioral claims
This body a 9-instruction body over 38 retained bytes with 2 observed direct callers. Mnemonic profile: mov:6, call:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xca5a1 (FUN_00eaa5a1). Direct callers (sample): 0xcb888 (FUN_00eab85b), 0xcb89d (FUN_00eab89d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbd6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eabd6a call 0xeaa5a1
00eabd6f xor eax eax
00eabd71 mov dword ptr [ecx] 0x118b340
00eabd77 mov byte ptr [ecx + 0x7c] al
00eabd7a mov dword ptr [ecx + 0x80] eax
00eabd80 mov dword ptr [ecx + 0x84] eax
00eabd86 mov eax ecx
00eabd88 mov dword ptr [ecx + 0x24] 3
00eabd8f ret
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
