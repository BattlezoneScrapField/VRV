# FUN_00ffdfa2 (0x21dfa2)

- Ticket: T-335
- RVA: `0x21dfa2` / VA: `0xffdfa2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 227 bytes, decoded 227 bytes, 91 instructions
- Body SHA256: `bf32c7ac2c87c973abe3e0016aac53e33276700bce409f00cfd36e23575c78b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x21dfa2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21dfa2.txt`

<!-- procedure-contracts: 0x21dfa2 -->

## Observed static contract
- Direct callees observed: 0x21ddfe (FUN_00ffddfe), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x11def2 (FUN_00efded8), 0x11e212 (FUN_00efe1f8), 0x28d946 (FUN_0106d836)
- Branch census: `{"calls_direct": 2, "calls_indirect": 21, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:37, call:23, mov:13, pop:5, xor:2, lea:2, add:2, sub:1, xorps:1, movlpd:1, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xffdf48, 0x1133cd8, 0xffe076, 0xffdef2, 0x1133cdc, 0x1133ce0, 0x1133ce4

## Supported behavioral claims
This body a 91-instruction body over 227 retained bytes with 3 observed direct callers. Mnemonic profile: push:37, call:23, mov:13, pop:5, xor:2, lea:2, add:2, sub:1. Branch census: {"calls_direct": 2, "calls_indirect": 21, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x21ddfe (FUN_00ffddfe), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x11def2 (FUN_00efded8), 0x11e212 (FUN_00efe1f8), 0x28d946 (FUN_0106d836). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21dfa2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00ffdfa2 push ebp
00ffdfa3 mov ebp esp
00ffdfa5 sub esp 0xc
00ffdfa8 mov eax dword ptr [0x123c034]
00ffdfad xor eax ebp
00ffdfaf mov dword ptr [ebp - 4] eax
00ffdfb2 push ebx
00ffdfb3 xorps xmm0 xmm0
00ffdfb6 push 0
00ffdfb8 movlpd qword ptr [ebp - 0xc] xmm0
00ffdfbd push 0xffdf48
00ffdfc2 mov byte ptr [ebp - 0xc] 0x69
00ffdfc6 call dword ptr [0x1133cd8]
00ffdfcc mov ebx eax
00ffdfce pop ecx
00ffdfcf pop ecx
00ffdfd0 test ebx ebx
00ffdfd2 je 0xffe076
00ffdfd8 push esi
00ffdfd9 push edi
00ffdfda push 0xffdef2
00ffdfdf push ebx
00ffdfe0 call dword ptr [0x1133cdc]
00ffdfe6 push ebx
00ffdfe7 call dword ptr [0x1133ce0]
00ffdfed mov edi dword ptr [0x1133ce4]
00ffdff3 push ebx
00ffdff4 call edi
00ffdff6 mov esi dword ptr [0x1133ce8]
00ffdffc lea eax [ebp - 0xc]
00ffdfff push eax
00ffe000 push ebx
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
