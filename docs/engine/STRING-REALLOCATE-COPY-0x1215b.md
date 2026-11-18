# String reallocation and byte copy at `0x1215b`

`FUN_00df215b`, RVA `0x1215b`, VA `0x00df215b`: 124 bytes, 51 instructions. `ECX` supplies the object. Stack arguments are requested length, an unread argument and source pointer; normal return consumes 12 bytes and returns the object in `EAX`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `ca9b9796d349c0c3417288d06fd071edb4cf4c53d52b97fd31fb2d6e6df37298`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x1215b.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x1215b.json), [growth helper, caller and captured imports](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x1215b -->

## Observed contract

Reject unsigned lengths above `0x7fffffff` by calling `0xb067` at `0x121d2`; the helper calls imported `std::_Xlength_error` with `string too long`. Otherwise retain old capacity `[object+0x14]`, then call `0x12124(object, length)` for a new capacity.

The retained helper rounds the request with `length | 0xf`, compares it with `old_capacity + floor(old_capacity/2)`, and returns the larger unless either bound requires saturation to `0x7fffffff`. At `0x12187..0x12192`, allocate `new_capacity+1` through `0xb0d9`; carry in that addition selects `0xffffffff` instead.

Publish the new capacity and length at offsets `+0x14` and `+0x10`, call captured `memcpy(new_buffer, source, length)` through VA `0x011335f8`, then write a zero terminator at `new_buffer[length]`. Only after copying, release the previous heap buffer with size `old_capacity+1` if old capacity was at least `0x10`. Finally replace `[object]` with the new pointer and return the object.

This routine always allocates on its normal path. Its caller, `FUN_00df21d8`, uses an in-place `memmove` path when the length fits, and invokes this routine only when it exceeds the current capacity. The second stack argument is consumed but not read; no meaning is assigned to it.

## Call evidence

One incoming direct site, `0x12217`, is retained with its argument setup. Four outgoing direct sites: `0x1217e` to `0x12124`, `0x12192` to `0xb0d9`, `0x121c0` to `0xb26e`, `0x121d2` to `0xb067`. One indirect site, `0x121a7`, resolves to `VCRUNTIME140.dll!memcpy` in this capture.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds page/body identities and independent instruction-level review, including the helper and caller distinction. `python tools/check_t120.py` reproduces structural checks. One full boundary gate covers all twelve procedures.

## Limits and unknowns

Exact template/source identity and allocator exception behavior remain unknown. The source must provide the requested readable bytes and must not overlap the newly allocated destination; the copy itself is `memcpy`, not `memmove`. No general recovery guarantee is established from the stores preceding the copy. No runtime or GPU semantic evidence is claimed.
