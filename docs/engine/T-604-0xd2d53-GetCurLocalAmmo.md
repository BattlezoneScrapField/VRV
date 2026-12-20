# GetCurLocalAmmo (0xd2d53)

- Ticket: T-604
- RVA: `0xd2d53` / VA: `0xeb2d53`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 23 instructions
- Body SHA256: `5560cd30ced9f2e89afce5bdbad98523249a544f67efed53590af4b355d1f8db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2d53.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2d53.txt`

<!-- procedure-contracts: 0xd2d53 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "returns": 2}`
- Mnemonic profile: test:4, je:4, mov:3, push:2, call:2, pop:2, ret:2, cmp:1, ja:1, fld:1, fldz:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb2d8a, 0xeb2d8a, 0xf36c88, 0xeb2d8a, 0xeb2d8a, 0xf14818, 0xeb2d8a

## Supported behavioral claims
A 23-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: test:4, je:4, mov:3, push:2, call:2, pop:2, ret:2, cmp:1, ja:1, fld:1, fldz:1. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2d53; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eb2d53 push ebp
00eb2d54 mov ebp esp
00eb2d56 mov ecx dword ptr [ebp + 8]
00eb2d59 test ecx ecx
00eb2d5b je 0xeb2d8a
00eb2d5d cmp dword ptr [ebp + 0xc] 4
00eb2d61 ja 0xeb2d8a
00eb2d63 call 0xf36c88
00eb2d68 test eax eax
00eb2d6a je 0xeb2d8a
00eb2d6c mov ecx dword ptr [eax + 0x4b8]
00eb2d72 test ecx ecx
00eb2d74 je 0xeb2d8a
00eb2d76 push dword ptr [ebp + 0xc]
00eb2d79 call 0xf14818
00eb2d7e test eax eax
00eb2d80 je 0xeb2d8a
00eb2d82 fld dword ptr [eax + 0x438]
00eb2d88 pop ebp
00eb2d89 ret
00eb2d8a fldz
00eb2d8c pop ebp
00eb2d8d ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
