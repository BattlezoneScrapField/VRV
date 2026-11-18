# Release wrapper at `0x72e8d`

`FUN_00e52e8d`, RVA `0x72e8d`, VA `0x00e52e8d`: 14 bytes, 7 instructions. One stack argument; plain `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `c75e776eeea4ab943c87515f6764e3ef093a206d10d48050d1b04f2f1c878380`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72e8d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x72e8d.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x72e8d -->

## Observed contract

`0x72e90..0x72e93` pushes the stack argument and calls the 5-byte thunk `0x73e87`, whose body jumps to `0x745bd` and finally through import slot `0x1133770`, the `free` entry of `api-ms-win-crt-heap-l1-1-0.dll`. `0x72e98` pops the argument and returns.

The supported reading is the `std::operator delete(void*)` replacement: a direct forward to the CRT heap release. The wrapper checks neither the pointer for null nor any size, and the returned `eax` is whatever the release path left there, so callers must not use it.

## Call evidence

One direct call site, `0x72e93`, target `0x73e87`. One thousand thirty decoded inbound sites, making this the most-referenced release entry in the census. Counts describe the retained static census, not runtime reachability.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

No destructor is invoked here; every caller of this wrapper is responsible for destroying the object first, and this body cannot verify that. The import binds to the CRT `free`, but CRT compatibility between the allocating and releasing module, and the return value's meaning, are not established. No runtime observation or GPU candidate supports these claims.
