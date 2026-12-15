# FUN_0102ccfb (0x24ccfb)

- Ticket: T-315
- RVA: `0x24ccfb` / VA: `0x102ccfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 387 bytes, decoded 387 bytes, 123 instructions
- Body SHA256: `1dceed63a528fafcd465eb36cb868977eca6bdcbde0d0e59571fc918209b3186`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0x24ccfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24ccfb.txt`

<!-- procedure-contracts: 0x24ccfb -->

## Observed static contract
- Direct callees observed: 0x3d547 (FUN_00e1d547), 0xbfdb (FUN_00debfdb), 0xf589 (FUN_00def589), 0xf113 (FUN_00def113), 0x3d547 (FUN_00e1d547), 0x2508d4 (FUN_010308d4)
- Direct callers observed (7 total): 0xac111 (FUN_00e8c0df), 0xb1e1b (FUN_00e91d92), 0xb2dd4 (FUN_00e92d4b), 0xc70f2 (FUN_00ea6ffe), 0xdef90 (FUN_00ebef6a), 0xe917f (FUN_00ec8d2c), 0xecb12 (FUN_00eccaec)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:43, movss:13, cmp:7, push:6, call:6, je:6, test:5, sub:3, jmp:3, xor:3, pop:3, sar:2
- SSE/FPU mnemonics: addss, movss, subss
- Stack memory operands: 20
- Image immediates referenced: 0x102ce62, 0xe1d547, 0x102ce5b, 0x102ce41, 0x102ce41, 0x102ce41, 0xdebfdb, 0xdef589

## Supported behavioral claims
This body a 123-instruction body over 387 retained bytes with 7 observed direct callers. Mnemonic profile: mov:43, movss:13, cmp:7, push:6, call:6, je:6, test:5, sub:3. Branch census: {"calls_direct": 6, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x3d547 (FUN_00e1d547), 0xbfdb (FUN_00debfdb), 0xf589 (FUN_00def589), 0xf113 (FUN_00def113), 0x3d547 (FUN_00e1d547), 0x2508d4 (FUN_010308d4). Direct callers (sample): 0xac111 (FUN_00e8c0df), 0xb1e1b (FUN_00e91d92), 0xb2dd4 (FUN_00e92d4b), 0xc70f2 (FUN_00ea6ffe), 0xdef90 (FUN_00ebef6a), 0xe917f (FUN_00ec8d2c). SSE/FPU mnemonics: addss, movss, subss. These are static observations from the retained linear decode of 0x24ccfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 123 instructions)
```asm
0102ccfb push ebp
0102ccfc mov ebp esp
0102ccfe sub esp 0x34
0102cd01 mov eax dword ptr [0x12f8d48]
0102cd06 mov dword ptr [ebp - 0x18] eax
0102cd09 push ebx
0102cd0a push esi
0102cd0b mov eax dword ptr [eax]
0102cd0d push edi
0102cd0e mov esi dword ptr [eax]
0102cd10 cmp esi eax
0102cd12 jmp 0x102ce62
0102cd17 mov ebx dword ptr [esi + 8]
0102cd1a or ecx 0xffffffff
0102cd1d mov dword ptr [ebp - 0x14] ebx
0102cd20 movss xmm3 dword ptr [ebx + 0xc]
0102cd25 movss xmm2 dword ptr [ebx + 8]
0102cd2a movss xmm1 dword ptr [ebx + 4]
0102cd2f movss xmm0 dword ptr [ebx]
0102cd33 call 0xe1d547
0102cd38 mov eax dword ptr [ebx + 0x24]
0102cd3b xor edx edx
0102cd3d mov ecx dword ptr [ebx + 0x20]
0102cd40 sub eax ecx
0102cd42 sar eax 2
0102cd45 mov dword ptr [ebp - 8] edx
0102cd48 test eax eax
0102cd4a je 0x102ce5b
0102cd50 mov eax dword ptr [ecx + edx*4]
0102cd53 test eax eax
0102cd55 je 0x102ce41
0102cd5b cmp dword ptr [ebx + 0x2c] 0
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
