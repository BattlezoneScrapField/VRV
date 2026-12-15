# ~ExternalContextBase (0xcd1bc)

- Ticket: T-338
- RVA: `0xcd1bc` / VA: `0xead1bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `da3e41d0aa7caf10f0441e3108ba10e49c0b60ca70c7070cbb49bc3001c85b22`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcd1bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd1bc.txt`

<!-- procedure-contracts: 0xcd1bc -->

## Observed static contract
- Direct callees observed: 0xcd109 (FUN_00ead109), 0xa18e9 (FUN_00e818e9)
- Direct callers observed (1 total): 0xfb0a (FUN_00defb04)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e5e4, 0x123c034, 0x118b994, 0xead109, 0xe818e9

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xcd109 (FUN_00ead109), 0xa18e9 (FUN_00e818e9). Direct callers (sample): 0xfb0a (FUN_00defb04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd1bc; no runtime behavior is claimed.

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
00ead1bc push ebp
00ead1bd mov ebp esp
00ead1bf push -1
00ead1c1 push 0x111e5e4
00ead1c6 mov eax dword ptr fs:[0]
00ead1cc push eax
00ead1cd push esi
00ead1ce mov eax dword ptr [0x123c034]
00ead1d3 xor eax ebp
00ead1d5 push eax
00ead1d6 lea eax [ebp - 0xc]
00ead1d9 mov dword ptr fs:[0] eax
00ead1df mov esi ecx
00ead1e1 mov dword ptr [esi] 0x118b994
00ead1e7 call 0xead109
00ead1ec mov ecx esi
00ead1ee call 0xe818e9
00ead1f3 mov ecx dword ptr [ebp - 0xc]
00ead1f6 mov dword ptr fs:[0] ecx
00ead1fd pop ecx
00ead1fe pop esi
00ead1ff leave
00ead200 ret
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
