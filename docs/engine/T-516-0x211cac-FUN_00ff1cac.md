# FUN_00ff1cac (0x211cac)

- Ticket: T-516
- RVA: `0x211cac` / VA: `0xff1cac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 233 bytes, decoded 233 bytes, 94 instructions
- Body SHA256: `cdafedd593515481cbe859235ac56078bfe3a2433e7ccb67bacf2c104aee6051`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x211cac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x211cac.txt`

<!-- procedure-contracts: 0x211cac -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x13860b (FUN_00f18501), 0x163b53 (FUN_00f43aa5), 0x18eec5 (FUN_00f6ee27)
- Branch census: `{"calls_indirect": 11, "returns": 1}`
- Mnemonic profile: push:38, mov:26, lea:11, call:11, pop:5, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a080c, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00

## Supported behavioral claims
A 94-instruction body over 233 retained bytes with 3 observed direct callers. Mnemonic profile: push:38, mov:26, lea:11, call:11, pop:5, xor:1, inc:1, ret:1. Branch census: {"calls_indirect": 11, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x13860b (FUN_00f18501), 0x163b53 (FUN_00f43aa5), 0x18eec5 (FUN_00f6ee27). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x211cac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00ff1cac push ebp
00ff1cad mov ebp esp
00ff1caf push ebx
00ff1cb0 push esi
00ff1cb1 push edi
00ff1cb2 mov edi dword ptr [ebp + 8]
00ff1cb5 mov esi ecx
00ff1cb7 push 0x11a080c
00ff1cbc push 4
00ff1cbe pop ebx
00ff1cbf mov edx dword ptr [edi]
00ff1cc1 lea eax [esi + 4]
00ff1cc4 push ebx
00ff1cc5 push eax
00ff1cc6 mov ecx edi
00ff1cc8 call dword ptr [edx + 0x94]
00ff1cce mov edx dword ptr [edi]
00ff1cd0 lea eax [esi + 0x2c]
00ff1cd3 push 0x1185e00
00ff1cd8 push ebx
00ff1cd9 push eax
00ff1cda mov ecx edi
00ff1cdc call dword ptr [edx + 0x60]
00ff1cdf mov edx dword ptr [edi]
00ff1ce1 lea eax [esi + 0x30]
00ff1ce4 push 0x1185e00
00ff1ce9 push ebx
00ff1cea push eax
00ff1ceb mov ecx edi
00ff1ced call dword ptr [edx + 0x88]
00ff1cf3 mov edx dword ptr [edi]
00ff1cf5 lea eax [esi + 0x34]
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
