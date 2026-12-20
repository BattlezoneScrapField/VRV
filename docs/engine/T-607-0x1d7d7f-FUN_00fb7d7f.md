# FUN_00fb7d7f (0x1d7d7f)

- Ticket: T-607
- RVA: `0x1d7d7f` / VA: `0xfb7d7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 195 bytes, decoded 195 bytes, 49 instructions
- Body SHA256: `7677077f302a53c8af7a64d88ae2e9f0bc28ca30bff7238541628bd92568fd00`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d7d7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d7d7f.txt`

<!-- procedure-contracts: 0x1d7d7f -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x32d6a8 (FUN_0110d6a8), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225)
- Direct callers observed (3 total): 0x1d0a5f (FUN_00fb096a), 0x1d0b40 (FUN_00fb096a), 0x1d32a7 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:10, call:5, pop:5, cmp:3, test:2, je:2, sub:1, jb:1, xor:1, jne:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb7e3e, 0xfb7e3e, 0x111344a, 0xfb7e03, 0x11b1fcc, 0x11b1fb0, 0x11b1f84, 0x110d6a8

## Supported behavioral claims
A 49-instruction body over 195 retained bytes with 3 observed direct callers. Mnemonic profile: mov:13, push:10, call:5, pop:5, cmp:3, test:2, je:2, sub:1, jb:1, xor:1, jne:1, add:1. Branch census: {"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x32d6a8 (FUN_0110d6a8), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1d0a5f (FUN_00fb096a), 0x1d0b40 (FUN_00fb096a), 0x1d32a7 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d7d7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00fb7d7f push ebx
00fb7d80 mov eax ecx
00fb7d82 sub eax dword ptr [0xb6d8e88]
00fb7d88 push esi
00fb7d89 push edi
00fb7d8a cmp eax 0xbb8
00fb7d8f jb 0xfb7e3e
00fb7d95 test ecx ecx
00fb7d97 je 0xfb7e3e
00fb7d9d mov dword ptr [0xb6d8e88] ecx
00fb7da3 xor esi esi
00fb7da5 mov edi dword ptr [esi*4 + 0x129b910]
00fb7dac mov ebx dword ptr [esi*4 + 0x129b310]
00fb7db3 push edi
00fb7db4 call 0x111344a
00fb7db9 pop ecx
00fb7dba test eax eax
00fb7dbc jne 0xfb7e03
00fb7dbe push edi
00fb7dbf push esi
00fb7dc0 push 0x11b1fcc
00fb7dc5 push 0xb642054
00fb7dca mov dword ptr [0xb642060] 0x11b1fb0
00fb7dd4 mov dword ptr [0xb642058] 0x11b1f84
00fb7dde mov dword ptr [0xb64205c] 0x483
00fb7de8 mov dword ptr [0xb642064] 2
00fb7df2 mov byte ptr [0xb642069] 1
00fb7df9 call 0x110d6a8
00fb7dfe add esp 0x10
00fb7e01 jmp 0xfb7e31
00fb7e03 mov ecx eax
00fb7e05 call 0x111426b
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
