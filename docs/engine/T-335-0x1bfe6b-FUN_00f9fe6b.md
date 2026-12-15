# FUN_00f9fe6b (0x1bfe6b)

- Ticket: T-335
- RVA: `0x1bfe6b` / VA: `0xf9fe6b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 199 bytes, decoded 199 bytes, 75 instructions
- Body SHA256: `cf612085b2483a02118d0e58283e4396e9ae2cec625571368ece5810e02cabd6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1bfe6b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bfe6b.txt`

<!-- procedure-contracts: 0x1bfe6b -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x1c6bcc (FUN_00fa6bcc), 0x1d3386 (FUN_00fb3386), 0x24170 (FUN_00e04170)
- Direct callers observed (1 total): 0x1bf7ad (FUN_00f9f74c)
- Branch census: `{"calls_direct": 4, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:12, test:10, call:8, je:7, pop:7, movsx:4, jle:2, movzx:2, sub:1, xor:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe5458d, 0xf9fee1, 0xfa6bcc, 0xf9fedc, 0xf9fedc, 0x113393c, 0xf9fecb, 0x1133928

## Supported behavioral claims
This body a 75-instruction body over 199 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:12, test:10, call:8, je:7, pop:7, movsx:4, jle:2. Branch census: {"calls_direct": 4, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x1c6bcc (FUN_00fa6bcc), 0x1d3386 (FUN_00fb3386), 0x24170 (FUN_00e04170). Direct callers (sample): 0x1bf7ad (FUN_00f9f74c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bfe6b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 75 instructions)
```asm
00f9fe6b push ebp
00f9fe6c mov ebp esp
00f9fe6e sub esp 0xc
00f9fe71 push ebx
00f9fe72 push esi
00f9fe73 push edi
00f9fe74 push 0x100
00f9fe79 xor ebx ebx
00f9fe7b push ebx
00f9fe7c push 0x129a420
00f9fe81 call 0xe5458d
00f9fe86 mov edi dword ptr [0x160c804]
00f9fe8c add esp 0xc
00f9fe8f mov esi ebx
00f9fe91 test edi edi
00f9fe93 je 0xf9fee1
00f9fe95 push esi
00f9fe96 mov ecx 0x160c800
00f9fe9b call 0xfa6bcc
00f9fea0 test eax eax
00f9fea2 je 0xf9fedc
00f9fea4 mov al byte ptr [eax]
00f9fea6 mov byte ptr [ebp - 1] al
00f9fea9 test al al
00f9feab je 0xf9fedc
00f9fead movsx eax al
00f9feb0 push eax
00f9feb1 mov dword ptr [ebp - 8] eax
00f9feb4 call dword ptr [0x113393c]
00f9feba pop ecx
00f9febb test eax eax
00f9febd je 0xf9fecb
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
