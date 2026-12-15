# FUN_00f4cb1a (0x16cb1a)

- Ticket: T-328
- RVA: `0x16cb1a` / VA: `0xf4cb1a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 505 bytes, decoded 505 bytes, 130 instructions
- Body SHA256: `bcdd1e8937576aa88661683e672cd6709f63aa12ede5d941e429b7470f21bc64`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x16cb1a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16cb1a.txt`

<!-- procedure-contracts: 0x16cb1a -->

## Observed static contract
- Direct callees observed: 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0), 0x16d79a (FUN_00f4d79a), 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0), 0x134818 (FUN_00f14818), 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0)
- Direct callers observed (4 total): 0x16b11c (FUN_00f4b0ed), 0x16b5a5 (FUN_00f4b1d8), 0x16b70f (FUN_00f4b1d8), 0x16d962 (FUN_00f4d920)
- Branch census: `{"calls_direct": 11, "calls_indirect": 7, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:40, push:18, call:18, movss:16, test:9, je:9, and:4, pop:4, jmp:3, cmp:2, lea:1, xor:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 17
- Image immediates referenced: 0x117a020, 0x117a020, 0x1099c50, 0xf4cb7b, 0x1099cb0, 0xf4d79a, 0xf4cbff, 0x1099c50

## Supported behavioral claims
This body a 130-instruction body over 505 retained bytes with 4 observed direct callers. Mnemonic profile: mov:40, push:18, call:18, movss:16, test:9, je:9, and:4, pop:4. Branch census: {"calls_direct": 11, "calls_indirect": 7, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0), 0x16d79a (FUN_00f4d79a), 0x2b9c50 (FUN_01099c50), 0x2b9cb0 (FUN_01099cb0), 0x134818 (FUN_00f14818). Direct callers (sample): 0x16b11c (FUN_00f4b0ed), 0x16b5a5 (FUN_00f4b1d8), 0x16b70f (FUN_00f4b1d8), 0x16d962 (FUN_00f4d920). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x16cb1a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 130 instructions)
```asm
00f4cb1a push ebp
00f4cb1b mov ebp esp
00f4cb1d mov edx dword ptr [ebp + 0xc]
00f4cb20 mov eax dword ptr [ebp + 8]
00f4cb23 push ebx
00f4cb24 push esi
00f4cb25 mov esi ecx
00f4cb27 push edi
00f4cb28 mov dword ptr [esi + 0x85c] eax
00f4cb2e lea eax [edx + eax*4]
00f4cb31 mov edi dword ptr [eax*4 + 0x117a020]
00f4cb38 mov eax dword ptr [edx*4 + 0x117a020]
00f4cb3f push edi
00f4cb40 mov dword ptr [esi + 0x860] edx
00f4cb46 mov dword ptr [ebp + 8] eax
00f4cb49 call 0x1099c50
00f4cb4e test al al
00f4cb50 je 0xf4cb7b
00f4cb52 push dword ptr [ebp + 0x10]
00f4cb55 mov ecx esi
00f4cb57 call 0x1099cb0
00f4cb5c movss xmm0 dword ptr [ebp + 0x14]
00f4cb61 movss dword ptr [esi + 0x278] xmm0
00f4cb69 movss xmm0 dword ptr [ebp + 0x18]
00f4cb6e movss dword ptr [esi + 0x27c] xmm0
00f4cb76 call 0xf4d79a
00f4cb7b mov eax dword ptr [esi]
00f4cb7d mov ecx esi
00f4cb7f call dword ptr [eax + 0x1f0]
00f4cb85 xor ebx ebx
00f4cb87 test eax eax
00f4cb89 je 0xf4cbff
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
