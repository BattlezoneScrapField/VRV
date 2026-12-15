# FUN_00efab6f (0x11ab6f)

- Ticket: T-338
- RVA: `0x11ab6f` / VA: `0xefab6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 61 instructions
- Body SHA256: `4dc1b6697c0092ded0e5f96f8a6180bd5915b99fcbb045bab3de1af2bcb53e98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x11ab6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11ab6f.txt`

<!-- procedure-contracts: 0x11ab6f -->

## Observed static contract
- Direct callees observed: 0x222a6b (FUN_01002a6b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:20, movsd:6, push:5, pop:4, subsd:3, shr:3, movaps:2, lea:2, je:2, rep movsd:2, and:1, xor:1
- SSE/FPU mnemonics: movsd, movss, subsd
- Stack memory operands: 2
- Image immediates referenced: 0x1002a6b, 0x11fd4e8, 0xefac0d, 0xefabf1, 0xefac32

## Supported behavioral claims
This body a 61-instruction body over 229 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, movsd:6, push:5, pop:4, subsd:3, shr:3, movaps:2, lea:2. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x222a6b (FUN_01002a6b). Direct callers (sample): none observed. SSE/FPU mnemonics: movsd, movss, subsd. These are static observations from the retained linear decode of 0x11ab6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00efab6f push ebp
00efab70 mov ebp esp
00efab72 and esp 0xfffffff8
00efab75 push ecx
00efab76 mov ecx dword ptr [0x12a8e18]
00efab7c push ebx
00efab7d push esi
00efab7e xor ebx ebx
00efab80 push edi
00efab81 mov byte ptr [0xb6433d6] bl
00efab87 call 0x1002a6b
00efab8c mov eax dword ptr [0x12a8e18]
00efab91 movsd xmm2 qword ptr [0x126c3a8]
00efab99 movsd xmm1 qword ptr [eax + 0x80]
00efaba1 mulsd xmm1 qword ptr [0x11fd4e8]
00efaba9 mov eax dword ptr [0xb65b998]
00efabae movaps xmm0 xmm1
00efabb1 subsd xmm0 xmm2
00efabb5 movsd qword ptr [eax*8 + 0xb65bba0] xmm0
00efabbe movaps xmm0 xmm1
00efabc1 subsd xmm0 qword ptr [0xb65b990]
00efabc9 movsd qword ptr [eax*8 + 0xb65baa0] xmm0
00efabd2 mov eax dword ptr [0x13dc3c0]
00efabd7 mov edx dword ptr [eax + 0x24]
00efabda lea ecx [eax + 0x438]
00efabe0 mov dword ptr [esp + 0xc] ecx
00efabe4 lea esi [eax + 0x538]
00efabea mov dword ptr [eax + 0x24] ebx
00efabed test edx edx
00efabef je 0xefac0d
00efabf1 movsd xmm0 qword ptr [eax + ebx*8 + 0x38]
00efabf7 subsd xmm0 xmm2
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
