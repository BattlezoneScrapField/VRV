# TeamplayTeamColors (0xd503e)

- Ticket: T-465
- RVA: `0xd503e` / VA: `0xeb503e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 20 instructions
- Body SHA256: `c715e9dd492f77b374ad300090fc161ff569b5c378388ead3694864885a90c26`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0xd503e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd503e.txt`

<!-- procedure-contracts: 0xd503e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x119237 (unnamed), 0x192f17 (FUN_00f72e26)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:15, movlpd:2, xor:1, xorps:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 20-instruction body over 97 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, movlpd:2, xor:1, xorps:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x119237 (unnamed), 0x192f17 (FUN_00f72e26). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd503e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb503e xor eax eax
00eb5040 xorps xmm0 xmm0
00eb5043 mov dword ptr [0x16ae4e0] eax
00eb5048 mov dword ptr [0x16ae51c] eax
00eb504d mov byte ptr [0x188fe1e] al
00eb5052 mov eax dword ptr [0x14b8294]
00eb5057 mov dword ptr [0x16ae4e4] eax
00eb505c mov dword ptr [0x16ae4e8] eax
00eb5061 mov dword ptr [0x16ae4ec] eax
00eb5066 mov dword ptr [0x16ae4f0] eax
00eb506b mov dword ptr [0x16ae4f4] eax
00eb5070 mov eax dword ptr [0x14b8298]
00eb5075 movlpd qword ptr [0x16ae50c] xmm0
00eb507d movlpd qword ptr [0x16ae514] xmm0
00eb5085 mov dword ptr [0x16ae4f8] eax
00eb508a mov dword ptr [0x16ae4fc] eax
00eb508f mov dword ptr [0x16ae500] eax
00eb5094 mov dword ptr [0x16ae504] eax
00eb5099 mov dword ptr [0x16ae508] eax
00eb509e ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
