# FUN_00f34cfa (0x154cfa)

- Ticket: T-606
- RVA: `0x154cfa` / VA: `0xf34cfa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 563 bytes, decoded 563 bytes, 157 instructions
- Body SHA256: `1edd751d4af77a8a64f070d8dc5e3f7dbc6ab395d72d149277d6874b8c084be9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x154cfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x154cfa.txt`

<!-- procedure-contracts: 0x154cfa -->

## Observed static contract
- Direct callees observed: 0x1bbd88 (FUN_00f9bd88), 0x1175c4 (FUN_00ef75c4), 0x1175c4 (FUN_00ef75c4), 0x182474 (FUN_00f62474), 0x182474 (FUN_00f62474), 0x182474 (FUN_00f62474), 0x1551ab (FUN_00f351ab), 0x1ef645 (FUN_00fcf645)
- Direct callers observed (1 total): 0x13e2cc (FUN_00f1e2c9)
- Branch census: `{"calls_direct": 20, "calls_indirect": 3, "jumps_conditional": 16, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:47, push:23, call:23, test:9, pop:9, xor:8, cmp:8, je:8, jne:5, and:5, jle:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123d730, 0xf34d12, 0xf9bd88, 0xf34d59, 0x123d734, 0xf34f28, 0xf34f28, 0xef75c4

## Supported behavioral claims
A 157-instruction body over 563 retained bytes with 1 observed direct caller. Mnemonic profile: mov:47, push:23, call:23, test:9, pop:9, xor:8, cmp:8, je:8, jne:5, and:5, jle:2, jmp:2. Branch census: {"calls_direct": 20, "calls_indirect": 3, "jumps_conditional": 16, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1bbd88 (FUN_00f9bd88), 0x1175c4 (FUN_00ef75c4), 0x1175c4 (FUN_00ef75c4), 0x182474 (FUN_00f62474), 0x182474 (FUN_00f62474), 0x182474 (FUN_00f62474). Direct callers (sample): 0x13e2cc (FUN_00f1e2c9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x154cfa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 157 instructions)
```asm
00f34cfa push ebp
00f34cfb mov ebp esp
00f34cfd push ecx
00f34cfe push ebx
00f34cff push esi
00f34d00 mov esi ecx
00f34d02 mov ecx dword ptr [0x123d730]
00f34d08 push edi
00f34d09 test ecx ecx
00f34d0b jne 0xf34d12
00f34d0d call 0xf9bd88
00f34d12 mov edi dword ptr [0x126d8c8]
00f34d18 xor ebx ebx
00f34d1a inc ebx
00f34d1b cmp esi edi
00f34d1d jne 0xf34d59
00f34d1f cmp dword ptr [0x123d734] ebx
00f34d25 jle 0xf34f28
00f34d2b test ecx ecx
00f34d2d je 0xf34f28
00f34d33 push 5
00f34d35 xor dl dl
00f34d37 pop ecx
00f34d38 call 0xef75c4
00f34d3d push 4
00f34d3f xor dl dl
00f34d41 pop ecx
00f34d42 call 0xef75c4
00f34d47 mov byte ptr [0x128a0c3] 0
00f34d4e mov dword ptr [0x124861c] ebx
00f34d54 jmp 0xf34f28
00f34d59 mov ecx dword ptr [esi + 0x47c]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
