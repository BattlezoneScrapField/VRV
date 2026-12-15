# FUN_00dfe4dd (0x1e4dd)

- Ticket: T-304
- RVA: `0x1e4dd` / VA: `0xdfe4dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 51 instructions
- Body SHA256: `13d03ab0983fda2b36de0ddbcc8a5aa1f8b9e7e34806be95aae04663a4e93064`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-304-0x1e4dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e4dd.txt`

<!-- procedure-contracts: 0x1e4dd -->

## Observed static contract
- Direct callees observed: 0x238a36 (FUN_01018a36), 0x1693aa (FUN_00f493aa), 0x16929d (FUN_00f4929d)
- Direct callers observed (7 total): 0x14458d (FUN_00f22e51), 0x1445ed (FUN_00f22e51), 0x14464d (FUN_00f22e51), 0x159156 (FUN_00f37a45), 0x15b62d (FUN_00f37a45), 0x15b6b0 (FUN_00f37a45), 0x16a65e (FUN_00f4a637)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:13, mov:12, pop:6, call:4, test:3, je:3, cmp:2, jne:2, jmp:2, and:1, add:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xdfe551, 0xdfe551, 0x119f2c0, 0x1133908, 0xdfe551, 0x1018a36, 0xdfe52e, 0x11a21a4

## Supported behavioral claims
This body a 51-instruction body over 125 retained bytes with 7 observed direct callers. Mnemonic profile: push:13, mov:12, pop:6, call:4, test:3, je:3, cmp:2, jne:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x238a36 (FUN_01018a36), 0x1693aa (FUN_00f493aa), 0x16929d (FUN_00f4929d). Direct callers (sample): 0x14458d (FUN_00f22e51), 0x1445ed (FUN_00f22e51), 0x14464d (FUN_00f22e51), 0x159156 (FUN_00f37a45), 0x15b62d (FUN_00f37a45), 0x15b6b0 (FUN_00f37a45). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e4dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00dfe4dd push ebp
00dfe4de mov ebp esp
00dfe4e0 and esp 0xfffffff8
00dfe4e3 push ecx
00dfe4e4 push ebx
00dfe4e5 push esi
00dfe4e6 mov esi dword ptr [ebp + 0x10]
00dfe4e9 mov ebx edx
00dfe4eb mov dword ptr [esp + 8] ecx
00dfe4ef push edi
00dfe4f0 test esi esi
00dfe4f2 je 0xdfe551
00dfe4f4 cmp byte ptr [esi] 0
00dfe4f7 je 0xdfe551
00dfe4f9 push 0x119f2c0
00dfe4fe push esi
00dfe4ff call dword ptr [0x1133908]
00dfe505 pop ecx
00dfe506 pop ecx
00dfe507 test eax eax
00dfe509 je 0xdfe551
00dfe50b mov ecx esi
00dfe50d call 0x1018a36
00dfe512 mov edi eax
00dfe514 test edi edi
00dfe516 jne 0xdfe52e
00dfe518 mov ecx dword ptr [esp + 0xc]
00dfe51c mov edx ebx
00dfe51e push esi
00dfe51f push 0x11a21a4
00dfe524 push dword ptr [ebp + 8]
00dfe527 call 0xf493aa
```

## Acceptance
The per-RVA result in [acceptance-t304.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t304.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-304` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
