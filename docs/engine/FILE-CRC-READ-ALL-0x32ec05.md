# File CRC read-all at `0x32ec05`

`FUN_0110ec05`, RVA `0x32ec05`, VA `0x0110ec05`: 202 bytes, 64 instructions. ECX supplies an object and is forwarded as an argument; no `[ebp+8]` is read; `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `9319a0203b819d17b40500ce464165caf9cd307c96dbe6a92fb070f1faa3f407`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ec05.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32ec05.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json)

<!-- procedure-contracts: 0x32ec05 -->

## Observed contract

The body starts with the exception frame setup (`push 0x14`, `mov eax,0x112e29e`, `call 0xe53a29`, `__EH_prolog3_GS`) and zeroes a 0x20-byte local record at `[ebp-0x20]` through four `stosd` writes at `0x110ec16..0x110ec1b`. `0x110ec2b..0x110ec31` calls `0x110ee40` (322-byte helper) with `ecx=&[ebp-0x20]` and two stack arguments `1` and `ecx`; when it returns `al == 0` the body takes the report path: it stores the message pointer `0x11fc118` (`Could not open file to collect CRC`), the file literal `0x11fbfe4`, the timestamp `0x11be4b4`, the line id `0x39f` and a flag byte, and calls `0x110d6a8` (the record-shaped log sink).

On the success path `0x110ec77` allocates `0x10000` bytes with `operator new` (`0xe52e9b`) into `edi`, then loops: `0x110ec85..0x110ec9e` reads through `0x110dd2c`, writes through `0x110f240` (`push ebx, push 0x10000, push edi, ecx=&[ebp-0x20]`) and continues at `0x110eca6` while the returned size equals `0x10000` (`cmp eax,0x10000; je 0x110ec85`), so the loop exits on a short count. After the loop it reads once more through `0x110dd2c` at `0x110eca8` and frees the buffer exactly once through `0xe52ea4` (`free`) at `0x110ecb0`, then closes the stream record with `0x110f29f` twice and returns the accumulated `esi` through `call 0xe539d3` (the `__EH_epilog3` tail helper).

The supported reading is "read a whole file into 64 KiB chunks, accumulate a running value and return it; report through the shared sink when the file cannot be opened". Whether the accumulated value is a CRC is asserted by the message literal but not proved by this body alone.

## Call evidence

Eleven direct call sites: `0xe53a29`, `0x110ee40`, `0x110d6a8`, `0xe52e9b`, `0x110dd2c` (two sites), `0x110f240`, `0xe52ea4`, `0x110f29f` (two sites), `0xe539d3`. Two conditional branches, one terminal `ret`. One decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The accumulated quantity, the `0x110ee40` open contract, the meaning of the `1` and `ecx` arguments, and the record layout at `[ebp-0x20]` are not established. No runtime observation or GPU candidate supports these claims.
