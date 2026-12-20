# GetObjInfo (0xd44be)

- Ticket: T-604
- RVA: `0xd44be` / VA: `0xeb44be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 302 bytes, decoded 302 bytes, 108 instructions
- Body SHA256: `7dc9283580031d548a8d0b7d75323357ca098f68a139484d1aa43583f434e7b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd44be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd44be.txt`

<!-- procedure-contracts: 0xd44be -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x156c88 (FUN_00f36c88), 0xd97b8 (FUN_00eb97b8), 0xd8d27 (FUN_00eb8d27), 0x134818 (FUN_00f14818), 0x134818 (FUN_00f14818), 0x134818 (FUN_00f14818)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 9, "returns": 1}`
- Mnemonic profile: mov:19, push:17, je:13, test:10, jmp:9, call:8, add:7, pop:6, cmp:4, sub:4, lea:3, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe5458d, 0xf36c88, 0xeb44ea, 0xeb45e8, 0xeb454f, 0xeb4542, 0xeb453a, 0xeb4532

## Supported behavioral claims
A 108-instruction body over 302 retained bytes with 0 observed direct callers. Mnemonic profile: mov:19, push:17, je:13, test:10, jmp:9, call:8, add:7, pop:6, cmp:4, sub:4, lea:3, jne:2. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 9, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x156c88 (FUN_00f36c88), 0xd97b8 (FUN_00eb97b8), 0xd8d27 (FUN_00eb8d27), 0x134818 (FUN_00f14818), 0x134818 (FUN_00f14818). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd44be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 108 instructions)
```asm
00eb44be push ebp
00eb44bf mov ebp esp
00eb44c1 push ebx
00eb44c2 push esi
00eb44c3 mov esi dword ptr [ebp + 0x10]
00eb44c6 push 0x40
00eb44c8 pop ebx
00eb44c9 push ebx
00eb44ca push 0
00eb44cc push esi
00eb44cd call 0xe5458d
00eb44d2 mov ecx dword ptr [ebp + 8]
00eb44d5 add esp 0xc
00eb44d8 call 0xf36c88
00eb44dd mov ecx eax
00eb44df test ecx ecx
00eb44e1 jne 0xeb44ea
00eb44e3 xor al al
00eb44e5 jmp 0xeb45e8
00eb44ea mov eax dword ptr [ebp + 0xc]
00eb44ed push edi
00eb44ee mov edi dword ptr [ecx + 0x478]
00eb44f4 cmp eax 4
00eb44f7 jg 0xeb454f
00eb44f9 je 0xeb4542
00eb44fb sub eax 0
00eb44fe je 0xeb453a
00eb4500 sub eax 1
00eb4503 je 0xeb4532
00eb4505 sub eax 1
00eb4508 je 0xeb4527
00eb450a sub eax 1
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
