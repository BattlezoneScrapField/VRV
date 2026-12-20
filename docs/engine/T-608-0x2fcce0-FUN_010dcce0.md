# FUN_010dcce0 (0x2fcce0)

- Ticket: T-608
- RVA: `0x2fcce0` / VA: `0x10dcce0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 803 bytes, decoded 803 bytes, 252 instructions
- Body SHA256: `b244d9393a6952b5ba7690b161e32360c5cc4fb913784e6867628b0127e3e5fb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2fcce0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fcce0.txt`

<!-- procedure-contracts: 0x2fcce0 -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x311fb0 (FUN_010f1fb0), 0x2fd780 (FUN_010dd780), 0x2fd040 (FUN_010dd040), 0x72e5d (FUN_00e52e5d), 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x312090 (FUN_010f2090)
- Direct callers observed (1 total): 0x2fe0a3 (FUN_010de090)
- Branch census: `{"calls_direct": 10, "calls_indirect": 8, "jumps_conditional": 15, "jumps_direct": 1, "jumps_indirect": 2, "returns": 2}`
- Mnemonic profile: mov:98, push:27, call:18, add:13, xor:11, test:8, pop:8, cmp:7, lea:6, movups:6, movlpd:5, je:4
- SSE/FPU mnemonics: none
- Stack memory operands: 57
- Image immediates referenced: 0x123c034, 0x11d25e4, 0x11d25d4, 0x1133d24, 0x10dcff0, 0x10dcff0, 0xe52e5d, 0x10f1fb0

## Supported behavioral claims
A 252-instruction body over 803 retained bytes with 1 observed direct caller. Mnemonic profile: mov:98, push:27, call:18, add:13, xor:11, test:8, pop:8, cmp:7, lea:6, movups:6, movlpd:5, je:4. Branch census: {"calls_direct": 10, "calls_indirect": 8, "jumps_conditional": 15, "jumps_direct": 1, "jumps_indirect": 2, "returns": 2}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x311fb0 (FUN_010f1fb0), 0x2fd780 (FUN_010dd780), 0x2fd040 (FUN_010dd040), 0x72e5d (FUN_00e52e5d), 0x72e9b (FUN_00e52e9b). Direct callers (sample): 0x2fe0a3 (FUN_010de090). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fcce0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 252 instructions)
```asm
010dcce0 push ebp
010dcce1 mov ebp esp
010dcce3 sub esp 0x5c
010dcce6 mov eax dword ptr [0x123c034]
010dcceb xor eax ebp
010dcced mov dword ptr [ebp - 4] eax
010dccf0 push ebx
010dccf1 push esi
010dccf2 push edi
010dccf3 lea eax [ebp - 0x40]
010dccf6 mov dword ptr [ebp - 0x40] 0
010dccfd push eax
010dccfe push 0x11d25e4
010dcd03 push 1
010dcd05 push 0
010dcd07 push 0x11d25d4
010dcd0c mov edi ecx
010dcd0e call dword ptr [0x1133d24]
010dcd14 test eax eax
010dcd16 js 0x10dcff0
010dcd1c cmp dword ptr [ebp - 0x40] 0
010dcd20 je 0x10dcff0
010dcd26 push 0x14c
010dcd2b call 0xe52e5d
010dcd30 mov ebx eax
010dcd32 add esp 4
010dcd35 mov ecx ebx
010dcd37 mov dword ptr [ebp - 0x58] ebx
010dcd3a call 0x10f1fb0
010dcd3f mov edx ebx
010dcd41 mov ecx edi
010dcd43 call 0x10dd780
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
