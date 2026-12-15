# FUN_00e1dc6f (0x3dc6f)

- Ticket: T-332
- RVA: `0x3dc6f` / VA: `0xe1dc6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 190 bytes, decoded 190 bytes, 69 instructions
- Body SHA256: `6a7fed4c865f751fcccad6c522980a76d5a1568ec9bb6370da8b5d83c1a53124`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x3dc6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3dc6f.txt`

<!-- procedure-contracts: 0x3dc6f -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x24d5ed (FUN_0102d5e6)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:18, push:10, pop:9, cmp:3, call:3, lea:3, movsd:3, jb:2, jmp:2, add:2, xor:2, sub:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 6
- Image immediates referenced: 0xe1dd1b, 0xe1dcb3, 0xe52e9b, 0xe1dd21, 0xe52e9b, 0xe1dcfc, 0xe1dcde, 0xe52e8d

## Supported behavioral claims
This body a 69-instruction body over 190 retained bytes with 1 observed direct callers. Mnemonic profile: mov:18, push:10, pop:9, cmp:3, call:3, lea:3, movsd:3, jb:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x24d5ed (FUN_0102d5e6). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3dc6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00e1dc6f push ebp
00e1dc70 mov ebp esp
00e1dc72 sub esp 0xc
00e1dc75 mov eax dword ptr [0x186a608]
00e1dc7a push ebx
00e1dc7b push esi
00e1dc7c mov esi dword ptr [0xb692618]
00e1dc82 mov dword ptr [ebp - 4] esi
00e1dc85 push edi
00e1dc86 cmp esi eax
00e1dc88 jb 0xe1dd1b
00e1dc8e test eax eax
00e1dc90 jne 0xe1dcb3
00e1dc92 push 0x10
00e1dc94 pop edi
00e1dc95 push 0xc0
00e1dc9a call 0xe52e9b
00e1dc9f mov ebx eax
00e1dca1 mov dword ptr [0x186a608] edi
00e1dca7 pop ecx
00e1dca8 mov dword ptr [ebp - 8] ebx
00e1dcab mov dword ptr [0x186a604] ebx
00e1dcb1 jmp 0xe1dd21
00e1dcb3 add eax eax
00e1dcb5 xor ecx ecx
00e1dcb7 push 0xc
00e1dcb9 pop edx
00e1dcba mov dword ptr [ebp - 8] eax
00e1dcbd mul edx
00e1dcbf seto cl
00e1dcc2 neg ecx
00e1dcc4 or ecx eax
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
