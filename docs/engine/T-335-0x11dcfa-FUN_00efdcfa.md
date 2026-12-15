# FUN_00efdcfa (0x11dcfa)

- Ticket: T-335
- RVA: `0x11dcfa` / VA: `0xefdcfa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 54 instructions
- Body SHA256: `6fff0085054d3cebeb2ddfa6a631dcc93f4e915e14c87047c54dc9fc38aed4c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11dcfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11dcfa.txt`

<!-- procedure-contracts: 0x11dcfa -->

## Observed static contract
- Direct callees observed: 0x7251b (FUN_00e5251b), 0x32dd81 (FUN_0110dd81), 0x11c285 (FUN_00efc285), 0x11be24 (FUN_00efbe24), 0x7458d (memset), 0x7458d (memset), 0x72e5d (FUN_00e52e5d), 0x32e4da (FUN_0110e4da)
- Direct callers observed (1 total): 0xfc18c (FUN_00edc0d4)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:19, mov:12, call:8, cmp:3, add:3, jne:2, pop:2, xor:1, or:1, jl:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1196cc0, 0xefdd33, 0xefdaf2, 0xefdb62, 0xefdb19, 0xe5251b, 0x110dd81, 0xefc285

## Supported behavioral claims
This body a 54-instruction body over 177 retained bytes with 1 observed direct callers. Mnemonic profile: push:19, mov:12, call:8, cmp:3, add:3, jne:2, pop:2, xor:1. Branch census: {"calls_direct": 8, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x7251b (FUN_00e5251b), 0x32dd81 (FUN_0110dd81), 0x11c285 (FUN_00efc285), 0x11be24 (FUN_00efbe24), 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0xfc18c (FUN_00edc0d4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11dcfa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00efdcfa push ebp
00efdcfb mov ebp esp
00efdcfd push ecx
00efdcfe push ecx
00efdcff push esi
00efdd00 push edi
00efdd01 xor edi edi
00efdd03 mov esi 0x1196cc0
00efdd08 cmp byte ptr [0xb6d8de4] 0
00efdd0f jne 0xefdd33
00efdd11 push edi
00efdd12 push 0xefdaf2
00efdd17 push 0xefdb62
00efdd1c push 0xefdb19
00efdd21 push esi
00efdd22 mov ecx 0x1263568
00efdd27 call 0xe5251b
00efdd2c mov byte ptr [0xb6d8de4] 1
00efdd33 push edi
00efdd34 push esi
00efdd35 call 0x110dd81
00efdd3a mov dword ptr [0xb65bce4] eax
00efdd3f call 0xefc285
00efdd44 call 0xefbe24
00efdd49 push 0x40
00efdd4b push edi
00efdd4c push 0x126c920
00efdd51 call 0xe5458d
00efdd56 add esp 0x14
00efdd59 push 0x40
00efdd5b push edi
00efdd5c push 0x126c8e0
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
