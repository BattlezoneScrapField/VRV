> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c0c81`
> Historical page: `MENU-CONFIG-INIT-DISPATCHER-0x1c0c81.md`
> Historical page SHA-256: `e1ddadf6d1e1abc64ce0dbc69f594aaa66bb9987cf2be5bfb96bfa48f56e703d`
> Revision ticket: T-610

# MENU config init dispatcher at `0x1c0c81`

161 instructions in a 489-byte body (`FUN_00fa0c81`, RVA `0x1c0c81`, VA `0x00fa0c81`). No explicit arguments (uses globals). The body checks a global config pointer, conditionally initializes it via a multi-step parse, then dispatches to the shared formatter `0xfa0b30`. One inbound site: `0x1c78d8`. Seven callee sites (deduped): `0xe03dfb`, `0xfa0b30`, `0xe029d5`, `0xe3c553`, `0xe3c2f2`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `8fc19d418eb48808f68f4b3a3f01b22ba6ddcf66722e2cc153eefcb4c9156171`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c0c81.txt` (161 lines); census `evidence/deep/coverage/scout-T-112-0x1c0c81.json`.

<!-- procedure-contracts: 0x1c0c81 -->

## Contract

**Fast path.** `0xfa0c94`–`0xfa0ca2` tests `0x129a56c`; if non-zero, sets `al=1` and jumps to exit (returning 1 in `al`).

**Buffer clear.** `0xfa0ca7`–`0xfa0cb1` clears 8 dwords at `0x129a520` (32 bytes) via `rep stosd`.

**Config source check.** `0xfa0cb3`–`0xfa0cc5` reads `0x1263584`; if null, `eax=0`. Else reads `[eax+0x18]`. Compares against `0xa293faeb`; if equal, clears `al` and jumps to exit (returning 0).

**Localization parse.** `0xfa0cd3`–`0xfa0cf8` pushes `0x123d8c0`, `0x123d77c`, `[ebp-0x804]`, `0x123d960`, `0xb65cf10`, calls `0xe03dfb` (localization lookup). Then `0xfa0cf8`–`0xfa0d07` calls shared formatter `0xfa0b30` with the result.

**String normalization.** `0xfa0d08`–`0xfa0d8a`:
- `0xfa0d08`: calls `0xe029d5` on `0x16097b0` (mission-state array base).
- `0xfa0d13`–`0xfa0d27`: computes `strlen` of `0x123d940` into `ecx`, if `< 2` fills with `0x20` via `0x1133958` and `0x11a0588`.
- `0xfa0d45`–`0xfa0d5b`: computes `strlen` of `0x123d8e0` into `ecx`, calls `0xe3c553` (normalizer), clears `0x123d8f4`, if `ecx < 3` fills with `0x20` similarly.

**Character filter loop.** `0xfa0d81`–`0xfa0e1a`: sets up a jump table at `[ebp-0x818..-0x80c]` pointing to `0xfa170d`, `0xfa1549`, `0xfa14fc`. Iterates `0x123d8e0` string (loop at `0xfa0dae`–`0xfa0e1a`): for each char, allows `a-z` (`0x61`–`0x7a`), `|` (`0x7c`), `^` (`0x5e`), `[` (`0x5b`), `]` (`0x5d`), `{` (`0x7b`), `}` (`0x7d`), `-` (`0x2d`), digits `0-9` (`0x30`–`0x39`); others replaced with `_` (`0x5f`). Writes filtered result to `0x123d940`.

**Final init.** `0xfa0e1c`–`0xfa0e40`: calls `0xe3c2f2` with the jump table struct, stores result to `0x129a56c`. If null, calls `0xfa0b30` with marker `0xb65d128` (via stack setup), then retests `0x129a56c`. Sets `al` from non-zero test.

**Exit.** Standard cookie-checked epilogue at `0xfa0e58`–`0xfa0e69`, returning `al`.

## Acceptance

`python tools/research_batch.py --rva 0x1c0c81 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 161 instructions with 0 undecoded bytes. The one inbound site is the census `callers` list; all callee sites are the census `calls` list.

## What remains unknown

- The global `0x129a56c` acts as an initialized flag; its writers (other than this body) are not enumerated.
- The constant `0xa293faeb` compared at `0xfa0cca` is a magic value from `0x1263584+0x18`; its meaning is not established.
- The localization lookup `0xe03dfb` uses `0x123d8c0`, `0x123d77c`, `0x123d960`, `0xb65cf10`; their roles are not in this body.
- `0xfa0b30`, `0xe029d5`, `0xe3c553`, `0xe3c2f2` are callees outside this page; their contracts are not reproduced.
- The jump table at `[ebp-0x818]` points to `0xfa170d`, `0xfa1549`, `0xfa14fc` (other pages in this batch); the dispatcher logic at `0xe3c2f2` is outside this body.
- The character filter allows a specific set (`a-z`, `|^[]{} -`, `0-9`); whether this is a path-character whitelist is inferred, not proved.
- The globals `0x129a520`, `0x123d940`, `0x123d8e0`, `0x123d8f4`, `0x123d954`, `0x123d960`, `0x123d77c`, `0x123d8c0`, `0xb65cf10`, `0x16097b0` are read/written; their full semantics are outside this batch.
- No GPU candidate contributed to any claim here.