# FUN_00e38fea (0x58fea)

- Ticket: T-283
- RVA: `0x58fea` / VA: `0xe38fea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 227 bytes, decoded 227 bytes, 92 instructions
- Body SHA256: `4a0a967e81398048d77b2565b1d06f384463c6aebbe4476cd1d4330852fb5797`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-283-0x58fea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x58fea.txt`

<!-- procedure-contracts: 0x58fea -->

## Observed static contract
- Direct callees observed: 0x59487 (FUN_00e39487), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x316d90 (FUN_010f6c90)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:41, test:10, push:9, pop:8, je:7, jne:4, jmp:4, call:2, cmp:2, cmovne:1, add:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe39487, 0xe390c6, 0xe390c6, 0xe39022, 0xe39027, 0xe3903f, 0xe390b0, 0xe39061

## Supported behavioral claims
This body a 92-instruction body over 227 retained bytes with 1 observed direct callers. Mnemonic profile: mov:41, test:10, push:9, pop:8, je:7, jne:4, jmp:4, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x59487 (FUN_00e39487), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x316d90 (FUN_010f6c90). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x58fea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 92 instructions)
```asm
00e38fea push ebp
00e38feb mov ebp esp
00e38fed push esi
00e38fee mov esi dword ptr [ebp + 8]
00e38ff1 push esi
00e38ff2 call 0xe39487
00e38ff7 mov edx eax
00e38ff9 test edx edx
00e38ffb je 0xe390c6
00e39001 cmp dword ptr [edx] esi
00e39003 jne 0xe390c6
00e39009 mov eax dword ptr [edx + 0x10]
00e3900c push ebx
00e3900d push edi
00e3900e test eax eax
00e39010 je 0xe39022
00e39012 cmp edx dword ptr [eax + 8]
00e39015 push 8
00e39017 pop edi
00e39018 push 0xc
00e3901a pop ecx
00e3901b cmovne edi ecx
00e3901e add edi eax
00e39020 jmp 0xe39027
00e39022 mov edi 0xb641850
00e39027 mov ecx dword ptr [edx + 0xc]
00e3902a mov ebx dword ptr [edx + 4]
00e3902d test ecx ecx
00e3902f jne 0xe3903f
00e39031 mov eax dword ptr [edx + 8]
00e39034 mov dword ptr [edi] eax
00e39036 mov ecx dword ptr [edx + 8]
```

## Acceptance
The per-RVA result in [acceptance-t283.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t283.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-283` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
