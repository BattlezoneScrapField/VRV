# FUN_00ebadf3 (0xdadf3)

- Ticket: T-659
- RVA: `0xdadf3` / VA: `0xebadf3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 21 instructions
- Body SHA256: `6edbd695c93df9b64e6dd76043ad06e2efce7ebd402f38d91ca9ac6ccd152d78`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-659-0xdadf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdadf3.txt`

<!-- procedure-contracts: 0xdadf3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xdaf10 (FUN_00ebaed9)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: sub:6, je:5, jmp:5, mov:1, dec:1, jne:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebae32, 0xebae2d, 0xebae28, 0xebae1d, 0xebae28, 0xebae37, 0xec6042, 0xdf143d

## Supported behavioral claims
A 21-instruction body over 69 retained bytes with 1 observed direct caller. Mnemonic profile: sub:6, je:5, jmp:5, mov:1, dec:1, jne:1, add:1, ret:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xdaf10 (FUN_00ebaed9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdadf3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00ebadf3 mov eax dword ptr [ecx + 0x11c]
00ebadf9 sub eax 1
00ebadfc je 0xebae32
00ebadfe sub eax 1
00ebae01 je 0xebae2d
00ebae03 sub eax 1
00ebae06 je 0xebae28
00ebae08 sub eax 1
00ebae0b je 0xebae1d
00ebae0d dec eax
00ebae0e sub eax 1
00ebae11 je 0xebae28
00ebae13 sub eax 3
00ebae16 jne 0xebae37
00ebae18 jmp 0xec6042
00ebae1d add ecx 0xa0
00ebae23 jmp 0xdf143d
00ebae28 jmp 0xec7bab
00ebae2d jmp 0xec7be5
00ebae32 jmp 0xec7b84
00ebae37 ret
```

## Acceptance
The per-RVA result in [acceptance-t659.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t659.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-659` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
