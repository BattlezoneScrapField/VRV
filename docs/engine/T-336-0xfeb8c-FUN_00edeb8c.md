# FUN_00edeb8c (0xfeb8c)

- Ticket: T-336
- RVA: `0xfeb8c` / VA: `0xedeb8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 23 instructions
- Body SHA256: `1a810f75c073fcaab7a7b03318789f447afbb698e4e1156cb7efd4f5defe7412`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xfeb8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfeb8c.txt`

<!-- procedure-contracts: 0xfeb8c -->

## Observed static contract
- Direct callees observed: 0xfea00 (FUN_00edea00)
- Direct callers observed (4 total): 0xfeaa9 (FUN_00edea38), 0xff671 (FUN_00edf1b3), 0x100277 (unnamed), 0x101328 (FUN_00ee129b)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:9, test:3, jne:2, je:2, and:1, push:1, or:1, call:1, pop:1, cmp:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedeba1, 0xedebc7, 0xedea00, 0xedebe2, 0x1045670, 0x1045780

## Supported behavioral claims
This body a 23-instruction body over 91 retained bytes with 4 observed direct callers. Mnemonic profile: mov:9, test:3, jne:2, je:2, and:1, push:1, or:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): 0xfea00 (FUN_00edea00). Direct callers (sample): 0xfeaa9 (FUN_00edea38), 0xff671 (FUN_00edf1b3), 0x100277 (unnamed), 0x101328 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfeb8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00edeb8c mov eax dword ptr [0x12a2ec0]
00edeb91 test dl dl
00edeb93 mov dl cl
00edeb95 jne 0xedeba1
00edeb97 mov byte ptr [eax + 0xe] 1
00edeb9b mov byte ptr [eax + 0xcbe] cl
00edeba1 mov byte ptr [eax + 0x20bd] dl
00edeba7 mov eax dword ptr [0x126b344]
00edebac and eax 0xffffbfff
00edebb1 mov dword ptr [0x126b344] eax
00edebb6 push esi
00edebb7 mov esi 0x4000
00edebbc test ecx ecx
00edebbe je 0xedebc7
00edebc0 or eax esi
00edebc2 mov dword ptr [0x126b344] eax
00edebc7 call 0xedea00
00edebcc test dword ptr [0x126b344] esi
00edebd2 pop esi
00edebd3 je 0xedebe2
00edebd5 cmp byte ptr [0x6355248] 0
00edebdc jne 0x1045670
00edebe2 jmp 0x1045780
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
