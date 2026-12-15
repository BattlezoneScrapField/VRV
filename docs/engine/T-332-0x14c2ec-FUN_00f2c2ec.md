# FUN_00f2c2ec (0x14c2ec)

- Ticket: T-332
- RVA: `0x14c2ec` / VA: `0xf2c2ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 316 bytes, decoded 316 bytes, 84 instructions
- Body SHA256: `0c61d21c7615c84319f06e45b0aad079e8f1c4c59ac20aa2a30eaa35496c6185`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x14c2ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14c2ec.txt`

<!-- procedure-contracts: 0x14c2ec -->

## Observed static contract
- Direct callees observed: 0x107fc (FUN_00df07fc), 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12), 0x2b7b00 (FUN_01097b00), 0x27fa70 (FUN_0105fa70)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:27, push:10, cmp:5, je:5, call:5, and:5, lea:3, xor:3, pop:3, test:2, jne:2, shr:2
- SSE/FPU mnemonics: addss, divss, movss, mulss
- Stack memory operands: 10
- Image immediates referenced: 0xf2c422, 0xdf07fc, 0xf2c39d, 0x123d730, 0xf2c34c, 0x123d72c, 0xf2c34c, 0xf2c34e

## Supported behavioral claims
This body a 84-instruction body over 316 retained bytes with 0 observed direct callers. Mnemonic profile: mov:27, push:10, cmp:5, je:5, call:5, and:5, lea:3, xor:3. Branch census: {"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x107fc (FUN_00df07fc), 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12), 0x2b7b00 (FUN_01097b00), 0x27fa70 (FUN_0105fa70). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, divss, movss, mulss. These are static observations from the retained linear decode of 0x14c2ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00f2c2ec push ebp
00f2c2ed mov ebp esp
00f2c2ef sub esp 0x20
00f2c2f2 push ebx
00f2c2f3 push esi
00f2c2f4 mov esi ecx
00f2c2f6 cmp dword ptr [esi + 0x8e0] 0
00f2c2fd mov ebx dword ptr [esi + 0x478]
00f2c303 mov dword ptr [ebp - 4] ebx
00f2c306 je 0xf2c422
00f2c30c push edi
00f2c30d lea ecx [esi + 0x86c]
00f2c313 call 0xdf07fc
00f2c318 mov edx dword ptr [esi + 0x8e4]
00f2c31e mov edi dword ptr [eax]
00f2c320 test edx edx
00f2c322 je 0xf2c39d
00f2c324 mov eax dword ptr [0x123d730]
00f2c329 cmp dword ptr [eax*4 + 0xb65b730] 4
00f2c331 jne 0xf2c34c
00f2c333 mov ax word ptr [esi + 0x4a0]
00f2c33a mov cx word ptr [0x123d72c]
00f2c341 shr ax cl
00f2c344 test al 1
00f2c346 jne 0xf2c34c
00f2c348 mov bl 1
00f2c34a jmp 0xf2c34e
00f2c34c xor bl bl
00f2c34e mov ecx dword ptr [edx + 0x2e8]
00f2c354 mov eax ecx
00f2c356 shr eax 4
00f2c359 and al 1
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
