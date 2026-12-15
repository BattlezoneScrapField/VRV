# basic_string<char,std::char_traits<char>,std::allocator<char>_> (0x1201c)

- Ticket: T-335
- RVA: `0x1201c` / VA: `0xdf201c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 24 instructions
- Body SHA256: `ce94c79804040110bfc57710419379deee66ca5ddc56965903c35b46a6a8d7d3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1201c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1201c.txt`

<!-- procedure-contracts: 0x1201c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (45 total): 0x11f00 (FUN_00df1e2e), 0x11ffc (FUN_00df1fe4), 0x17bf5 (FUN_00df7bde), 0x17d01 (FUN_00df7ce1), 0x1e22c (FUN_00dfe219), 0x1e816 (FUN_00dfe7bd), 0x1eade (FUN_00dfeace), 0x245a1 (FUN_00e0456b)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:11, push:5, pop:5, xor:1, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
This body a 24-instruction body over 49 retained bytes with 45 observed direct callers. Mnemonic profile: mov:11, push:5, pop:5, xor:1, rep movsd:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x11f00 (FUN_00df1e2e), 0x11ffc (FUN_00df1fe4), 0x17bf5 (FUN_00df7bde), 0x17d01 (FUN_00df7ce1), 0x1e22c (FUN_00dfe219), 0x1e816 (FUN_00dfe7bd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1201c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00df201c push ebp
00df201d mov ebp esp
00df201f mov eax dword ptr [ebp + 8]
00df2022 mov edx ecx
00df2024 push ebx
00df2025 push esi
00df2026 push edi
00df2027 xor ebx ebx
00df2029 mov esi eax
00df202b push 6
00df202d mov dword ptr [edx + 0x10] ebx
00df2030 mov edi edx
00df2032 mov dword ptr [edx + 0x14] ebx
00df2035 pop ecx
00df2036 rep movsd dword ptr es:[edi] dword ptr [esi]
00df2038 pop edi
00df2039 mov dword ptr [eax + 0x10] ebx
00df203c mov dword ptr [eax + 0x14] 0xf
00df2043 mov byte ptr [eax] bl
00df2045 mov eax edx
00df2047 pop esi
00df2048 pop ebx
00df2049 pop ebp
00df204a ret 4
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
