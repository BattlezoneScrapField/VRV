# Stream adjustor destructor at `0x71e96`

`FUN_00e51e96`, RVA `0x71e96`, VA `0x00e51e96`: 20 bytes, 7 instructions. `ECX` supplies an adjusted object pointer; the routine ends in a tail jump.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `c8bcfe05094d34194f9ddea60ac15fd0d1013213289eee4991e048ae22973cdd`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x71e96.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x71e96.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x71e96 -->

## Observed contract

`0x71e97` forms `esi = ECX + 0x68`, giving the stream base from a pointer that arrives aimed at an interior subobject. `0x71e9a..0x71e9c` loads `ECX` with that base and calls the stream destructor `0x71e24`. `0x71ea1..0x71ea4` restores `ECX` to the same base and tail-jumps through import slot `0x11333a4`, which is `std::basic_ios<wchar_t>::~basic_ios`.

The supported reading is an adjustor destructor: it maps an interior pointer to the stream base, runs the local stream destructor, then delegates the same base to the imported `basic_ios` destructor. The addition and the corresponding subtraction in `0x71ed4` agree, which is consistent with the compiler's virtual-base adjustor pattern.

## Call evidence

One direct call site, `0x71e9c`, target `0x71e24`. One indirect transfer through slot `0x11333a4`. One decoded inbound site, `0x71edd`, inside `scalar_deleting_destructor` at `0x71ed4`.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The class layout behind the `+0x68` adjustment is inferred from this thunk and its caller, not proven. Whether callers can pass an already-adjusted base is not checked, and the body has no idempotence guard against double destruction. The imported `basic_ios` destructor was not executed. No runtime observation or GPU candidate supports these claims.
