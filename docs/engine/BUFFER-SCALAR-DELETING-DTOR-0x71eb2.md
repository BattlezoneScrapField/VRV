# Buffer subobject deleting destructor at `0x71eb2`

`FUN_00e51eb2`, RVA `0x71eb2`, VA `0x00e51eb2`: 34 bytes, 16 instructions. `ECX` supplies the object; `ret 4` consumes one stack argument, and the routine reads only its low byte.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `4e411582d660e175c3f9c887d5bf43b8d3884768e1a27014a16134c8603cdb2a`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x71eb2.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x71eb2.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x71eb2 -->

## Observed contract

`0x71eb6..0x71eb8` copies `ECX` into `esi` and calls `0x71dde` with `ECX` unchanged, so the subobject's own destructor runs on the entry pointer. `0x71ebd` tests the low bit of the stack argument. When it is set, `0x71ec3..0x71ec6` pushes `0x44` and the object pointer and calls `0x72e8d`, the operator-delete wrapper; when clear, no release occurs.

`0x71ecd..0x71ed1` returns `esi` in `eax` and pops the single argument with `ret 4`. The supported reading is a scalar deleting destructor: it runs the destructor `0x71dde`, conditionally frees the 0x44-byte allocation, and returns the object address, matching the MSVC `(this, unsigned flags)` deletion entry point.

## Call evidence

Two direct call sites: `0x71eb8` to `0x71dde` and `0x71ec6` to `0x72e8d`. One conditional branch at `0x71ec1`, one `ret 4`. No decoded inbound call site; the routine is vtable-reachable only, and the slot was not located.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The declaring class and its vtable are not recovered, so the two non-zero flag values the caller may pass are unknown. `0x44` is only the free-argument; nothing verifies the allocation's true size or provenance. `0x71dde` runs on `ECX` unchanged, so a caller that passes an interior pointer would destroy the wrong address; the decoded body does not guard against that. No runtime observation or GPU candidate supports these claims.
