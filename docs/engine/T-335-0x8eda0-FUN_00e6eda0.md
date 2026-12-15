# FUN_00e6eda0 (0x8eda0)

- Ticket: T-335
- RVA: `0x8eda0` / VA: `0xe6eda0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 397 bytes, decoded 397 bytes, 143 instructions
- Body SHA256: `a838b17b08283697c9a6366266ef39ed1622837bd3e949d28b7f6b8af95aa396`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x8eda0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8eda0.txt`

<!-- procedure-contracts: 0x8eda0 -->

## Observed static contract
- Direct callees observed: 0x74700 (FUN_00e54700), 0x74670 (FUN_00e54670), 0x74df0 (FUN_00e54df0), 0x74df0 (FUN_00e54df0), 0x7a280 (FUN_00e5a280), 0x792f0 (FUN_00e592f0), 0x7d360 (FUN_00e5d360), 0x74df0 (FUN_00e54df0)
- Direct callers observed (2 total): 0x8efea (FUN_00e6ef30), 0x8effe (FUN_00e6ef30)
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: push:40, mov:39, add:13, call:10, pop:10, test:7, je:5, cmp:3, xor:2, jne:2, ret:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 27
- Image immediates referenced: 0x111c868, 0x123c034, 0xe6ee1a, 0xe54700, 0xe6ef0b, 0xe54670, 0xe6ee31, 0xe54df0

## Supported behavioral claims
This body a 143-instruction body over 397 retained bytes with 2 observed direct callers. Mnemonic profile: push:40, mov:39, add:13, call:10, pop:10, test:7, je:5, cmp:3. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0x74700 (FUN_00e54700), 0x74670 (FUN_00e54670), 0x74df0 (FUN_00e54df0), 0x74df0 (FUN_00e54df0), 0x7a280 (FUN_00e5a280), 0x792f0 (FUN_00e592f0). Direct callers (sample): 0x8efea (FUN_00e6ef30), 0x8effe (FUN_00e6ef30). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8eda0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 143 instructions)
```asm
00e6eda0 push ebp
00e6eda1 mov ebp esp
00e6eda3 push -1
00e6eda5 push 0x111c868
00e6edaa mov eax dword ptr fs:[0]
00e6edb0 push eax
00e6edb1 sub esp 0x14
00e6edb4 push ebx
00e6edb5 push esi
00e6edb6 push edi
00e6edb7 mov eax dword ptr [0x123c034]
00e6edbc xor eax ebp
00e6edbe push eax
00e6edbf lea eax [ebp - 0xc]
00e6edc2 mov dword ptr fs:[0] eax
00e6edc8 mov edi dword ptr [ebp + 8]
00e6edcb cmp dword ptr [edi + 0x14] 0
00e6edcf je 0xe6ee1a
00e6edd1 movzx eax byte ptr [ebp + 0x10]
00e6edd5 mov ebx dword ptr [ebp + 0xc]
00e6edd8 add eax 0x1c
00e6eddb push 0
00e6eddd push 1
00e6eddf push 1
00e6ede1 push dword ptr [edi + 4]
00e6ede4 mov dword ptr [ebp - 0x10] eax
00e6ede7 push dword ptr [edi]
00e6ede9 push eax
00e6edea push ebx
00e6edeb call 0xe54700
00e6edf0 add esp 0x1c
00e6edf3 test eax eax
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
