# FUN_00fc7d5a (0x1e7d5a)

- Ticket: T-338
- RVA: `0x1e7d5a` / VA: `0xfc7d5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 31 instructions
- Body SHA256: `bf54737d5311b3d2a9666ef09082ca95408d57189303bd0207822bab284de245`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1e7d5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7d5a.txt`

<!-- procedure-contracts: 0x1e7d5a -->

## Observed static contract
- Direct callees observed: 0x1e742a (FUN_00fc742a), 0x1e686b (FUN_00fc686b), 0x225303 (FUN_01005303)
- Direct callers observed (1 total): 0x1c74e2 (FUN_00fa735b)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, je:4, cmp:3, call:3, push:1, xor:1, test:1, jmp:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc7d6f, 0xfc7d85, 0xfc7dcb, 0xfc7dab, 0xfc742a, 0xfc7dc0, 0xfc686b, 0x1005303

## Supported behavioral claims
This body a 31-instruction body over 115 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, je:4, cmp:3, call:3, push:1, xor:1, test:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e742a (FUN_00fc742a), 0x1e686b (FUN_00fc686b), 0x225303 (FUN_01005303). Direct callers (sample): 0x1c74e2 (FUN_00fa735b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7d5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fc7d5a push ecx
00fc7d5b xor edx edx
00fc7d5d cmp byte ptr [ecx + 0x10] dl
00fc7d60 je 0xfc7d6f
00fc7d62 mov word ptr [ecx + 0x10] 0x100
00fc7d68 mov dword ptr [ecx + 4] 1
00fc7d6f mov eax dword ptr [0x12a8e18]
00fc7d74 mov eax dword ptr [eax + 0x78]
00fc7d77 mov dword ptr [ecx] eax
00fc7d79 mov eax dword ptr [0x1263584]
00fc7d7e test eax eax
00fc7d80 je 0xfc7d85
00fc7d82 mov edx dword ptr [eax + 0x18]
00fc7d85 cmp edx 0xa293faeb
00fc7d8b je 0xfc7dcb
00fc7d8d mov eax dword ptr [0x12a8e1c]
00fc7d92 mov byte ptr [eax + 0x41] 1
00fc7d96 mov eax dword ptr [0x12a2ec0]
00fc7d9b cmp byte ptr [eax + 0xda] 0
00fc7da2 je 0xfc7dab
00fc7da4 call 0xfc742a
00fc7da9 jmp 0xfc7dc0
00fc7dab mov eax dword ptr [0x12a8e18]
00fc7db0 mov eax dword ptr [eax + 0x78]
00fc7db3 add eax 0x4650
00fc7db8 mov dword ptr [ecx + 4] eax
00fc7dbb call 0xfc686b
00fc7dc0 mov ecx dword ptr [0x12a8e1c]
00fc7dc6 call 0x1005303
00fc7dcb pop ecx
00fc7dcc ret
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
