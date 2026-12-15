# FUN_00e9bf5e (0xbbf5e)

- Ticket: T-338
- RVA: `0xbbf5e` / VA: `0xe9bf5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 18 instructions
- Body SHA256: `db7f5ebfb840c76039ea478f2b38bfdf3ae622dde21b58ab87c72ba6501256b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbbf5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbbf5e.txt`

<!-- procedure-contracts: 0xbbf5e -->

## Observed static contract
- Direct callees observed: 0x156c38 (FUN_00f36c38)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9bf87, 0xe9bf7e, 0xf36c38

## Supported behavioral claims
This body a 18-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x156c38 (FUN_00f36c38). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbbf5e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e9bf5e push esi
00e9bf5f mov esi ecx
00e9bf61 mov ecx dword ptr [esi + 0x38]
00e9bf64 mov eax dword ptr [ecx]
00e9bf66 call dword ptr [eax + 0x18]
00e9bf69 test al al
00e9bf6b je 0xe9bf87
00e9bf6d mov ecx dword ptr [esi + 0x34]
00e9bf70 cmp dword ptr [ecx + 0x440] 0x1e
00e9bf77 jne 0xe9bf7e
00e9bf79 call 0xf36c38
00e9bf7e mov dword ptr [esi + 0x24] 3
00e9bf85 pop esi
00e9bf86 ret
00e9bf87 mov ecx dword ptr [esi + 0x38]
00e9bf8a pop esi
00e9bf8b mov eax dword ptr [ecx]
00e9bf8d jmp dword ptr [eax + 0x1c]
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
