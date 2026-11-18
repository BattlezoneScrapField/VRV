# Startup/cleanup routine at `0x32ce35`

`FUN_0110ce35`, RVA `0x32ce35`, VA `0x0110ce35`: 187 bytes, 44 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `66fb3d74114cf54a1c8743a74e745a15d6e6f26c37868942b425a35bc96d5c31`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ce35.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t139-0x32ce35.json).

<!-- procedure-contracts: 0x32ce35 -->

## Observed contract

Stack frame `sub esp,0x120`; stack cookie `[ebp-4]` from `[0x123c034]` checked via `__security_check_cookie` `0xe52e4c`. The body:

1. Calls `[0x11331ac]` with `(0, &buf, 0x104)` to fill a 260-byte local buffer at `[ebp-0x108]` (argument shape consistent with `GetModuleFileNameA(NULL, buf, 260)`).
2. Constructs a local object at `[ebp-0x120]` via `lea ecx,[ebp-0x120]; push &buf; call 0xdf6406` (`FUN_00df6406`).
3. If `byte [0xb6ce2d7] != 0`: calls `[0x11330f4]` with `dword [0xb64206c]` (FlushFileBuffers-like handle argument), calls `0x110f29f` (`FUN_0110f29f`) with `ecx=0xb64206c`, then calls `[0x113375c]` with `(0xb6d2588, 0xb6d2380)` (two global buffer/object pointers).
4. If `byte [0xb6d31a0] != 0`: calls `[0x113367c]` with `-1` (WaitForSingleObject/infinite-timeout shape), stores `0xffffffff` into `[0x1246524]` (`or dword ptr [0x1246524], 0xffffffff`), calls `[0x1133558]` with `[0x1494a54]`, and calls `[0x11335b4]` with `(0x11fbbf8, [0x1494c7c])`.
5. Calls `0xe3a7d4` (`FUN_00e3a7d4`), then destructs/cleans the local object via `lea ecx,[ebp-0x120]; call 0xdf20ed` (`FUN_00df20ed`), validates cookie, and returns.

Caller observed in census: `0x711d7` (`FUN_00e511cd`).

## Limits and unknowns

- Indirect imports `[0x11331ac]`, `[0x11330f4]`, `[0x113375c]`, `[0x113367c]`, `[0x1133558]`, `[0x11335b4]` and callees `FUN_00df6406`, `FUN_0110f29f`, `FUN_00e3a7d4`, `FUN_00df20ed` are identified here only by call shape/address/name from capture evidence, not by full external contracts.
- Semantics of flags `0xb6ce2d7`, `0xb6d31a0` and globals `0xb64206c`, `0xb64206c` object state, `0xb6d2588`/`0xb6d2380`, `0x1246524`, `0x1494a54`, `0x1494c7c`, `0x11fbbf8` are not fully established.
- No runtime observation or GPU candidate supports these claims.
