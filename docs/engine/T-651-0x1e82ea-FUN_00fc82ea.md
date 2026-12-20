# FUN_00fc82ea (0x1e82ea)

- Ticket: T-651
- RVA: `0x1e82ea` / VA: `0xfc82ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 35 instructions
- Body SHA256: `de6d0e270596250d5bd6bb2bbfa1adb084097360aa9e3a176e9654335c697330`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-651-0x1e82ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e82ea.txt`

<!-- procedure-contracts: 0x1e82ea -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1e77c7 (FUN_00fc7704)
- Branch census: `{"jumps_conditional": 7, "returns": 2}`
- Mnemonic profile: mov:5, push:3, cmp:3, lea:3, inc:3, jb:2, test:2, jne:2, sub:2, je:2, leave:2, ret:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc8332, 0xfc8305, 0xfc8309, 0xfc8332, 0xfc8320, 0xfc8323, 0xfc8332

## Supported behavioral claims
A 35-instruction body over 76 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, push:3, cmp:3, lea:3, inc:3, jb:2, test:2, jne:2, sub:2, je:2, leave:2, ret:2. Branch census: {"jumps_conditional": 7, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1e77c7 (FUN_00fc7704). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e82ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fc82ea push ebp
00fc82eb mov ebp esp
00fc82ed push ecx
00fc82ee cmp dword ptr [ecx + 0xa0] 0x2706
00fc82f8 jg 0xfc8332
00fc82fa lea edx [ecx + 0x38]
00fc82fd cmp dword ptr [edx + 0x14] 0x10
00fc8301 jb 0xfc8305
00fc8303 mov edx dword ptr [edx]
00fc8305 push esi
00fc8306 lea esi [edx + 1]
00fc8309 mov al byte ptr [edx]
00fc830b inc edx
00fc830c test al al
00fc830e jne 0xfc8309
00fc8310 sub edx esi
00fc8312 pop esi
00fc8313 je 0xfc8332
00fc8315 add ecx 0x50
00fc8318 cmp dword ptr [ecx + 0x14] 0x10
00fc831c jb 0xfc8320
00fc831e mov ecx dword ptr [ecx]
00fc8320 lea edx [ecx + 1]
00fc8323 mov al byte ptr [ecx]
00fc8325 inc ecx
00fc8326 test al al
00fc8328 jne 0xfc8323
00fc832a sub ecx edx
00fc832c je 0xfc8332
00fc832e inc al
00fc8330 leave
00fc8331 ret
```

## Acceptance
The per-RVA result in [acceptance-t651.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t651.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-651` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
