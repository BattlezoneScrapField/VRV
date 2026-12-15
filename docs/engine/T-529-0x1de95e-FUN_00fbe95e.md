# FUN_00fbe95e (0x1de95e)

- Ticket: T-529
- RVA: `0x1de95e` / VA: `0xfbe95e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 23 instructions
- Body SHA256: `e0c1b59e540d6f8e28530dff7e3f09f8fb975d6275b9af0befd90bf71e583f79`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-529-0x1de95e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de95e.txt`

<!-- procedure-contracts: 0x1de95e -->

## Observed static contract
- Direct callees observed: 0xa057a (FUN_00e8057a), 0x1df39d (FUN_00fbf39d)
- Direct callers observed (3 total): 0x1d4f4c (FUN_00fb4ed9), 0x1eca3b (FUN_00fcc91e), 0x1ed371 (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, push:2, cmp:2, call:2, pop:2, je:1, test:1, js:1, imul:1, add:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbe9aa, 0xe8057a, 0xfbf39d, 0xfbe995, 0xfbe96d

## Supported behavioral claims
A 23-instruction body over 78 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, push:2, cmp:2, call:2, pop:2, je:1, test:1, js:1, imul:1, add:1, jne:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xa057a (FUN_00e8057a), 0x1df39d (FUN_00fbf39d). Direct callers (sample): 0x1d4f4c (FUN_00fb4ed9), 0x1eca3b (FUN_00fcc91e), 0x1ed371 (FUN_00fcd2f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de95e; no runtime behavior is claimed.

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
00fbe95e push esi
00fbe95f mov esi dword ptr [0x16adc90]
00fbe965 cmp esi dword ptr [0x16adc94]
00fbe96b je 0xfbe9aa
00fbe96d mov edx dword ptr [esi + 4]
00fbe970 mov ecx dword ptr [esi]
00fbe972 push 0
00fbe974 call 0xe8057a
00fbe979 pop ecx
00fbe97a mov ecx dword ptr [esi]
00fbe97c call 0xfbf39d
00fbe981 test eax eax
00fbe983 js 0xfbe995
00fbe985 imul ecx eax 0xf70
00fbe98b mov eax dword ptr [0x129aa54]
00fbe990 mov byte ptr [ecx + eax + 0x38] 1
00fbe995 add esi 8
00fbe998 cmp esi dword ptr [0x16adc94]
00fbe99e jne 0xfbe96d
00fbe9a0 mov eax dword ptr [0x16adc90]
00fbe9a5 mov dword ptr [0x16adc94] eax
00fbe9aa pop esi
00fbe9ab ret
```

## Acceptance
The per-RVA result in [acceptance-t529.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t529.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-529` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
