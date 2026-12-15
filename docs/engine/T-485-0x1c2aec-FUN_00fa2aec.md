# FUN_00fa2aec (0x1c2aec)

- Ticket: T-485
- RVA: `0x1c2aec` / VA: `0xfa2aec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 330 bytes, decoded 330 bytes, 104 instructions
- Body SHA256: `5e0787e66983a40e42ce7da20471454dada706f1abe8262156d84bcb692f7f57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-485-0x1c2aec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c2aec.txt`

<!-- procedure-contracts: 0x1c2aec -->

## Observed static contract
- Direct callees observed: 0x292536 (FUN_01072536), 0x1c4e00 (FUN_00fa4e00), 0x1c2cd0 (FUN_00fa2cd0), 0x24fe6 (FUN_00e04fe6)
- Direct callers observed (1 total): 0x1d0afe (FUN_00fb096a)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:29, push:9, pop:8, cmp:7, je:6, lea:6, test:5, sub:4, call:4, stosd:4, jne:3, add:3
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xfa2bca, 0x123da00, 0xfa2bca, 0xfa2bca, 0xfa2bca, 0xfa2bc4, 0xfa2bb2, 0x1072536

## Supported behavioral claims
A 104-instruction body over 330 retained bytes with 1 observed direct caller. Mnemonic profile: mov:29, push:9, pop:8, cmp:7, je:6, lea:6, test:5, sub:4, call:4, stosd:4, jne:3, add:3. Branch census: {"calls_direct": 4, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x292536 (FUN_01072536), 0x1c4e00 (FUN_00fa4e00), 0x1c2cd0 (FUN_00fa2cd0), 0x24fe6 (FUN_00e04fe6). Direct callers (sample): 0x1d0afe (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c2aec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 104 instructions)
```asm
00fa2aec push ebp
00fa2aed mov ebp esp
00fa2aef and esp 0xfffffff8
00fa2af2 sub esp 0x1c
00fa2af5 push ebx
00fa2af6 xor ebx ebx
00fa2af8 push esi
00fa2af9 push edi
00fa2afa cmp byte ptr [0x129aa0d] bl
00fa2b00 je 0xfa2bca
00fa2b06 mov eax dword ptr [0x123da00]
00fa2b0b test eax eax
00fa2b0d js 0xfa2bca
00fa2b13 mov ecx dword ptr [0x129aa54]
00fa2b19 imul eax eax 0xf70
00fa2b1f cmp byte ptr [eax + ecx + 0x45] bl
00fa2b23 je 0xfa2bca
00fa2b29 mov esi dword ptr [0x16097c8]
00fa2b2f mov eax dword ptr [0x16097cc]
00fa2b34 cmp esi eax
00fa2b36 je 0xfa2bca
00fa2b3c sub eax esi
00fa2b3e mov edi 0x418
00fa2b43 cdq
00fa2b44 idiv edi
00fa2b46 mov dword ptr [esp + 0xc] eax
00fa2b4a test eax eax
00fa2b4c je 0xfa2bc4
00fa2b4e mov eax dword ptr [0x129aa58]
00fa2b53 mov edi ebx
00fa2b55 mov edx dword ptr [esp + 0xc]
00fa2b59 test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t485.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t485.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-485` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
