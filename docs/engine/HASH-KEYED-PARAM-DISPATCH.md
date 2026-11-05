# Hash-keyed parameter dispatch into global settings: `0x102c45`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal, no printable string operand and no direct caller in the linear call sweep. It is
nevertheless one of the most regular shapes in the inventory: a binary decision tree over 32-bit
keys, 38 descriptor-driven cases, and a store into one of 32 global slots per case. This page
documents the measured structure, the exact counts, and what the bytes do not settle.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x102c45.txt` (381 lines).

## Contract

#### `0x102c45` — key dispatcher writing 32 global settings (1,833 bytes)

Inventory name `FUN_00ee2c45`; body SHA-256 `9057cda9e80526fcae587dcaca42c90a7b5f3ce805ddfcbaa068bce8f203e752`;
381 decoded instructions over 1,833 bytes; 52 direct calls, no indirect call site; no printable
string operand; no direct caller in the call sweep. The frame is `push ebp; mov ebp,esp; push ecx`
with a bare `ret`, so the single argument at `[ebp+8]` is caller-cleaned — the body never writes a
`this` pointer and uses `ECX` only as a compare scratch register.

**Key space (pinned).** Dispatch is a multi-level tree over the 32-bit argument: seven pivot levels
load a key with `mov ecx, <imm>` and compare `cmp eax, ecx`, then `ja`/`je`; 31 leaf levels compare
`cmp eax, <imm>` and `je`. The 38 keys are arbitrary 32-bit values (`0x9374a673`, `0x36582970`,
`0x1b155b59`, `0x53a5148b`, `0xcdf787d9`, `0xb716938a`, `0xe315be8d` are the pivots; the leaves
include `0x187ff3e2`, `0x1fd446ee`, `0x25505bf4`, `0x2fa0b230`, `0xf6199517`). No comparison uses a
string, and no key is derived in the body — the values are immediates.

**Case shapes (pinned).** Every leaf resolves a descriptor and then stores one value:

- **float case (25 stores).** `mov ecx, <descriptor>; call FUN_01113945`, result in `XMM0`, stored
  with `movss` at `0x102ce7`, `0x102d16`, `0x102d45`, `0x102e15`, `0x102e47?`, `0x102ee9`,
  `0x102f00?`, `0x102fd8`, `0x103003`, `0x103011`, `0x103077`, `0x10308e`, `0x103117`, `0x10314e`,
  `0x103165`, `0x10317c`, `0x103193`, `0x10328b`, `0x1032e0`, `0x103311`, `0x10331d` and the
  clamped variants noted below.
- **int and byte case (12 `mov` stores).** `call FUN_01113966`, result in `EAX`, stored as a dword
  (`0x102d79`, `0x102e2c`, `0x102e6a`, `0x102f70`, `0x103103`, `0x103277`, `0x1032cc`, `0x10335b`)
  or as one byte (`0x102db1`, `0x102f32`, `0x102fef`).
- **scaled-int case (12 sites).** The accessor's integer is converted with `cvtdq2ps`, multiplied by
  the value returned from `FUN_010f692f` (43 bytes: `call 0x10f6046`, then `cvtdq2pd`, `mulsd` by the
  double `0.5` at `0x11fd3a0` and `addsd` the double `1.0` at `0x11fd3e0`, i.e. a boolean mapped to
  `{0.5, 1.0}`), passed through the import slot `0x11337a0` (one float argument, float return), then
  truncated with `cvttss2si` and stored as a dword.

**Clamps (pinned values).** Five float constants are read from `.rdata` and their values are exact:
`0x11fd15c = 0.1`, `0x11fd27c = 1.0`, `0x11fd588 = 10.0`, `0x11fd5a8 = 15.0`, `0x11fd604 = 50.0`.
The clamped cases keep the larger of the read value and the floor (`comiss`/`ja` at `0x102d06`,
`0x102d35`, `0x102dcd`, `0x102f08`), add `0.1` before a ceiling test (`0x102d4d`, `0x102ded`), and one
path writes the immediate `0x42480000` — `50.0` — when the read value falls below the floor
(`0x102f19`).

**Descriptors (pinned count, open layout).** The 38 distinct descriptor addresses lie in `.data`
between `0x12473a4` and `0x12475f4`, one per key. Each begins with a pointer into `.text`
(`0x01195268` for the float-descriptor group, `0x01194a3c` for the int group), a 16-bit count and
another pointer. The two accessors are 33 bytes each and have the same shape: `call 0x111333c`,
test a byte from `call 0xdf6fb9` on `[ecx+4]`, load `[ecx+8]` when the test passes, then tail-jump —
`0x1114330` for the float reader and `0x111426b` for the integer reader. They are reported as
descriptor accessors, not as named APIs, because the descriptor layout is not decoded.

**Stores (pinned counts).** 37 store instructions write 32 distinct globals: 25 `movss` and 12
`mov`, spread over three blocks — 18 slots at `0x123d594`–`0x123d5f8`, 10 at
`0x123d600`–`0x123d65c`, and 4 at `0x126b350`–`0x126b35c`. Two slots are written twice
(`0x123d638` and `0x123d63c`, the clamp pair), which is why 37 stores cover 32 addresses.

**Exit (pinned).** Every case jumps to `0x103361`, which calls `FUN_00f7afbc` (270 bytes), then
`0x103366` calls `FUN_00f6a691` (226 bytes), and `0x10336d` returns. Both calls are unconditional,
so they are the body's shared epilogue, not per-case work.

## Limits

- The 38 keys are opaque 32-bit constants. Nothing in the body relates a key to a parameter name, and
  the descriptor records do not begin with a printable name, so the key-to-name mapping is not
  established by these bytes.
- The descriptor layout is only partially read here: a `.text` pointer, a 16-bit count and a second
  pointer are visible, but what the accessors load from `[ecx+8]` (or why `0x1114330`/`0x111426b`
  convert it) is not decoded. The case bodies are reported as float, int or scaled-int by the
  instruction they execute, not by the parameter's declared type.
- The import at `0x11337a0` is called with one float argument and returns through `ST0`; its import
  name is not resolved here, so the scaled-int cases are stated as "value × factor through the import,
  then truncation".
- No instruction references a `__FILE__` literal, so module binding never places this procedure, and
  the call sweep finds no direct caller: the entry is reached indirectly, which means the caller
  identity is outside this page's evidence. The block of globals it writes is therefore not attributed
  to a subsystem here.
- The 38-descriptor/38-key correspondence is a count agreement; the pairing between a specific key
  and a specific descriptor is compiler order, not a recovered semantic mapping.

Regenerate with `python tools/coverage_ledger.py`; verify with `python tools/verify_coverage.py`.
