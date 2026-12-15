# CameraCancelled (0xd6238)

- Ticket: T-470
- RVA: `0xd6238` / VA: `0xeb6238`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 120 bytes, decoded 120 bytes, 26 instructions
- Body SHA256: `575c28bbe874c1d1d23b8660a42851badf484bfc75e9db5edfb66f6bbd754e91`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xd6238.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6238.txt`

<!-- procedure-contracts: 0xd6238 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 6, "returns": 2}`
- Mnemonic profile: cmp:4, mov:4, je:3, movss:3, jne:2, ret:2, and:1, comiss:1, ja:1, push:1, call:1, test:1
- SSE/FPU mnemonics: addss, comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeb62ad, 0xeb6254, 0xeb62ad, 0xeb62ad, 0xeb62ad, 0x11334e0, 0xeb62ad

## Supported behavioral claims
A 26-instruction body over 120 retained bytes with 0 observed direct callers. Mnemonic profile: cmp:4, mov:4, je:3, movss:3, jne:2, ret:2, and:1, comiss:1, ja:1, push:1, call:1, test:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 6, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss. These are static observations from the retained linear decode of 0xd6238; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eb6238 cmp dword ptr [0x123d730] 0
00eb623f jne 0xeb62ad
00eb6241 and dword ptr [0x188fe6c] 0
00eb6248 cmp byte ptr [0x188fe1d] 0
00eb624f je 0xeb6254
00eb6251 mov al 1
00eb6253 ret
00eb6254 cmp byte ptr [0x188fe1c] 0
00eb625b je 0xeb62ad
00eb625d mov eax dword ptr [0x12a8e18]
00eb6262 movss xmm0 dword ptr [0x629f50c]
00eb626a comiss xmm0 dword ptr [eax + 0xb0]
00eb6271 ja 0xeb62ad
00eb6273 cmp byte ptr [0x1263dd6] 0
00eb627a jne 0xeb62ad
00eb627c push 0x20
00eb627e call dword ptr [0x11334e0]
00eb6284 test ax ax
00eb6287 je 0xeb62ad
00eb6289 mov eax dword ptr [0x12a8e18]
00eb628e mov byte ptr [0x1263dd6] 1
00eb6295 movss xmm0 dword ptr [eax + 0xb0]
00eb629d addss xmm0 dword ptr [0x11fd330]
00eb62a5 movss dword ptr [0x629f50c] xmm0
00eb62ad xor al al
00eb62af ret
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
