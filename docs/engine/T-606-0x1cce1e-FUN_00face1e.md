# FUN_00face1e (0x1cce1e)

- Ticket: T-606
- RVA: `0x1cce1e` / VA: `0xface1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2196 bytes, decoded 2196 bytes, 573 instructions
- Body SHA256: `3f80176c8d93ac76f00d86ba020448e73d7afe33c68f26d2ea3a737a9d6ba0da`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cce1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cce1e.txt`

<!-- procedure-contracts: 0x1cce1e -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x33344a (FUN_0111344a), 0x3381cb (FUN_011181cb), 0x24170 (FUN_00e04170), 0x32d6a8 (FUN_0110d6a8), 0x1d29ed (FUN_00fb29ed), 0x1e7c2b (FUN_00fc7c2b)
- Direct callers observed (2 total): 0x1c6f23 (FUN_00fa6de0), 0x1c7a74 (unnamed)
- Branch census: `{"calls_direct": 69, "calls_indirect": 6, "jumps_conditional": 61, "jumps_direct": 15, "returns": 1}`
- Mnemonic profile: mov:165, push:89, call:75, test:35, lea:33, cmp:30, jne:24, je:24, pop:19, add:15, jmp:15, jb:11
- SSE/FPU mnemonics: movsd
- Stack memory operands: 71
- Image immediates referenced: 0x112454e, 0xe53a29, 0x123d734, 0xfad57c, 0x11afad8, 0xe5458d, 0x125703c, 0x111344a

## Supported behavioral claims
A 573-instruction body over 2196 retained bytes with 2 observed direct callers. Mnemonic profile: mov:165, push:89, call:75, test:35, lea:33, cmp:30, jne:24, je:24, pop:19, add:15, jmp:15, jb:11. Branch census: {"calls_direct": 69, "calls_indirect": 6, "jumps_conditional": 61, "jumps_direct": 15, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x33344a (FUN_0111344a), 0x3381cb (FUN_011181cb), 0x24170 (FUN_00e04170), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1c6f23 (FUN_00fa6de0), 0x1c7a74 (unnamed). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1cce1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 573 instructions)
```asm
00face1e push 0x254
00face23 mov eax 0x112454e
00face28 call 0xe53a29
00face2d mov byte ptr [ebp - 0x23d] dl
00face33 mov byte ptr [ebp - 0x23e] cl
00face39 cmp byte ptr [0x12a229a] 0
00face40 mov dword ptr [0x123d734] 3
00face4a jne 0xfad57c
00face50 mov esi 0x11afad8
00face55 lea edi [ebp - 0x218]
00face5b push 0xf2
00face60 xor ebx ebx
00face62 lea eax [ebp - 0x208]
00face68 push ebx
00face69 movsd dword ptr es:[edi] dword ptr [esi]
00face6a push eax
00face6b movsd dword ptr es:[edi] dword ptr [esi]
00face6c movsd dword ptr es:[edi] dword ptr [esi]
00face6d movsd dword ptr es:[edi] dword ptr [esi]
00face6e call 0xe5458d
00face73 add esp 0xc
00face76 mov byte ptr [0x125703c] bl
00face7c mov esi 0x129b910
00face81 push dword ptr [esi]
00face83 call 0x111344a
00face88 add esi 4
00face8b pop ecx
00face8c and dword ptr [eax + 0x18] 0xfffffffe
00face90 cmp esi 0x129bf10
00face96 jl 0xface81
00face98 xor ecx ecx
00face9a mov byte ptr [0x129a615] bl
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
