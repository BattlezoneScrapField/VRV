# Stream deleting destructor at `0x71ed4`

`scalar_deleting_destructor'`, RVA `0x71ed4`, VA `0x00e51ed4`: 40 bytes, 17 instructions. `ECX` supplies an interior pointer; `ret 4` consumes one stack argument whose low byte is read.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `7464bb6849141100b2b114e9f496e8ea83aefef2b264dddf2e259c3c6f8414de`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x71ed4.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x71ed4.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x71ed4 -->

## Observed contract

`0x71ed8..0x71edd` computes `esi = ECX - 0x68`, loads `ECX` with that value and calls the adjustor destructor `0x71e96`, which adds `0x68` back and runs the stream teardown. `0x71ee2` tests the low bit of the stack argument. When set, `0x71ee8..0x71eee` pushes `0xb0` and `esi` and calls the operator-delete wrapper `0x72e8d`; when clear, no release occurs.

`0x71ef5..0x71ef9` returns `esi` in `eax` and pops the argument with `ret 4`. The supported reading is the deleting-destructor companion of the adjustor thunk: it recovers the allocation base by subtracting `0x68`, destroys through the adjusted path, and conditionally frees `0xb0` bytes from that base.

## Call evidence

Two direct call sites: `0x71edd` to `0x71e96` and `0x71eee` to `0x72e8d`. One conditional branch at `0x71ee6`, one `ret 4`. No decoded inbound call site; reachability is through the unnamed vtable slot this pointer was taken from.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The `-0x68` recovery assumes `ECX` really points inside the allocation; a caller that passes the allocation base instead would destroy and free an out-of-range address, and the body does not check this. `0xb0` is only the free-argument. The unnamed vtable and the class layout are not recovered. No runtime observation or GPU candidate supports these claims.
