# FUN_00f1fa1b (0x13fa1b)

- Ticket: T-512
- RVA: `0x13fa1b` / VA: `0xf1fa1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 193 bytes, decoded 193 bytes, 65 instructions
- Body SHA256: `d89b2e1d4c3079e891998acce2ca71bed337643c7918a1fb819dae0b56d63c68`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-512-0x13fa1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13fa1b.txt`

<!-- procedure-contracts: 0x13fa1b -->

## Observed static contract
- Direct callees observed: 0x15490b (FUN_00f3490b), 0x1f3296 (FUN_00fd3296), 0x1f3296 (FUN_00fd3296), 0x32c613 (FUN_0110c613), 0xe111 (FUN_00dee111), 0x24c87b (FUN_0102c87b), 0x25babc (FUN_0103babc)
- Direct callers observed (1 total): 0x1882a1 (FUN_00f6828e)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:29, push:10, call:7, pop:6, test:3, jne:2, je:1, jmp:1, xor:1, rep movsd:1, lea:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xf3490b, 0x119cb94, 0xfd3296, 0xf1fa6a, 0x119cba0, 0xfd3296, 0xf1fa6a, 0x110c613

## Supported behavioral claims
A 65-instruction body over 193 retained bytes with 1 observed direct caller. Mnemonic profile: mov:29, push:10, call:7, pop:6, test:3, jne:2, je:1, jmp:1, xor:1, rep movsd:1, lea:1, inc:1. Branch census: {"calls_direct": 7, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15490b (FUN_00f3490b), 0x1f3296 (FUN_00fd3296), 0x1f3296 (FUN_00fd3296), 0x32c613 (FUN_0110c613), 0xe111 (FUN_00dee111), 0x24c87b (FUN_0102c87b). Direct callers (sample): 0x1882a1 (FUN_00f6828e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13fa1b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00f1fa1b push ebp
00f1fa1c mov ebp esp
00f1fa1e push ecx
00f1fa1f push ebx
00f1fa20 push esi
00f1fa21 push edi
00f1fa22 push dword ptr [ebp + 8]
00f1fa25 mov ebx ecx
00f1fa27 call 0xf3490b
00f1fa2c push 0xb
00f1fa2e mov edx 0x119cb94
00f1fa33 mov dword ptr [ebx + 0x5a0] ebx
00f1fa39 mov ecx ebx
00f1fa3b call 0xfd3296
00f1fa40 mov dword ptr [ebx + 0x728] eax
00f1fa46 pop ecx
00f1fa47 test eax eax
00f1fa49 jne 0xf1fa6a
00f1fa4b push 8
00f1fa4d mov edx 0x119cba0
00f1fa52 mov ecx ebx
00f1fa54 call 0xfd3296
00f1fa59 mov dword ptr [ebx + 0x728] eax
00f1fa5f pop ecx
00f1fa60 test eax eax
00f1fa62 jne 0xf1fa6a
00f1fa64 mov dword ptr [ebx + 0x728] ebx
00f1fa6a push 0x3c
00f1fa6c mov ecx 0x14ad930
00f1fa71 call 0x110c613
00f1fa76 mov dword ptr [ebp - 4] eax
00f1fa79 test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t512.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t512.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-512` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
