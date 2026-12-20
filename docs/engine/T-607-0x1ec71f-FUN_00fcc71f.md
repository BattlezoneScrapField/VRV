# FUN_00fcc71f (0x1ec71f)

- Ticket: T-607
- RVA: `0x1ec71f` / VA: `0xfcc71f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 46 instructions
- Body SHA256: `45a693e91c075da295a92765adb473decada2f3b3360d87ce1f2c8b4d476c07c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ec71f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ec71f.txt`

<!-- procedure-contracts: 0x1ec71f -->

## Observed static contract
- Direct callees observed: 0x222a6b (FUN_01002a6b), 0x22273e (FUN_0100273e), 0x1bbd88 (FUN_00f9bd88), 0x1f1bdc (FUN_00fd1bdc)
- Direct callers observed (2 total): 0x1ed082 (FUN_00fcc91e), 0x1ed46d (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:4, call:4, and:3, xorps:2, movsd:2, add:2, pop:2, cmp:1, jne:1, test:1, jle:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 0
- Image immediates referenced: 0xfcc74c, 0x1002a6b, 0x100273e, 0xf9bd88, 0xfcc7c6, 0xfcc7c6, 0xfcc79e, 0xfd1bdc

## Supported behavioral claims
A 46-instruction body over 177 retained bytes with 2 observed direct callers. Mnemonic profile: mov:18, push:4, call:4, and:3, xorps:2, movsd:2, add:2, pop:2, cmp:1, jne:1, test:1, jle:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x222a6b (FUN_01002a6b), 0x22273e (FUN_0100273e), 0x1bbd88 (FUN_00f9bd88), 0x1f1bdc (FUN_00fd1bdc). Direct callers (sample): 0x1ed082 (FUN_00fcc91e), 0x1ed46d (FUN_00fcd2f9). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1ec71f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00fcc71f push ebp
00fcc720 mov ebp esp
00fcc722 and esp 0xfffffff8
00fcc725 push ecx
00fcc726 cmp byte ptr [0x129aa0d] 0
00fcc72d mov ecx dword ptr [0x12a8e18]
00fcc733 push esi
00fcc734 mov eax dword ptr [ecx + 0x60]
00fcc737 mov dword ptr [ecx + 0x68] eax
00fcc73a jne 0xfcc74c
00fcc73c mov eax dword ptr [0x12a8e18]
00fcc741 xorps xmm0 xmm0
00fcc744 movsd qword ptr [eax + 0xa0] xmm0
00fcc74c mov esi dword ptr [0x12a8e18]
00fcc752 mov ecx esi
00fcc754 call 0x1002a6b
00fcc759 push dword ptr [esi + 0x60]
00fcc75c xorps xmm2 xmm2
00fcc75f mov ecx esi
00fcc761 call 0x100273e
00fcc766 mov edx dword ptr [0x12a8e18]
00fcc76c mov byte ptr [0x12a1a7d] 0
00fcc773 movsd qword ptr [0x12a21b0] xmm2
00fcc77b mov eax dword ptr [edx + 0x78]
00fcc77e mov dword ptr [0x12a21b8] eax
00fcc783 call 0xf9bd88
00fcc788 mov esi dword ptr [0x129aa58]
00fcc78e test esi esi
00fcc790 jle 0xfcc7c6
00fcc792 mov ecx dword ptr [0x129aa54]
00fcc798 add ecx 0x214
00fcc79e mov eax dword ptr [edx + 0x78]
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
