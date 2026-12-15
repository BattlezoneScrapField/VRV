# FUN_00e4b0cf (0x6b0cf)

- Ticket: T-326
- RVA: `0x6b0cf` / VA: `0xe4b0cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 150 bytes, decoded 150 bytes, 53 instructions
- Body SHA256: `eefa8d5c84b0d32f6d8108e4b6980833d83a3cdf92513783a4871202cd8816d2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x6b0cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6b0cf.txt`

<!-- procedure-contracts: 0x6b0cf -->

## Observed static contract
- Direct callees observed: 0x6af67 (FUN_00e4af67), 0x16fb9 (FUN_00df6fb9), 0x65962 (FUN_00e45962), 0x73ae0 (__alloca_probe_16), 0x7458d (memset), 0x32d683 (FUN_0110d683), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:16, mov:11, call:8, xor:3, lea:3, test:2, jmp:2, add:2, pop:2, je:1, jne:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0xe4af67, 0xe4b107, 0xdf6fb9, 0xe4b0fa, 0xe4b0fd, 0xe45962, 0xe4b152

## Supported behavioral claims
This body a 53-instruction body over 150 retained bytes with 0 observed direct callers. Mnemonic profile: push:16, mov:11, call:8, xor:3, lea:3, test:2, jmp:2, add:2. Branch census: {"calls_direct": 8, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x6af67 (FUN_00e4af67), 0x16fb9 (FUN_00df6fb9), 0x65962 (FUN_00e45962), 0x73ae0 (__alloca_probe_16), 0x7458d (memset), 0x32d683 (FUN_0110d683). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6b0cf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00e4b0cf push ebp
00e4b0d0 mov ebp esp
00e4b0d2 push ecx
00e4b0d3 mov eax dword ptr [0x123c034]
00e4b0d8 xor eax ebp
00e4b0da mov dword ptr [ebp - 4] eax
00e4b0dd push esi
00e4b0de push edi
00e4b0df mov esi ecx
00e4b0e1 call 0xe4af67
00e4b0e6 test al al
00e4b0e8 je 0xe4b107
00e4b0ea lea ecx [esi + 0x3c]
00e4b0ed call 0xdf6fb9
00e4b0f2 test al al
00e4b0f4 jne 0xe4b0fa
00e4b0f6 xor ecx ecx
00e4b0f8 jmp 0xe4b0fd
00e4b0fa mov ecx dword ptr [esi + 0x44]
00e4b0fd push dword ptr [ebp + 8]
00e4b100 call 0xe45962
00e4b105 jmp 0xe4b152
00e4b107 mov esi dword ptr [ebp + 8]
00e4b10a lea eax [esi + 1]
00e4b10d call 0xe53ae0
00e4b112 mov edi esp
00e4b114 push esi
00e4b115 push 0x20
00e4b117 push edi
00e4b118 call 0xe5458d
00e4b11d add esp 0xc
00e4b120 mov byte ptr [edi + esi] 0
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
