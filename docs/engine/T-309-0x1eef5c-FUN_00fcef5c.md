# FUN_00fcef5c (0x1eef5c)

- Ticket: T-309
- RVA: `0x1eef5c` / VA: `0xfcef5c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 55 instructions
- Body SHA256: `aad5a9ccb7e0eadeb4820137dd1d9f9c2e1c51762ea69731d4e9ece009b26112`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1eef5c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eef5c.txt`

<!-- procedure-contracts: 0x1eef5c -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1efa25 (FUN_00fcf9b8)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:15, push:14, call:5, cmp:4, je:4, pop:3, xor:2, jne:2, lea:2, test:2, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0x1185e00, 0xfcefd2, 0xfcefa5, 0xfcefa5, 0xfcefd2, 0xfcefd2, 0xfcefd2

## Supported behavioral claims
This body a 55-instruction body over 135 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:14, call:5, cmp:4, je:4, pop:3, xor:2, jne:2. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1efa25 (FUN_00fcf9b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eef5c; no runtime behavior is claimed.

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
00fcef5c push ebp
00fcef5d mov ebp esp
00fcef5f push ecx
00fcef60 push ecx
00fcef61 mov eax dword ptr [0x123c034]
00fcef66 xor eax ebp
00fcef68 mov dword ptr [ebp - 4] eax
00fcef6b push ebx
00fcef6c push esi
00fcef6d mov esi dword ptr [ebp + 8]
00fcef70 mov ebx 0x1185e00
00fcef75 push edi
00fcef76 mov edi ecx
00fcef78 cmp byte ptr [esi + 0xe] 0
00fcef7c jne 0xfcefd2
00fcef7e mov eax dword ptr [esi]
00fcef80 lea ecx [ebp - 5]
00fcef83 push ebx
00fcef84 push 1
00fcef86 push ecx
00fcef87 mov ecx esi
00fcef89 call dword ptr [eax + 0xa4]
00fcef8f cmp byte ptr [ebp - 5] 0
00fcef93 je 0xfcefa5
00fcef95 mov ecx dword ptr [edi + 0xf4]
00fcef9b test ecx ecx
00fcef9d je 0xfcefa5
00fcef9f mov eax dword ptr [ecx]
00fcefa1 push esi
00fcefa2 call dword ptr [eax + 0x6c]
00fcefa5 cmp byte ptr [esi + 0xe] 0
00fcefa9 jne 0xfcefd2
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
