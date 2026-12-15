# FUN_00eeef7d (0x10ef7d)

- Ticket: T-328
- RVA: `0x10ef7d` / VA: `0xeeef7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 473 bytes, decoded 473 bytes, 106 instructions
- Body SHA256: `e8a598a3320068884993127b04a64093b679baaf79f3fb28c34f3253f63baaf6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x10ef7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10ef7d.txt`

<!-- procedure-contracts: 0x10ef7d -->

## Observed static contract
- Direct callees observed: 0x3339b4 (FUN_011139b4), 0x3339b4 (FUN_011139b4), 0x3339b4 (FUN_011139b4), 0x10d25c (FUN_00eed25c), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x10ef24 (FUN_00eeef24), 0x10eccb (FUN_00eeeccb)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 14, "jumps_conditional": 17, "jumps_direct": 12, "returns": 1}`
- Mnemonic profile: mov:33, cmp:15, call:14, je:13, jmp:12, push:5, pop:4, jne:3, and:1, xor:1, inc:1, ja:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeef151, 0xeef0a8, 0xeef084, 0xeef054, 0xeef048, 0xeef084, 0xeef109, 0xeef025

## Supported behavioral claims
This body a 106-instruction body over 473 retained bytes with 0 observed direct callers. Mnemonic profile: mov:33, cmp:15, call:14, je:13, jmp:12, push:5, pop:4, jne:3. Branch census: {"calls_direct": 14, "jumps_conditional": 17, "jumps_direct": 12, "returns": 1}. Resolved callees (sample): 0x3339b4 (FUN_011139b4), 0x3339b4 (FUN_011139b4), 0x3339b4 (FUN_011139b4), 0x10d25c (FUN_00eed25c), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10ef7d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 106 instructions)
```asm
00eeef7d push ebp
00eeef7e mov ebp esp
00eeef80 and esp 0xfffffff8
00eeef83 push ecx
00eeef84 cmp byte ptr [0x129aa0e] 0
00eeef8b push esi
00eeef8c jne 0xeef151
00eeef92 mov eax dword ptr [ebp + 8]
00eeef95 xor esi esi
00eeef97 inc esi
00eeef98 mov ecx 0x88aa5730
00eeef9d mov dword ptr [0xb65c0a8] esi
00eeefa3 cmp eax ecx
00eeefa5 ja 0xeef0a8
00eeefab je 0xeef084
00eeefb1 cmp eax 0xbbf36ba
00eeefb6 je 0xeef054
00eeefbc cmp eax 0x1b5b770d
00eeefc1 je 0xeef048
00eeefc7 cmp eax 0x4f985fc8
00eeefcc je 0xeef084
00eeefd2 cmp eax 0x55a30060
00eeefd7 je 0xeef109
00eeefdd cmp eax 0x5890986d
00eeefe2 je 0xeef025
00eeefe4 cmp eax 0x76598ab4
00eeefe9 je 0xeef002
00eeefeb cmp eax 0x7b55084e
00eeeff0 jne 0xeef151
00eeeff6 mov dword ptr [0x126c100] 0xeedf5e
00eef000 jmp 0xeef00c
00eef002 mov dword ptr [0x126c100] 0xeee6a2
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
