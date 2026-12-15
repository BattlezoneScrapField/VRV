# FUN_00e49ffc (0x69ffc)

- Ticket: T-326
- RVA: `0x69ffc` / VA: `0xe49ffc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 185 bytes, decoded 185 bytes, 63 instructions
- Body SHA256: `329c869fd9272e6a39548f93dd788fa2ddfeb053364389d6b0880072b44a31ba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x69ffc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x69ffc.txt`

<!-- procedure-contracts: 0x69ffc -->

## Observed static contract
- Direct callees observed: 0x6a4bf (FUN_00e4a4bf), 0x32f512 (FUN_0110f512), 0x32dd81 (FUN_0110dd81), 0x6a3f3 (FUN_00e4a3f3), 0x32f57a (FUN_0110f57a), 0x32f5a7 (FUN_0110f5a7), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x69f99 (FUN_00e49f45)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:18, mov:8, lea:8, call:8, pop:6, add:3, xor:2, test:2, jne:2, sub:1, cmp:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xe4a4bf, 0xe4a028, 0x1135504, 0x110f512, 0xe4a096, 0xe4a089, 0x11336f8

## Supported behavioral claims
This body a 63-instruction body over 185 retained bytes with 1 observed direct callers. Mnemonic profile: push:18, mov:8, lea:8, call:8, pop:6, add:3, xor:2, test:2. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x6a4bf (FUN_00e4a4bf), 0x32f512 (FUN_0110f512), 0x32dd81 (FUN_0110dd81), 0x6a3f3 (FUN_00e4a3f3), 0x32f57a (FUN_0110f57a), 0x32f5a7 (FUN_0110f5a7). Direct callers (sample): 0x69f99 (FUN_00e49f45). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x69ffc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00e49ffc push ebp
00e49ffd mov ebp esp
00e49fff sub esp 0x364
00e4a005 mov eax dword ptr [0x123c034]
00e4a00a xor eax ebp
00e4a00c mov dword ptr [ebp - 4] eax
00e4a00f push esi
00e4a010 mov esi ecx
00e4a012 push edi
00e4a013 lea edi [esi + 0x3c]
00e4a016 mov ecx edi
00e4a018 call 0xe4a4bf
00e4a01d add esi 0x20
00e4a020 cmp dword ptr [esi + 0x14] 8
00e4a024 jb 0xe4a028
00e4a026 mov esi dword ptr [esi]
00e4a028 push 0
00e4a02a push 0x1135504
00e4a02f lea eax [ebp - 0x364]
00e4a035 push esi
00e4a036 push eax
00e4a037 call 0x110f512
00e4a03c add esp 0x10
00e4a03f jmp 0xe4a096
00e4a041 test byte ptr [ebp - 0x35c] 0x10
00e4a048 jne 0xe4a089
00e4a04a push -1
00e4a04c lea eax [ebp - 0x330]
00e4a052 push eax
00e4a053 push 0x104
00e4a058 lea eax [ebp - 0x108]
00e4a05e push eax
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
