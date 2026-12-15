# AuthenticatedEncryption (0x298e4)

- Ticket: T-337
- RVA: `0x298e4` / VA: `0xe098e4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 184 bytes, decoded 184 bytes, 55 instructions
- Body SHA256: `5bc7b665575d4ef871cb9543f6be024c0badd39a010bc5c9f90da8b153a30495`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x298e4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x298e4.txt`

<!-- procedure-contracts: 0x298e4 -->

## Observed static contract
- Direct callees observed: 0x2951e (Skein), 0x296e6 (HMAC_MD5), 0x296e6 (HMAC_MD5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:18, lea:12, push:11, pop:6, call:3, rep movsd:3, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe0951e, 0xe096e6, 0xe096e6

## Supported behavioral claims
This body a 55-instruction body over 184 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, lea:12, push:11, pop:6, call:3, rep movsd:3, leave:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x2951e (Skein), 0x296e6 (HMAC_MD5), 0x296e6 (HMAC_MD5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x298e4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00e098e4 push ebp
00e098e5 mov ebp esp
00e098e7 push ecx
00e098e8 push ebx
00e098e9 mov ebx dword ptr [ebp + 8]
00e098ec push esi
00e098ed mov esi ecx
00e098ef push edi
00e098f0 mov al byte ptr [ebx]
00e098f2 mov dword ptr [ebp - 4] esi
00e098f5 mov byte ptr [esi] al
00e098f7 lea ecx [esi + 8]
00e098fa mov al byte ptr [ebx + 1]
00e098fd mov byte ptr [esi + 1] al
00e09900 lea eax [ebx + 8]
00e09903 push eax
00e09904 call 0xe0951e
00e09909 lea eax [ebx + 0xb8]
00e0990f push eax
00e09910 lea ecx [esi + 0xb8]
00e09916 call 0xe096e6
00e0991b lea eax [ebx + 0x140]
00e09921 push eax
00e09922 lea ecx [esi + 0x140]
00e09928 call 0xe096e6
00e0992d mov edx dword ptr [ebp - 4]
00e09930 lea esi [ebx + 0x1c8]
00e09936 push 0x10
00e09938 pop ecx
00e09939 push 0x10
00e0993b lea edi [edx + 0x1c8]
00e09941 rep movsd dword ptr es:[edi] dword ptr [esi]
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
