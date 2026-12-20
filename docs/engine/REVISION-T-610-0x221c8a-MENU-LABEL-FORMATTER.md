> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x221c8a`
> Historical page: `MENU-LABEL-FORMATTER-0x221c8a.md`
> Historical page SHA-256: `fa309837b4362cbc2b6c7b5bd232096de980fdf112c227ecf8165b7305d06ae8`
> Revision ticket: T-610

# MENU label formatter at `0x221c8a`

68 instructions in a 190-byte body (`FUN_01001c8a`, RVA `0x221c8a`, VA `0x01001c8a`). Thiscall: `ecx` = the formatter object (`esi`), `[ebp+8]` = the integer value (`edi`). Two inbound sites: `0x1dd09c` and `0x1dd195`, both in `FUN_00fbcdb9`. Six callee sites: the cookie setup `0x72e4c` (`__security_check_cookie`), the `sprintf` import pointer `[0x11338f4]`, the format helpers `0xdec1e0` and `0xdf21d8`, and the append `0xdf6338`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `a79491b5f05fb8f54ac8df239c93ed2f76ff4514aef7c73f9e28b3042437dc9c`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x221c8a.txt` (68 lines); census `evidence/deep/coverage/scout-t111-0x221c8a.json`.

<!-- procedure-contracts: 0x221c8a -->

## Contract

**Cookie and stack frame.** `0x221c8a`–`0x221c97` sets up the stack cookie and saves `ecx` and `edi`.

**Mode flag at `[esi+0x20]`.** `0x221ca1` tests `byte [esi+0x20]`. When it is non-zero the body formats `"%d"` (`0x11aa330`) into a local buffer `[ebp-0x44]` via `0xdec1e0` (the `sprintf` family), then appends to the object's string with `0xdf6338`. When the flag is zero, the body reads `[esi+0x1c]`: if it is zero it formats `",%d"` (`0x11be8d4`), otherwise it formats `"-%d,%d"` (`0x11be8dc`). In both branches the first argument is `edi` (the caller's value) and the second is the incremented counter `[esi+0x18]`.

**Counter logic.** `0x1001cd5`–`0x1001ce6` loads the counter at `[esi+0x18]`, computes `eax = counter + 1` and compares it with `edi`. When `eax == edi` the body writes `1` to `[esi+0x1c]` (the branch selector for the next call) and jumps to the epilogue without appending. Otherwise it proceeds to one of the two format strings.

**Append and return.** The `sprintf` call writes into `[ebp-0x44]`; the append helper `0xdf6338` is called with `ecx = esi`, the local buffer, and the length from the `sprintf` return. The epilogue clears `[esi+0x1c]`, stores `edi` as the new counter at `[esi+0x18]`, and returns via `0xe52e4c` (the cookie check) with a plain `ret 4`.

## Acceptance

`python tools/research_batch.py --rva 0x221c8a --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 68 instructions with 0 undecoded bytes. The two inbound sites are the census `callers` list and the six callee sites are the census `calls` list.

## What remains unknown

- `[esi+0x18]` is a counter, `[esi+0x1c]` is a branch selector, `[esi+0x20]` is a mode flag; no writer of any of these three fields is in this batch, so the initial state and the state machine are not established.
- The format strings `0x11aa330` (`%d`), `0x11be8d4` (`,%d`), `0x11be8dc` (`-%d,%d`) are printable; the labels "first", "continuation", "range" are inferences from the counter comparison, not proved.
- `0xdec1e0` is the `sprintf` import (the import pointer `[0x11338f4]` is passed as the third argument); the body uses it correctly but its return semantics are taken from the CRT spec, not from this procedure.
- `0xdf21d8` and `0xdf6338` are string append helpers in the same cluster; their contract is not re-proved here.
- No GPU candidate contributed to any claim here.