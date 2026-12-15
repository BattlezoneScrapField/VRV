# `eh_vector_destructor_iterator' (0x7366c)

- Ticket: T-338
- RVA: `0x7366c` / VA: `0xe5366c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 36 instructions
- Body SHA256: `c10d3ced1bc78eee0379dc32f4f9077bce559d8731e9642601355683d1233dbb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x7366c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x7366c.txt`

<!-- procedure-contracts: 0x7366c -->

## Observed static contract
- Direct callees observed: 0x74370 (__SEH_prolog4), 0x736e1 (FUN_00e536e1)
- Direct callers observed (126 total): 0x1065c (FUN_00df0623), 0x106fa (FUN_00df06c1), 0x10798 (FUN_00df075f), 0x1f7d6 (FUN_00dff79d), 0x25953 (FUN_00e05900), 0x2788c (FUN_00e07857), 0x282a7 (FUN_00e0826e), 0x283fc (FUN_00e083c3)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, call:4, pop:4, push:2, imul:1, add:1, and:1, dec:1, test:1, je:1, sub:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x12150e0, 0xe54370, 0xe536b2, 0x1133d74, 0xe53693, 0xe536e1

## Supported behavioral claims
This body a 36-instruction body over 105 retained bytes with 126 observed direct callers. Mnemonic profile: mov:16, call:4, pop:4, push:2, imul:1, add:1, and:1, dec:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74370 (__SEH_prolog4), 0x736e1 (FUN_00e536e1). Direct callers (sample): 0x1065c (FUN_00df0623), 0x106fa (FUN_00df06c1), 0x10798 (FUN_00df075f), 0x1f7d6 (FUN_00dff79d), 0x25953 (FUN_00e05900), 0x2788c (FUN_00e07857). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x7366c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e5366c push 0xc
00e5366e push 0x12150e0
00e53673 call 0xe54370
00e53678 mov byte ptr [ebp - 0x19] 0
00e5367c mov ebx dword ptr [ebp + 0xc]
00e5367f mov eax ebx
00e53681 mov edi dword ptr [ebp + 0x10]
00e53684 imul eax edi
00e53687 mov esi dword ptr [ebp + 8]
00e5368a add esi eax
00e5368c mov dword ptr [ebp + 8] esi
00e5368f and dword ptr [ebp - 4] 0
00e53693 mov eax edi
00e53695 dec edi
00e53696 mov dword ptr [ebp + 0x10] edi
00e53699 test eax eax
00e5369b je 0xe536b2
00e5369d sub esi ebx
00e5369f mov dword ptr [ebp + 8] esi
00e536a2 mov ecx dword ptr [ebp + 0x14]
00e536a5 call dword ptr [0x1133d74]
00e536ab mov ecx esi
00e536ad call dword ptr [ebp + 0x14]
00e536b0 jmp 0xe53693
00e536b2 mov al 1
00e536b4 mov byte ptr [ebp - 0x19] al
00e536b7 mov dword ptr [ebp - 4] 0xfffffffe
00e536be call 0xe536e1
00e536c3 mov ecx dword ptr [ebp - 0x10]
00e536c6 mov dword ptr fs:[0] ecx
00e536cd pop ecx
00e536ce pop edi
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
