# Exception object deleting destructor at `0x7410d`

`FUN_00e5410d`, RVA `0x7410d`, VA `0x00e5410d`: 45 bytes, 20 instructions. `ECX` supplies the object; `ret 4` consumes one stack argument whose low byte is read.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `b826400b96dae622c1d52f4b2e6c245d8dfd9af8fc2063881b3f159669c0951a`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x7410d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x7410d.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x7410d -->

## Observed contract

`0x74113..0x7411d` stores image address `0x11380a8` at `[esi]`, forms `esi+4`, and passes it to the thunk `0x74599`, which jumps through import slot `0x11335d4` to `__std_exception_destroy` from `VCRUNTIME140.dll`. That call releases the exception base subobject at `+4`.

`0x74122` tests the low bit of the stack argument. When set, `0x74129..0x7412c` pushes `0xc` and `esi` and calls the operator-delete wrapper `0x72e8d`; when clear, nothing is freed. `0x74133..0x74137` returns `esi` in `eax` and pops the argument.

The supported reading is a deleting destructor for a 12-byte exception-derived object: vtable at `+0`, the runtime exception base at `+4`, and conditional release of the whole 0xc-byte allocation. This is the standard MSVC shape for an exception class with a replaced vtable.

## Call evidence

Two direct call sites: `0x7411d` to `0x74599` and `0x7412c` to `0x72e8d`. One conditional branch at `0x74127`, one `ret 4`. No decoded inbound call site; the routine is reachable only through the unnamed vtable whose address it stores.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The concrete exception class and any `what()` storage beyond the 12 bytes are not recovered; `0xc` is only the free-argument. The vtable address `0x11380a8` is recorded but its slot layout, and therefore which of these two entry points the runtime will call, is not resolved. The imported destroy routine was not executed. No runtime observation or GPU candidate supports these claims.
