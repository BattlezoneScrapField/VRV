# File read error report at `0x32ea84`

The file name carries the earlier read/write assumption; the decode shows this shim pushes the reading message, so the title states what the body does.

`FUN_0110ea84`, RVA `0x32ea84`, VA `0x0110ea84`: 43 bytes, 14 instructions. ECX and EDX are both moved into registers before the calls; plain `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `36fa6de7ef63cffecc3f5acf959d0fceeb6a9e3deba81e03f46ccf93b22f52d5`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ea84.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32ea84.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32ea84 -->

## Observed contract

The twin of `0x32ea58` for `e:\bigboat\bz2\source\core\system\file.cpp` line `0x3c3`: pushes `7`, the build timestamp `0x11be4b4`, the line id `0x3c3` and the file literal `0x11fbfe4`, calls `0x110f78a`, then pushes `esi, edi, 0x11fc0a8` (`Error reading %u bytes: Error %lu`) and calls `0x110f7af`.

The supported reading is the read branch of the same read/write report pair, and the reader/writer branch selection is fixed at compile time in each shim.

## Call evidence

Two direct call sites, `0x110ea9b` to `0x110f78a` and `0x110eaaa` to `0x110f7af`. One decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The pushed `7`, the timestamp string's role, and the report pair's contract are inferred from call shape only. No runtime observation or GPU candidate supports these claims.
