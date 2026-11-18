# Time query helper at `0x32dbba`

`FUN_0110dbba`, RVA `0x32dbba`, VA `0x0110dbba`: 47 bytes, 19 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `266eb240df1d9cb0209ff114c5741835806638fa4d3a1839b767fe0af813759b`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32dbba.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t139-0x32dbba.json).

<!-- procedure-contracts: 0x32dbba -->

## Observed contract

Stack frame allocates 8 bytes (`push ecx; push ecx`), installs stack cookie from `[0x123c034]` (`xor eax,ebp; mov [ebp-4],eax`). It calls the indirect import at `[0x1133850]` with arguments `( &local8, 0, 0 )` (`push 0; lea eax,[ebp-8]; push 0; push eax; call [0x1133850]`), cleans 0xc bytes of arguments (`add esp,0xc`), loads `eax = dword [ebp-8]`, validates cookie via `__security_check_cookie` `0xe52e4c`, and returns with that value in `eax`.

Observed callers (census): `0xfc82f` (`FUN_00edc76a`), `0x1d1801` (`FUN_00fb17ad`).

## Limits and unknowns

- The import at `[0x1133850]` is not named here; the call shape `(out, 0, 0)` is consistent with a time/tick query but the exact API and units of the returned `dword` are not proven statically.
- No runtime observation or GPU candidate supports these claims.
