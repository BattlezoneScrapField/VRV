# FUN_00f6fdbd (0x18fdbd)

- Ticket: T-606
- RVA: `0x18fdbd` / VA: `0xf6fdbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 4574 bytes, decoded 4574 bytes, 987 instructions
- Body SHA256: `613f75baac256d77b890938a605a8797055116300e5f90b4336a3044680d5a2d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x18fdbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18fdbd.txt`

<!-- procedure-contracts: 0x18fdbd -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x142e51 (FUN_00f22e51), 0xe8fb (FUN_00dee8fb), 0x7458d (memset), 0x16b037 (FUN_00f4b037), 0x16aad6 (FUN_00f4aad6), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x18fda5 (unnamed)
- Branch census: `{"calls_direct": 73, "calls_indirect": 2, "jumps_conditional": 26, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: movss:221, push:181, mov:133, mulss:96, call:75, lea:72, subss:44, add:31, movaps:23, addss:21, pop:20, test:19
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss, ucomiss
- Stack memory operands: 85
- Image immediates referenced: 0x11237f5, 0xe539f5, 0xf22e51, 0x11a7720, 0xdee8fb, 0xe5458d, 0xf4b037, 0xf4aad6

## Supported behavioral claims
A 987-instruction body over 4574 retained bytes with 1 observed direct caller. Mnemonic profile: movss:221, push:181, mov:133, mulss:96, call:75, lea:72, subss:44, add:31, movaps:23, addss:21, pop:20, test:19. Branch census: {"calls_direct": 73, "calls_indirect": 2, "jumps_conditional": 26, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x142e51 (FUN_00f22e51), 0xe8fb (FUN_00dee8fb), 0x7458d (memset), 0x16b037 (FUN_00f4b037), 0x16aad6 (FUN_00f4aad6). Direct callers (sample): 0x18fda5 (unnamed). SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0x18fdbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 987 instructions)
```asm
00f6fdbd push 0x10
00f6fdbf mov eax 0x11237f5
00f6fdc4 call 0xe539f5
00f6fdc9 mov edi ecx
00f6fdcb mov dword ptr [ebp - 0x10] edi
00f6fdce push dword ptr [ebp + 0xc]
00f6fdd1 mov ebx dword ptr [ebp + 8]
00f6fdd4 push ebx
00f6fdd5 call 0xf22e51
00f6fdda and dword ptr [ebp - 4] 0
00f6fdde lea ecx [edi + 0x399c]
00f6fde4 mov dword ptr [edi] 0x11a7720
00f6fdea call 0xdee8fb
00f6fdef push 0x2ac
00f6fdf4 lea esi [edi + 0x36f0]
00f6fdfa push 0
00f6fdfc push esi
00f6fdfd call 0xe5458d
00f6fe02 movzx eax byte ptr [ebx + 0x36f0]
00f6fe09 mov edx 0xc3c3e560
00f6fe0e mov ecx dword ptr [edi + 0xac]
00f6fe14 push eax
00f6fe15 push esi
00f6fe16 push 0xf5d161ee
00f6fe1b call 0xf4b037
00f6fe20 push dword ptr [ebx + 0x36f4]
00f6fe26 mov ecx dword ptr [edi + 0xac]
00f6fe2c lea esi [edi + 0x36f4]
00f6fe32 push esi
00f6fe33 push 0x972327bb
00f6fe38 mov edx 0xc3c3e560
00f6fe3d call 0xf4aad6
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
