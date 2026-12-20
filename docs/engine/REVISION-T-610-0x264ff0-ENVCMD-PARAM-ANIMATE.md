> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x264ff0`
> Historical page: `ENVCMD-PARAM-ANIMATE-0x264ff0.md`
> Historical page SHA-256: `079f349dc840cb4f76e7e801d30567aa7998d6201a8b5e0f56365070677ab575`
> Revision ticket: T-610

# Environment command parameter animation at `0x264ff0`

The last T-97 member and the one that ties the batch together: a four-state
per-frame machine that integrates a rate against the frame delta, interpolates the
fifteen values the `0x265670`/`0x265780` pair exchange, clamps them into `[0, 2π]`,
and pushes two derived outputs into `0x63551e0` and `[0x12fa7b8] + 0x18`. On
completion of state 0 it calls the **capture** member `0x265670` and then re-enters
**itself** once. The implicit argument is a pointer to the frame delta in `ecx`
(`[ecx]` is read as a float at `0x1045065`, `0x10450a4`, `0x104534f` and
`0x1045627`); the body takes no stack arguments and its `ret` pops nothing.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4a488ef3d9d641b31e1e4a3fc0d6ab787fd5f4718c9abf8b2fe81bccc065475f`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x264ff0.txt` (322 lines), census at
`evidence/deep/coverage/scout-t97-0x264ff0.json`.

<!-- procedure-contracts: 0x264ff0 -->

## Contract

#### RVA `0x264ff0` (VA `0x1044ff0`) — parameter animator state machine

**Frame and gates.** `0x1044ff3` reserves `0x38` bytes and `0x1044ff6` sets up the
stack cookie from `0x123c034`, checked at `0x1045667`. Two early gates jump to the
fallback at `0x1045654`: byte `[0x6355248]` must be non-zero (`0x1045000`) and byte
`[[0x12a2ec0] + 0x20bd]` must be non-zero (`0x1045012`).

**State dispatch.** `0x104501f` loads dword `[0x12fa708]` and walks a
subtract-and-compare chain with `edx = 0`:

| state | entry | meaning measured |
|---|---|---|
| 0 | `0x104560b` | idle; waits on `[0x6355220]` then completes into capture |
| 1 | `0x1045344` | integrates `0x12fa704` against `[0x6355230]`, then sets state 3 |
| 2 | `0x1045099` | integrates `0x12fa700` against `[0x6355230]`; completes to state 0 |
| 3 | `0x1045045` | waits on `0x635521c`, integrates `0x12fa700`, then sets state 2 |
| ≥4 | — | falls through to the cookie check |

**State 3.** `0x1045045` exits when `[0x635521c]` is not zero (the
`lahf`/`test ah, 0x44`/`jnp` idiom is an unordered-or-equal test against zero).
Otherwise `subss` subtracts the delta from `0x12fa700` and stores it back; if the
result is still non-negative the body exits, and only when it went negative does it
reset `0x12fa700` to `[0x6355230]` and set state 2 (`0x104508a`).

**State 2, the interpolator.** `0x1045099`..`0x10450f9` computes:

- `t = [0x12fa700] − delta`, stored back to `0x12fa700` (`0x10450c4`).
- `p = max(t, 0) / [0x6355230]`, spilled to `[ebp − 0x34]` and `[ebp − 0x38]`
  (`0x10450cc`..`0x10450dd`).
- `w = 2π − p` (`xmm5`, `0x10450d4`), where `2π` is the constant at `0x11fd27c`.
- `xmm2 = (2π − [0x6355234]) × w + [0x6355234]`.
- `xmm6 = w × [0x11fd580] + 2π`.

When `t` is negative (`jbe` not taken at `0x10450fd`) the body takes the reset
branch: `p` becomes 0, `w` becomes `2π`, `xmm2` becomes `2π`, `xmm6` becomes `2π`,
`0x12fa704` is loaded from `0x6355220`, byte `0x12fa70c` is cleared, and state is
set to **0**.

**Shared fifteen-slot block.** Gated on `[0x6355244] != 0` (`0x104513c`, again the
unordered-or-equal idiom; failing it jumps to `0x104532f`). Fifteen destinations,
each written as `clamp(source × w + offset, 0, 2π)` with `maxss` against zero and
`minss` against `2π`:

| group | sources | destinations |
|---|---|---|
| A | `0x12fa780`, `0x12fa784`, `0x12fa788` | `0x629f5c4`, `0x629f5c8`, `0x629f5cc` |
| B | `0x12fa710`, `0x12fa720`, `0x12fa730` | `0x629f5ec`, `0x629f730`, `0x629f874` |
| C | `0x12fa714`, `0x12fa724`, `0x12fa734` | `0x629f5f0`, `0x629f734`, `0x629f878` |
| D | `0x12fa718`, `0x12fa728`, `0x12fa738` | `0x629f5f4`, `0x629f738`, `0x629f87c` |
| E | `0x12fa750`, `0x12fa754`, `0x12fa758` | `0x629f5e4`, `0x629f728`, `0x629f86c` |

The offsets are `xmm1 = [0x6355238] × q`, `xmm2 = [0x635523c] × q` and
`xmm3 = [0x6355240] × p`, applied by group (A and E-1 to `xmm1`, and so on), and
`q` is `xmm3` in state 2 and `xmm4` (the progress) in state 1. These are exactly
the destinations `0x265780` copies back and `0x265670` copies in, so the animator
is the body that *produces* the values the handshake pair exchanges.

**Outputs.** Both states converge at `0x104532f` / `0x10455da`:
`xmm0 = float([0x12fa7ac]) × [ebp − 0x38]`, converted by `cvttss2si` and stored to
`0x63551e0` (`0x10455f6`); and `xmm0 = [0x12fa7b0] × xmm6`, stored at
`[[0x12fa7b8] + 0x18]` (`0x1045604`). The receiver field is written without a null
check, which the entry gates make acceptable only because `0x6355248` is set by the
loader that also allocates the receiver.

**State 1.** `0x1045344` mirrors state 2 with `0x12fa704` as the accumulator and
`max([0x6355230], eps)` as the divisor (`0x104535b`). On going negative it sets
`0x12fa700 = [0x635521c]` and state **3** (`0x10453d2`), so 1 → 3 → 2 → 0 is the
whole cycle.

**State 0 and the self-call.** `0x104560b` exits when `[0x6355220]` is zero.
Otherwise it subtracts the delta from `0x12fa704` and, once that is negative,
calls `0x1045670` — the capture member `0x265670` — then two calls on a local at
`[ebp − 0x30]` (`0x10bec60` with `ecx` as its address, `0x10beb30` with
`xmm1 = 0`), and finally `0x104564d call 0x1044ff0`, a **direct self-call**.

The self-call is bounded. Capture's tail sets `[0x12fa708] = 1` (`0x1045769`), so
the re-entry dispatches to state 1, and state 1 sets state 3 while state 3 only
sets state 2 — neither re-enters, and state 0 is not reachable again in that chain.
The recursion therefore has depth one by construction, not by a guard.

**Fallback.** `0x1045654` reads `[0x12fa708]`; when it is non-zero the body calls
`0x1045780` — the commit member `0x265780` — before the cookie check. That path
runs when either entry gate failed, so a disabled subsystem still flushes a pending
commit.

## What remains unknown

- The constants at `0x11fd27c`, `0x11fd0a0`, `0x11fd580`, `0x11fd1d4` and
  `0x11fd194` are read but not named; `0x11fd27c` behaves as `2π` (it is used as the
  wrap limit and as the `minss` bound) but that is inferred from its role.
- `0x12a2ec0` (with the byte at `+0x20bd`) and the fields `[0x635521c]`,
  `[0x6355220]`, `[0x6355230]`, `[0x6355234]`, `[0x6355238]`, `[0x635523c]`,
  `[0x6355240]` and `[0x6355244]` are measured as gates, rates and weights; which
  visual or gameplay quantity each represents is not established.
- `0x10bec60` and `0x10beb30` are not documented; they receive a stack local and a
  zeroed `xmm1`.
- The units of the delta at `[ecx]`, and whether the animator is called once per
  frame, are not established by this body alone.
- No gameplay effect is claimed.
