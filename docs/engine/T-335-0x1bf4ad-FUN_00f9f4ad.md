# FUN_00f9f4ad (0x1bf4ad)

- Ticket: T-335
- RVA: `0x1bf4ad` / VA: `0xf9f4ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 20 instructions
- Body SHA256: `684f10debb394b06d7211d6e095e44ac0ea7feaafe4c050857d66d41f25bd5e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1bf4ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bf4ad.txt`

<!-- procedure-contracts: 0x1bf4ad -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x23eec (FUN_00e03eec)
- Direct callers observed (10 total): 0x164cda (FUN_00f44c72), 0x164d40 (FUN_00f44c72), 0x169868 (FUN_00f4982c), 0x16a909 (FUN_00f4a8b3), 0x1f2923 (FUN_00fd2733), 0x1f2985 (FUN_00fd2733), 0x22aadc (FUN_0100aa34), 0x22ab64 (FUN_0100aa34)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:4, lea:2, call:2, sub:1, add:1, xor:1, movzx:1, inc:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe5458d, 0xe03eec

## Supported behavioral claims
This body a 20-instruction body over 75 retained bytes with 10 observed direct callers. Mnemonic profile: push:5, mov:4, lea:2, call:2, sub:1, add:1, xor:1, movzx:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x23eec (FUN_00e03eec). Direct callers (sample): 0x164cda (FUN_00f44c72), 0x164d40 (FUN_00f44c72), 0x169868 (FUN_00f4982c), 0x16a909 (FUN_00f4a8b3), 0x1f2923 (FUN_00fd2733), 0x1f2985 (FUN_00fd2733). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bf4ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00f9f4ad push ebp
00f9f4ae mov ebp esp
00f9f4b0 sub esp 0x444
00f9f4b6 push 0x400
00f9f4bb lea eax [ebp - 0x400]
00f9f4c1 mov byte ptr [ebp - 0x444] 0
00f9f4c8 push 0
00f9f4ca push eax
00f9f4cb call 0xe5458d
00f9f4d0 mov eax dword ptr [ebp + 0xc]
00f9f4d3 add esp 0xc
00f9f4d6 xor eax 0xffffffc3
00f9f4d9 movzx eax al
00f9f4dc mov dword ptr [ebp - 0x404] eax
00f9f4e2 lea eax [ebp - 0x444]
00f9f4e8 push eax
00f9f4e9 call 0xe03eec
00f9f4ee inc dword ptr [0x1608fa4]
00f9f4f4 leave
00f9f4f5 ret 0xc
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
