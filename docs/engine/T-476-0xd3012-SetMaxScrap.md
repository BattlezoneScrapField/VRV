# SetMaxScrap (0xd3012)

- Ticket: T-476
- RVA: `0xd3012` / VA: `0xeb3012`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `ed8e973ab58331ebe6a06926c3e7627d46114688779b5e694442bde9eea6aece`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-476-0xd3012.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3012.txt`

<!-- procedure-contracts: 0xd3012 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, cmp:2, push:1, ja:1, jmp:1, xor:1, test:1, je:1, jle:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb3026, 0xeb3028, 0xeb3038, 0xeb3038

## Supported behavioral claims
A 17-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, cmp:2, push:1, ja:1, jmp:1, xor:1, test:1, je:1, jle:1, pop:1, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3012; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00eb3012 push ebp
00eb3013 mov ebp esp
00eb3015 mov eax dword ptr [ebp + 8]
00eb3018 cmp eax 0xf
00eb301b ja 0xeb3026
00eb301d mov eax dword ptr [eax*4 + 0x126d940]
00eb3024 jmp 0xeb3028
00eb3026 xor eax eax
00eb3028 test eax eax
00eb302a je 0xeb3038
00eb302c mov ecx dword ptr [ebp + 0xc]
00eb302f mov dword ptr [eax + 4] ecx
00eb3032 cmp dword ptr [eax] ecx
00eb3034 jle 0xeb3038
00eb3036 mov dword ptr [eax] ecx
00eb3038 pop ebp
00eb3039 ret
```

## Acceptance
The per-RVA result in [acceptance-t476.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t476.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-476` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
