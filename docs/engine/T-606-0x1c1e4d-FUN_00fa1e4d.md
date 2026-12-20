# FUN_00fa1e4d (0x1c1e4d)

- Ticket: T-606
- RVA: `0x1c1e4d` / VA: `0xfa1e4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 765 bytes, decoded 765 bytes, 185 instructions
- Body SHA256: `9cb91b67e14b51336ad92c5e396a66dda42405e510c386410bb7ab6a10761cda`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c1e4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1e4d.txt`

<!-- procedure-contracts: 0x1c1e4d -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x5c848 (FUN_00e3c848), 0x32d6a8 (FUN_0110d6a8), 0x5b265 (FUN_00e3b265), 0x5c997 (FUN_00e3c997), 0x32d6a8 (FUN_0110d6a8), 0x5b5d5 (FUN_00e3b5d5), 0x121d8 (FUN_00df21d8)
- Direct callers observed (2 total): 0x1d2726 (FUN_00fb2697), 0x1ea64e (FUN_00fca60c)
- Branch census: `{"calls_direct": 18, "calls_indirect": 4, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:54, push:26, call:22, lea:14, pop:13, movsd:8, and:7, add:7, cmp:5, je:5, jne:4, test:4
- SSE/FPU mnemonics: movsd
- Stack memory operands: 41
- Image immediates referenced: 0x11241cc, 0xe54530, 0x123c034, 0xfa2130, 0xe3c848, 0xfa1edf, 0x11ae03c, 0x11adf6c

## Supported behavioral claims
A 185-instruction body over 765 retained bytes with 2 observed direct callers. Mnemonic profile: mov:54, push:26, call:22, lea:14, pop:13, movsd:8, and:7, add:7, cmp:5, je:5, jne:4, test:4. Branch census: {"calls_direct": 18, "calls_indirect": 4, "jumps_conditional": 11, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x5c848 (FUN_00e3c848), 0x32d6a8 (FUN_0110d6a8), 0x5b265 (FUN_00e3b265), 0x5c997 (FUN_00e3c997), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1d2726 (FUN_00fb2697), 0x1ea64e (FUN_00fca60c). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1c1e4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 185 instructions)
```asm
00fa1e4d push ebp
00fa1e4e mov ebp esp
00fa1e50 push -1
00fa1e52 push 0x11241cc
00fa1e57 mov eax dword ptr fs:[0]
00fa1e5d push eax
00fa1e5e mov eax 0x2e44
00fa1e63 call 0xe54530
00fa1e68 mov eax dword ptr [0x123c034]
00fa1e6d xor eax ebp
00fa1e6f mov dword ptr [ebp - 0x10] eax
00fa1e72 push ebx
00fa1e73 push esi
00fa1e74 push edi
00fa1e75 push eax
00fa1e76 lea eax [ebp - 0xc]
00fa1e79 mov dword ptr fs:[0] eax
00fa1e7f mov ebx ecx
00fa1e81 mov dword ptr [ebp - 0x2e4c] ebx
00fa1e87 cmp byte ptr [ebx + 0x28] 0
00fa1e8b jne 0xfa2130
00fa1e91 call 0xe3c848
00fa1e96 test eax eax
00fa1e98 jne 0xfa1edf
00fa1e9a push 0x11ae03c
00fa1e9f push 0xb642054
00fa1ea4 mov dword ptr [0xb642060] 0x11adf6c
00fa1eae mov dword ptr [0xb642058] 0x11adf3c
00fa1eb8 mov dword ptr [0xb64205c] 0xd5
00fa1ec2 mov dword ptr [0xb642064] 3
00fa1ecc mov byte ptr [0xb642069] 1
00fa1ed3 call 0x110d6a8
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
