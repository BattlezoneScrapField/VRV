# GetBuildClass (0xd221d)

- Ticket: T-602
- RVA: `0xd221d` / VA: `0xeb221d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 128 bytes, decoded 128 bytes, 43 instructions
- Body SHA256: `5077b4985501c9e3708e69e86615552755ecd90181af5a88dcedb52600849a20`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd221d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd221d.txt`

<!-- procedure-contracts: 0xd221d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x107e2 (FUN_00df07e2), 0x107fc (FUN_00df07fc)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 4, "returns": 2}`
- Mnemonic profile: mov:10, cmp:6, je:5, jmp:4, call:3, pop:2, ret:2, xor:2, lea:2, push:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb2230, 0xeb227b, 0xeb2273, 0xeb226b, 0xeb2260, 0xeb2260, 0xeb2292

## Supported behavioral claims
A 43-instruction body over 128 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, cmp:6, je:5, jmp:4, call:3, pop:2, ret:2, xor:2, lea:2, push:1, test:1, jne:1. Branch census: {"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 4, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x107e2 (FUN_00df07e2), 0x107fc (FUN_00df07fc). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd221d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00eb221d push ebp
00eb221e mov ebp esp
00eb2220 mov ecx dword ptr [ebp + 8]
00eb2223 call 0xdeb37d
00eb2228 mov edx eax
00eb222a test edx edx
00eb222c jne 0xeb2230
00eb222e pop ebp
00eb222f ret
00eb2230 mov eax dword ptr [edx + 0x478]
00eb2236 mov eax dword ptr [eax + 0x20]
00eb2239 cmp eax 0x41524d52
00eb223e je 0xeb227b
00eb2240 cmp eax 0x434e5354
00eb2245 je 0xeb2273
00eb2247 cmp eax 0x434e5454
00eb224c je 0xeb226b
00eb224e cmp eax 0x46414354
00eb2253 je 0xeb2260
00eb2255 cmp eax 0x52435943
00eb225a je 0xeb2260
00eb225c xor ecx ecx
00eb225e jmp 0xeb2292
00eb2260 mov ecx edx
00eb2262 call 0xdf07e2
00eb2267 mov ecx eax
00eb2269 jmp 0xeb2292
00eb226b mov ecx dword ptr [edx + 0xa04]
00eb2271 jmp 0xeb2292
00eb2273 mov ecx dword ptr [edx + 0x934]
00eb2279 jmp 0xeb2292
00eb227b xor ecx ecx
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
