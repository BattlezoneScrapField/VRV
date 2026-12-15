# FUN_00dee8fb (0xe8fb)

- Ticket: T-507
- RVA: `0xe8fb` / VA: `0xdee8fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 12 instructions
- Body SHA256: `0b37f818014a6c57fd950bc53b8b4766923e9bdca5cae53b4e3a5b4de7461327`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-507-0xe8fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe8fb.txt`

<!-- procedure-contracts: 0xe8fb -->

## Observed static contract
- Direct callees observed: 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151)
- Direct callers observed (8 total): 0xbb30e (FUN_00e9b2ce), 0xbb704 (FUN_00e9b6d7), 0x13b3a0 (FUN_00f1b360), 0x13b893 (FUN_00f1b865), 0x1641b4 (FUN_00f44180), 0x164a0e (FUN_00f449e0), 0x18fdea (FUN_00f6fdbd), 0x190fc4 (FUN_00f70f9b)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: call:4, lea:3, mov:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xff2151, 0xff2151, 0xff2151, 0xff2151

## Supported behavioral claims
A 12-instruction body over 45 retained bytes with 8 observed direct callers. Mnemonic profile: call:4, lea:3, mov:2, push:1, pop:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151), 0x212151 (FUN_00ff2151). Direct callers (sample): 0xbb30e (FUN_00e9b2ce), 0xbb704 (FUN_00e9b6d7), 0x13b3a0 (FUN_00f1b360), 0x13b893 (FUN_00f1b865), 0x1641b4 (FUN_00f44180), 0x164a0e (FUN_00f449e0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe8fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00dee8fb push esi
00dee8fc mov esi ecx
00dee8fe call 0xff2151
00dee903 lea ecx [esi + 0x308]
00dee909 call 0xff2151
00dee90e lea ecx [esi + 0x610]
00dee914 call 0xff2151
00dee919 lea ecx [esi + 0x918]
00dee91f call 0xff2151
00dee924 mov eax esi
00dee926 pop esi
00dee927 ret
```

## Acceptance
The per-RVA result in [acceptance-t507.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t507.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-507` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
