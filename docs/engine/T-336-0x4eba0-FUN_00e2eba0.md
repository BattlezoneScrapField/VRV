# FUN_00e2eba0 (0x4eba0)

- Ticket: T-336
- RVA: `0x4eba0` / VA: `0xe2eba0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 308 bytes, decoded 308 bytes, 125 instructions
- Body SHA256: `3dc4c6c223bc0dbb1e1b2bcdee8ba10be985e3a8d601d247f0489b8953ec611b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x4eba0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4eba0.txt`

<!-- procedure-contracts: 0x4eba0 -->

## Observed static contract
- Direct callees observed: 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x72d74 (FUN_00e52d74), 0x72d74 (FUN_00e52d74)
- Direct callers observed (1 total): 0x4eb86 (FUN_00e2e910)
- Branch census: `{"calls_direct": 11, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:40, mov:32, call:11, add:10, sub:9, cmp:5, pop:4, je:3, jmp:3, jg:3, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 39
- Image immediates referenced: 0xe2ec90, 0xe2ebf8, 0xe2ec90, 0xe2ec30, 0xe2ec30, 0xe5457b, 0xe5457b, 0xe5457b

## Supported behavioral claims
This body a 125-instruction body over 308 retained bytes with 1 observed direct callers. Mnemonic profile: push:40, mov:32, call:11, add:10, sub:9, cmp:5, pop:4, je:3. Branch census: {"calls_direct": 11, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove), 0x7457b (memmove). Direct callers (sample): 0x4eb86 (FUN_00e2e910). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4eba0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 125 instructions)
```asm
00e2eba0 push ebp
00e2eba1 mov ebp esp
00e2eba3 sub esp 0x2c
00e2eba6 mov eax dword ptr [ebp + 8]
00e2eba9 mov dword ptr [ebp - 0x28] eax
00e2ebac mov eax dword ptr [ebp + 0x14]
00e2ebaf mov dword ptr [ebp - 4] eax
00e2ebb2 mov eax dword ptr [ebp + 0x1c]
00e2ebb5 push ebx
00e2ebb6 mov ebx dword ptr [ebp + 0x20]
00e2ebb9 mov dword ptr [ebp - 0xc] eax
00e2ebbc mov eax dword ptr [ebp + 0x28]
00e2ebbf push esi
00e2ebc0 mov esi dword ptr [ebp + 0x24]
00e2ebc3 mov dword ptr [ebp - 0x20] ecx
00e2ebc6 mov ecx dword ptr [ebp + 0xc]
00e2ebc9 mov dword ptr [ebp - 8] eax
00e2ebcc sub ecx dword ptr [ebp - 8]
00e2ebcf mov eax dword ptr [ebp + 0x2c]
00e2ebd2 push edi
00e2ebd3 mov edi edx
00e2ebd5 mov dword ptr [ebp - 0x14] esi
00e2ebd8 mov edx dword ptr [ebp + 0x18]
00e2ebdb mov dword ptr [ebp - 0x18] edi
00e2ebde mov dword ptr [ebp - 0x10] edx
00e2ebe1 mov dword ptr [ebp - 0x1c] eax
00e2ebe4 mov dword ptr [ebp - 0x24] ecx
00e2ebe7 je 0xe2ec90
00e2ebed test eax eax
00e2ebef jne 0xe2ebf8
00e2ebf1 mov esi ebx
00e2ebf3 jmp 0xe2ec90
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
