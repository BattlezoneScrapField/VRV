# Global list clear at `0x72d21`

`FUN_00e52d21`, RVA `0x72d21`, VA `0x00e52d21`: 39 bytes, 16 instructions. No arguments; the routine operates on process-wide state at `0x12635b8` and ends with a plain `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `69f3080d985e0c3631592a9acd583eda50f931f0502a7254bd53d1dbb219c3a2`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72d21.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x72d21.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x72d21 -->

## Observed contract

The entry jumps straight to the loop test at `0x72d3c`, which loads `esi = [0x12635b8]` and repeats while it is non-null. Each iteration first stores the node's forward link `[esi]` back into the global at `0x72d28`, so the global never points at a node that is about to be freed.

It then calls `0x72cc2` with `ECX` set to the node and frees the node with size `8`. `0x72cc2` loads the payload pointer `node+4`, calls a virtual method at that payload's vtable byte offset `8`, and then, if the call returned non-null, invokes slot `0` of the returned object's vtable with argument `1`. So the node is an 8-byte pair of `{forward link, payload pointer}`; the payload is destroyed polymorphically, and the object it returns in turn is released through its own slot `0`. The supported reading is a full clear of a single-linked global list.

## Call evidence

Two direct call sites: `0x72d2d` to `0x72cc2` and `0x72d35` to `0x72e8d`. One conditional backward branch at `0x72d44` and one unconditional forward jump at `0x72d22`. No decoded inbound call site; the routine is reached through a direct reference the census did not attribute to a row.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The body has no lock, interlocked operation or re-entry guard, so a concurrent insertion during the loop can lose nodes or leave the global non-empty; no thread-safety claim is supported. Node size `8` is the free-argument. The payload's concrete type, the virtual destructors behind `0x72cc2` and the global's ownership discipline are not recovered. No runtime observation or GPU candidate supports these claims.
