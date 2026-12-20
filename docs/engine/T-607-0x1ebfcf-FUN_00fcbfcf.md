# FUN_00fcbfcf (0x1ebfcf)

- Ticket: T-607
- RVA: `0x1ebfcf` / VA: `0xfcbfcf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 396 bytes, decoded 396 bytes, 117 instructions
- Body SHA256: `4e99ecba8b052b3db755b8da1faa14a9c4f332aa75ff9243faa74c4e78a1a141`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ebfcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ebfcf.txt`

<!-- procedure-contracts: 0x1ebfcf -->

## Observed static contract
- Direct callees observed: 0x1e9767 (FUN_00fc9767), 0x1e9767 (FUN_00fc9767), 0x1e9437 (FUN_00fc9437), 0x1e9363 (FUN_00fc9363), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0xa057a (FUN_00e8057a), 0x1d32ae (FUN_00fb32ae)
- Direct callers observed (1 total): 0x1ed36c (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 11, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:41, push:16, call:11, cmp:10, je:6, add:6, pop:6, xor:2, jne:2, test:2, jmp:2, lea:2
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xfcc06b, 0x123dc50, 0x123dc4c, 0xfcc02b, 0x123d9fc, 0xfcc053, 0xfcc053, 0xfc9767

## Supported behavioral claims
A 117-instruction body over 396 retained bytes with 1 observed direct caller. Mnemonic profile: mov:41, push:16, call:11, cmp:10, je:6, add:6, pop:6, xor:2, jne:2, test:2, jmp:2, lea:2. Branch census: {"calls_direct": 11, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e9767 (FUN_00fc9767), 0x1e9767 (FUN_00fc9767), 0x1e9437 (FUN_00fc9437), 0x1e9363 (FUN_00fc9363), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1ed36c (FUN_00fcd2f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ebfcf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 117 instructions)
```asm
00fcbfcf push ebp
00fcbfd0 mov ebp esp
00fcbfd2 sub esp 0xc
00fcbfd5 cmp byte ptr [0x12a21a8] 0
00fcbfdc mov eax ecx
00fcbfde push ebx
00fcbfdf push esi
00fcbfe0 push edi
00fcbfe1 mov dword ptr [ebp - 8] eax
00fcbfe4 je 0xfcc06b
00fcbfea mov edx dword ptr [0x12a8e18]
00fcbff0 xor esi esi
00fcbff2 mov dword ptr [0x12a229c] esi
00fcbff8 mov dword ptr [0x123dc50] esi
00fcbffe mov eax dword ptr [edx + 0x60]
00fcc001 add eax 2
00fcc004 cmp byte ptr [0x129aa0d] 0
00fcc00b mov dword ptr [0x123dc4c] eax
00fcc010 jne 0xfcc02b
00fcc012 mov ecx dword ptr [0x123d9fc]
00fcc018 test ecx ecx
00fcc01a js 0xfcc053
00fcc01c cmp ecx dword ptr [0x129aa58]
00fcc022 jge 0xfcc053
00fcc024 call 0xfc9767
00fcc029 jmp 0xfcc04d
00fcc02b mov eax dword ptr [0x129aa58]
00fcc030 test eax eax
00fcc032 jle 0xfcc053
00fcc034 cmp esi dword ptr [0x123da00]
00fcc03a je 0xfcc048
00fcc03c mov ecx esi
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
