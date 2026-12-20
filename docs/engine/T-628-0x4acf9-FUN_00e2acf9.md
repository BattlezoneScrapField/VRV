# FUN_00e2acf9 (0x4acf9)

- Ticket: T-628
- RVA: `0x4acf9` / VA: `0xe2acf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 202 bytes, decoded 202 bytes, 71 instructions
- Body SHA256: `94273bad6e54e88af9c53a97e4fd92eb4dfc302775c4f4d318b0700d84f27cfb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-628-0x4acf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4acf9.txt`

<!-- procedure-contracts: 0x4acf9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2adac0 (FUN_0108d9ff)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:61, push:2, sub:2, pop:2, lea:1, inc:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2adb1

## Supported behavioral claims
A 71-instruction body over 202 retained bytes with 1 observed direct caller. Mnemonic profile: mov:61, push:2, sub:2, pop:2, lea:1, inc:1, jne:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2adac0 (FUN_0108d9ff). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4acf9; no runtime behavior is claimed.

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
00e2acf9 mov edx dword ptr [esp + 4]
00e2acfd push esi
00e2acfe push edi
00e2acff lea esi [ecx + 0x6c]
00e2ad02 mov edi 0x80
00e2ad07 mov eax dword ptr [edx]
00e2ad09 mov dword ptr [ecx] eax
00e2ad0b mov eax dword ptr [edx + 4]
00e2ad0e mov dword ptr [ecx + 4] eax
00e2ad11 mov eax dword ptr [edx + 8]
00e2ad14 mov dword ptr [ecx + 8] eax
00e2ad17 mov al byte ptr [edx + 0xc]
00e2ad1a mov byte ptr [ecx + 0xc] al
00e2ad1d mov ax word ptr [edx + 0xe]
00e2ad21 mov word ptr [ecx + 0xe] ax
00e2ad25 mov eax dword ptr [edx + 0x10]
00e2ad28 mov dword ptr [ecx + 0x10] eax
00e2ad2b mov eax dword ptr [edx + 0x14]
00e2ad2e mov dword ptr [ecx + 0x14] eax
00e2ad31 mov eax dword ptr [edx + 0x18]
00e2ad34 mov dword ptr [ecx + 0x18] eax
00e2ad37 mov eax dword ptr [edx + 0x1c]
00e2ad3a mov dword ptr [ecx + 0x1c] eax
00e2ad3d mov eax dword ptr [edx + 0x20]
00e2ad40 mov dword ptr [ecx + 0x20] eax
00e2ad43 mov al byte ptr [edx + 0x24]
00e2ad46 mov byte ptr [ecx + 0x24] al
00e2ad49 mov eax dword ptr [edx + 0x28]
00e2ad4c mov dword ptr [ecx + 0x28] eax
00e2ad4f mov eax dword ptr [edx + 0x2c]
00e2ad52 mov dword ptr [ecx + 0x2c] eax
00e2ad55 mov eax dword ptr [edx + 0x30]
```

## Acceptance
The per-RVA result in [acceptance-t628.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t628.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-628` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
