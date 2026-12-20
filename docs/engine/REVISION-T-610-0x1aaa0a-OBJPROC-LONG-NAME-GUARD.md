> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1aaa0a`
> Historical page: `OBJPROC-LONG-NAME-GUARD-0x1aaa0a.md`
> Historical page SHA-256: `083fc329a06d95c444427cc722d8ce999eb2480477ae77833dbbb36b50a9689a`
> Revision ticket: T-610

# File open with a 60-character name guard at `0x1aaa0a`

A 447-byte body (133 instructions) with `ret 0xc`, one stack argument and `ECX`
as the object. It formats a path, opens it, and when the resulting name is
longer than 62 characters raises a warning dialog whose text is preserved in the
string census: `BZ2 cannot use file names over 60 characters. Try again?`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `5d8a30b7d8f9900e53313ed2c68287eb0f27b47377cfcd4f24429a6d019d06c6`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1aaa0a.txt` (133 lines), census at
`evidence/deep/coverage/scout-t100-0x1aaa0a.json`.

<!-- procedure-contracts: 0x1aaa0a -->

## Contract

#### RVA `0x1aaa0a` (VA `0xf8aa0a`) — format, open, warn on long names, retry

**Name buffers.** A 0x104-byte name is copied from `[0x1133948]` into the stack
buffer at `[ebp-0x424]`, which is also stored at `[object+0x1c]`; a second
buffer at `[ebp-0x21c]` goes to `[object+0x2c]`. `[object+0x30]` and
`[object+0xc]` receive `0x11aaf30` and `0x11aaf60`, and the stack argument is
kept at `[ebp-0xa28]`.

**Path format.** When word `0x12625d0` is non-zero, `[0x113396c]` appends it to
the buffer; otherwise `[0x113349c]` formats `0x11aafd0` and `0x11aafdc` with the
`0x1261fb8` value (`0xf8aa6e`–`0xf8aa9e`). `0xe44275(buf)` then normalises the
result, and `[object+0x3c] = 0x11aafec`, `[object+0x34] = 0xe` are set.

**Open.** The same `0x10f48b8(0,1)` / `0x10b6a20` / `0x1093e70` /
`0xf762c8`/`0xf7609b`/`0xf75f80` sequence as `0x1aa902` brackets
`[0x1133030]` with `object`, whose result is the handle in `edi`
(`0xf8aac0`–`0xf8aaf1`).

**Long-name guard.** With a non-null handle, `[0x113374c]` is called with seven
arguments (three 0x100-byte buffers, `[ebp-0x10]`, the name buffer and `3`).
When it returns zero, `[0x113394c]` with `name` measures the formatted name; a length
above `0x3e` (62) raises `0x110d435([0x13dc264], 0x11aaff4, 0x11aaffc, 0x2034)`
— the `Warning` / 60-character dialog literals — and a dialog result of `6`
loops back to the open, while any other result falls to the failure path
(`0xf8ab26`–`0xf8ab5f`).

**Result.** The closing bracket runs, a non-null handle copies the name back
through `[0x1133948]` and returns one; otherwise `[0x113302c]` is called and
zero returned (`0xf8ab8d`–`0xf8abb6`).

## What remains unknown

- The dialog's button mapping is inferred from the `6` comparison only.
- `[0x113374c]`, `[0x113394c]`, `[0x113396c]` and `[0x1133030]` are unnamed
  import slots; their exact API is not proven.
- The literals `0x11aaf30`, `0x11aafd0`, `0x11aafdc`, `0x11aaff4`, `0x11aaffc`
  are data addresses; only the two census strings are readable in this batch.
- The object's class and the `[object+0x34] = 0xe` field are not established.
