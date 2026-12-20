# CountThreats (0xd564f)

- Ticket: T-604
- RVA: `0xd564f` / VA: `0xeb564f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 221 bytes, decoded 221 bytes, 72 instructions
- Body SHA256: `e86dd892e62bc6ab9efe0a10ae646bc97831b83a846c2f6a5f643906bd2cc2e2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd564f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd564f.txt`

<!-- procedure-contracts: 0xd564f -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0x16830c (FUN_00f482f9)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:22, push:6, call:6, test:5, and:4, je:3, jne:3, movss:3, pop:3, jmp:2, subss:2, mulss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 11
- Image immediates referenced: 0xf36c88, 0xeb5729, 0xeb571b, 0xdeca1e, 0xeb5712, 0xdeca1e, 0xeb5712, 0xeb5712

## Supported behavioral claims
A 72-instruction body over 221 retained bytes with 1 observed direct caller. Mnemonic profile: mov:22, push:6, call:6, test:5, and:4, je:3, jne:3, movss:3, pop:3, jmp:2, subss:2, mulss:2. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x16830c (FUN_00f482f9). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd564f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00eb564f push ebp
00eb5650 mov ebp esp
00eb5652 sub esp 0xc
00eb5655 mov eax dword ptr [ebp + 0x10]
00eb5658 mov ecx dword ptr [ebp + 8]
00eb565b push ebx
00eb565c mov ebx dword ptr [ebp + 0xc]
00eb565f mov dword ptr [ebp - 8] eax
00eb5662 and dword ptr [ebx] 0
00eb5665 and dword ptr [eax] 0
00eb5668 call 0xf36c88
00eb566d mov ecx eax
00eb566f mov dword ptr [ebp - 4] ecx
00eb5672 test ecx ecx
00eb5674 je 0xeb5729
00eb567a mov eax dword ptr [0x126d838]
00eb567f push esi
00eb5680 push edi
00eb5681 mov dword ptr [ebp - 0xc] eax
00eb5684 mov esi dword ptr [eax + 4]
00eb5687 jmp 0xeb571b
00eb568c mov eax dword ptr [edi + 0x2e8]
00eb5692 and eax 0xf
00eb5695 push eax
00eb5696 call 0xdeca1e
00eb569b test al al
00eb569d jne 0xeb5712
00eb569f mov eax dword ptr [edi + 0x46c]
00eb56a5 mov ecx dword ptr [ebp - 4]
00eb56a8 shr eax 0xa
00eb56ab and eax 0xf
00eb56ae push eax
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
