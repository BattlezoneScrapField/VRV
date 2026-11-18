# Global 28-byte-record array replacement at `0x11f78`

`FUN_00df1f78`, RVA `0x11f78`, VA `0x00df1f78`: 108 bytes, 42 instructions. Three stack arguments supply the new allocation, live element count and capacity count; `ret 0xc` consumes them. No object argument is read from `ECX` on entry.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `a195fb364493dd7fc9ef85595743b17780a455b84b727ee46550c24716fdaee8`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x11f78.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x11f78.json), [shared helpers](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x11f78 -->

## Observed contract

The globals at VAs `0x014b42ec`, `0x014b42f0`, `0x014b42f4` act as begin, live-end and allocation-end pointers. If old begin is nonzero, walk from begin to live-end in `0x1c`-byte steps; each old record is passed in `ECX` to [string-storage reset `0x120ed`](STRING-STORAGE-RESET-0x120ed.md) at `0x11f97`.

Then release the old allocation at `0x11fb7`. Its size is calculated exactly as signed division of `(allocation_end-begin)` by `0x1c`, followed by multiplication by `0x1c`; under the valid vector invariant this is the old capacity in bytes. An empty but allocated array skips record cleanup yet still releases its allocation. A null old begin skips both operations.

At `0x11fc0..0x11fdb`, publish the new triplet: `begin = arg1`, `live_end = arg1 + arg2*0x1c`, `allocation_end = arg1 + arg3*0x1c`, using 32-bit arithmetic. The routine does not allocate, construct or copy the new records. The element reset establishes a string-like prefix, not the meaning of the full 28-byte record.

## Call evidence

One incoming site: `0x11f20` in `FUN_00df1e2e`. Two outgoing direct sites: `0x11f97` to `0x120ed`, `0x11fb7` to `0xb26e`. Global addresses above are capture VAs, not installed-image addresses.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) retains the exact binary/body identity, page hash and independent review. `python tools/check_t120.py` reproduces structural checks. The twelve-page batch has one shared full boundary gate.

## Limits and unknowns

Global ownership and the records' additional fields remain unknown. The caller must supply a consistent old triplet, an aligned terminating live-end, valid new counts and an allocation not invalidated by old-storage release. No validation, synchronization or exception recovery is visible here. No runtime or GPU semantic evidence is claimed.
