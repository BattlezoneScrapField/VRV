# FUN_00e87dea (0xa7dea)

- Ticket: T-630
- RVA: `0xa7dea` / VA: `0xe87dea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 21 instructions
- Body SHA256: `93c090fa6c063656c1ab30ebcd2fabe04082d324417d9744088f63fa14e272a4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-630-0xa7dea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa7dea.txt`

<!-- procedure-contracts: 0xa7dea -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xa7e78 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:3, call:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x11860d4

## Supported behavioral claims
A 21-instruction body over 81 retained bytes with 1 observed direct caller. Mnemonic profile: mov:13, push:3, call:1, xor:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xa7e78 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xa7dea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e87dea push ebp
00e87deb mov ebp esp
00e87ded push ecx
00e87dee push esi
00e87def mov esi ecx
00e87df1 mov dword ptr [ebp - 4] esi
00e87df4 call 0xec6ab8
00e87df9 xor eax eax
00e87dfb mov dword ptr [esi] 0x11860d4
00e87e01 mov word ptr [esi + 0x158] ax
00e87e08 mov byte ptr [esi + 0x15a] al
00e87e0e mov dword ptr [esi + 0x15c] eax
00e87e14 mov dword ptr [esi + 0x160] eax
00e87e1a mov dword ptr [esi + 0x164] eax
00e87e20 mov dword ptr [esi + 0x168] eax
00e87e26 mov dword ptr [esi + 0x16c] eax
00e87e2c mov eax esi
00e87e2e mov dword ptr [esi + 0x170] 0x41700000
00e87e38 pop esi
00e87e39 leave
00e87e3a ret
```

## Acceptance
The per-RVA result in [acceptance-t630.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t630.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-630` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
