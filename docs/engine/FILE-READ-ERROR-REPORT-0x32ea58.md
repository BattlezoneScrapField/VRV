# File write error report at `0x32ea58`

The file name carries the earlier read/write assumption; the decode shows this shim pushes the writing message, so the title states what the body does.

`FUN_0110ea58`, RVA `0x32ea58`, VA `0x0110ea58`: 43 bytes, 14 instructions. ECX and EDX are both moved into registers before the calls; plain `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `a1dbb91e6049a48fd75339ec79384a212b77bdc4dcc3bc0ad3faf32173ddc198`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ea58.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32ea58.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32ea58 -->

## Observed contract

The body is a straight-line error-report shim for `e:\bigboat\bz2\source\core\system\file.cpp` line `0x3cc`. It pushes, in order, `7`, the build timestamp string `0x11be4b4`, the line id `0x3cc` and the file-name literal `0x11fbfe4`, keeps ECX in `edi` and EDX in `esi`, and calls `0x110f78a` with those four arguments, then `add esp,0x10`. It then pushes `esi, edi, 0x11fc0cc` (`Error writing %u bytes: Error %lu`) and calls `0x110f7af`.

The supported reading is the write branch of a two-case error reporter: same shape as its twin `0x32ea84`, differing in the line id (`0x3cc` here, `0x3c3` there) and in the message (`0x11fc0cc` is the writing text here, `0x11fc0a8` the reading text there).

## Call evidence

Two direct call sites, `0x110ea6f` to `0x110f78a` and `0x110ea7e` to `0x110f7af`. One decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The `7` pushed first, the role of the `0x11be4b4` timestamp, and the argument meaning of the `0x110f78a`/`0x110f7af` report pair are not established beyond their call shape. No runtime observation or GPU candidate supports these claims.
