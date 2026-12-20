# FUN_00ff5baf (0x215baf)

- Ticket: T-607
- RVA: `0x215baf` / VA: `0xff5baf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 170 bytes, decoded 170 bytes, 55 instructions
- Body SHA256: `a8385d756b811489b5247bc56e6a4b793d5b0513325564dcafdaada29cb36572`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x215baf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x215baf.txt`

<!-- procedure-contracts: 0x215baf -->

## Observed static contract
- Direct callees observed: 0x215e36 (FUN_00ff5e36), 0x215c8e (FUN_00ff5c8e), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:15, call:3, je:3, pop:3, cmp:2, test:2, and:2, lea:1, movzx:1, jae:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xff5e36, 0xff5c03, 0xff5c03, 0xff5bed, 0xff5c8e, 0xff5c52, 0xff5c4c, 0x11bcfa4

## Supported behavioral claims
A 55-instruction body over 170 retained bytes with 0 observed direct callers. Mnemonic profile: mov:17, push:15, call:3, je:3, pop:3, cmp:2, test:2, and:2, lea:1, movzx:1, jae:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x215e36 (FUN_00ff5e36), 0x215c8e (FUN_00ff5c8e), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x215baf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00ff5baf push ebp
00ff5bb0 mov ebp esp
00ff5bb2 push ecx
00ff5bb3 push ebx
00ff5bb4 push esi
00ff5bb5 push edi
00ff5bb6 push dword ptr [ebp + 0x10]
00ff5bb9 lea eax [ebp - 1]
00ff5bbc mov esi ecx
00ff5bbe push 1
00ff5bc0 push eax
00ff5bc1 call 0xff5e36
00ff5bc6 mov cl byte ptr [ebp - 1]
00ff5bc9 mov bl al
00ff5bcb mov eax dword ptr [ebp + 0xc]
00ff5bce movzx edi cl
00ff5bd1 cmp edi eax
00ff5bd3 jae 0xff5c03
00ff5bd5 test bl bl
00ff5bd7 je 0xff5c03
00ff5bd9 test cl cl
00ff5bdb je 0xff5bed
00ff5bdd push dword ptr [ebp + 0x10]
00ff5be0 mov ecx esi
00ff5be2 push edi
00ff5be3 push dword ptr [ebp + 8]
00ff5be6 call 0xff5c8e
00ff5beb and bl al
00ff5bed mov eax dword ptr [ebp + 8]
00ff5bf0 mov ecx dword ptr [ebp + 0xc]
00ff5bf3 mov byte ptr [edi + eax] 0
00ff5bf7 mov byte ptr [eax + ecx - 1] 0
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
