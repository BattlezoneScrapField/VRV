# List<unsigned_int> (0x2b917)

- Ticket: T-502
- RVA: `0x2b917` / VA: `0xe0b917`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 35 instructions
- Body SHA256: `2e5e23014c2a432080a4f66c5ba303f33ada147a9255e90ad0eb8b7e69ce4036`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-502-0x2b917.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b917.txt`

<!-- procedure-contracts: 0x2b917 -->

## Observed static contract
- Direct callees observed: 0x2c537 (OP_NEW_ARRAY<unsigned_int>)
- Direct callers observed (5 total): 0x28c57 (UDPProxyClient), 0x28e48 (TCPInterface), 0x28f64 (TCPInterface), 0x2917e (HTTPConnection2), 0x2918e (HTTPConnection2)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:6, pop:3, cmp:2, xor:2, jne:1, jmp:1, call:1, add:1, test:1, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe0b92b, 0xe0b95d, 0x11b400c, 0xe0c537, 0xe0b95d, 0xe0b94b

## Supported behavioral claims
A 35-instruction body over 84 retained bytes with 5 observed direct callers. Mnemonic profile: mov:13, push:6, pop:3, cmp:2, xor:2, jne:1, jmp:1, call:1, add:1, test:1, je:1, inc:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c537 (OP_NEW_ARRAY<unsigned_int>). Direct callers (sample): 0x28c57 (UDPProxyClient), 0x28e48 (TCPInterface), 0x28f64 (TCPInterface), 0x2917e (HTTPConnection2), 0x2918e (HTTPConnection2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b917; no runtime behavior is claimed.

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
00e0b917 push ebp
00e0b918 mov ebp esp
00e0b91a push esi
00e0b91b push edi
00e0b91c mov edi dword ptr [ebp + 8]
00e0b91f mov esi ecx
00e0b921 cmp dword ptr [edi + 4] 0
00e0b925 jne 0xe0b92b
00e0b927 xor eax eax
00e0b929 jmp 0xe0b95d
00e0b92b push 0xa3
00e0b930 push 0x11b400c
00e0b935 push dword ptr [edi + 4]
00e0b938 call 0xe0c537
00e0b93d mov dword ptr [esi] eax
00e0b93f add esp 0xc
00e0b942 mov eax dword ptr [edi + 4]
00e0b945 xor edx edx
00e0b947 test eax eax
00e0b949 je 0xe0b95d
00e0b94b mov eax dword ptr [edi]
00e0b94d mov ecx dword ptr [esi]
00e0b94f mov eax dword ptr [eax + edx*4]
00e0b952 mov dword ptr [ecx + edx*4] eax
00e0b955 inc edx
00e0b956 mov eax dword ptr [edi + 4]
00e0b959 cmp edx eax
00e0b95b jb 0xe0b94b
00e0b95d mov dword ptr [esi + 8] eax
00e0b960 mov dword ptr [esi + 4] eax
00e0b963 mov eax esi
00e0b965 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t502.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t502.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-502` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
