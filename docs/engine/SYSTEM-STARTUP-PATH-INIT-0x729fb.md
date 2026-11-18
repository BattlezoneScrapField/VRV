# System startup/path initialization at `0x729fb`

`FUN_00e529fb`, RVA `0x729fb`, VA `0xe529fb`: 497 bytes, 142 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `b562081d9d100dabe122f491902a03aca25c8096fefb7b276ad8f58d8aa12a66`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x729fb.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x729fb.json).

<!-- procedure-contracts: 0x729fb -->

## Observed contract

Large stack frame `sub esp,0x31c` with stack cookie `[ebp-4]` from `[0x123c034]` checked via `__security_check_cookie` `0xe52e4c`. Orchestrates startup/path setup and logs to logger `0xb642054` (source `0x1190d44`, facility `0x1137e44`) via `FUN_0110d683`/`FUN_0110d6a8`:

- Calls `0xffdb9a`, zeroes local buffer `[ebp-0x318]`, and calls `FUN_00e528b5` (`0xe528b5`, profile/path selection). On failure (`al==0`) reports fatal-style messages via `FUN_0110f78a`/`FUN_0110f7af` (line `0x9a`, `0x1137ecc`) and exits through tail path.
- On success obtains working directory/path into `[ebp-0x318]` via `FUN_0110e906` (`0x110e906`); if it fails, logs warning (line `0xa0`, `0x1137ef4`) and copies fallback string `0x11fb340` into the buffer via `[0x1133958]`.
- Logs resolved path (line `0xa4`, `0x1137f2c`). Builds/derives related paths using `[0x11336f4]` into `[ebp-0x20c]/[ebp-0x214]` and calls `FUN_00e443d2` with `0x1137f44`, then `FUN_00e44594` with `(0, 0x1192cac, &path, &out_flag)`; initializes globals `0x1261fb8`, `0x12621c0`.
- Retrieves known folder path via `FUN_00e4424c` (`0x1135180`), and on success stores/processes with `FUN_00deaf2c` into `0x12621c0`/`0x11bd2c0`, copies to `0x1261fb8` via `[0x1133948]`, validates with `FUN_00e44275` and conditionally formats with `FUN_00e443d2`/`0x11354b0` when `word [0x12623c8] == 0`; releases handle with `[0x1133d1c]`.
- Performs further initialization/registration calls: `0xfeb477`/`0xfe9abe`, `0xedbc34`, `FUN_00e449ee`/`FUN_00e44949` with `0x1192cac`, method call on `0x14b854c` via `0xe52c31`, `0xedbba6`, and `0x111816b` with `0x11af01c`, then returns after cookie check.

## Limits and unknowns

- Contracts of many helpers/imports (`0xffdb9a`, `[0x11336f4]`, `[0x1133958]`, `[0x1133948]`, `[0x1133d1c]`, `FUN_00e4424c/75/d2/594/9ee/949`, `FUN_00deaf2c`, `0xfeb477`, `0xfe9abe`, `0xedbc34`, `0xe52c31`, `0xedbba6`, `0x111816b`) and globals are inferred only from call sites/arguments.
- Error-handling completeness and full lifecycle semantics of initialized globals/paths are not fully established.
- No runtime observation or GPU candidate supports these claims.
