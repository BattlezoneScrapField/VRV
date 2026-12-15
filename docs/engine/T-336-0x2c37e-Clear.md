# Clear (0x2c37e)

- Ticket: T-336
- RVA: `0x2c37e` / VA: `0xe0c37e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 249 bytes, decoded 249 bytes, 95 instructions
- Body SHA256: `218ac9bb8b2f3571a39818b9fedb709acb92e1f42c152e104393d1766a6f53bc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2c37e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c37e.txt`

<!-- procedure-contracts: 0x2c37e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x2ba23 (~MemoryPool<RakNet::RemoteClient*>), 0x480b6 (FUN_00e28042), 0x48214 (FUN_00e2819b), 0x4829b (FUN_00e28223), 0x2aab45 (FUN_0108a902)
- Branch census: `{"calls_indirect": 12, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:34, mov:26, call:12, add:6, cmp:4, pop:4, jle:2, jmp:2, jne:2, and:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0xe0c3f9, 0x1245d94, 0x1245d94, 0xe0c3e6, 0x1245d94, 0x1245d94, 0x1245d94, 0xe0c3ba

## Supported behavioral claims
This body a 95-instruction body over 249 retained bytes with 5 observed direct callers. Mnemonic profile: push:34, mov:26, call:12, add:6, cmp:4, pop:4, jle:2, jmp:2. Branch census: {"calls_indirect": 12, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ba23 (~MemoryPool<RakNet::RemoteClient*>), 0x480b6 (FUN_00e28042), 0x48214 (FUN_00e2819b), 0x4829b (FUN_00e28223), 0x2aab45 (FUN_0108a902). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2c37e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 95 instructions)
```asm
00e0c37e push ebp
00e0c37f mov ebp esp
00e0c381 push ebx
00e0c382 mov ebx ecx
00e0c384 push esi
00e0c385 mov esi dword ptr [ebp + 0xc]
00e0c388 push edi
00e0c389 cmp dword ptr [ebx + 8] 0
00e0c38d mov edi dword ptr [ebp + 8]
00e0c390 jle 0xe0c3f9
00e0c392 mov eax dword ptr [ebx]
00e0c394 push esi
00e0c395 push edi
00e0c396 mov dword ptr [ebp + 0xc] eax
00e0c399 push dword ptr [eax]
00e0c39b call dword ptr [0x1245d94]
00e0c3a1 mov eax dword ptr [ebp + 0xc]
00e0c3a4 push esi
00e0c3a5 push edi
00e0c3a6 push dword ptr [eax + 8]
00e0c3a9 call dword ptr [0x1245d94]
00e0c3af mov ecx dword ptr [ebp + 0xc]
00e0c3b2 add esp 0x18
00e0c3b5 mov eax dword ptr [ecx + 0xc]
00e0c3b8 jmp 0xe0c3e6
00e0c3ba call dword ptr [0x1245d94]
00e0c3c0 mov eax dword ptr [ebp + 0xc]
00e0c3c3 push esi
00e0c3c4 push edi
00e0c3c5 push dword ptr [eax]
00e0c3c7 call dword ptr [0x1245d94]
00e0c3cd mov eax dword ptr [ebp + 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
