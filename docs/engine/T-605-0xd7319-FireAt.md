# FireAt (0xd7319)

- Ticket: T-605
- RVA: `0xd7319` / VA: `0xeb7319`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 248 bytes, decoded 248 bytes, 91 instructions
- Body SHA256: `62ece26b9fcaeb913da35abfec6b642824ddce7d6690ffdb6650f7f8177c3fe5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd7319.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7319.txt`

<!-- procedure-contracts: 0xd7319 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1346e8 (FUN_00f146e8), 0x134769 (FUN_00f14769), 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc), 0xd7554 (FUN_00eb7554), 0xd7411 (FUN_00eb7411), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:26, push:17, call:12, lea:10, je:6, test:5, pop:4, xor:2, cmp:2, sub:1, add:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb7403, 0xeb7402, 0xf146e8, 0xf14769, 0xdeb37d, 0xeb7402

## Supported behavioral claims
A 91-instruction body over 248 retained bytes with 0 observed direct callers. Mnemonic profile: mov:26, push:17, call:12, lea:10, je:6, test:5, pop:4, xor:2, cmp:2, sub:1, add:1, jne:1. Branch census: {"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1346e8 (FUN_00f146e8), 0x134769 (FUN_00f14769), 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc), 0xd7554 (FUN_00eb7554). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd7319; no runtime behavior is claimed.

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
00eb7319 push ebp
00eb731a mov ebp esp
00eb731c sub esp 0x38
00eb731f mov eax dword ptr [0x123c034]
00eb7324 xor eax ebp
00eb7326 mov dword ptr [ebp - 4] eax
00eb7329 mov ecx dword ptr [ebp + 8]
00eb732c push ebx
00eb732d mov ebx dword ptr [ebp + 0xc]
00eb7330 push esi
00eb7331 call 0xdeb37d
00eb7336 mov esi eax
00eb7338 test esi esi
00eb733a je 0xeb7403
00eb7340 push edi
00eb7341 mov edi dword ptr [esi + 0x4b8]
00eb7347 test edi edi
00eb7349 je 0xeb7402
00eb734f mov edx dword ptr [esi]
00eb7351 mov ecx esi
00eb7353 call dword ptr [edx + 0x16c]
00eb7359 push eax
00eb735a mov ecx edi
00eb735c call 0xf146e8
00eb7361 mov ecx edi
00eb7363 call 0xf14769
00eb7368 mov ecx ebx
00eb736a call 0xdeb37d
00eb736f mov edi eax
00eb7371 test edi edi
00eb7373 je 0xeb7402
00eb7379 push edi
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
