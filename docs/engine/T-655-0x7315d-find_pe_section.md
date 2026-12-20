# find_pe_section (0x7315d)

- Ticket: T-655
- RVA: `0x7315d` / VA: `0xe5315d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 30 instructions
- Body SHA256: `25efdf5626000bbc5a39902574bf380cd0c056cb63a4ac5fd5a1ed51a8ba015b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-655-0x7315d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x7315d.txt`

<!-- procedure-contracts: 0x7315d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x732fa (unnamed)
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, add:5, cmp:4, push:2, movzx:2, jb:2, pop:2, lea:1, imul:1, je:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe53198, 0xe53191, 0xe5319d, 0xe53182, 0xe5319a

## Supported behavioral claims
A 30-instruction body over 68 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, add:5, cmp:4, push:2, movzx:2, jb:2, pop:2, lea:1, imul:1, je:1, jne:1, xor:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x732fa (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x7315d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00e5315d push ebp
00e5315e mov ebp esp
00e53160 mov eax dword ptr [ebp + 8]
00e53163 push esi
00e53164 mov ecx dword ptr [eax + 0x3c]
00e53167 add ecx eax
00e53169 movzx eax word ptr [ecx + 0x14]
00e5316d lea edx [ecx + 0x18]
00e53170 add edx eax
00e53172 movzx eax word ptr [ecx + 6]
00e53176 imul esi eax 0x28
00e53179 add esi edx
00e5317b cmp edx esi
00e5317d je 0xe53198
00e5317f mov ecx dword ptr [ebp + 0xc]
00e53182 cmp ecx dword ptr [edx + 0xc]
00e53185 jb 0xe53191
00e53187 mov eax dword ptr [edx + 8]
00e5318a add eax dword ptr [edx + 0xc]
00e5318d cmp ecx eax
00e5318f jb 0xe5319d
00e53191 add edx 0x28
00e53194 cmp edx esi
00e53196 jne 0xe53182
00e53198 xor eax eax
00e5319a pop esi
00e5319b pop ebp
00e5319c ret
00e5319d mov eax edx
00e5319f jmp 0xe5319a
```

## Acceptance
The per-RVA result in [acceptance-t655.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t655.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-655` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
