# Wide working directory path helper at `0x32eb4a`

`FUN_0110eb4a`, RVA `0x32eb4a`, VA `0x0110eb4a`: 172 bytes, 55 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `dfaba9ad37ed96cb84f04b6a519074993eabd34c38d36aa28b70a0bc203eb976`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32eb4a.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t139-0x32eb4a.json).

<!-- procedure-contracts: 0x32eb4a -->

## Observed contract

Stack frame `sub esp,0x204`; stack cookie `[ebp-4]` from `[0x123c034]` checked via `__security_check_cookie` `0xe52e4c`. Receives `ecx` as destination pointer (saved in `esi`).

1. Zeroes 0x200 bytes of local buffer `[ebp-0x204]` via `memset` `0xe5458d` (`push 0x200; push 0; push eax`).
2. Calls `[0x1133720]` with `( &local_wide, 0x100 )` and saves result in `edi` (wide/UTF-16 buffer shape: 0x100 wide chars in 0x200 bytes).
3. Calls `[0x113394c]` with `(&local_wide)` to obtain a length/index in `eax`.
4. If `eax != 0`, loads `movzx ecx, word ptr [ebp + eax*2 - 0x206]` (last character) and if it is `'/'` (0x2f) or `'\'` (0x5c) computes `eax = eax*2 - 2` (byte offset of previous wide char) and, when `< 0x200`, stores a NUL wide char `word 0` at `[ebp + eax - 0x204]` (trailing separator trim). If the offset is `>= 0x200` (`jae`), calls `___report_rangecheckfailure` `0xe5351e`.
5. Copies the (possibly trimmed) wide string to `esi` via `[0x11338f8]` called as `(esi, 0x104, &local_wide, -1)` (`push -1; lea eax,[ebp-0x204]; push eax; push 0x104; push esi`).
6. Returns `al = (edi != 0)` (`setne al`).

Observed caller (census): `0x32cf3b` (`FUN_0110cef0`).

## Limits and unknowns

- Imports `[0x1133720]`, `[0x113394c]`, `[0x11338f8]` are not named here; contracts inferred only from argument shapes (wide current-directory/length/copy operations).
- Exact element-size/termination semantics of the copy (0x104 argument) relative to the 0x100-wide-char buffer are not fully proven beyond observed call form.
- No runtime observation or GPU candidate supports these claims.
