# FUN_00ebc99a (0xdc99a)

- Ticket: T-332
- RVA: `0xdc99a` / VA: `0xebc99a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `35c63cc33ab0e038dd79f29f2013df35e4da22620026888c16a610ab00a57441`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdc99a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc99a.txt`

<!-- procedure-contracts: 0xdc99a -->

## Observed static contract
- Direct callees observed: 0xdc852 (FUN_00ebc852), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x10bfd (FUN_00df0bf7)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ec72, 0x123c034, 0x118e068, 0xebc852, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xdc852 (FUN_00ebc852), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x10bfd (FUN_00df0bf7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdc99a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00ebc99a push ebp
00ebc99b mov ebp esp
00ebc99d push -1
00ebc99f push 0x111ec72
00ebc9a4 mov eax dword ptr fs:[0]
00ebc9aa push eax
00ebc9ab push esi
00ebc9ac mov eax dword ptr [0x123c034]
00ebc9b1 xor eax ebp
00ebc9b3 push eax
00ebc9b4 lea eax [ebp - 0xc]
00ebc9b7 mov dword ptr fs:[0] eax
00ebc9bd mov esi ecx
00ebc9bf mov dword ptr [esi] 0x118e068
00ebc9c5 call 0xebc852
00ebc9ca mov ecx esi
00ebc9cc mov dword ptr [esi + 0x11c] 0x13
00ebc9d6 call 0xec6af8
00ebc9db mov ecx dword ptr [ebp - 0xc]
00ebc9de mov dword ptr fs:[0] ecx
00ebc9e5 pop ecx
00ebc9e6 pop esi
00ebc9e7 leave
00ebc9e8 ret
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
