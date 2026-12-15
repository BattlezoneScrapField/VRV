# FUN_00deacda (0xacda)

- Ticket: T-337
- RVA: `0xacda` / VA: `0xdeacda`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 188 bytes, decoded 188 bytes, 71 instructions
- Body SHA256: `8dbd59b3f6e07aee2d615c84aeb14f19c97287dc746ae37d40bd482eea3eb01a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xacda.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xacda.txt`

<!-- procedure-contracts: 0xacda -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72ea4 (free)
- Direct callers observed (2 total): 0xa028e (FUN_00e8018c), 0xa0319 (FUN_00e8018c)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:21, push:8, pop:5, add:3, cmp:3, test:3, je:3, lea:3, movsd:3, jbe:2, xor:2, call:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 9
- Image immediates referenced: 0x124692c, 0x1246930, 0x1246924, 0xdead91, 0x1246928, 0xe52e9b, 0xdead43, 0xdead45

## Supported behavioral claims
This body a 71-instruction body over 188 retained bytes with 2 observed direct callers. Mnemonic profile: mov:21, push:8, pop:5, add:3, cmp:3, test:3, je:3, lea:3. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72ea4 (free). Direct callers (sample): 0xa028e (FUN_00e8018c), 0xa0319 (FUN_00e8018c). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xacda; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00deacda push ebp
00deacdb mov ebp esp
00deacdd push ecx
00deacde push ecx
00deacdf push esi
00deace0 mov esi dword ptr [0x124692c]
00deace6 add esi dword ptr [ebp + 8]
00deace9 and esi dword ptr [0x1246930]
00deacef mov dword ptr [ebp - 4] esi
00deacf2 cmp esi dword ptr [0x1246924]
00deacf8 jbe 0xdead91
00deacfe mov eax dword ptr [0x1246928]
00dead03 xor ecx ecx
00dead05 push edi
00dead06 mov dword ptr [ebp + 8] eax
00dead09 mov eax esi
00dead0b push 0xc
00dead0d pop edx
00dead0e mul edx
00dead10 seto cl
00dead13 neg ecx
00dead15 or ecx eax
00dead17 push ecx
00dead18 call 0xe52e9b
00dead1d pop ecx
00dead1e xor ecx ecx
00dead20 mov dword ptr [ebp - 8] eax
00dead23 test eax eax
00dead25 je 0xdead43
00dead27 mov edi esi
00dead29 test esi esi
00dead2b je 0xdead45
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
