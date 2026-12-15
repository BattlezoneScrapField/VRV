# FUN_00debb3d (0xbb3d)

- Ticket: T-335
- RVA: `0xbb3d` / VA: `0xdebb3d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 284 bytes, decoded 284 bytes, 101 instructions
- Body SHA256: `032ff067891d24002ce74ece039b489a7c6fa61f879ecfa028076edc76785b5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xbb3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbb3d.txt`

<!-- procedure-contracts: 0xbb3d -->

## Observed static contract
- Direct callees observed: 0xbc59 (FUN_00debc59), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9)
- Direct callers observed (6 total): 0xbcd3 (FUN_00debc6c), 0xbd40 (FUN_00debc6c), 0xbda4 (FUN_00debd77), 0x30e4d (FUN_00e10e20), 0x30ff3 (FUN_00e10f8c), 0x31060 (FUN_00e10f8c)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:51, cmp:12, push:10, jne:8, call:6, jmp:4, pop:4, je:3, jb:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdebb5d, 0xdebc59, 0x1185ec4, 0x1133360, 0xdebb80, 0xdebb9f, 0xdebb92, 0xdebb9f

## Supported behavioral claims
This body a 101-instruction body over 284 retained bytes with 6 observed direct callers. Mnemonic profile: mov:51, cmp:12, push:10, jne:8, call:6, jmp:4, pop:4, je:3. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xbc59 (FUN_00debc59), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9). Direct callers (sample): 0xbcd3 (FUN_00debc6c), 0xbd40 (FUN_00debc6c), 0xbda4 (FUN_00debd77), 0x30e4d (FUN_00e10e20), 0x30ff3 (FUN_00e10f8c), 0x31060 (FUN_00e10f8c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbb3d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 101 instructions)
```asm
00debb3d push ebp
00debb3e mov ebp esp
00debb40 mov eax dword ptr [ecx + 4]
00debb43 cmp eax 0xaaaaaa9
00debb48 jb 0xdebb5d
00debb4a push dword ptr [ebp + 0x18]
00debb4d call 0xdebc59
00debb52 push 0x1185ec4
00debb57 call dword ptr [0x1133360]
00debb5d push esi
00debb5e push edi
00debb5f mov edi dword ptr [ebp + 0x18]
00debb62 inc eax
00debb63 mov dword ptr [ecx + 4] eax
00debb66 mov eax dword ptr [ebp + 0x10]
00debb69 mov dword ptr [edi + 4] eax
00debb6c mov edx dword ptr [ecx]
00debb6e cmp eax edx
00debb70 jne 0xdebb80
00debb72 mov dword ptr [edx + 4] edi
00debb75 mov eax dword ptr [ecx]
00debb77 mov dword ptr [eax] edi
00debb79 mov eax dword ptr [ecx]
00debb7b mov dword ptr [eax + 8] edi
00debb7e jmp 0xdebb9f
00debb80 cmp byte ptr [ebp + 0xc] 0
00debb84 je 0xdebb92
00debb86 mov dword ptr [eax] edi
00debb88 mov edx dword ptr [ecx]
00debb8a cmp eax dword ptr [edx]
00debb8c jne 0xdebb9f
00debb8e mov dword ptr [edx] edi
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
