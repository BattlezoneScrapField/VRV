# FUN_00eccc4f (0xecc4f)

- Ticket: T-330
- RVA: `0xecc4f` / VA: `0xeccc4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 28 instructions
- Body SHA256: `24b23435388815c4d938f2fa8b7e4e4a8853211e1ae4d077639498e5f2d866d5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xecc4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecc4f.txt`

<!-- procedure-contracts: 0xecc4f -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xed3dd (FUN_00ecd3dd)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:8, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeccc89, 0xe5458d, 0xecd3dd, 0x1190bb8, 0xeccc8b

## Supported behavioral claims
This body a 28-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:8, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xed3dd (FUN_00ecd3dd). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecc4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eccc4f push ebp
00eccc50 mov ebp esp
00eccc52 push ecx
00eccc53 push esi
00eccc54 push edi
00eccc55 mov edi 0x80
00eccc5a mov ecx 0x14b3f30
00eccc5f push edi
00eccc60 call 0x110c613
00eccc65 mov esi eax
00eccc67 mov dword ptr [ebp - 4] esi
00eccc6a test esi esi
00eccc6c je 0xeccc89
00eccc6e push edi
00eccc6f push 0
00eccc71 push esi
00eccc72 call 0xe5458d
00eccc77 add esp 0xc
00eccc7a mov ecx esi
00eccc7c call 0xecd3dd
00eccc81 mov dword ptr [esi] 0x1190bb8
00eccc87 jmp 0xeccc8b
00eccc89 xor esi esi
00eccc8b pop edi
00eccc8c mov eax esi
00eccc8e pop esi
00eccc8f leave
00eccc90 ret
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
