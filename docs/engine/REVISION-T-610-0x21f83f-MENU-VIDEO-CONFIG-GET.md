> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x21f83f`
> Historical page: `MENU-VIDEO-CONFIG-GET-0x21f83f.md`
> Historical page SHA-256: `830e6eccf203270dd23477ff95ed61f5556ce0533f7b9f8f94d7e489763235e7`
> Revision ticket: T-610

# MENU video-config lazy accessor at `0x21f83f`

26 instructions in a 94-byte body (`FUN_00fff83f`, RVA `0x21f83f`, VA `0x00fff83f`). No parameters and no `ecx` use; returns the address of the video-settings singleton `0xb6db200`. 114 inbound sites, dominated by `FUN_010914a0` (7), `FUN_00fc7cdb` (7), `FUN_00ede9a9` (3), `FUN_00efe1f8` (1), and 2 in `FUN_00e4bf57`; the census lists `0x6c33a`, `0x6c39f`, `0x6c3b2`, `0x6c3cb`, `0x71202`, `0xfd81f`, `0xfda39`, `0xfe3b4`, `0xfe500`, `0xfe50e`, `0xfe9c5`, `0xfe9de`, `0xfe9f1`, `0xfedbf`, `0xff1be`, `0xffa1d`, `0xffa4e`, `0xffbc0`, `0xffbd4`, `0x100d46`, `0x101375`, `0x101434`, `0x101f79`, `0x118e11`, `0x118f75`, `0x11e2c2`, `0x11f112`, `0x11f122`, `0x11f15a`, `0x11f16b`, `0x11f7e1`, `0x11f853`, `0x123b17`, `0x123b3b`, `0x123b51`, `0x19b12c`, `0x19b284`, `0x19fffe`, `0x1a0060`, `0x1a623d`, `0x1a624f`, `0x1a62b4`, `0x1ac605`, `0x1ad007`, `0x1ad472`, `0x1ad5be`, `0x1adb6e`, `0x1adf19`, `0x1ae1b0`, `0x1ae67b`, `0x1afa4e`, `0x1afe87`, `0x1b0eec`, `0x1b3fb7`, `0x1b4118`, `0x1b42e4`, `0x1b4492`, `0x1b483a`, `0x1b5134`, `0x1b525f`, `0x1b538a`, `0x1b54b0`, `0x1d3b25`, `0x1d3b4b`, `0x1e65db`, `0x1e65e9`, `0x1e7ce5`, `0x1e7cf8`, `0x1e7d0d`, `0x1e7d1e`, `0x1e7d2f`, `0x209133`, `0x209a96`, `0x209b54`, `0x209b77`, `0x209c7f`, `0x20a237`, `0x20a25a`, `0x20ad97`, `0x210aaf`, `0x210ad8`, `0x217212`, `0x2174a4`, `0x21dbac`, `0x2233ba`, `0x223bff`, `0x277098`, `0x2770c1`, `0x277655`, `0x27767e`, `0x281862`, `0x2b1509`, `0x2b151a`, `0x2b152b`, `0x2b153c`, `0x2b154d`, `0x2b1563`, `0x2b157c`, `0x2b17d0`, `0x2b2270`, `0x2b2d73`, `0x2b349b`, `0x2b3622`, `0x2b4397`, `0x2b43a5`, `0x2c3cff`, `0x2c9164`, `0x2eb564`, `0x2f02ed`, `0x315422`, `0x315f5b`, `0x3160cd`. Six callee sites: the prologue/epilogue (`__EH_prolog3`/`__EH_epilog3`), `0xe53069`, `0x21ee19`, `0xe533c5` (`_atexit`), `0xe5301f`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `db9d6e69406c551a3ac37720d06efe227776367901261287586dd5de20aaeedf`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21f83f.txt` (26 lines); census `evidence/deep/coverage/scout-t111-0x21f83f.json`.

<!-- procedure-contracts: 0x21f83f -->

## Contract

**Fast path.** `0x21f84b` reads `fs:[0x2c]` (the thread-local storage array) into `eax`, then `ecx = [eax]`. `0x21f853` loads the guard dword `0xb6db1f8` and `0x21f858` compares it with `dword [ecx+4]`. When the guard is greater than the thread's TLS slot value the body returns `0xb6db200` immediately (`0x21f860`), so the common path is one TLS read, one compare and a return.

**Initialise once.** On the cold path `0x21f86b` pushes `0xb6db1f8` into `esi` and calls `0xe53069` (the TLS guard acquire), then `0x21f876` re-tests `dword [0xb6db1f8]` against `-1`. If it is not `-1` the body falls through to the same `0xb6db200` return at `0x21f860`; only a `-1` guard reaches the initialiser.

**Initialiser.** `0x21f880` clears `[ebp-4]`, calls `0x21ee19` (the `launch.ini` video-config loader, `0xffee19`), registers the destructor `0x1130b98` with `_atexit` at `0x21f88e` (`call 0xe533c5`), releases the TLS guard with `0xe5301f`, and jumps back to `0x21f860` to return `0xb6db200`.

**Return.** `eax = 0xb6db200` on every path; the epilogue is `0xe539be`.

## Acceptance

`python tools/research_batch.py --rva 0x21f83f --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 26 instructions with 0 undecoded bytes. The 114 inbound sites are the census `callers` list and the six callee sites are the census `calls` list.

## What remains unknown

- `0xe53069` / `0xe5301f` are classified as the TLS guard acquire/release pair from their arguments and position around the `-1` test; their bodies are not in this batch.
- `fs:[0x2c]` is read as the TLS array pointer and `[ecx+4]` as the guard's compare slot; this is the standard MSVC `__declspec(thread)` use, not proven from this body.
- The destructor registered by `_atexit` at `0x1130b98` is not documented here, so what teardown runs at exit is unknown.
- `0x21ee19` is the only initialiser call, so the singleton's content is defined entirely by that loader; a failure inside it is not distinguished here from success.
- No GPU candidate contributed to any claim here.