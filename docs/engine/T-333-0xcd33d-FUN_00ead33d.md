# FUN_00ead33d (0xcd33d)

- Ticket: T-333
- RVA: `0xcd33d` / VA: `0xead33d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 226 bytes, decoded 226 bytes, 91 instructions
- Body SHA256: `41e79a5cc2094b9579168562dc05e8d4b5e03baeb8169a35b368364f2a08eb5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xcd33d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd33d.txt`

<!-- procedure-contracts: 0xcd33d -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xbee3 (FUN_00debee3), 0xbee3 (FUN_00debee3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 10, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:35, mov:26, call:13, lea:8, pop:5, test:1, jne:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xead355, 0xdebee3, 0x1187704, 0xdebee3, 0x118b7ec, 0x118b7f4, 0x118b800

## Supported behavioral claims
This body a 91-instruction body over 226 retained bytes with 0 observed direct callers. Mnemonic profile: push:35, mov:26, call:13, lea:8, pop:5, test:1, jne:1, and:1. Branch census: {"calls_direct": 3, "calls_indirect": 10, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xbee3 (FUN_00debee3), 0xbee3 (FUN_00debee3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd33d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00ead33d push ebp
00ead33e mov ebp esp
00ead340 push ebx
00ead341 mov ebx ecx
00ead343 push esi
00ead344 push edi
00ead345 lea edi [ebx + 0x28]
00ead348 mov ecx dword ptr [edi]
00ead34a call 0xf36c88
00ead34f test eax eax
00ead351 jne 0xead355
00ead353 and dword ptr [edi] eax
00ead355 push dword ptr [ebx + 0x14]
00ead358 mov esi dword ptr [ebp + 8]
00ead35b mov ecx esi
00ead35d call 0xdebee3
00ead362 mov edx dword ptr [esi]
00ead364 mov ecx esi
00ead366 push 0x1187704
00ead36b push eax
00ead36c call dword ptr [edx + 0xd8]
00ead372 push dword ptr [ebx + 0x18]
00ead375 mov ecx esi
00ead377 call 0xdebee3
00ead37c mov edx dword ptr [esi]
00ead37e mov ecx esi
00ead380 push 0x118b7ec
00ead385 push eax
00ead386 call dword ptr [edx + 0xd8]
00ead38c mov edx dword ptr [esi]
00ead38e lea eax [ebx + 0x1c]
00ead391 push 0x118b7f4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
