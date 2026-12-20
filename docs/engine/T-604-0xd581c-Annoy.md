# Annoy (0xd581c)

- Ticket: T-604
- RVA: `0xd581c` / VA: `0xeb581c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 24 instructions
- Body SHA256: `9828f70278683a2a33f60d40a6013c462da0d65920180e321eceeaa1951de87a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd581c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd581c.txt`

<!-- procedure-contracts: 0xd581c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x155549 (FUN_00f35549)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:3, pop:3, test:2, je:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf36c88, 0xeb5857, 0xf36c88, 0xeb5856, 0xf35549

## Supported behavioral claims
A 24-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:5, call:3, pop:3, test:2, je:2, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x155549 (FUN_00f35549). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd581c; no runtime behavior is claimed.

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
00eb581c push ebp
00eb581d mov ebp esp
00eb581f mov ecx dword ptr [ebp + 8]
00eb5822 call 0xf36c88
00eb5827 test eax eax
00eb5829 je 0xeb5857
00eb582b mov ecx dword ptr [ebp + 0xc]
00eb582e push edi
00eb582f call 0xf36c88
00eb5834 mov edi eax
00eb5836 test edi edi
00eb5838 je 0xeb5856
00eb583a mov ecx dword ptr [0x12a8e18]
00eb5840 push esi
00eb5841 push ecx
00eb5842 push dword ptr [ebp + 8]
00eb5845 mov esi dword ptr [ecx + 0x60]
00eb5848 mov ecx edi
00eb584a call 0xf35549
00eb584f mov dword ptr [edi + 0x53c] esi
00eb5855 pop esi
00eb5856 pop edi
00eb5857 pop ebp
00eb5858 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
