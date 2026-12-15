# FUN_00ff1acd (0x211acd)

- Ticket: T-521
- RVA: `0x211acd` / VA: `0xff1acd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 23 instructions
- Body SHA256: `afbd09b6c8b0a0c7df8cbf853eef5bd52f17c92cec8918c6e0752b406b190063`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-521-0x211acd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x211acd.txt`

<!-- procedure-contracts: 0x211acd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0x1382ba (FUN_00f18265), 0x139f3f (FUN_00f19ee0), 0x163d41 (FUN_00f43d25), 0x163d91 (FUN_00f43d68), 0x18f0e6 (FUN_00f6f0af), 0x18f89a (FUN_00f6f855)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:14, push:2, pop:2, xor:1, lea:1, rep stosd:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119c954

## Supported behavioral claims
A 23-instruction body over 75 retained bytes with 6 observed direct callers. Mnemonic profile: mov:14, push:2, pop:2, xor:1, lea:1, rep stosd:1, and:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1382ba (FUN_00f18265), 0x139f3f (FUN_00f19ee0), 0x163d41 (FUN_00f43d25), 0x163d91 (FUN_00f43d68), 0x18f0e6 (FUN_00f6f0af), 0x18f89a (FUN_00f6f855). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x211acd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ff1acd mov edx ecx
00ff1acf xor eax eax
00ff1ad1 push edi
00ff1ad2 push 8
00ff1ad4 pop ecx
00ff1ad5 mov dword ptr [edx] 0x119c954
00ff1adb lea edi [edx + 0x38]
00ff1ade rep stosd dword ptr es:[edi] eax
00ff1ae0 and dword ptr [edx + 0x30] eax
00ff1ae3 mov dword ptr [edx + 0x20] eax
00ff1ae6 mov dword ptr [edx + 0x10] eax
00ff1ae9 mov dword ptr [edx + 0x24] eax
00ff1aec mov dword ptr [edx + 0x28] eax
00ff1aef mov dword ptr [edx + 4] eax
00ff1af2 mov dword ptr [edx + 0xc] 0x3f800000
00ff1af9 mov dword ptr [edx + 8] 0x3dcccccd
00ff1b00 mov dword ptr [edx + 0x1c] eax
00ff1b03 mov dword ptr [edx + 0x58] eax
00ff1b06 mov eax edx
00ff1b08 mov dword ptr [edx + 0x34] 1
00ff1b0f mov dword ptr [edx + 0x2c] 2
00ff1b16 pop edi
00ff1b17 ret
```

## Acceptance
The per-RVA result in [acceptance-t521.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t521.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-521` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
