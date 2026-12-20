# FUN_00f9e9ce (0x1be9ce)

- Ticket: T-606
- RVA: `0x1be9ce` / VA: `0xf9e9ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 213 bytes, decoded 213 bytes, 52 instructions
- Body SHA256: `3f3f094cc37f23f56a96c706c26ed28bc8f42acb2c32a977d5490326667d99a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1be9ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1be9ce.txt`

<!-- procedure-contracts: 0x1be9ce -->

## Observed static contract
- Direct callees observed: 0x1bcc5f (FUN_00f9cc5f), 0x32d6a8 (FUN_0110d6a8), 0x725d6 (FUN_00e525d6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:5, pop:5, test:4, cmp:4, jne:3, call:3, js:2, je:2, imul:2, jl:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x123da00, 0xf9eaa1, 0x123d9fc, 0xf9eaa1, 0xf9e9f7, 0xf9e9fc, 0x11adafc, 0xf9cc5f

## Supported behavioral claims
A 52-instruction body over 213 retained bytes with 0 observed direct callers. Mnemonic profile: mov:17, push:5, pop:5, test:4, cmp:4, jne:3, call:3, js:2, je:2, imul:2, jl:1, or:1. Branch census: {"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1bcc5f (FUN_00f9cc5f), 0x32d6a8 (FUN_0110d6a8), 0x725d6 (FUN_00e525d6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1be9ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00f9e9ce push ebp
00f9e9cf mov ebp esp
00f9e9d1 mov eax dword ptr [0x123da00]
00f9e9d6 test eax eax
00f9e9d8 js 0xf9eaa1
00f9e9de cmp dword ptr [0x123d9fc] 0
00f9e9e5 jl 0xf9eaa1
00f9e9eb mov edx dword ptr [ebp + 8]
00f9e9ee test edx edx
00f9e9f0 je 0xf9e9f7
00f9e9f2 cmp byte ptr [edx] 0
00f9e9f5 jne 0xf9e9fc
00f9e9f7 mov edx 0x11adafc
00f9e9fc imul ecx eax 0xf70
00f9ea02 mov eax dword ptr [0x129aa54]
00f9ea07 push edx
00f9ea08 or dl 0xff
00f9ea0b mov cl byte ptr [ecx + eax + 0x11]
00f9ea0f call 0xf9cc5f
00f9ea14 cmp dword ptr [0x12a219c] 1
00f9ea1b pop ecx
00f9ea1c jne 0xf9ea24
00f9ea1e pop ebp
00f9ea1f jmp 0xfaf8e3
00f9ea24 mov eax dword ptr [0x123da00]
00f9ea29 xor edx edx
00f9ea2b test eax eax
00f9ea2d js 0xf9ea3e
00f9ea2f imul ecx eax 0xf70
00f9ea35 mov eax dword ptr [0x129aa54]
00f9ea3a mov byte ptr [ecx + eax + 0x45] dl
00f9ea3e mov eax dword ptr [0x1263584]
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
