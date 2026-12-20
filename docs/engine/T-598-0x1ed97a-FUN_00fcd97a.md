# FUN_00fcd97a (0x1ed97a)

- Ticket: T-598
- RVA: `0x1ed97a` / VA: `0xfcd97a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 206 bytes, decoded 206 bytes, 57 instructions
- Body SHA256: `11c22af8e0679cc517b04de2fd955b71c9e77b682fac047ee49e2a7415f46abd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-598-0x1ed97a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ed97a.txt`

<!-- procedure-contracts: 0x1ed97a -->

## Observed static contract
- Direct callees observed: 0x1ed865 (FUN_00fcd865), 0x1ed865 (FUN_00fcd865)
- Direct callers observed (1 total): 0x1d1090 (FUN_00fb1031)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:9, push:7, lea:6, cmp:5, jl:3, jmp:3, imul:2, call:2, movsd:2, subsd:2, pop:2, sub:1
- SSE/FPU mnemonics: maxss, minss, movsd, movss, subsd
- Stack memory operands: 8
- Image immediates referenced: 0xfcda3c, 0x123d9fc, 0xfcda3c, 0x123da00, 0xfcda34, 0xfcda42, 0xfcda30, 0xfcda30

## Supported behavioral claims
A 57-instruction body over 206 retained bytes with 1 observed direct caller. Mnemonic profile: mov:9, push:7, lea:6, cmp:5, jl:3, jmp:3, imul:2, call:2, movsd:2, subsd:2, pop:2, sub:1. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1ed865 (FUN_00fcd865), 0x1ed865 (FUN_00fcd865). Direct callers (sample): 0x1d1090 (FUN_00fb1031). SSE/FPU mnemonics: maxss, minss, movsd, movss, subsd. These are static observations from the retained linear decode of 0x1ed97a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00fcd97a push ebp
00fcd97b mov ebp esp
00fcd97d sub esp 0x30
00fcd980 push esi
00fcd981 mov esi edx
00fcd983 push edi
00fcd984 mov edi ecx
00fcd986 and dword ptr [esi] 0
00fcd989 cmp edi 0xf
00fcd98c ja 0xfcda3c
00fcd992 cmp dword ptr [0x123d9fc] 0
00fcd999 jl 0xfcda3c
00fcd99f mov ecx dword ptr [0x123da00]
00fcd9a5 test ecx ecx
00fcd9a7 js 0xfcda34
00fcd9ad cmp edi ecx
00fcd9af je 0xfcda42
00fcd9b5 mov edx dword ptr [0x129aa54]
00fcd9bb imul eax edi 0xf70
00fcd9c1 cmp dword ptr [eax + edx + 0x214] 0x10
00fcd9c9 jl 0xfcda30
00fcd9cb imul eax ecx 0xf70
00fcd9d1 cmp dword ptr [eax + edx + 0x214] 0x10
00fcd9d9 jl 0xfcda30
00fcd9db lea eax [ebp - 0x10]
00fcd9de push eax
00fcd9df lea eax [ebp - 0x20]
00fcd9e2 push eax
00fcd9e3 lea edx [ebp - 0x30]
00fcd9e6 call 0xfcd865
00fcd9eb lea eax [ebp - 8]
00fcd9ee mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t598.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t598.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-598` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
