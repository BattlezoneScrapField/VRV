# FUN_00fd7b4d (0x1f7b4d)

- Ticket: T-457
- RVA: `0x1f7b4d` / VA: `0xfd7b4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 39 instructions
- Body SHA256: `8ab083505ee9217b36b6ddac9570cfa517759854c589fc2b1745043ca9b1690b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-457-0x1f7b4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f7b4d.txt`

<!-- procedure-contracts: 0x1f7b4d -->

## Observed static contract
- Direct callees observed: 0x1f7ba9 (FUN_00fd7ba9), 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, pop:6, inc:3, call:3, add:2, xor:1, test:1, jle:1, cmp:1, jl:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfd7b88, 0xfd7ba9, 0xfd7b67, 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 39-instruction body over 92 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, pop:6, inc:3, call:3, add:2, xor:1, test:1, jle:1, cmp:1, jl:1, lea:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1f7ba9 (FUN_00fd7ba9), 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f7b4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00fd7b4d push ebp
00fd7b4e mov ebp esp
00fd7b50 push esi
00fd7b51 mov esi ecx
00fd7b53 push edi
00fd7b54 xor edi edi
00fd7b56 mov eax dword ptr [esi + 0x7b0]
00fd7b5c inc eax
00fd7b5d test eax eax
00fd7b5f mov eax dword ptr [ebp + 8]
00fd7b62 jle 0xfd7b88
00fd7b64 push ebx
00fd7b65 mov ebx edi
00fd7b67 push dword ptr [ebp + 0xc]
00fd7b6a mov ecx dword ptr [esi + 0x7b8]
00fd7b70 push eax
00fd7b71 add ecx ebx
00fd7b73 call 0xfd7ba9
00fd7b78 mov ecx dword ptr [esi + 0x7b0]
00fd7b7e inc edi
00fd7b7f add ebx 0x60
00fd7b82 inc ecx
00fd7b83 cmp edi ecx
00fd7b85 jl 0xfd7b67
00fd7b87 pop ebx
00fd7b88 push eax
00fd7b89 push 0x18
00fd7b8b lea ecx [esi + 0x7a0]
00fd7b91 pop edx
00fd7b92 call 0x110dd5e
00fd7b97 pop ecx
00fd7b98 push dword ptr [ebp + 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t457.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t457.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-457` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
