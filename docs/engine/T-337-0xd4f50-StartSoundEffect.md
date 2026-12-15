# StartSoundEffect (0xd4f50)

- Ticket: T-337
- RVA: `0xd4f50` / VA: `0xeb4f50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 48 instructions
- Body SHA256: `eea7dd25c817bbb70ba4cbf4e00300df276b921f72eb07f34ed6a8f10a197acf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd4f50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4f50.txt`

<!-- procedure-contracts: 0xd4f50 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x1f0eb1 (FUN_00fd0eb1), 0x32dd81 (FUN_0110dd81), 0xf314a (FUN_00ed314a), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "returns": 1}`
- Mnemonic profile: push:13, mov:11, call:7, pop:5, lea:4, xor:2, add:2, and:1, sub:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0xe5458d, 0xdf0a16, 0xdf09ec, 0xfd0eb1, 0x110dd81, 0xed314a, 0xe52e4c

## Supported behavioral claims
This body a 48-instruction body over 139 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:11, call:7, pop:5, lea:4, xor:2, add:2, and:1. Branch census: {"calls_direct": 7, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x1f0eb1 (FUN_00fd0eb1), 0x32dd81 (FUN_0110dd81), 0xf314a (FUN_00ed314a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4f50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00eb4f50 push ebp
00eb4f51 mov ebp esp
00eb4f53 and esp 0xfffffff8
00eb4f56 sub esp 0xa0
00eb4f5c mov eax dword ptr [0x123c034]
00eb4f61 xor eax esp
00eb4f63 mov dword ptr [esp + 0x9c] eax
00eb4f6a push esi
00eb4f6b mov esi dword ptr [ebp + 0xc]
00eb4f6e lea eax [esp + 0x24]
00eb4f72 push edi
00eb4f73 mov edi dword ptr [ebp + 8]
00eb4f76 push 0x78
00eb4f78 push 0
00eb4f7a push eax
00eb4f7b call 0xe5458d
00eb4f80 add esp 0xc
00eb4f83 lea ecx [esp + 0x28]
00eb4f87 push 2
00eb4f89 call 0xdf0a16
00eb4f8e or dword ptr [esp + 0x80] 4
00eb4f96 lea ecx [esp + 0xc]
00eb4f9a call 0xdf09ec
00eb4f9f mov eax ecx
00eb4fa1 mov ecx esi
00eb4fa3 push 0
00eb4fa5 push eax
00eb4fa6 lea eax [esp + 0x30]
00eb4faa push eax
00eb4fab call 0xfd0eb1
00eb4fb0 push eax
00eb4fb1 push 0
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
