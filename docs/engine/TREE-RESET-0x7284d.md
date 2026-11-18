# Tree container reset at `0x7284d`

`FUN_00e5284d`, RVA `0x7284d`, VA `0x00e5284d`: 24 bytes, 10 instructions. `ECX` supplies the container; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `dae074579a6b7019686703e4d3bd95d6892ca9913deada42b743db4c83f55f5a`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x7284d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x7284d.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x7284d -->

## Observed contract

`0x72850..0x72853` reads the pointer at `container+0`. When it is non-null, `0x72855..0x72857` pushes it as the node argument and calls `0x72865` with `ECX` still holding the container, so the container pointer serves as the recursive context. When the pointer is null, no teardown runs.

Both paths continue at `0x7285c..0x7285f`, which zero `container+0` and `container+4`. The supported reading is a container reset: it discards the node tree rooted at `+0` and clears the root and one further field, but it never releases the container itself. Allocation of the container and the role of `+4` are outside this body.

## Call evidence

One direct call site, `0x72857`, target `0x72865`. One conditional branch at `0x72853`, one terminal `ret`. No decoded inbound call site; the routine is invoked through a reference the census did not attribute to an inventory row.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

Whether `+4` is a size, a hint or a second root is unknown; it is only cleared. The emptiness test reads the pointer, not the container state, so a container with a non-null but stale pointer takes the teardown path. The teardown at `0x72865` assumes acyclic child links. No runtime observation or GPU candidate supports these claims.
