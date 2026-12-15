# FUN_00f4ca3f (0x16ca3f)

- Ticket: T-328
- RVA: `0x16ca3f` / VA: `0xf4ca3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 219 bytes, decoded 219 bytes, 60 instructions
- Body SHA256: `c02d42c75a54f8953db3d8508d8a37fd9ba638121e8d3df586b06f5d34f4e908`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x16ca3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16ca3f.txt`

<!-- procedure-contracts: 0x16ca3f -->

## Observed static contract
- Direct callees observed: 0x134818 (FUN_00f14818)
- Direct callers observed (2 total): 0x16b547 (FUN_00f4b1d8), 0x16b5e3 (FUN_00f4b1d8)
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 14, "returns": 1}`
- Mnemonic profile: mov:13, cmp:10, je:9, push:4, jne:4, or:4, call:4, test:4, pop:3, lea:1, xor:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x117a020, 0x117a020, 0xf4ca79, 0xf4ca79, 0xf4cab1, 0xf4cab1, 0xf4cab1, 0xf4cb16

## Supported behavioral claims
This body a 60-instruction body over 219 retained bytes with 2 observed direct callers. Mnemonic profile: mov:13, cmp:10, je:9, push:4, jne:4, or:4, call:4, test:4. Branch census: {"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 14, "returns": 1}. Resolved callees (sample): 0x134818 (FUN_00f14818). Direct callers (sample): 0x16b547 (FUN_00f4b1d8), 0x16b5e3 (FUN_00f4b1d8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16ca3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00f4ca3f push ebx
00f4ca40 push esi
00f4ca41 mov esi ecx
00f4ca43 push edi
00f4ca44 mov edx dword ptr [esi + 0x860]
00f4ca4a mov eax dword ptr [esi + 0x85c]
00f4ca50 mov ebx dword ptr [edx*4 + 0x117a020]
00f4ca57 lea eax [edx + eax*4]
00f4ca5a mov edi dword ptr [eax*4 + 0x117a020]
00f4ca61 cmp dword ptr [esi + 0x254] edi
00f4ca67 jne 0xf4ca79
00f4ca69 cmp dword ptr [esi + 0x250] 0
00f4ca70 je 0xf4ca79
00f4ca72 or dword ptr [esi + 0x24c] 1
00f4ca79 mov eax dword ptr [esi]
00f4ca7b call dword ptr [eax + 0x1f0]
00f4ca81 test eax eax
00f4ca83 je 0xf4cab1
00f4ca85 mov eax dword ptr [esi]
00f4ca87 mov ecx esi
00f4ca89 call dword ptr [eax + 0x1f0]
00f4ca8f cmp dword ptr [eax + 0x254] edi
00f4ca95 jne 0xf4cab1
00f4ca97 mov eax dword ptr [esi]
00f4ca99 mov ecx esi
00f4ca9b call dword ptr [eax + 0x1f0]
00f4caa1 cmp dword ptr [eax + 0x250] 0
00f4caa8 je 0xf4cab1
00f4caaa or dword ptr [eax + 0x24c] 1
00f4cab1 cmp dword ptr [esi + 0x4b8] 0
00f4cab8 je 0xf4cb16
00f4caba xor edi edi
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
