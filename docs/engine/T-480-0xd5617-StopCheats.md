# StopCheats (0xd5617)

- Ticket: T-480
- RVA: `0xd5617` / VA: `0xeb5617`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 6 instructions
- Body SHA256: `159651541d9d47c80bdaf1e019bb90ed95e93216e9a8e32d625a49d7cf2de9e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0xd5617.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5617.txt`

<!-- procedure-contracts: 0xd5617 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:4, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 6-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5617; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb5617 mov eax dword ptr [0x12a2ec0]
00eb561c xor ecx ecx
00eb561e mov byte ptr [eax + 0xe] 1
00eb5622 mov dword ptr [eax + 0x4b8] ecx
00eb5628 mov word ptr [eax + 0x4bc] cx
00eb562f ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
