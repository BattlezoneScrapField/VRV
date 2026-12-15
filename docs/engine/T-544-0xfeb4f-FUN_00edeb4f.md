# FUN_00edeb4f (0xfeb4f)

- Ticket: T-544
- RVA: `0xfeb4f` / VA: `0xedeb4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 15 instructions
- Body SHA256: `ebda37e79a47c5068701962d3ddbc86569110d3ca64e3792c84744a48a434327`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-544-0xfeb4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfeb4f.txt`

<!-- procedure-contracts: 0xfeb4f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xfeab7 (FUN_00edea38), 0xff67f (FUN_00edf1b3), 0xffd1a (unnamed), 0x101336 (FUN_00ee129b)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:8, test:2, jne:1, and:1, je:1, or:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedeb64, 0xedeb87, 0xedea00

## Supported behavioral claims
A 15-instruction body over 61 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, test:2, jne:1, and:1, je:1, or:1, jmp:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfeab7 (FUN_00edea38), 0xff67f (FUN_00edf1b3), 0xffd1a (unnamed), 0x101336 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfeb4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00edeb4f mov eax dword ptr [0x12a2ec0]
00edeb54 test dl dl
00edeb56 mov dl cl
00edeb58 jne 0xedeb64
00edeb5a mov byte ptr [eax + 0xe] 1
00edeb5e mov byte ptr [eax + 0xcbf] cl
00edeb64 mov byte ptr [eax + 0x20be] dl
00edeb6a mov eax dword ptr [0x126b344]
00edeb6f and eax 0xffffdfff
00edeb74 mov dword ptr [0x126b344] eax
00edeb79 test ecx ecx
00edeb7b je 0xedeb87
00edeb7d or eax 0x2000
00edeb82 mov dword ptr [0x126b344] eax
00edeb87 jmp 0xedea00
```

## Acceptance
The per-RVA result in [acceptance-t544.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t544.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-544` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
