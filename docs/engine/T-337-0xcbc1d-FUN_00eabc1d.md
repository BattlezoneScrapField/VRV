# FUN_00eabc1d (0xcbc1d)

- Ticket: T-337
- RVA: `0xcbc1d` / VA: `0xeabc1d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 19 instructions
- Body SHA256: `e24c82bb8e6f6ed8ad4d3a6e067ab7d942f99fd4487b45baa821a5557463ef1a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcbc1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbc1d.txt`

<!-- procedure-contracts: 0xcbc1d -->

## Observed static contract
- Direct callees observed: 0xa309e (FUN_00e8309e)
- Direct callers observed (3 total): 0xcba39 (unnamed), 0xcbaa8 (FUN_00eaba97), 0xcbbfe (FUN_00eabbef)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "returns": 2}`
- Mnemonic profile: mov:5, test:4, jne:3, je:2, ret:2, cmp:1, call:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeabc4d, 0xe8309e, 0xeabc4d, 0xeabc3f, 0xeabc3c, 0xeabc4f

## Supported behavioral claims
This body a 19-instruction body over 51 retained bytes with 3 observed direct callers. Mnemonic profile: mov:5, test:4, jne:3, je:2, ret:2, cmp:1, call:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "returns": 2}. Resolved callees (sample): 0xa309e (FUN_00e8309e). Direct callers (sample): 0xcba39 (unnamed), 0xcbaa8 (FUN_00eaba97), 0xcbbfe (FUN_00eabbef). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbc1d; no runtime behavior is claimed.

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
00eabc1d mov eax dword ptr [ecx + 0x478]
00eabc23 cmp byte ptr [eax + 0x16df] 0
00eabc2a jne 0xeabc4d
00eabc2c call 0xe8309e
00eabc31 test eax eax
00eabc33 je 0xeabc4d
00eabc35 mov ecx dword ptr [eax + 0x24]
00eabc38 test ecx ecx
00eabc3a je 0xeabc3f
00eabc3c mov eax ecx
00eabc3e ret
00eabc3f mov ecx dword ptr [eax + 0x28]
00eabc42 test ecx ecx
00eabc44 jne 0xeabc3c
00eabc46 mov eax dword ptr [eax + 0x2c]
00eabc49 test eax eax
00eabc4b jne 0xeabc4f
00eabc4d xor eax eax
00eabc4f ret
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
