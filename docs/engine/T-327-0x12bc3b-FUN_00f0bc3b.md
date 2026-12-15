# FUN_00f0bc3b (0x12bc3b)

- Ticket: T-327
- RVA: `0x12bc3b` / VA: `0xf0bc3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 36 instructions
- Body SHA256: `9de291036440ddaee09af566223b15f97586a7716776ef43baaa3e644820c074`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x12bc3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12bc3b.txt`

<!-- procedure-contracts: 0x12bc3b -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (4 total): 0x12bdea (FUN_00f0bd53), 0x12bf9f (FUN_00f0bd53), 0x12c012 (FUN_00f0bd53), 0x12c210 (FUN_00f0c193)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:5, pop:5, xor:4, cmp:2, ja:2, imul:1, add:1, test:1, je:1, lea:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf0bc98, 0xf0bc98, 0x1179760, 0xf0bc8f, 0x110dd81, 0xf0bc97

## Supported behavioral claims
This body a 36-instruction body over 98 retained bytes with 4 observed direct callers. Mnemonic profile: mov:9, push:5, pop:5, xor:4, cmp:2, ja:2, imul:1, add:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): 0x12bdea (FUN_00f0bd53), 0x12bf9f (FUN_00f0bd53), 0x12c012 (FUN_00f0bd53), 0x12c210 (FUN_00f0c193). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12bc3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00f0bc3b push ebp
00f0bc3c mov ebp esp
00f0bc3e mov eax dword ptr [ebp + 8]
00f0bc41 push esi
00f0bc42 mov esi ecx
00f0bc44 mov ecx dword ptr [ebp + 0xc]
00f0bc47 cmp eax 9
00f0bc4a ja 0xf0bc98
00f0bc4c cmp ecx 9
00f0bc4f ja 0xf0bc98
00f0bc51 mov edx dword ptr [ebp + 0x10]
00f0bc54 push edi
00f0bc55 imul edi eax 0xa
00f0bc58 mov eax dword ptr [esi + 0x2b90]
00f0bc5e xor eax esi
00f0bc60 xor eax 0x607de6f3
00f0bc65 add edi ecx
00f0bc67 mov ecx dword ptr [edi*4 + 0x1179760]
00f0bc6e xor ecx edx
00f0bc70 xor ecx esi
00f0bc72 mov dword ptr [eax + edi*4] ecx
00f0bc75 test edx edx
00f0bc77 je 0xf0bc8f
00f0bc79 lea eax [edx + 0x28]
00f0bc7c push 0
00f0bc7e push eax
00f0bc7f call 0x110dd81
00f0bc84 pop ecx
00f0bc85 pop ecx
00f0bc86 mov dword ptr [esi + edi*4 + 0x2f2c] eax
00f0bc8d jmp 0xf0bc97
00f0bc8f and dword ptr [esi + edi*4 + 0x2f2c] 0
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
