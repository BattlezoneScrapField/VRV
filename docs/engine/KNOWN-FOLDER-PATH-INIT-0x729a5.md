# Known folder path init at `0x729a5`

`FUN_00e529a5`, RVA `0x729a5`, VA `0xe529a5`: 86 bytes, 28 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `a87611c25067b7ff713979d6a95bde4d4551ce876162626376f54a87bad6d418`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x729a5.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x729a5.json).

<!-- procedure-contracts: 0x729a5 -->

## Observed contract

Stack cookie `[ebp-4]` from `[0x123c034]`, checked via `__security_check_cookie` `0xe52e4c`. Initializes local `[ebp-8] = 0`, then calls `SHGetKnownFolderPath`-shaped helper `0xe4424c` as `( &local, 0, 0x100, 0x1135180 )` (FOLDERID pointer/descriptor at `0x1135180`). On success (`test eax,eax; js` not taken) it calls `FUN_00deaf2c` (`0xdeaf2c`) with `(0x12621c0, 0x11bd2c0, [ebp-8])` (`add esp,0xc`), then unconditionally calls the indirect import at `[0x1133d1c]` with `[ebp-8]` (release/free shape) before returning.

Caller observed (census): `0x21ee9d` (`FUN_00ffee19`).

## Limits and unknowns

- Exact FOLDERID at `0x1135180` and contracts of `FUN_00e4424c` / `FUN_00deaf2c` / import `[0x1133d1c]` are identified only by call shape and addresses.
- Semantics of destination globals `0x12621c0` and format/source `0x11bd2c0` are not fully established.
- No runtime observation or GPU candidate supports these claims.
