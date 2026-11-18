# System startup logging at `0x70f4e`

`FUN_00e50f4e`, RVA `0x70f4e`, VA `0xe50f4e`: 495 bytes, 153 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `00fbe513b7bde1f063a401070e3fca5d1e210644fb2045f845e9959f83ddb488`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x70f4e.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x70f4e.json).

<!-- procedure-contracts: 0x70f4e -->

## Observed contract

Large stack frame `sub esp,0x254` with stack cookie `[ebp-4]` from `[0x123c034]` checked via `__security_check_cookie` `0xe52e4c`. The body performs a sequence of environment/system queries and logs formatted lines through the logging helpers `FUN_0110d683` (`0x110d683`) and `FUN_0110d6a8` (`0x110d6a8`) targeting logger/object `0x1263550` with source `0x1185e58` and format/literal addresses:

- Calls `[0x113398c]` with `&[ebp-0x20c]` (user/profile info shape), logs `0x110fdc0` result with `"%s"`-like `0x1190f04` (tag args include line `0x272`, facility `0x113792c`).
- Converts/query chain `[0x113399c]` and `[0x1133990]` to produce a string in `[ebp-0x204]` (buffer 0x200), scans for NUL and trims trailing character (`mov byte ptr [ebp+ecx-0x205], bl`), logs with `0x1137cc4`.
- Calls `[0x11331b4]` for memory/status into `[ebp-0x230]` and logs values `[ebp-0x21c]`, `[ebp-0x218]` with `0x1137cd8`.
- Calls `0x110e391` / `0x110e39e` and logs results with format `0x1137770` (lines `0x284`/`0x285`).
- Calls `0x110e3ab` -> `0x110e049` -> `0x110e054` and logs with `0x1137cf4` (line `0x288`), then iterates `0x110e137` starting at index 0: for each non-zero result logs `"%s"` entry with `0x1190f04` (line `0x28e`) until `0x110e137(index)` returns zero.
- All log calls follow the pattern `push sev/flags; push 3; push line; push 0x113792c; push 0x1185e58; mov ecx,0x1263550; call FUN_0110d683; ... push fmt/args; push logger; call FUN_0110d6a8`.

## Limits and unknowns

- Exact contracts/names of imports `[0x113398c]`, `[0x113399c]`, `[0x1133990]`, `[0x11331b4]` and helpers `0x110fdc0`, `0x110e391`, `0x110e39e`, `0x110e3ab`, `0x110e049`, `0x110e054`, `0x110e137` are inferred only from call shapes and logged usage.
- Precise meaning of structure fields written to `[ebp-0x230]`/locals and the iteration source of `0x110e137` is not fully established.
- No runtime observation or GPU candidate supports these claims.
