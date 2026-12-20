# FUN_00fc2a8f (0x1e2a8f)

- Ticket: T-607
- RVA: `0x1e2a8f` / VA: `0xfc2a8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1014 bytes, decoded 1014 bytes, 209 instructions
- Body SHA256: `f26e4bf389593abade81c231e28f6898d3092fcd47710081688b840cfaa72a93`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e2a8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e2a8f.txt`

<!-- procedure-contracts: 0x1e2a8f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x299d6f (FUN_01079d6f), 0x299eca (FUN_01079eca), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x1e763e (FUN_00fc763e)
- Direct callers observed (1 total): 0x1e49b4 (FUN_00fc445d)
- Branch census: `{"calls_direct": 17, "jumps_conditional": 17, "jumps_direct": 9, "returns": 1}`
- Mnemonic profile: mov:86, push:36, call:17, lea:11, je:10, sub:10, jmp:9, jne:7, add:7, cmp:4, and:4, test:3
- SSE/FPU mnemonics: none
- Stack memory operands: 20
- Image immediates referenced: 0x1124c10, 0xe539f5, 0xfc2e7f, 0xfc2e7f, 0xfc2e7f, 0x1245d08, 0x1079d6f, 0xfc2c1d

## Supported behavioral claims
A 209-instruction body over 1014 retained bytes with 1 observed direct caller. Mnemonic profile: mov:86, push:36, call:17, lea:11, je:10, sub:10, jmp:9, jne:7, add:7, cmp:4, and:4, test:3. Branch census: {"calls_direct": 17, "jumps_conditional": 17, "jumps_direct": 9, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x299d6f (FUN_01079d6f), 0x299eca (FUN_01079eca), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1e49b4 (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e2a8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 209 instructions)
```asm
00fc2a8f push 0x2c
00fc2a91 mov eax 0x1124c10
00fc2a96 call 0xe539f5
00fc2a9b mov edi ecx
00fc2a9d mov ecx dword ptr [edi + 0x24]
00fc2aa0 test ecx ecx
00fc2aa2 je 0xfc2e7f
00fc2aa8 cmp dword ptr [edi + 0x670] 0
00fc2aaf je 0xfc2e7f
00fc2ab5 lea ebx [edi + 0x66c]
00fc2abb mov esi dword ptr [ebx]
00fc2abd mov esi dword ptr [esi]
00fc2abf cmp byte ptr [esi + 0xc] 0
00fc2ac3 je 0xfc2e7f
00fc2ac9 mov eax 0x1245d08
00fc2ace mov dword ptr [ebp - 0x1c] eax
00fc2ad1 and dword ptr [ebp - 4] 0
00fc2ad5 mov dword ptr [ebp - 0x18] eax
00fc2ad8 mov dword ptr [ebp - 0x10] eax
00fc2adb lea eax [ebp - 0x14]
00fc2ade mov byte ptr [ebp - 4] 2
00fc2ae2 push eax
00fc2ae3 lea eax [ebp - 0x20]
00fc2ae6 push eax
00fc2ae7 lea eax [ebp - 0x34]
00fc2aea push eax
00fc2aeb lea eax [ebp - 0x10]
00fc2aee push eax
00fc2aef lea eax [ebp - 0x18]
00fc2af2 push eax
00fc2af3 lea eax [ebp - 0x1c]
00fc2af6 push eax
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
