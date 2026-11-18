# Wide stream destructor chain at `0x71e24`

`FUN_00e51e24`, RVA `0x71e24`, VA `0x00e51e24`: 48 bytes, 14 instructions. `ECX` supplies the object; the routine ends in a tail jump, so the imported destructor it reaches serves as its epilogue.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `a4f30646522b6730bee4f5c588aab753dae43d688edb7d17e29aa9c3c42aa048`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x71e24.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x71e24.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x71e24 -->

## Observed contract

`0x71e27..0x71e41` rewrites a pair of self-relative vtable values. It loads `eax = [object-0x68]`, then `eax = [eax+4]`, and stores the image address `0x1137918` at `[eax+object-0x68]`. It loads the same two fields again, forms `eax = edx-0x68`, and stores that back at `[edx+object-0x6c]`. Both stores write image addresses into fields reached through the object at `object-0x68`; the second value is derived from the pointer itself, not from a constant.

It then destroys the subobject at `object-0x50` by loading `ECX` with that address and calling `0x71dde` at `0x71e45`. That callee installs vtable `0x11378d8` at its entry pointer, calls `0xe51f33`, calls the imported `std::basic_streambuf<wchar_t>` destructor through slot `0x1133388`, and returns through its SEH epilogue. Finally `0x71e4a..0x71e4e` loads `ECX` with `object-0x48` and tail-jumps through the import slot `0x11333c8`, which is `std::basic_iostream<wchar_t>::~basic_iostream`.

The supported reading is a compiler-generated destructor for a wide-character iostream-derived stream: it repoints the computed vtable/base fields, destroys the buffer subobject at `-0x50`, and delegates the base subobject at `-0x48` to the imported runtime destructor.

## Call evidence

One direct call site, `0x71e45`, target `0x71dde`. One indirect transfer through slot `0x11333c8`. Two decoded inbound sites: `0x718e3` in `FUN_00e511e1` and `0x71e9c` in `FUN_00e51e96`. Counts describe the retained static census, not runtime reachability.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The concrete C++ class, its template arguments and the meaning of the struct at `[object-0x68]+4` are inferred from the two stores, not proven. Offsets `-0x50`, `-0x48`, `-0x68` and `-0x6c` are decode facts; the corresponding subobject graph is not recovered. The imported destructors were not executed. No runtime observation or GPU candidate supports these claims.
