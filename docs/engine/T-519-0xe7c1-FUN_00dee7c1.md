# FUN_00dee7c1 (0xe7c1)

- Ticket: T-519
- RVA: `0xe7c1` / VA: `0xdee7c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 34 instructions
- Body SHA256: `48a52400d2bd40a19c097ed8feeb8811383cd30064961654ae3e8b0719279b43`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0xe7c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe7c1.txt`

<!-- procedure-contracts: 0xe7c1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0xb8953 (FUN_00e988fe), 0xb8c2f (FUN_00e98be6), 0x138848 (FUN_00f187f3), 0x13aa02 (FUN_00f1a9b9), 0x14c660 (FUN_00f2c610), 0x14da8e (FUN_00f2da28)
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, lea:4, cmp:4, push:3, pop:3, inc:2, jl:2, xor:1, test:1, jle:1, je:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdee7f3, 0xdee7eb, 0xdee7dd, 0xdee7f2, 0xdee811, 0xdee800

## Supported behavioral claims
A 34-instruction body over 85 retained bytes with 6 observed direct callers. Mnemonic profile: mov:7, lea:4, cmp:4, push:3, pop:3, inc:2, jl:2, xor:1, test:1, jle:1, je:1, add:1. Branch census: {"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb8953 (FUN_00e988fe), 0xb8c2f (FUN_00e98be6), 0x138848 (FUN_00f187f3), 0x13aa02 (FUN_00f1a9b9), 0x14c660 (FUN_00f2c610), 0x14da8e (FUN_00f2da28). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe7c1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00dee7c1 push ebp
00dee7c2 mov ebp esp
00dee7c4 push esi
00dee7c5 mov esi ecx
00dee7c7 xor edx edx
00dee7c9 mov eax dword ptr [esi + 0x8a8]
00dee7cf test eax eax
00dee7d1 jle 0xdee7f3
00dee7d3 push edi
00dee7d4 mov edi dword ptr [ebp + 8]
00dee7d7 lea ecx [esi + 0x828]
00dee7dd cmp edi dword ptr [ecx]
00dee7df je 0xdee7eb
00dee7e1 inc edx
00dee7e2 add ecx 4
00dee7e5 cmp edx eax
00dee7e7 jl 0xdee7dd
00dee7e9 jmp 0xdee7f2
00dee7eb dec eax
00dee7ec mov dword ptr [esi + 0x8a8] eax
00dee7f2 pop edi
00dee7f3 cmp edx eax
00dee7f5 jge 0xdee811
00dee7f7 lea ecx [esi + 0x828]
00dee7fd lea ecx [ecx + edx*4]
00dee800 mov eax dword ptr [ecx + 4]
00dee803 inc edx
00dee804 mov dword ptr [ecx] eax
00dee806 lea ecx [ecx + 4]
00dee809 cmp edx dword ptr [esi + 0x8a8]
00dee80f jl 0xdee800
00dee811 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
