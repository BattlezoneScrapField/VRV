# Working directory path helper at `0x32e906`

`FUN_0110e906`, RVA `0x32e906`, VA `0x0110e906`: 161 bytes, 57 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `d2a8f28fe0f0e637b3bf67bb0eab27e71bdba8ec2bc75fd2ac6ec68fc19b3d1a`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32e906.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t139-0x32e906.json).

<!-- procedure-contracts: 0x32e906 -->

## Observed contract

Stack frame `sub esp,0x104`; stack cookie `[ebp-4]` from `[0x123c034]` checked via `__security_check_cookie` `0xe52e4c`. Takes one argument `[ebp+8]` (output buffer pointer, in `esi`).

1. Zeroes a 0x100-byte local buffer `[ebp-0x104]` via `memset` `0xe5458d` (`push 0x100; push 0; lea eax,[ebp-0x104]; push eax`).
2. Calls `[0x11338e0]` with `( &local, 0x100 )` and stores result in `edi` (argument/return shape consistent with `GetCurrentDirectoryA(0x100, buf)`).
3. Computes string length of the local buffer with a scan loop; if non-empty, inspects the last character: if it is `'/'` (0x2f) or `'\'` (0x5c) it decrements the index and, when `index < 0x100`, NUL-terminates at that position (trailing separator trim). If the decremented index is `>= 0x100` (`jae`), calls `___report_rangecheckfailure` `0xe5351e`.
4. Copies the (possibly trimmed) local path into the caller buffer via `[0x1133958]` called as `(esi, 0x101, &local, -1)` (`push -1; lea eax,[ebp-0x104]; push eax; push 0x101; push esi; call [0x1133958]`).
5. Returns `al = (edi != 0)` (`setne al`) indicating whether the directory query result was non-zero.

Observed caller (census): `0x72a32` (`FUN_00e529fb`).

## Limits and unknowns

- Imports `[0x11338e0]` and `[0x1133958]` are not named here; contracts inferred only from argument shapes (current-directory query, bounded string copy).
- The exact failure semantics beyond the returned boolean and range-check path are not established.
- No runtime observation or GPU candidate supports these claims.
