# FUN_0102bbfc (0x24bbfc)

- Ticket: T-338
- RVA: `0x24bbfc` / VA: `0x102bbfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 189 bytes, decoded 189 bytes, 76 instructions
- Body SHA256: `7defb308018c973670c250e0e422ec090f28126664f0cad2f18527f0cc7c3f67`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x24bbfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24bbfc.txt`

<!-- procedure-contracts: 0x24bbfc -->

## Observed static contract
- Direct callees observed: 0x24c208 (FUN_0102c208), 0x24f7d6 (FUN_0102f7d6), 0x24f9ed (FUN_0102f9ed), 0x24fc46 (FUN_0102fc46), 0x24ff9c (FUN_0102ff9c), 0x24c208 (FUN_0102c208), 0x24c1c4 (FUN_0102c1c4), 0x25031e (FUN_0103031e)
- Direct callers observed (1 total): 0x250be5 (FUN_01030baf)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 10, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:21, push:9, call:9, pop:7, je:6, jmp:5, sub:4, test:4, jne:3, lea:2, cmp:2, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x102bcab, 0x102bc67, 0x102bc2d, 0x102bcb4, 0x102c208, 0x102bc4e, 0x102f7d6, 0x102bcb4

## Supported behavioral claims
This body a 76-instruction body over 189 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, push:9, call:9, pop:7, je:6, jmp:5, sub:4, test:4. Branch census: {"calls_direct": 9, "jumps_conditional": 10, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x24c208 (FUN_0102c208), 0x24f7d6 (FUN_0102f7d6), 0x24f9ed (FUN_0102f9ed), 0x24fc46 (FUN_0102fc46), 0x24ff9c (FUN_0102ff9c), 0x24c208 (FUN_0102c208). Direct callers (sample): 0x250be5 (FUN_01030baf). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x24bbfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
0102bbfc push ebp
0102bbfd mov ebp esp
0102bbff push ecx
0102bc00 push ebx
0102bc01 mov ebx ecx
0102bc03 push esi
0102bc04 push edi
0102bc05 mov ecx dword ptr [ebx + 0x1c]
0102bc08 mov eax dword ptr [ebx + 4]
0102bc0b mov esi dword ptr [ecx + 4]
0102bc0e mov edi dword ptr [ecx]
0102bc10 sub eax 0
0102bc13 je 0x102bcab
0102bc19 sub eax 1
0102bc1c je 0x102bc67
0102bc1e dec eax
0102bc1f sub eax 1
0102bc22 je 0x102bc2d
0102bc24 sub eax 1
0102bc27 jne 0x102bcb4
0102bc2d lea eax [ebp - 4]
0102bc30 mov edx esi
0102bc32 push eax
0102bc33 mov ecx edi
0102bc35 call 0x102c208
0102bc3a mov edx esi
0102bc3c pop ecx
0102bc3d test al al
0102bc3f je 0x102bc4e
0102bc41 push dword ptr [ebp - 4]
0102bc44 mov ecx edi
0102bc46 call 0x102f7d6
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
