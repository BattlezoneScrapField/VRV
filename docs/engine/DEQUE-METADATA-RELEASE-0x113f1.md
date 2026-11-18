# Deque-style storage and metadata teardown at `0x113f1`

`FUN_00df13f1`, RVA `0x113f1`, VA `0x00df13f1`: 24 bytes, 11 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `11ff21b1ba332551881767bec3a71b765cd9bdad44d6cc872acee713f53551eb`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x113f1.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x113f1.json), [shared helpers and imports](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x113f1 -->

## Observed contract

At `0x113f4`, call [storage tidy `0x1143d`](DEQUE-STORAGE-TIDY-0x1143d.md) with the same object. It empties the count, releases non-null 12-byte blocks and the pointer map, then clears the map pointer and capacity. Next, `0x113fd` invokes `0xb26e([object], 8)` and `0x11402` sets `object+0` to zero.

The 8-byte block is distinct from the map at `object+4`. A deque-associated proxy/metadata allocation is a plausible interpretation, supported by the related growth helper's `deque<T> too long` error; its fields are not inspected here. The containing object is not directly freed. The first field is released without an explicit null test.

## Call evidence

No inbound direct site is recorded; indirect use remains unmeasured. Two direct outgoing sites: `0x113f4` to `0x1143d`, `0x113fd` to `0xb26e`.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds this page, capture/body hashes, exact RVA and independent instruction-level review. `python tools/check_t120.py` reproduces structural checks; these do not by themselves prove the metadata interpretation. One full boundary gate covers the twelve-page batch.

## Limits and unknowns

No concrete template element type, class name or proxy field layout is established. The tidy callee leaves an initially nonzero offset unchanged when its count was already zero; the wrapper adds no offset reset. No runtime or GPU semantic evidence is claimed.
