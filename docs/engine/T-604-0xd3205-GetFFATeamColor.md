# GetFFATeamColor (0xd3205)

- Ticket: T-604
- RVA: `0xd3205` / VA: `0xeb3205`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 53 instructions
- Body SHA256: `2c7046e61666679cf1db39334d52049988548b33805ddfbf1dc15b41d797a280`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3205.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3205.txt`

<!-- procedure-contracts: 0xd3205 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:18, movzx:12, push:4, sub:4, pop:4, je:3, jmp:3, xor:1, cmp:1, ja:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb32b6, 0xeb3298, 0xeb327a, 0xeb325c, 0xeb32b6, 0xeb32b4, 0xeb32b4, 0x1247a92

## Supported behavioral claims
A 53-instruction body over 182 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, movzx:12, push:4, sub:4, pop:4, je:3, jmp:3, xor:1, cmp:1, ja:1, jne:1, ret:1. Branch census: {"jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3205; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00eb3205 push ebp
00eb3206 mov ebp esp
00eb3208 mov edx dword ptr [ebp + 0x10]
00eb320b mov ecx dword ptr [ebp + 0xc]
00eb320e push ebx
00eb320f push esi
00eb3210 mov esi dword ptr [ebp + 0x14]
00eb3213 xor ebx ebx
00eb3215 mov dword ptr [edx] ebx
00eb3217 push edi
00eb3218 mov edi dword ptr [ebp + 0x18]
00eb321b mov dword ptr [esi] ebx
00eb321d mov dword ptr [edi] ebx
00eb321f cmp ecx 0xf
00eb3222 ja 0xeb32b6
00eb3228 mov eax dword ptr [ebp + 8]
00eb322b sub eax ebx
00eb322d je 0xeb3298
00eb322f sub eax 1
00eb3232 je 0xeb327a
00eb3234 sub eax 1
00eb3237 je 0xeb325c
00eb3239 sub eax 1
00eb323c jne 0xeb32b6
00eb323e movzx eax byte ptr [ecx*4 + 0x16ae4e2]
00eb3246 mov dword ptr [edx] eax
00eb3248 movzx eax byte ptr [ecx*4 + 0x16ae4e1]
00eb3250 mov dword ptr [esi] eax
00eb3252 movzx eax byte ptr [ecx*4 + 0x16ae4e0]
00eb325a jmp 0xeb32b4
00eb325c movzx eax byte ptr [ecx*4 + 0x14b82a2]
00eb3264 mov dword ptr [edx] eax
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
