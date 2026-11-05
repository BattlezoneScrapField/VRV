# How commands and variables are registered and dispatched

[Reference home](../IFACE_REFERENCE.md) · [Catalogue](CATALOGUE.md)
· [Per-function reference](FUNCTIONS.md) · [Sources](SOURCES.md)

This page documents the layer the [catalogue](CATALOGUE.md) only counts: the
native functions that create console items, the item types they write, and the
dispatcher that turns a typed command name into a branch. Every address here is
an **absolute address in the rebased public 2.0.185 capture** (`b3f07e6c…`,
image base `0x00de0000`), the form the pseudocode prints. The catalogue's
`handler_rva` subtracts that base: handler `0x00e81d33` is RVA `0x000a1d33`.
**RE185** means a reviewed body in that capture; **inference** means a reading
no execution confirms.

## The item and its types

Registration fills one VarSys item. The type byte at `item + 0x1c` decides how
the console treats it, and the three argument helpers in this page read that
byte directly:

| Type | Meaning | Established by |
| ---: | --- | --- |
| 1 | string | `0x011181cb` accepts only type 1 |
| 2 | integer | `0x011181fc` reads it directly |
| 3 | float | `0x011181fc` accepts it and converts |
| 5 | command | `0x01113594` writes it |
| 6 | scope | `0x011134d4` requires it |

The item also carries flags at `+0x18`, a value at `+0xc`, and — for a scope — a
handler pointer at `payload + 0x28`.

## Registration functions

| Function | Shape | What it actually does |
| --- | --- | --- |
| `0x011134d4` | `RegisterScope(name, handler, flags)` | Resolves or creates the item, **fatal-checks** that its type is 6, writes `handler` at `payload+0x28`, stores `flags` in the scope and in the item. Failure calls the log with `core\utilsys\varsys.cpp:0x218` and the message `Attempt to register handler with an item that wasn't a scope`. |
| `0x01113594` | `RegisterCommand(name, flags)` | Creates the item, sets type 5 and `flags = inherited | flags | 1`. The forced bit 1 marks a command rather than a variable. |
| `0x011135c8` | `RegisterInteger(name, default, flags, storage)` | Sets type 2, writes `default` at `+0xc`, merges `flags`, and when `storage` is non-null calls `0x0111373a(name)` to bind the item to its backing variable. Returns the item. |
| `0x0111348d` | `value` | Hashes a pending name, looks the item up and calls `0x011142a6(hash, value)`. In the `iface` registrar it follows an integer with a larger number (2000→10000, 5→100, 5000→20000), consistent with a range or list bound; the same call also appears beside float tables, so the exact slot is **not established**. |

The three registrars share one creation path (`0x011131c6`), which is why every
registration site in the catalogue has the same call shape. A site that fails
the scope type check aborts the process rather than returning an error.

## Argument helpers

Handlers receive the command's CRC and fetch arguments by index:

| Function | Contract |
| --- | --- |
| `0x01117f20` | argument count; used as `if (1 < count)` before reading index 1 |
| `0x011181cb(index, &out)` | succeeds only when the item at `index` is a string; returns the string pointer |
| `0x011181fc(index, &out)` | integer (type 2) or float (type 3) converted to integer |
| `0x01117f78` | variant used by the large editors' handlers for numeric arguments |

An index is 1-based in the reviewed bodies: `(1, …)` reads the first argument
after the command name, and `(2, …)` the second.

## The dispatcher compares a folded CRC-32

A scope handler is called with the **CRC of the command name**, not with the
name text. The `ai` scope's handler `0x00e81d33` is a compact example: it
compares its argument against four constants and runs one block per match.

That hash is the same routine the ODF layer uses: `CalcCRC` delegates to
`0x0110dd81`, the case-folded MSB-first CRC-32 documented in
[ODF keys](../engine/ODF.md#keys-case-folded-crc-32). Hashing the catalogued
names reproduces the dispatcher's constants exactly:

| Constant | Name | Branch behaviour (**RE185**) |
| --- | --- | --- |
| `0x7aeb9d3c` | `ai.calccliffs` | calls `0x01052581(DAT_012faccc, DAT_012facd0)` |
| `0xd72fc4aa` | `ai.autopilot` | if not in multiplayer (`DAT_0129aa0e == 0`) sets `DAT_0186004c = 1` |
| `0xdeec2805` | `ai.setplan` | if not in multiplayer, reads a plan name (default null) and an integer (default 2) and calls `SetPlan` |
| `0xefe8c111` | `ai.addscrap` | if not in multiplayer, reads an amount (default 5) and a team index (default 1); adds to the team's scrap and clamps to the stored maximum |
| — | `ai.controltest` | registered, but its CRC `0x103a37f7` does not appear in this handler; no branch was attributed |

`ai.addscrap` shows the shape of a real per-command contract: two optional
arguments with defaults, a multiplayer guard, and a clamp. Every other scope,
handler and callee is listed in [the per-function reference](FUNCTIONS.md),
which carries one row per registered command and names the block it selects.

## What the registrations say about variables

The `iface` registrar `0x010f4f3f` shows the variable pattern end to end:

```text
RegisterScope("iface", 0x010f4bf0, 0)
RegisterScope("iface.dyndata", 0x010f4bf0, 2)
commands: fadein, fadeout, activate, deactivate, toggleactive,
          closedialog, listclasses, listcontrols, screenshot,
          setlocale, setnativeres
variables: drawiface 1, consolespeed 2000, consolelines 5,
           consolemsgtime 5000, shellresx 1, shellresy 1,
           shellexpandfont 1
```

Three of those variables are followed by `0x0111348d` with a larger value, so
their usable bound is visible at registration even though the slot's name is
not. Six of the eleven `iface.*` commands are documented in
[Console and VarSys](CONSOLE.md); the remaining five are now attributable to
the same dispatcher (`0x010f4bf0`).

## Limits

- **Coverage of bodies.** 35 distinct handler addresses serve the catalogue's
  1,424 items. The 447 command names use 28 of those addresses; 23 have a
  procedure in the recorded analysis and five do not (`not_in_procedure`:
  `0x11bf1c`, `0x120508`, `0x19387c`, `0x1c75e1`, `0x0ff731`). For those five,
  linear disassembly still finds the folded CRC of 126 names compared in the
  span, 25 more were found as `cmp` immediates inside their handler function's
  bytes, and 27 names have no compared key anywhere in `.text`. Two further
  addresses (`0x1b27dd`, `0x1b804d`) serve typed variables only and are also
  unanalysed.
  [The per-function reference](FUNCTIONS.md) reports that split handler by
  handler.
- **Dispatcher scope.** A command can be registered in one scope and executed
  through another (mission commands and dynamic names exist), so a missing
  branch in the family dispatcher is not proof the command does nothing.
- **Argument arity.** `flags | 1` and the presence of argument helpers show
  that arguments exist, not how many are accepted or whether extras are
  rejected.
- **State.** Every branch read here is static; multiplayer guards appear as a
  global test, but no runtime state was exercised.
- **One build.** Item offsets and helper addresses are public185-specific.
