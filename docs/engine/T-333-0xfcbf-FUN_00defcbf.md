# FUN_00defcbf (0xfcbf)

- Ticket: T-333
- RVA: `0xfcbf` / VA: `0xdefcbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `4423f4e51455f291dd69997254a1cacf8a8d5f17056f4dbe62ad92324ffeae01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfcbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfcbf.txt`

<!-- procedure-contracts: 0xfcbf -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (3 total): 0xfd0e (FUN_00defd08), 0xfdb8 (FUN_00defdb2), 0xfded (FUN_00defde7)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11192e0, 0x123c034, 0x118c57c, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xfd0e (FUN_00defd08), 0xfdb8 (FUN_00defdb2), 0xfded (FUN_00defde7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfcbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00defcbf push ebp
00defcc0 mov ebp esp
00defcc2 push -1
00defcc4 push 0x11192e0
00defcc9 mov eax dword ptr fs:[0]
00defccf push eax
00defcd0 push esi
00defcd1 mov eax dword ptr [0x123c034]
00defcd6 xor eax ebp
00defcd8 push eax
00defcd9 lea eax [ebp - 0xc]
00defcdc mov dword ptr fs:[0] eax
00defce2 mov esi ecx
00defce4 mov dword ptr [esi] 0x118c57c
00defcea call 0xec0cbe
00defcef and dword ptr [esi + 0x20] 0
00defcf3 mov ecx esi
00defcf5 call 0xec0c79
00defcfa mov ecx dword ptr [ebp - 0xc]
00defcfd mov dword ptr fs:[0] ecx
00defd04 pop ecx
00defd05 pop esi
00defd06 leave
00defd07 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
