# FUN_00ded91b (0xd91b)

- Ticket: T-656
- RVA: `0xd91b` / VA: `0xded91b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 30 instructions
- Body SHA256: `801e00cc7a935458bddcd5c783bb11cb839cfed226805d17dce1a31b0d0ae59c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-656-0xd91b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd91b.txt`

<!-- procedure-contracts: 0xd91b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1589 (unnamed)
- Branch census: `{"calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:15, mov:4, lea:3, call:3, pop:3, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133958, 0x1185e00

## Supported behavioral claims
A 30-instruction body over 64 retained bytes with 1 observed direct caller. Mnemonic profile: push:15, mov:4, lea:3, call:3, pop:3, add:1, ret:1. Branch census: {"calls_indirect": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1589 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd91b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00ded91b push ebx
00ded91c push esi
00ded91d mov esi dword ptr [0x1133958]
00ded923 mov ebx 0x1185e00
00ded928 push edi
00ded929 mov edi ecx
00ded92b push -1
00ded92d push ebx
00ded92e push 0x40
00ded930 lea eax [edi + 0x4c]
00ded933 push eax
00ded934 call esi
00ded936 push -1
00ded938 push ebx
00ded939 lea eax [edi + 0xd0]
00ded93f push 0x40
00ded941 push eax
00ded942 call esi
00ded944 push -1
00ded946 push ebx
00ded947 lea eax [edi + 0x114]
00ded94d push 0x40
00ded94f push eax
00ded950 call esi
00ded952 add esp 0x30
00ded955 mov eax edi
00ded957 pop edi
00ded958 pop esi
00ded959 pop ebx
00ded95a ret
```

## Acceptance
The per-RVA result in [acceptance-t656.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t656.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-656` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
