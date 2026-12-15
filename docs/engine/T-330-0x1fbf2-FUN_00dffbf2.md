# FUN_00dffbf2 (0x1fbf2)

- Ticket: T-330
- RVA: `0x1fbf2` / VA: `0xdffbf2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 30 instructions
- Body SHA256: `5d40e746a9dc5641df190e975050398bf273173d93fd48af13e943f273a90471`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fbf2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fbf2.txt`

<!-- procedure-contracts: 0x1fbf2 -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x72ea4 (free), 0x2011a (FUN_00e0011a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:6, call:5, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11a2c2c, 0xe52ea4, 0xe52ea4, 0xe0011a, 0xdffc43, 0xdffc36, 0x110c88b, 0xdffc43

## Supported behavioral claims
This body a 30-instruction body over 88 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:6, call:5, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x72ea4 (free), 0x2011a (FUN_00e0011a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fbf2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00dffbf2 push ebp
00dffbf3 mov ebp esp
00dffbf5 push esi
00dffbf6 mov esi ecx
00dffbf8 push dword ptr [esi + 0x298]
00dffbfe mov dword ptr [esi] 0x11a2c2c
00dffc04 call 0xe52ea4
00dffc09 push dword ptr [esi + 0x234]
00dffc0f call 0xe52ea4
00dffc14 pop ecx
00dffc15 pop ecx
00dffc16 mov ecx esi
00dffc18 call 0xe0011a
00dffc1d test byte ptr [ebp + 8] 1
00dffc21 je 0xdffc43
00dffc23 test byte ptr [ebp + 8] 4
00dffc27 jne 0xdffc36
00dffc29 push esi
00dffc2a mov ecx 0x159e410
00dffc2f call 0x110c88b
00dffc34 jmp 0xdffc43
00dffc36 push 0x2a0
00dffc3b push esi
00dffc3c call 0xdeabb0
00dffc41 pop ecx
00dffc42 pop ecx
00dffc43 mov eax esi
00dffc45 pop esi
00dffc46 pop ebp
00dffc47 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
