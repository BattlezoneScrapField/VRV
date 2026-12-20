# FUN_00fc0b5d (0x1e0b5d)

- Ticket: T-607
- RVA: `0x1e0b5d` / VA: `0xfc0b5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 671 bytes, decoded 671 bytes, 177 instructions
- Body SHA256: `147537577829d13caf267c9c8bd9faf314747c1962374be8ddd87b8e4a0c2930`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e0b5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e0b5d.txt`

<!-- procedure-contracts: 0x1e0b5d -->

## Observed static contract
- Direct callees observed: 0x32dc3c (FUN_0110dc3c), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 14, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:48, push:42, call:20, jne:11, lea:9, pop:8, sub:6, xor:5, inc:5, test:4, cmp:4, jmp:4
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0x11b3ecc, 0x110dc3c, 0xfc0b95, 0x1133684, 0xfc0dba, 0x1133688, 0xfc0c14

## Supported behavioral claims
A 177-instruction body over 671 retained bytes with 0 observed direct callers. Mnemonic profile: mov:48, push:42, call:20, jne:11, lea:9, pop:8, sub:6, xor:5, inc:5, test:4, cmp:4, jmp:4. Branch census: {"calls_direct": 6, "calls_indirect": 14, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dc3c (FUN_0110dc3c), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e0b5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 177 instructions)
```asm
00fc0b5d push ebp
00fc0b5e mov ebp esp
00fc0b60 and esp 0xfffffff8
00fc0b63 sub esp 0x5ac
00fc0b69 mov eax dword ptr [0x123c034]
00fc0b6e xor eax esp
00fc0b70 mov dword ptr [esp + 0x5a8] eax
00fc0b77 push ebx
00fc0b78 push esi
00fc0b79 mov esi dword ptr [ebp + 8]
00fc0b7c mov edx 0x11b3ecc
00fc0b81 push edi
00fc0b82 call 0x110dc3c
00fc0b87 mov ebx 0x400
00fc0b8c lea eax [esp + 0x1b0]
00fc0b93 mov ecx ebx
00fc0b95 mov byte ptr [eax] 0
00fc0b98 inc eax
00fc0b99 sub ecx 1
00fc0b9c jne 0xfc0b95
00fc0b9e lea eax [esp + 0x20]
00fc0ba2 push eax
00fc0ba3 push 0x202
00fc0ba8 call dword ptr [0x1133684]
00fc0bae test eax eax
00fc0bb0 jne 0xfc0dba
00fc0bb6 push 6
00fc0bb8 push 1
00fc0bba push 2
00fc0bbc pop edi
00fc0bbd push edi
00fc0bbe call dword ptr [0x1133688]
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
