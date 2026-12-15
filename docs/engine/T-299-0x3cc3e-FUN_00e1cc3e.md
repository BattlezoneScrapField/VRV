# FUN_00e1cc3e (0x3cc3e)

- Ticket: T-299
- RVA: `0x3cc3e` / VA: `0xe1cc3e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 265 bytes, decoded 265 bytes, 89 instructions
- Body SHA256: `da3ceb8ed9d2d09f4ed9ec629ed70c6e3306fba73fcef775ea06c333a003ce61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3cc3e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cc3e.txt`

<!-- procedure-contracts: 0x3cc3e -->

## Observed static contract
- Direct callees observed: 0xbee3 (FUN_00debee3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 7, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:34, push:23, call:9, lea:5, pop:3, xor:2, cmp:2, jne:2, test:2, je:2, sub:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xe1cd38, 0x11bfff0, 0xe1cd2a, 0xe1cd27, 0xe1cd27, 0x11c0038, 0x11b66c0

## Supported behavioral claims
This body a 89-instruction body over 265 retained bytes with 0 observed direct callers. Mnemonic profile: mov:34, push:23, call:9, lea:5, pop:3, xor:2, cmp:2, jne:2. Branch census: {"calls_direct": 2, "calls_indirect": 7, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbee3 (FUN_00debee3), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cc3e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
00e1cc3e push ebp
00e1cc3f mov ebp esp
00e1cc41 sub esp 0x14
00e1cc44 mov eax dword ptr [0x123c034]
00e1cc49 xor eax ebp
00e1cc4b mov dword ptr [ebp - 4] eax
00e1cc4e push ebx
00e1cc4f mov ebx dword ptr [ebp + 8]
00e1cc52 cmp dword ptr [ebx + 8] 3
00e1cc56 jne 0xe1cd38
00e1cc5c mov eax dword ptr [0x12f8cd0]
00e1cc61 lea ecx [ebp - 8]
00e1cc64 push esi
00e1cc65 push edi
00e1cc66 push 0x11bfff0
00e1cc6b mov eax dword ptr [eax + 0x10]
00e1cc6e mov dword ptr [ebp - 8] eax
00e1cc71 mov eax dword ptr [ebx]
00e1cc73 push 4
00e1cc75 push ecx
00e1cc76 mov ecx ebx
00e1cc78 call dword ptr [eax + 0x3c]
00e1cc7b mov ecx dword ptr [0x12f8cd0]
00e1cc81 mov esi dword ptr [ecx + 4]
00e1cc84 jmp 0xe1cd2a
00e1cc89 test edi edi
00e1cc8b je 0xe1cd27
00e1cc91 mov eax dword ptr [edi + 0x400]
00e1cc97 mov dword ptr [ebp - 0xc] eax
00e1cc9a test eax eax
00e1cc9c je 0xe1cd27
00e1cca2 mov eax dword ptr [ebx]
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
