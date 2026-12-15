# FUN_00fdbbb1 (0x1fbbb1)

- Ticket: T-309
- RVA: `0x1fbbb1` / VA: `0xfdbbb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 714 bytes, decoded 714 bytes, 177 instructions
- Body SHA256: `000ea4839c7a14df180da8f0f0214b66dc7b860c7d3454d857605256e18d3f74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1fbbb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fbbb1.txt`

<!-- procedure-contracts: 0x1fbbb1 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (5 total): 0x1f9f78 (FUN_00fd9f61), 0x1fbaf9 (unnamed), 0x1fe922 (FUN_00fde90b), 0x203130 (FUN_00fe3119), 0x203769 (FUN_00fe3751)
- Branch census: `{"calls_direct": 21, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:51, mov:45, call:21, lea:14, movss:13, add:6, pop:6, jne:6, test:4, cmp:3, and:2, je:1
- SSE/FPU mnemonics: maxss, movss, mulss
- Stack memory operands: 9
- Image immediates referenced: 0x11259fc, 0xe539f5, 0xfe4d32, 0x11b865c, 0xe5458d, 0xfdbc0e, 0xfdbc14, 0xf4b0a5

## Supported behavioral claims
This body a 177-instruction body over 714 retained bytes with 5 observed direct callers. Mnemonic profile: push:51, mov:45, call:21, lea:14, movss:13, add:6, pop:6, jne:6. Branch census: {"calls_direct": 21, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x1f9f78 (FUN_00fd9f61), 0x1fbaf9 (unnamed), 0x1fe922 (FUN_00fde90b), 0x203130 (FUN_00fe3119), 0x203769 (FUN_00fe3751). SSE/FPU mnemonics: maxss, movss, mulss. These are static observations from the retained linear decode of 0x1fbbb1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 177 instructions)
```asm
00fdbbb1 push 4
00fdbbb3 mov eax 0x11259fc
00fdbbb8 call 0xe539f5
00fdbbbd mov edi ecx
00fdbbbf mov dword ptr [ebp - 0x10] edi
00fdbbc2 push dword ptr [ebp + 0xc]
00fdbbc5 mov ebx dword ptr [ebp + 8]
00fdbbc8 push ebx
00fdbbc9 call 0xfe4d32
00fdbbce and dword ptr [ebp - 4] 0
00fdbbd2 lea esi [edi + 0x730]
00fdbbd8 push 0xb0
00fdbbdd push 0
00fdbbdf push esi
00fdbbe0 mov dword ptr [edi] 0x11b865c
00fdbbe6 call 0xe5458d
00fdbbeb mov eax dword ptr [edi + 0x724]
00fdbbf1 add esp 0xc
00fdbbf4 test eax eax
00fdbbf6 je 0xfdbc0e
00fdbbf8 movss xmm0 dword ptr [eax + 0x620]
00fdbc00 mulss xmm0 dword ptr [eax + 0x61c]
00fdbc08 movss dword ptr [esi] xmm0
00fdbc0c jmp 0xfdbc14
00fdbc0e and dword ptr [esi] 0
00fdbc11 xorps xmm0 xmm0
00fdbc14 push ecx
00fdbc15 mov ecx dword ptr [edi + 0xac]
00fdbc1b movss dword ptr [esp] xmm0
00fdbc20 push esi
00fdbc21 mov esi 0x21bb6606
00fdbc26 push 0x44350985
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
