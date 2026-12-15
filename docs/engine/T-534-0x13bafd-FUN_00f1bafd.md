# FUN_00f1bafd (0x13bafd)

- Ticket: T-534
- RVA: `0x13bafd` / VA: `0xf1bafd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 27 instructions
- Body SHA256: `35c7035cc1384f66dc603ce128e6fe63dac4e90f6cd7117221a245a51a4a2ee8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-534-0x13bafd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13bafd.txt`

<!-- procedure-contracts: 0x13bafd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x14036c (FUN_00f20282), 0x15dbea (FUN_00f3db65), 0x185bc1 (FUN_00f65b5e), 0x18e962 (FUN_00f6e92d)
- Branch census: `{"jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:8, test:6, jne:5, and:4, shr:1, je:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf1bb66, 0xf1bb36, 0xf1bb40, 0xf1bb4b, 0xf1bb5b, 0xf1bb66

## Supported behavioral claims
A 27-instruction body over 106 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, test:6, jne:5, and:4, shr:1, je:1, xor:1, ret:1. Branch census: {"jumps_conditional": 6, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x14036c (FUN_00f20282), 0x15dbea (FUN_00f3db65), 0x185bc1 (FUN_00f65b5e), 0x18e962 (FUN_00f6e92d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13bafd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00f1bafd mov eax dword ptr [ecx + 0x46c]
00f1bb03 shr eax 1
00f1bb05 test al 1
00f1bb07 je 0xf1bb66
00f1bb09 mov eax dword ptr [ecx + 0x478]
00f1bb0f xor edx edx
00f1bb11 and dword ptr [ecx + 0x71c] 0
00f1bb18 and dword ptr [ecx + 0x718] 0
00f1bb1f mov word ptr [ecx + 0x720] dx
00f1bb26 mov eax dword ptr [eax + 0x3384]
00f1bb2c test al 1
00f1bb2e jne 0xf1bb36
00f1bb30 mov byte ptr [ecx + 0x723] dl
00f1bb36 test al 2
00f1bb38 jne 0xf1bb40
00f1bb3a mov byte ptr [ecx + 0x722] dl
00f1bb40 test al 4
00f1bb42 jne 0xf1bb4b
00f1bb44 mov word ptr [ecx + 0x724] dx
00f1bb4b test al 8
00f1bb4d jne 0xf1bb5b
00f1bb4f and dword ptr [ecx + 0x710] edx
00f1bb55 and dword ptr [ecx + 0x714] edx
00f1bb5b test al 0x10
00f1bb5d jne 0xf1bb66
00f1bb5f mov word ptr [ecx + 0x726] dx
00f1bb66 ret
```

## Acceptance
The per-RVA result in [acceptance-t534.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t534.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-534` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
