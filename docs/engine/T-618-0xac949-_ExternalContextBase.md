# ~ExternalContextBase (0xac949)

- Ticket: T-618
- RVA: `0xac949` / VA: `0xe8c949`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `8a518f9009e6b5606905ffa56a1dcfad4bf81dcff27ebcc193745ae38f58912c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-618-0xac949.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac949.txt`

<!-- procedure-contracts: 0xac949 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0xd241 (FUN_00ded23b)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d0ac, 0x123c034, 0x1186a94, 0xec0cbe, 0xec0c79

## Supported behavioral claims
A 23-instruction body over 69 retained bytes with 1 observed direct caller. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xd241 (FUN_00ded23b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac949; no runtime behavior is claimed.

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
00e8c949 push ebp
00e8c94a mov ebp esp
00e8c94c push -1
00e8c94e push 0x111d0ac
00e8c953 mov eax dword ptr fs:[0]
00e8c959 push eax
00e8c95a push esi
00e8c95b mov eax dword ptr [0x123c034]
00e8c960 xor eax ebp
00e8c962 push eax
00e8c963 lea eax [ebp - 0xc]
00e8c966 mov dword ptr fs:[0] eax
00e8c96c mov esi ecx
00e8c96e mov dword ptr [esi] 0x1186a94
00e8c974 call 0xec0cbe
00e8c979 mov ecx esi
00e8c97b call 0xec0c79
00e8c980 mov ecx dword ptr [ebp - 0xc]
00e8c983 mov dword ptr fs:[0] ecx
00e8c98a pop ecx
00e8c98b pop esi
00e8c98c leave
00e8c98d ret
```

## Acceptance
The per-RVA result in [acceptance-t618.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t618.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-618` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
