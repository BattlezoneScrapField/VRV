# FUN_00f5fc5f (0x17fc5f)

- Ticket: T-415
- RVA: `0x17fc5f` / VA: `0xf5fc5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 20 instructions
- Body SHA256: `cc90fb0c44035fc399f66a7538e9cb647c353f784073f45dcd59c8202bb69bec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-415-0x17fc5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17fc5f.txt`

<!-- procedure-contracts: 0x17fc5f -->

## Observed static contract
- Direct callees observed: 0x131d2d (FUN_00f11d2d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119e538, 0xf11d2d

## Supported behavioral claims
This body a 20-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x131d2d (FUN_00f11d2d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17fc5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00f5fc5f push ebp
00f5fc60 mov ebp esp
00f5fc62 push esi
00f5fc63 mov esi dword ptr [ebp + 8]
00f5fc66 push edi
00f5fc67 mov edi ecx
00f5fc69 mov ecx esi
00f5fc6b push 0x119e538
00f5fc70 mov edx dword ptr [esi]
00f5fc72 push 4
00f5fc74 lea eax [edi + 0x800]
00f5fc7a push eax
00f5fc7b call dword ptr [edx + 0x30]
00f5fc7e push esi
00f5fc7f mov ecx edi
00f5fc81 call 0xf11d2d
00f5fc86 pop edi
00f5fc87 pop esi
00f5fc88 pop ebp
00f5fc89 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t415.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t415.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-415` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
