# FUN_00e32bec (0x52bec)

- Ticket: T-337
- RVA: `0x52bec` / VA: `0xe32bec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 326 bytes, decoded 326 bytes, 104 instructions
- Body SHA256: `3dcaab21cf800aebbb2edff727614ab2f6352b6c3714e5ed6d0a38a5e05014de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x52bec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x52bec.txt`

<!-- procedure-contracts: 0x52bec -->

## Observed static contract
- Direct callees observed: 0x52e9a (FUN_00e32e9a), 0x52e9a (FUN_00e32e9a), 0x52e9a (FUN_00e32e9a)
- Direct callers observed (1 total): 0x2e5ca9 (FUN_010c52b7)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:50, push:12, pop:6, call:5, movzx:5, add:4, inc:4, cmp:3, xor:2, test:2, jle:2, cmove:2
- SSE/FPU mnemonics: none
- Stack memory operands: 29
- Image immediates referenced: 0x1133b14, 0xe32d2d, 0x1133b18, 0xe32e9a, 0xe32e9a, 0xe32d1a, 0xe32e9a, 0x1258a24

## Supported behavioral claims
This body a 104-instruction body over 326 retained bytes with 1 observed direct callers. Mnemonic profile: mov:50, push:12, pop:6, call:5, movzx:5, add:4, inc:4, cmp:3. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x52e9a (FUN_00e32e9a), 0x52e9a (FUN_00e32e9a), 0x52e9a (FUN_00e32e9a). Direct callers (sample): 0x2e5ca9 (FUN_010c52b7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x52bec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 104 instructions)
```asm
00e32bec push ebp
00e32bed mov ebp esp
00e32bef sub esp 0x28
00e32bf2 push ebx
00e32bf3 mov ebx dword ptr [0xb6cdf20]
00e32bf9 push esi
00e32bfa push edi
00e32bfb mov edi edx
00e32bfd mov dword ptr [ebp - 0x1c] ebx
00e32c00 mov ecx edi
00e32c02 mov dword ptr [ebp - 0x14] edi
00e32c05 call dword ptr [0x1133b14]
00e32c0b xor esi esi
00e32c0d mov dword ptr [ebp - 0x28] eax
00e32c10 mov dword ptr [ebp - 4] esi
00e32c13 test eax eax
00e32c15 jle 0xe32d2d
00e32c1b push esi
00e32c1c mov ecx edi
00e32c1e call dword ptr [0x1133b18]
00e32c24 mov edx dword ptr [ebx + 0x57e54]
00e32c2a mov cx word ptr [ebx + 0xc]
00e32c2e push 0
00e32c30 push esi
00e32c31 mov word ptr [ebx + edx*2 + 0x57e5c] cx
00e32c39 lea edx [eax - 2]
00e32c3c mov ecx dword ptr [ebx + 0x57e54]
00e32c42 mov dword ptr [ebp - 0x10] eax
00e32c45 mov word ptr [ebx + ecx*2 + 0x7531c] dx
00e32c4d mov ecx edi
00e32c4f mov edx dword ptr [ebp + 8]
00e32c52 call 0xe32e9a
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
