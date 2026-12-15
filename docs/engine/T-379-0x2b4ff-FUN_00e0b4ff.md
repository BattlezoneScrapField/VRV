# FUN_00e0b4ff (0x2b4ff)

- Ticket: T-379
- RVA: `0x2b4ff` / VA: `0xe0b4ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 43 instructions
- Body SHA256: `b2278c93f62f89ef03ff6b33734f9a69fa3f962f838da940079d900ca3c260dc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0x2b4ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b4ff.txt`

<!-- procedure-contracts: 0x2b4ff -->

## Observed static contract
- Direct callees observed: 0x29388f (FUN_0107388f), 0x293ad4 (FUN_01073ad4), 0x293ad4 (FUN_01073ad4), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0x1e52cf (FUN_00fc445d), 0x2980e0 (unnamed), 0x2a4a53 (FUN_01084099), 0x2a5a7f (FUN_01084099)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:9, xor:4, call:4, test:2, lea:2, jmp:2, pop:2, jne:1, je:1, inc:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0x107388f, 0xe0b54a, 0x1073ad4, 0xe0b546, 0xe0b536, 0xe0b550, 0xe0b550

## Supported behavioral claims
This body a 43-instruction body over 97 retained bytes with 4 observed direct callers. Mnemonic profile: mov:10, push:9, xor:4, call:4, test:2, lea:2, jmp:2, pop:2, jne:1, je:1, inc:1, dec:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x29388f (FUN_0107388f), 0x293ad4 (FUN_01073ad4), 0x293ad4 (FUN_01073ad4), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1e52cf (FUN_00fc445d), 0x2980e0 (unnamed), 0x2a4a53 (FUN_01084099), 0x2a5a7f (FUN_01084099). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b4ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00e0b4ff push ebp
00e0b500 mov ebp esp
00e0b502 push ecx
00e0b503 push ecx
00e0b504 mov eax dword ptr [0x123c034]
00e0b509 xor eax ebp
00e0b50b mov dword ptr [ebp - 4] eax
00e0b50e push esi
00e0b50f push edi
00e0b510 mov edi dword ptr [ebp + 8]
00e0b513 mov esi ecx
00e0b515 call 0x107388f
00e0b51a mov ecx esi
00e0b51c push 1
00e0b51e push 0x20
00e0b520 test al al
00e0b522 jne 0xe0b54a
00e0b524 lea eax [ebp - 8]
00e0b527 push eax
00e0b528 call 0x1073ad4
00e0b52d test al al
00e0b52f je 0xe0b546
00e0b531 xor edx edx
00e0b533 lea esi [ebp - 5]
00e0b536 mov cl byte ptr [esi]
00e0b538 mov byte ptr [edi + edx] cl
00e0b53b inc edx
00e0b53c dec esi
00e0b53d cmp edx 4
00e0b540 jb 0xe0b536
00e0b542 mov al 1
00e0b544 jmp 0xe0b550
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
