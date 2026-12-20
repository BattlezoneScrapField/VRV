# FUN_00f7e1bf (0x19e1bf)

- Ticket: T-606
- RVA: `0x19e1bf` / VA: `0xf7e1bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 934 bytes, decoded 934 bytes, 298 instructions
- Body SHA256: `986c4f1d0a34bf6b6220b763276e64cdbb0d40d35d6abbdb351907a59e5a95d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x19e1bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19e1bf.txt`

<!-- procedure-contracts: 0x19e1bf -->

## Observed static contract
- Direct callees observed: 0x3334d4 (FUN_011134d4), 0xc1e0 (FUN_00dec1e0), 0x333604 (FUN_01113604), 0x3335b6 (FUN_011135b6), 0x3340ce (FUN_011140ce), 0xc1e0 (FUN_00dec1e0), 0x333604 (FUN_01113604), 0x3335b6 (FUN_011135b6)
- Direct callers observed (1 total): 0x19f46d (FUN_00f7f340)
- Branch census: `{"calls_direct": 47, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:74, mov:50, call:47, lea:29, pop:24, add:19, xorps:12, test:8, je:6, movss:6, movsx:6, xor:5
- SSE/FPU mnemonics: movss
- Stack memory operands: 24
- Image immediates referenced: 0x123c034, 0xf7df30, 0x11aa140, 0x11134d4, 0x11aa150, 0xdec1e0, 0x1113604, 0x11135b6

## Supported behavioral claims
A 298-instruction body over 934 retained bytes with 1 observed direct caller. Mnemonic profile: push:74, mov:50, call:47, lea:29, pop:24, add:19, xorps:12, test:8, je:6, movss:6, movsx:6, xor:5. Branch census: {"calls_direct": 47, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3334d4 (FUN_011134d4), 0xc1e0 (FUN_00dec1e0), 0x333604 (FUN_01113604), 0x3335b6 (FUN_011135b6), 0x3340ce (FUN_011140ce), 0xc1e0 (FUN_00dec1e0). Direct callers (sample): 0x19f46d (FUN_00f7f340). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x19e1bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 298 instructions)
```asm
00f7e1bf push ebp
00f7e1c0 mov ebp esp
00f7e1c2 sub esp 0x4c
00f7e1c5 mov eax dword ptr [0x123c034]
00f7e1ca xor eax ebp
00f7e1cc mov dword ptr [ebp - 4] eax
00f7e1cf push ebx
00f7e1d0 push esi
00f7e1d1 push edi
00f7e1d2 xor ebx ebx
00f7e1d4 push ebx
00f7e1d5 push 0xf7df30
00f7e1da push 0x11aa140
00f7e1df call 0x11134d4
00f7e1e4 add esp 0xc
00f7e1e7 mov edi ebx
00f7e1e9 mov esi ebx
00f7e1eb push edi
00f7e1ec lea eax [ebp - 0x48]
00f7e1ef push 0x11aa150
00f7e1f4 push eax
00f7e1f5 call 0xdec1e0
00f7e1fa add esp 0xc
00f7e1fd lea eax [esi + 0x1607630]
00f7e203 xorps xmm1 xmm1
00f7e206 lea ecx [ebp - 0x48]
00f7e209 push eax
00f7e20a push 4
00f7e20c pop edx
00f7e20d call 0x1113604
00f7e212 pop ecx
00f7e213 lea ecx [ebp - 0x48]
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
