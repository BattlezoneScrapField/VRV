# FUN_00f8ecce (0x1aecce)

- Ticket: T-332
- RVA: `0x1aecce` / VA: `0xf8ecce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 997 bytes, decoded 997 bytes, 278 instructions
- Body SHA256: `ed4ae4774ec70b3d9fd9f54b337ff9de1a6f34d43779b91b18b600c4f473b8dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1aecce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aecce.txt`

<!-- procedure-contracts: 0x1aecce -->

## Observed static contract
- Direct callees observed: 0x1af796 (FUN_00f8f796), 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d)
- Direct callers observed (1 total): 0x1ae9a5 (FUN_00f8e97a)
- Branch census: `{"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:57, movss:34, push:27, mulss:24, call:15, movaps:14, subss:14, addss:13, lea:10, pop:10, xorps:8, cvtsi2ss:8
- SSE/FPU mnemonics: addss, cvttss2si, divss, movss, mulss, subss
- Stack memory operands: 65
- Image immediates referenced: 0xf8f796, 0x10a7410, 0xf8f0ae, 0x10ad5a0, 0xf8f0ae, 0xf8f0ae, 0x10a7680, 0xf8f0ae

## Supported behavioral claims
This body a 278-instruction body over 997 retained bytes with 1 observed direct callers. Mnemonic profile: mov:57, movss:34, push:27, mulss:24, call:15, movaps:14, subss:14, addss:13. Branch census: {"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1af796 (FUN_00f8f796), 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d). Direct callers (sample): 0x1ae9a5 (FUN_00f8e97a). SSE/FPU mnemonics: addss, cvttss2si, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1aecce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 278 instructions)
```asm
00f8ecce push ebp
00f8eccf mov ebp esp
00f8ecd1 sub esp 0x44
00f8ecd4 push ebx
00f8ecd5 push esi
00f8ecd6 push edi
00f8ecd7 lea eax [ebp - 0x10]
00f8ecda push eax
00f8ecdb lea eax [ebp - 0xc]
00f8ecde push eax
00f8ecdf lea edx [ebp - 0x2c]
00f8ece2 lea ecx [ebp - 0x14]
00f8ece5 call 0xf8f796
00f8ecea mov edx dword ptr [ebp - 0xc]
00f8eced sub edx dword ptr [ebp - 0x14]
00f8ecf0 pop ecx
00f8ecf1 pop ecx
00f8ecf2 lea esi [edx*4 + 4]
00f8ecf9 mov ecx esi
00f8ecfb mov dword ptr [ebp - 0x44] esi
00f8ecfe call 0x10a7410
00f8ed03 test al al
00f8ed05 je 0xf8f0ae
00f8ed0b lea eax [edx + 1]
00f8ed0e imul ecx eax 6
00f8ed11 call 0x10ad5a0
00f8ed16 test al al
00f8ed18 je 0xf8f0ae
00f8ed1e mov ebx dword ptr [ebp - 0x2c]
00f8ed21 xorps xmm0 xmm0
00f8ed24 mov eax dword ptr [0x129a174]
00f8ed29 xorps xmm4 xmm4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
