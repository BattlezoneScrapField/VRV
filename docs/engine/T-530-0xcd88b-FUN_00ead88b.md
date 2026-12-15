# FUN_00ead88b (0xcd88b)

- Ticket: T-530
- RVA: `0xcd88b` / VA: `0xead88b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 132 bytes, decoded 132 bytes, 32 instructions
- Body SHA256: `9cd546aee8ed9c93ec4412266cb4a96931a33cb51faf042aeca10501fc403543`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-530-0xcd88b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd88b.txt`

<!-- procedure-contracts: 0xcd88b -->

## Observed static contract
- Direct callees observed: 0xbf2ee (FUN_00e9f2ee)
- Direct callers observed (1 total): 0x2243 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:7, stosd:3, xor:2, pop:2, call:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x118be20, 0xe9f2ee, 0x118be38

## Supported behavioral claims
A 32-instruction body over 132 retained bytes with 1 observed direct caller. Mnemonic profile: mov:15, push:7, stosd:3, xor:2, pop:2, call:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xbf2ee (FUN_00e9f2ee). Direct callers (sample): 0x2243 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd88b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00ead88b push ebp
00ead88c mov ebp esp
00ead88e push ecx
00ead88f push esi
00ead890 push edi
00ead891 push 2
00ead893 push 0x118be20
00ead898 mov esi 0x14ae960
00ead89d push 0x52454348
00ead8a2 mov ecx esi
00ead8a4 call 0xe9f2ee
00ead8a9 xor eax eax
00ead8ab mov dword ptr [0x14ae960] 0x118be38
00ead8b5 mov edi 0x14b2f50
00ead8ba xor ecx ecx
00ead8bc stosd dword ptr es:[edi] eax
00ead8bd stosd dword ptr es:[edi] eax
00ead8be stosd dword ptr es:[edi] eax
00ead8bf mov eax esi
00ead8c1 pop edi
00ead8c2 mov dword ptr [0x14b0030] 0x18
00ead8cc mov byte ptr [0x14b003e] 1
00ead8d3 mov byte ptr [0x14b1d01] cl
00ead8d9 mov byte ptr [0x14b1cfd] cl
00ead8df mov dword ptr [0x14aefd4] 1
00ead8e9 mov dword ptr [0x14aefd8] 3
00ead8f3 mov dword ptr [0x14b2f50] 0xa
00ead8fd mov byte ptr [0x14b2f54] cl
00ead903 mov byte ptr [0x14b2f58] 1
00ead90a pop esi
00ead90b leave
00ead90c ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t530.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t530.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-530` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
