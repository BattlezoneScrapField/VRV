# FUN_00fcc15b (0x1ec15b)

- Ticket: T-607
- RVA: `0x1ec15b` / VA: `0xfcc15b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 758 bytes, decoded 758 bytes, 195 instructions
- Body SHA256: `abe53a6ea65f0f5aded4f7fb39836587c360cd1155cfd3463962df79bcb65d63`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ec15b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ec15b.txt`

<!-- procedure-contracts: 0x1ec15b -->

## Observed static contract
- Direct callees observed: 0x1ec451 (FUN_00fcc451), 0x1df39d (FUN_00fbf39d), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1d32ae (FUN_00fb32ae), 0x29251b (FUN_0107251b), 0x1c6106 (FUN_00fa6106), 0x117a5 (FUN_00df17a5)
- Direct callers observed (1 total): 0x1eca55 (FUN_00fcc91e)
- Branch census: `{"calls_direct": 19, "calls_indirect": 1, "jumps_conditional": 21, "returns": 1}`
- Mnemonic profile: mov:70, push:23, call:20, cmp:15, je:10, add:10, pop:8, jne:7, lea:6, xor:5, movzx:5, test:4
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xfcc451, 0x123da00, 0xfcc442, 0xfcc2f7, 0xfbf39d, 0xfcc227, 0x11b5940

## Supported behavioral claims
A 195-instruction body over 758 retained bytes with 1 observed direct caller. Mnemonic profile: mov:70, push:23, call:20, cmp:15, je:10, add:10, pop:8, jne:7, lea:6, xor:5, movzx:5, test:4. Branch census: {"calls_direct": 19, "calls_indirect": 1, "jumps_conditional": 21, "returns": 1}. Resolved callees (sample): 0x1ec451 (FUN_00fcc451), 0x1df39d (FUN_00fbf39d), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1d32ae (FUN_00fb32ae), 0x29251b (FUN_0107251b). Direct callers (sample): 0x1eca55 (FUN_00fcc91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ec15b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 195 instructions)
```asm
00fcc15b push ebp
00fcc15c mov ebp esp
00fcc15e sub esp 0x214
00fcc164 mov eax dword ptr [0x123c034]
00fcc169 xor eax ebp
00fcc16b mov dword ptr [ebp - 4] eax
00fcc16e mov eax dword ptr [0x12a219c]
00fcc173 push ebx
00fcc174 mov bl byte ptr [0x16add3e]
00fcc17a push esi
00fcc17b push edi
00fcc17c mov byte ptr [ebp - 0x209] bl
00fcc182 mov dword ptr [ebp - 0x214] eax
00fcc188 call 0xfcc451
00fcc18d cmp dword ptr [0x123da00] 0
00fcc194 jl 0xfcc442
00fcc19a test bl bl
00fcc19c je 0xfcc2f7
00fcc1a2 movzx eax bl
00fcc1a5 mov edi 0x16add70
00fcc1aa mov dword ptr [ebp - 0x210] eax
00fcc1b0 mov ecx dword ptr [edi - 4]
00fcc1b3 call 0xfbf39d
00fcc1b8 mov edx dword ptr [0x129aa54]
00fcc1be imul ebx eax 0xf70
00fcc1c4 mov al byte ptr [edi]
00fcc1c6 cmp byte ptr [ebx + edx + 0x11] al
00fcc1ca je 0xfcc227
00fcc1cc movzx eax al
00fcc1cf push eax
00fcc1d0 mov dword ptr [0xb642060] 0x11b5940
00fcc1da mov dword ptr [0xb642058] 0x11b60e0
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
