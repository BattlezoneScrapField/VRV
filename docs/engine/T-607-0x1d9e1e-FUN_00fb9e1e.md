# FUN_00fb9e1e (0x1d9e1e)

- Ticket: T-607
- RVA: `0x1d9e1e` / VA: `0xfb9e1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 801 bytes, decoded 801 bytes, 198 instructions
- Body SHA256: `9265db60e1314dbaf09222753ae25fad472f87b368f35bf21d5f451f094471cf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d9e1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9e1e.txt`

<!-- procedure-contracts: 0x1d9e1e -->

## Observed static contract
- Direct callees observed: 0x1da3e9 (FUN_00fba3e9), 0x1da2e9 (FUN_00fba2e9), 0x1da3e9 (FUN_00fba3e9), 0x1da13f (FUN_00fba13f), 0x74575 (memcpy), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x74575 (memcpy)
- Direct callers observed (1 total): 0x1d9dc0 (FUN_00fb9cb5)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:68, push:33, add:20, call:13, lea:12, cmp:9, movzx:4, or:4, sub:3, xor:3, imul:3, jne:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 40
- Image immediates referenced: 0x123c034, 0xfba12c, 0xfb9e86, 0xfba3e9, 0xfb9eaa, 0xfb9ebb, 0xfba2e9, 0xfba3e9

## Supported behavioral claims
A 198-instruction body over 801 retained bytes with 1 observed direct caller. Mnemonic profile: mov:68, push:33, add:20, call:13, lea:12, cmp:9, movzx:4, or:4, sub:3, xor:3, imul:3, jne:3. Branch census: {"calls_direct": 13, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1da3e9 (FUN_00fba3e9), 0x1da2e9 (FUN_00fba2e9), 0x1da3e9 (FUN_00fba3e9), 0x1da13f (FUN_00fba13f), 0x74575 (memcpy), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1d9dc0 (FUN_00fb9cb5). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1d9e1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 198 instructions)
```asm
00fb9e1e push ebp
00fb9e1f mov ebp esp
00fb9e21 sub esp 0x5d4
00fb9e27 mov eax dword ptr [0x123c034]
00fb9e2c xor eax ebp
00fb9e2e mov dword ptr [ebp - 4] eax
00fb9e31 push ebx
00fb9e32 push esi
00fb9e33 mov esi dword ptr [ebp + 8]
00fb9e36 push edi
00fb9e37 mov edi ecx
00fb9e39 cmp esi 0xf
00fb9e3c ja 0xfba12c
00fb9e42 mov eax dword ptr [ebp + 0xc]
00fb9e45 and eax 0x1ff
00fb9e4a imul ebx esi 0x3e010
00fb9e50 imul eax eax 0x1f0
00fb9e56 cmp dword ptr [edi + 0x228] 0
00fb9e5d mov dword ptr [ebp - 0x5c8] ebx
00fb9e63 mov dword ptr [ebp - 0x5c4] eax
00fb9e69 lea ecx [eax + ebx]
00fb9e6c mov eax dword ptr [edi + 0x1f0]
00fb9e72 movzx eax word ptr [ecx + eax + 0x24]
00fb9e77 mov dword ptr [ebp - 0x5cc] eax
00fb9e7d jne 0xfb9e86
00fb9e7f mov ecx edi
00fb9e81 call 0xfba3e9
00fb9e86 mov ecx dword ptr [ebp - 0x5cc]
00fb9e8c mov eax dword ptr [edi + 0x22c]
00fb9e92 add ecx 0x11
00fb9e95 add eax ecx
00fb9e97 cmp eax 0x5a4
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
