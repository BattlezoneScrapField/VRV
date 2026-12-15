# FUN_00fbb25d (0x1db25d)

- Ticket: T-335
- RVA: `0x1db25d` / VA: `0xfbb25d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 217 bytes, decoded 217 bytes, 70 instructions
- Body SHA256: `e41d71c364767128ab98a2220a094d4b317ab726588bc18e683d19065230a99d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1db25d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1db25d.txt`

<!-- procedure-contracts: 0x1db25d -->

## Observed static contract
- Direct callees observed: 0x217b9b (FUN_00ff7b9b), 0x1e05a2 (FUN_00fc05a2)
- Direct callers observed (8 total): 0xc19d (unnamed), 0xb51c3 (unnamed), 0x19ed97 (FUN_00f7ec97), 0x19eee0 (FUN_00f7ec97), 0x1a52c2 (unnamed), 0x1aae12 (FUN_00f8ade5), 0x1baed0 (unnamed), 0x1d35ce (FUN_00fb35bf)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:27, push:12, test:4, je:4, lea:3, pop:3, xor:2, cmp:2, jle:2, call:2, add:2, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xfbb32f, 0xfbb287, 0xfbb289, 0xfbb32f, 0xfbb2b3, 0x11b2114, 0xff7b9b, 0xfc05a2

## Supported behavioral claims
This body a 70-instruction body over 217 retained bytes with 8 observed direct callers. Mnemonic profile: mov:27, push:12, test:4, je:4, lea:3, pop:3, xor:2, cmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x217b9b (FUN_00ff7b9b), 0x1e05a2 (FUN_00fc05a2). Direct callers (sample): 0xc19d (unnamed), 0xb51c3 (unnamed), 0x19ed97 (FUN_00f7ec97), 0x19eee0 (FUN_00f7ec97), 0x1a52c2 (unnamed), 0x1aae12 (FUN_00f8ade5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1db25d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00fbb25d push ebp
00fbb25e mov ebp esp
00fbb260 mov eax dword ptr [ebp + 0x10]
00fbb263 sub esp 0x5b0
00fbb269 push ebx
00fbb26a push esi
00fbb26b push edi
00fbb26c mov edi ecx
00fbb26e test eax eax
00fbb270 je 0xfbb32f
00fbb276 mov ecx dword ptr [0x1263584]
00fbb27c xor esi esi
00fbb27e test ecx ecx
00fbb280 je 0xfbb287
00fbb282 mov ecx dword ptr [ecx + 0x18]
00fbb285 jmp 0xfbb289
00fbb287 mov ecx esi
00fbb289 cmp ecx 0x23c19271
00fbb28f je 0xfbb32f
00fbb295 mov ebx 0xff
00fbb29a cmp eax ebx
00fbb29c jle 0xfbb2b3
00fbb29e push eax
00fbb29f push 0x11b2114
00fbb2a4 push 1
00fbb2a6 call 0xff7b9b
00fbb2ab mov eax ebx
00fbb2ad add esp 0xc
00fbb2b0 mov dword ptr [ebp + 0x10] eax
00fbb2b3 movzx ecx word ptr [edi + 0x14]
00fbb2b7 lea eax [eax*4 + 7]
00fbb2be add ecx dword ptr [edi + 0x10]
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
