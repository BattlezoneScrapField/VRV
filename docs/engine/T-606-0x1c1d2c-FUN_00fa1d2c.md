# FUN_00fa1d2c (0x1c1d2c)

- Ticket: T-606
- RVA: `0x1c1d2c` / VA: `0xfa1d2c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 289 bytes, decoded 289 bytes, 78 instructions
- Body SHA256: `98436cb3423ee6fd369481fcce0d88d7e8c10f0c596f5d533a5c83993f6b1aa6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c1d2c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1d2c.txt`

<!-- procedure-contracts: 0x1c1d2c -->

## Observed static contract
- Direct callees observed: 0x1c1cf5 (FUN_00fa1cf5), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (3 total): 0x1c2626 (FUN_00fa261c), 0x1c56f3 (FUN_00fa5538), 0x1ea5bb (FUN_00fca4b8)
- Branch census: `{"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:20, push:12, pop:12, je:8, call:7, test:7, cmp:5, setne:2, xor:2, jne:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa1cf5, 0xfa1e49, 0xfa1e49, 0xfa1e49, 0x111344a, 0x111426b, 0xfa1e49, 0x11adf6c

## Supported behavioral claims
A 78-instruction body over 289 retained bytes with 3 observed direct callers. Mnemonic profile: mov:20, push:12, pop:12, je:8, call:7, test:7, cmp:5, setne:2, xor:2, jne:2, ret:1. Branch census: {"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0x1c1cf5 (FUN_00fa1cf5), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1c2626 (FUN_00fa261c), 0x1c56f3 (FUN_00fa5538), 0x1ea5bb (FUN_00fca4b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c1d2c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 78 instructions)
```asm
00fa1d2c push ebx
00fa1d2d push esi
00fa1d2e push edi
00fa1d2f mov esi ecx
00fa1d31 call 0xfa1cf5
00fa1d36 cmp byte ptr [esi + 0x28] 0
00fa1d3a je 0xfa1e49
00fa1d40 cmp byte ptr [0x129aa0e] 0
00fa1d47 je 0xfa1e49
00fa1d4d cmp byte ptr [0x12a229a] 0
00fa1d54 je 0xfa1e49
00fa1d5a push dword ptr [0x129b994]
00fa1d60 call 0x111344a
00fa1d65 pop ecx
00fa1d66 mov ecx eax
00fa1d68 call 0x111426b
00fa1d6d test eax eax
00fa1d6f je 0xfa1e49
00fa1d75 mov ecx dword ptr [esi + 0x18]
00fa1d78 mov edi 0x11adf6c
00fa1d7d mov ebx 0x11adf3c
00fa1d82 test ecx ecx
00fa1d84 je 0xfa1de8
00fa1d86 mov eax dword ptr [0x12a2ec0]
00fa1d8b cmp byte ptr [eax + 0x8d3] 0
00fa1d92 je 0xfa1de8
00fa1d94 push 1
00fa1d96 push ecx
00fa1d97 call dword ptr [ecx + 0x1c]
00fa1d9a pop ecx
00fa1d9b test eax eax
00fa1d9d pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
