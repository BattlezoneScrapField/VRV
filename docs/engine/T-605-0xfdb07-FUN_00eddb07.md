# FUN_00eddb07 (0xfdb07)

- Ticket: T-605
- RVA: `0xfdb07` / VA: `0xeddb07`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 258 bytes, decoded 258 bytes, 60 instructions
- Body SHA256: `ea1eec5cd7c42adbd3e01dc0934a1609f63f601dc4d244c4a35db7b046366a97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfdb07.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfdb07.txt`

<!-- procedure-contracts: 0xfdb07 -->

## Observed static contract
- Direct callees observed: 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (5 total): 0x10122f (unnamed), 0x11779a (unnamed), 0x119bf1 (unnamed), 0x12382f (FUN_00f0368d), 0x1cdfd9 (FUN_00fadf3a)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:20, call:7, cmp:6, push:4, pop:4, jmp:3, setne:3, xor:2, shr:2, and:2, je:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11948e4, 0xede0aa, 0x1194910, 0xede0aa, 0xeddb50, 0xeddb50, 0xeddb52, 0x119444c

## Supported behavioral claims
A 60-instruction body over 258 retained bytes with 5 observed direct callers. Mnemonic profile: mov:20, call:7, cmp:6, push:4, pop:4, jmp:3, setne:3, xor:2, shr:2, and:2, je:2, jne:2. Branch census: {"calls_direct": 7, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa). Direct callers (sample): 0x10122f (unnamed), 0x11779a (unnamed), 0x119bf1 (unnamed), 0x12382f (FUN_00f0368d), 0x1cdfd9 (FUN_00fadf3a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfdb07; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00eddb07 mov edx dword ptr [0x185d43c]
00eddb0d mov ecx 0x11948e4
00eddb12 push ebx
00eddb13 xor ebx ebx
00eddb15 shr edx 6
00eddb18 inc ebx
00eddb19 and dl bl
00eddb1b call 0xede0aa
00eddb20 mov edx dword ptr [0x185d43c]
00eddb26 mov ecx 0x1194910
00eddb2b shr edx 7
00eddb2e and dl bl
00eddb30 call 0xede0aa
00eddb35 cmp byte ptr [0x126b37d] 0
00eddb3c je 0xeddb50
00eddb3e mov eax dword ptr [0x12a2ec0]
00eddb43 cmp byte ptr [eax + 0xcbf] 0
00eddb4a je 0xeddb50
00eddb4c mov dl bl
00eddb4e jmp 0xeddb52
00eddb50 xor dl dl
00eddb52 mov ecx 0x119444c
00eddb57 call 0xede0aa
00eddb5c mov eax dword ptr [0x12a2ec0]
00eddb61 mov ecx 0x11943c0
00eddb66 cmp byte ptr [eax + 0xcbc] 0
00eddb6d setne dl
00eddb70 call 0xede0aa
00eddb75 mov eax dword ptr [0x12a2ec0]
00eddb7a mov ecx 0x11943f0
00eddb7f cmp byte ptr [eax + 0xcbc] 0
00eddb86 setne dl
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
