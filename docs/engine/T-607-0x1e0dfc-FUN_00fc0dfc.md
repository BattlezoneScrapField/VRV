# FUN_00fc0dfc (0x1e0dfc)

- Ticket: T-607
- RVA: `0x1e0dfc` / VA: `0xfc0dfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3619 bytes, decoded 3619 bytes, 969 instructions
- Body SHA256: `2ebf1056dcfe89d96a5db1eaeb5ea8c37dcd9883e47a81725ec9164440fc9997`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e0dfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e0dfc.txt`

<!-- procedure-contracts: 0x1e0dfc -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x2145a1 (FUN_00ff45a1), 0x1e9717 (FUN_00fc9717), 0x120ed (FUN_00df20ed), 0x33344a (FUN_0111344a), 0x3341ea (FUN_011141ea), 0x7458d (memset), 0x2af96 (FUN_00e0af96)
- Direct callers observed (1 total): 0x1e48c4 (FUN_00fc445d)
- Branch census: `{"calls_direct": 95, "calls_indirect": 10, "jumps_conditional": 32, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:265, push:244, lea:114, call:105, cmp:38, pop:37, xor:24, stosd:24, je:16, test:14, add:11, cmovae:9
- SSE/FPU mnemonics: none
- Stack memory operands: 275
- Image immediates referenced: 0x1124ba3, 0xe54530, 0x123c034, 0xfc1c05, 0xfc1c05, 0xfc1c05, 0xfc0ef3, 0x1185748

## Supported behavioral claims
A 969-instruction body over 3619 retained bytes with 1 observed direct caller. Mnemonic profile: mov:265, push:244, lea:114, call:105, cmp:38, pop:37, xor:24, stosd:24, je:16, test:14, add:11, cmovae:9. Branch census: {"calls_direct": 95, "calls_indirect": 10, "jumps_conditional": 32, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x2145a1 (FUN_00ff45a1), 0x1e9717 (FUN_00fc9717), 0x120ed (FUN_00df20ed), 0x33344a (FUN_0111344a), 0x3341ea (FUN_011141ea). Direct callers (sample): 0x1e48c4 (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e0dfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 969 instructions)
```asm
00fc0dfc push ebp
00fc0dfd mov ebp esp
00fc0dff push -1
00fc0e01 push 0x1124ba3
00fc0e06 mov eax dword ptr fs:[0]
00fc0e0c push eax
00fc0e0d mov eax 0x1174
00fc0e12 call 0xe54530
00fc0e17 mov eax dword ptr [0x123c034]
00fc0e1c xor eax ebp
00fc0e1e mov dword ptr [ebp - 0x10] eax
00fc0e21 push ebx
00fc0e22 push esi
00fc0e23 push edi
00fc0e24 push eax
00fc0e25 lea eax [ebp - 0xc]
00fc0e28 mov dword ptr fs:[0] eax
00fc0e2e mov ebx ecx
00fc0e30 mov dword ptr [ebp - 0x1154] ebx
00fc0e36 mov edx dword ptr [ebx + 0x1c]
00fc0e39 test edx edx
00fc0e3b je 0xfc1c05
00fc0e41 cmp dword ptr [ebx + 0x28] 1
00fc0e45 jne 0xfc1c05
00fc0e4b mov eax dword ptr [0x12a2ec0]
00fc0e50 cmp byte ptr [eax + 0xda] 0
00fc0e57 jne 0xfc1c05
00fc0e5d xor eax eax
00fc0e5f cmp byte ptr [ebx + 0x51] al
00fc0e62 jne 0xfc0ef3
00fc0e68 mov byte ptr [ebx + 0x51] 1
00fc0e6c mov dword ptr [ebp - 0xa8] eax
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
