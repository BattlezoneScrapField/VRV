# FUN_00e1ea5b (0x3ea5b)

- Ticket: T-600
- RVA: `0x3ea5b` / VA: `0xe1ea5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 79 instructions
- Body SHA256: `48f248ff6d486c36a503f7402655f019152f555ec9b77058dd8c987e40583cf0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-600-0x3ea5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ea5b.txt`

<!-- procedure-contracts: 0x3ea5b -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (2 total): 0x3e02d (FUN_00e1e01a), 0x3e07b (FUN_00e1e03d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:25, movsd:10, push:8, add:7, shl:4, pop:4, cmp:2, lea:2, jmp:2, call:2, sub:1, movaps:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 4
- Image immediates referenced: 0xe1eada, 0xe1eac1, 0xe1eac9, 0xe1eaa1, 0xe1eb39, 0x11b689c, 0xe1eb2f, 0x11b68c4

## Supported behavioral claims
A 79-instruction body over 229 retained bytes with 2 observed direct callers. Mnemonic profile: mov:25, movsd:10, push:8, add:7, shl:4, pop:4, cmp:2, lea:2, jmp:2, call:2, sub:1, movaps:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0x3e02d (FUN_00e1e01a), 0x3e07b (FUN_00e1e03d). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3ea5b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
00e1ea5b push ebp
00e1ea5c mov ebp esp
00e1ea5e sub esp 0x18
00e1ea61 movaps xmm0 xmm2
00e1ea64 push ebx
00e1ea65 mov ebx ecx
00e1ea67 push esi
00e1ea68 push edi
00e1ea69 mov eax dword ptr [ebx + 8]
00e1ea6c mov ecx dword ptr [ebx + 4]
00e1ea6f dec eax
00e1ea70 cmp ecx eax
00e1ea72 jge 0xe1eada
00e1ea74 mov eax dword ptr [ebx + 0x10]
00e1ea77 lea edi [ebp - 0x14]
00e1ea7a inc ecx
00e1ea7b mov dword ptr [ebx + 4] ecx
00e1ea7e add ecx ecx
00e1ea80 movsd qword ptr [eax + ecx*8] xmm0
00e1ea85 mov edx dword ptr [ebx + 4]
00e1ea88 mov ecx dword ptr [ebx + 0x10]
00e1ea8b add edx edx
00e1ea8d mov eax dword ptr [ebp + 8]
00e1ea90 mov dword ptr [ecx + edx*8 + 8] eax
00e1ea94 mov ecx dword ptr [ebx + 4]
00e1ea97 mov esi ecx
00e1ea99 shl esi 4
00e1ea9c add esi dword ptr [ebx + 0x10]
00e1ea9f jmp 0xe1eac1
00e1eaa1 mov edi dword ptr [ebx + 0x10]
00e1eaa4 mov edx ecx
00e1eaa6 sar edx 1
```

## Acceptance
The per-RVA result in [acceptance-t600.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t600.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-600` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
