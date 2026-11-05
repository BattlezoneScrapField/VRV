# The player manager: join screening, roster slots, migration switch and stats files

Ten complete recorded bodies in `playermgr.cpp` — **5,686 bytes** — cover the
file's remaining uncited surface: screening a join request, inserting or
updating a roster row, clearing a slot two different ways, removing a row and
closing the gap, recording a migration target, finishing a server migration,
re-pointing the local/server input index and opening and closing the
game-stats file. Nothing here was executed.

<!-- procedure-contracts: 0x1dda27 0x1df192 0x1de434 0x1de322 0x1df4dd 0x1dfa78 0x1dea82 0x1df3f8 0x1dd6b6 0x1dd833 -->

Evidence: `_BZ_REA/evidence/deep/network/playermgr-contracts.json`, generated
by `_BZ_REA/tools/network_playermgr.py` and verified by
`_BZ_REA/tools/verify_network_playermgr.py`. Each entry retains its exact
inventory span, bytes, SHA-256, every decoded instruction, direct calls and
string operands. This is file-backed Capstone extraction, **not REA Evidence**
and not a runtime trace. Capture SHA-256:
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Addresses are RVAs; explicit VAs name globals in the
[public185 carrier](BINARY-CARRIERS.md). Labels describe bounded behavior.

Read [the network model](NETWORK.md) for the session vocabulary,
[the player packet contracts](NETWORK-PLAYERS.md) for how rows arrive,
[the session-end contracts](NETWORK-LIFECYCLE.md) for the teardown that reuses
two of these type ids, and [the control contracts](NETWORK-CONTROL.md) for the
same `-990` sentinel.

## The roster these bodies edit

A roster is a fixed table: base `U32(VA 0x129aa54)`, count `VA 0x129aa58`, row
stride **`0xf70`** (3,952) bytes and **16** slots — the bodies refuse slot
indices at `0x10` and treat `0xf` as the last one. 16 × 0xf70 is 63,232 bytes of
row storage, and the two buffer arrays below are indexed the same way.

| Field | Measured use in these bodies |
| --- | --- |
| row `+0x00` | dword key compared against a joiner's id; cleared to `-1` only by the full slot clear |
| row `+0x04` | signed slot/turn dword written with the `0xfffffc22` sentinel on removal and clear |
| row `+0x08` | second sentinel dword, written with `0xfffffc22` on clear |
| row `+0x10` | length byte recomputed after a name copy |
| row `+0x11` | role byte compared against the migration target byte and set to `0xfd` on a full clear |
| row `+0x12` | byte argument written by insert and update |
| row `+0x14` | name storage; the copy limit is `0x21` (33) bytes |
| row `+0x2a`, `+0x2b`, `+0x2f` | bytes/dword set for the migration target and the peers that are not it |
| row `+0x40` | dword written with tick `+ 0x3a98` (15,000) on insert |
| row `+0x44` | byte left at 1 by the full clear |
| row `+0x45` | byte cleared by both clears and tested before the post-removal call |
| row `+0x46` | byte zeroed on insert |
| row `+0x48`, `+0x4c` | word and signed dword used as migration inputs elsewhere |
| row `+0x50`, `+0x54`, `+0x58`, `+0x60`, `+0x74`, `+0x78`, `+0x7c` | zeroed by both clears |
| row `+0x64`, `+0x68`, `+0x6c` | signed dwords written with `-1` by both clears |
| row `+0x80`, `+0x84` | dwords written with the `0xfffffc22` sentinel by both clears |
| row `+0x88` | 16-byte copy destination on insert, and an operand of helper `0x24fc0` during screening |
| row `+0x98` | 10 bytes copied from `VA 0x1257040`..`VA 0x1257048` on a full clear; a 16-byte copy on removal |
| row `+0xa8` | destination of a `0x15`-byte copy during insert |
| row `+0xb68` | signed index written with `-1` by both clears |
| row `+0xb6c` | `0x400`-byte buffer cleared by both clears and by `apply_server_migration` |
| row `+0x210`, `+0x214` | dwords zeroed by both clears |
| row `+0x218` | dword written with `0xfffffc22` on a full clear, and with the upstream slot on migration |
| row `+0x21c` | byte cleared on removal and by `apply_server_migration` |
| row `+0x220` | base of a `0x948`-byte region cleared by both clears |
| joiner `+0x18` | version dword compared with `0x1113f2` |
| joiner `+0x1c` | password dword compared with `VA 0x12a2210` |
| joiner `+0x24` | pointer handed to helper `0x24fc0` during the duplicate scan |
| joiner `+0x4a` | name length byte, clamped to `0x1f` (31) |
| joiner `+0x4b` | name source for the screening copy |

Two per-index buffer arrays share the roster's indexing: base `0x160db90` and
base `0x1612b98`, stride **`0xa010`** (40,976) bytes each. The two bases are
exactly **`0x5008`** (20,488) apart — half a row — so each 0xa010 row is two
0x5008 halves. Slot 15's headers sit at `0x16a3c80` and `0x16a8c88`, which is
15 × 0xa010 past each base.

State outside the rows: local slot `VA 0x123da00`, upstream slot `VA 0x123d9fc`,
the key looked up on a switch `VA 0x123d9f4`, the local role byte
`VA 0x123db2e`, server mode `VA 0x129aa0d`, the roster-dirty byte
`VA 0x129a9fc`, the lockdown byte `VA 0x129a9fd`, the pending migration pair
`VA 0x123dc44`/`VA 0x123dc48` (sentinel **`0xfffffc22`**, -990), the target
role byte `VA 0x12a1a56`, session state `VA 0x12a219c`, the lobby object
`VA 0x12a21a0`, and the stats handle `VA 0x12a1a78`. Every log line these
bodies emit goes through the record at `VA 0xb642054` — file pointer `+4`,
line `+8`, severity `+0x10`, flag `+0x15` — and logger `0x32d6a8`.

## Screening a join request

### `0x1dda27` — screen_join_request (1,011 bytes)

ECX is the joiner record, EDX the connection. The body copies the name: it
reads the length byte at `+0x4a`, clamps it to `0x1f` (31), and copies from
`+0x4b` into a 0x28-byte stack buffer through the import at `VA 0x1133958`.
The address string for every message comes from helper `0x2924d2` called with
`1`.

The gates run in a fixed order, and each failure sets the reason byte kept in
`bl` and logs its own `Blocking joiner '%s' at %s, <reason>` line:

1. **password** — `VA 0x12a2210` must equal the joiner dword at `+0x1c`, else
   reason **1** and `Blocking joiner '%s' at %s, bad password` (line 0x3a1).
2. **version** — the joiner dword at `+0x18` must equal `0x1113f2`, and the
   import at `VA 0x113390c` must return 0 for a four-character compare of
   `+8` against `2.0.185`; otherwise reason **2** and
   `Blocking joiner '%s' at %s, wrong version` (line 0x3aa).
3. **capacity** — `VA 0x129aa58` must be below `VA 0x123d9e0`; otherwise
   reason **3** and `Blocking joiner '%s' at %s, session full` (line 0x3b2).
4. **lockdown** — taken when `VA 0x129a9fd` is nonzero **or** when
   `VA 0x123dc48` is not the `-990` sentinel, i.e. a migration is already
   pending; reason **4** and `Blocking joiner '%s' at %s, lockdown`
   (line 0x3be).
5. **name suffix** — the copy must not end with `--Joiner`, `-Joiner` or
   `---Joiner`; otherwise reason **6** and `Join Denied due to a bad name %s`
   (line 0x3c7).

Only then does it scan the roster: a row whose first dword equals the joiner's
dword at `+4` logs `Join Denied due to dpid desired is already in the game
%d-%s` (line 0x3d5), and a row for which helper `0x24fc0` — called with
`row+0x88` and the pointer at joiner `+0x24` — returns true logs
`Join Denied due to player with ID is already in the game %d-%s`
(line 0x3db). Both are reason **6**. A passing joiner returns `1`.

The answer is a nine-byte record built on the stack: byte 0 is `0x86`, the word
at +1 is 0, byte 3 is `0x8b`, the dword at +4 is the joiner's id and byte 8 is
the reason byte. Helper `0x1d8bb7` hashes it, `0x1e4184` is called with
length **9**, and `0x1e383f` pushes the result to the lobby object
`VA 0x12a21a0`.

## Editing the roster

### `0x1df192` — insert_or_update_player (523 bytes)

ECX is a key, DL the role byte; the stack carries a flag, a pointer to the
16 bytes copied with four `movsd`, an optional name pointer and an existing
index (or a negative one for a new row). The body sets `VA 0x129a9fc` to 1,
and when ECX equals `VA 0x123d9f4` it first calls `0x1551ab` with the flag.

With a negative index it scans for a row whose first dword already equals ECX
and, if found, takes the update path below. Otherwise it refuses when the count
has reached **`0x10`** (16 rows are the whole table), calls `0x1de434` to clear
slot `count`, increments `VA 0x129aa58`, and writes `tick + 0x3a98` (15,000)
into the new row at `+0x40`.

The name is copied when its pointer is present — limit `0x21` (33) bytes into
`row+0x14` through the import at `VA 0x1133958` — after which the body walks to
the terminator and stores the length at `row+0x10`. It then writes the low byte
of the flag to `+0x12`, the key to `+0x00`, the role byte to `+0x11`, zeroes
`+0x46` and copies the 16 bytes to `+0x88`. `0x1d32ae` is called as
`set_player_state(row, 1, file, 0x370)` — state **1**, source line 0x370 (880)
— or with **5** instead of 1 when `VA 0x129aa10` is set.

When server mode is off and the role byte equals `VA 0x123db2e`, the body also
copies three fields out of the object at `VA 0x12a21a0` (offsets `+0x5f8`,
`+0x5fc`, `+0x600`) into `row+0x98`, makes the virtual call at `[eax+0xd8]`,
and copies through `0x2924d2` into `row+0xa8` with limit `0x15` (21).

The update path writes `+0x12` and `+0x11` only, and copies the name only when
`row+0x10` is still zero. Both paths end at `0x1df3f8`.

### `0x1de434` — clear_player_slot (445 bytes)

ECX is the slot index. The body derives `index * 0xa010` for the two buffer
arrays and `index * 0xf70` for the row, zeroes the four header dwords at
`0x160db90`, `0x160db94`, `0x1612b98` and `0x1612b9c`, writes `-1` into the
row's first dword and calls `0x1daf48` on the manager `VA 0x12a1a50`.

It then writes the **`0xfffffc22`** sentinel to `+0x04` and `+0x08`, calls
`0x1d32ae` as `set_player_state(row, 0, file, 0x100)` — state **0**, source
line 0x100 (256) — and sets the role word at `+0x11` to `0xfd`. What follows is
a full field sweep: `memset(row+0x220, 0, 0x948)`, index `+0xb68` = -1, the
33 name bytes at `+0x14` zeroed with `rep stosd` plus one `stosb`, the 10 bytes
at `+0x98`..`+0xa1` reloaded from `VA 0x1257040`, two sub-object inits at
`row+0x00` and `row+0x108` through `0x1c6c33`, `+0x44` = 1,
`memset(row+0x150, 0, 0x80)`, `-1` into `+0x64`/`+0x68`/`+0x6c`, zeros at
`+0x50`/`+0x54`/`+0x58`/`+0x60`/`+0x74`/`+0x35`/`+0x38`/`+0x46`, the
`0xfffffc22` sentinel at `+0x80` and `+0x84`, `memset(row+0xb6c, 0, 0x400)`,
and zeros at `+0x45`, `+0x78`, `+0x7c`, `+0xc0`, `+0x210`, `+0x214`, `+0x21c`,
the word at `+0x3b` and `+0x218` = `0xfffffc22`.

### `0x1de322` — clear_player_slot_fields (274 bytes)

The lighter clear. ECX is the slot index; it zeroes the same four buffer
headers at `0x160db90`/`0x1612b98`, calls `0x1daf48`, writes the
**`0xfffffc22`** sentinel to `+0x04` and `+0x08`, and calls `0x1d32ae` as
`set_player_state(row, 1, file, 0x14d)` — state **1**, source line 0x14d (333).

It shares the field sweep with `0x1de434` — `0x948` bytes at `+0x220`, index
`+0xb68` = -1, `-1` at `+0x4c`, zeros at `+0x50`/`+0x54`/`+0x58`/`+0x60`/
`+0x74`/`+0x46`/`+0x38`/``+0x35`, the sentinel at `+0x80` and `+0x84`,
`memset(row+0x150, 0, 0x80)`, `memset(row+0xb6c, 0, 0x400)` and zeros at
`+0x45`, `+0x78`, `+0x7c`, `+0xc0` — but it never touches the row's first
dword, the name, the role byte at `+0x11`, `+0x44` or the two sub-objects. The
row keeps its identity and only its transient state is dropped. None of the ten
bodies calls it directly.

### `0x1df4dd` — remove_player_from_roster (796 bytes)

ECX is the slot to remove. The body opens with `0xa034` (41,012) bytes of
stack — `mov eax, 0xa034` followed by `__alloca_probe` — sets
`VA 0x129a9fc` to 1, and refuses an index that is negative or not below
`VA 0x129aa58`.

It saves the row's role byte at `+0x11`, then walks every row calling
`0x1c6cd8` twice per row (arrays at `row+0xc4` and `row+0x108`) with that
saved role byte, calls `0x1bd88`, and — when server mode is off or `+0x3b` is
set — `0x1de242`. The row's 16 bytes at `+0x98` are copied to the lobby object,
`row+0x04` is written with **`0xfffffc22`**, the name and index are logged
(line 0x2f0), and `0x1cbb2e` runs.

Closing the gap is then explicit: the row is staged in a `0xf84`-byte stack
buffer, rows above it are copied down with `0x27a9b` while the index is below
`0xf`, and the vacated row 15 is passed to `0x1de434`. The two buffer arrays are
shifted the same way with `0x1bc6bb` between neighbours up to `0x16a3c80` and
`0x16a8c88`, and their row-15 headers at `0x16a3c80`/`0x16a3c84`/
`0x16a8c88`/`0x16a8c8c` are zeroed. Finally the count at `VA 0x129aa58` is
decremented, `0x1ea976` and `0x1df3f8` run, and — when tracing and diagnostics
are on — `0x1dcdb9` is called with source line 0x2f0 (752).

The tail is conditional: unless `VA 0x129aa10` is set, it requires a
nonnegative local slot, session state **5** and a set byte `+0x45`, and then
calls `0x1dfdfd7` with the saved role byte and the row's `+0x12` byte, followed
by `0x1f816`.

## The migration switch

### `0x1dfa78` — record_migration_target (529 bytes)

ECX and EDX are the two slot arguments and the stack byte is the target's role
byte, kept in `bl`. The body opens with `__EH_prolog3`
(`push 0x18`, `mov eax, 0x1124a82`, `call 0x739f5`) and closes with
`__EH_epilog3` (`call 0x739be`).

When `VA 0x123dc48` still holds the **`0xfffffc22`** sentinel it first clears
the message pointer at `VA 0xb65ce70` through `0x1f9f1e2`. It then overwrites
the pending pair: `VA 0x123dc44` takes ECX's value, `VA 0x123dc48` takes EDX's
- replacing the sentinel - and `VA 0x12a1a56` takes the role byte.

If the role byte equals the local row's byte at `+0x11`, the body marks the
local player as target: every row gets `+0x2a` = 1, and every row that is
neither the local slot `VA 0x123da00` nor the upstream slot `VA 0x123d9fc` also
gets `+0x2b` = 1 and `+0x2f` = `tick + 0xafc8` (45,000).

Otherwise it scans the roster for a row whose `+0x11` equals the role byte. No
match logs `Current Server Requested a host migration to a player with hash %d,
but we don't have one.  Migration will fail.` (line 0x7b9, 1,977); a match logs
`Server scheduled to switch to %s - %s %s` with `(ME)` or `(REMOTE)` chosen by
comparison against `VA 0x123da00` (line 0x7bc, 1,980). Either way the body ends
in the virtual call through `[edx+4]` on the object returned by `0x207695`.

### `0x1dea82` — apply_server_migration (1,404 bytes)

The largest body here. It opens with `__EH_prolog3_GS` — `push 0x4c`,
`mov eax, 0x1124a55`, `call 0x73a29` — and closes with `0x739d3`, the cookie
check that tails into `__EH_epilog3` (`0x739be`).

It proceeds only when `VA 0x123dc48` equals dword `+0x64` of the object at
`VA 0x12a8e18` and the local slot `VA 0x123da00` is nonnegative. It copies the
target role byte from `VA 0x12a1a56` into `VA 0x123db2e`, compares that byte
with the local row's `+0x11`, looks a player up with `0x1e0187`, and writes the
comparison result back into server mode `VA 0x129aa0d` and into the row's
`+0x218`.

The roster update runs next: `0x1df3f8` re-points the local/server index,
`0x1e3b34` is called twice (once with `2`, once with `1`) and a loop over
`VA 0x129b910`..`VA 0x129bf10` — **384** dwords at a 4-byte stride — clears or
sets bit 0 of dword `+0x18` of each object returned by `0x33344a`. A `0xa0`-byte
block is hashed through `0x1bc406` and `0x1d8bb7`.

The body then waits: it polls until `row+0x21c` is set, calling the per-frame
update `0x1d096a` and the import at `VA 0x1133130` with `1` each pass, until
`VA 0x12a8e18`'s `+0x78` reaches the saved value plus `0x3a98` (15,000). A wait
longer than **`0x1f4`** (500) logs `Exit sim after migrate client switch check
delayed exit by %ldms` (line 0x863). It then logs
`Server Migrated, All clients moved to new host` (line 0x864), and branches on
the saved flag: set, it writes 1 to `VA 0x129aa1c` and **2** to
`VA 0x126c330`; clear, it writes **4** to `VA 0x12a21e4`, calls `0x1e93e1` and
writes **1** to `VA 0x126c330`.

With a nonnegative local slot it clears that row's `0x400`-byte buffer at
`+0xb6c` and its byte `+0x45`. The close reuses the two type ids
[the session-end page](NETWORK-LIFECYCLE.md) documents: the object at
`VA 0x1263584` with type **`0xa293faeb`** logs `Switching to CLEANUP, server
migrated` (line 0x87b) and hands `CLEANUP` to `0x725d6` with object
`VA 0x1263568`; type **`0xabaa7b48`** logs `Bailing after INIT, server
migrated` (line 0x880) and sets `VA 0x126c113` to 1. Any other type falls
through silently, and the body ends at `0x1e3c0c` when the lobby object exists.

## Re-pointing the input index

### `0x1df3f8` — adjust_all_inputs (229 bytes)

No arguments. It sets `VA 0x129a9fc` to 1 and records whether the upstream slot
`VA 0x123d9fc` already equalled the local slot `VA 0x123da00` and was not `-1`.
It then calls `0x1df39d` with `VA 0x123d9f4` to resolve a new local slot into
`VA 0x123da00`, and `0x1e0187` with the role byte `VA 0x123db2e` to resolve a
new upstream slot into `VA 0x123d9fc`. Both are logged as
`AdjustAllInputs: Local Index=%d, Server Index=%d` (line 0x4dd, 1,245).

When the upstream slot is negative and the local player was not already its own
host, byte `VA 0xb6d8ea0` is set to 1 (with a message from `VA 0xb65ccb4` when
`VA 0x129aa0e` is on); in every other case a set `VA 0xb6d8ea0` is cleared to
0, with a message from `VA 0xb65ccb8` under the same condition.

## The game-stats file

### `0x1dd6b6` — open_game_stats_file (381 bytes)

No arguments; the body allocates `0x434` (1,076) bytes of frame with
`__EH_prolog3_GS` and **calls `0x1dd833` first**, so any previous handle is
closed before a new one is taken. It proceeds only when `VA 0x1247376` is
nonzero.

It builds a name from `GameStats\Game Ended` and `.txt` through `0x65205`,
joins it into a `0x104`-byte buffer with the import at `VA 0x11336f4`, logs
`About to open stats file %s` (line 0x688, 1,672), formats the final path with
`0xaf2c` and the strings at `VA 0x11a7ea0` and `VA 0x11a7eac`, and calls the
import at `VA 0x1133890`. The result is stored in `VA 0x12a1a78`, and the body
logs `Stats file opened` (line 0x68e, 1,678) when it is non-null or
`Stats file failed to open :(` (line 0x692, 1,682) when it is not.

### `0x1dd833` — close_game_stats_file (94 bytes)

The smallest body here. It returns immediately when `VA 0x12a1a78` is 0.
Otherwise it logs `Closing stats file` (line 0x674, 1,652), passes the handle
to the import at `VA 0x1133880`, releases the four bytes pushed for it, and
writes 0 back into `VA 0x12a1a78`.

## What this establishes, and what it does not

- The bodies prove the five admission gates and their reason codes 1, 2, 3, 4
  and 6, the nine-byte `0x86`/`0x8b` answer, the 16-slot boundary at `0x10`,
  the `0xf70` row stride, the `0xa010`/`0x5008` buffer split, the `0xfffffc22`
  sentinel written to four different offsets, and the two type ids that turn a
  completed migration into a CLEANUP or an INIT bail.
- They do **not** prove that a join is ever accepted, that a migration ever
  completes, that a roster row is dropped on every peer, or that the stats file
  is ever written. No join, migration, removal or stats write was executed.
- `0x1d32ae`, `0x1e0187`, `0x1df39d`, `0x1de242`, `0x1daf48`, `0x1cbb2e`,
  `0x1dcdb9`, `0x1ea976`, `0x1bc6bb`, `0x1bc756`, `0x1bc406`, `0x1c6cd8`,
  `0x1c6c33`, `0x1d8bb7`, `0x1e4184`, `0x1e383f`, `0x1e9717`, `0x1e3b34`,
  `0x1cf816`, `0x1551ab`, `0x1bd88`, `0x1ea3f3`, `0x24fc0`, `0x2789e`,
  `0x27a9b`, `0x1baeb5`, `0x1dfdfd7`, `0x1f816`, `0x1e93e1`, `0x207695`,
  `0x725d6`, `0x33344a`, `0x65205` and `0xaf2c` are cited for their measured
  call shape only and are **not** in this page's procedure-contracts list.
- The rows at `VA 0x1124a55` and `VA 0x1124a82`, loaded into `eax` immediately
  before `__EH_prolog3_GS`/`__EH_prolog3`, are recorded as operands; their type
  is not resolved here.
- The trailing constants passed to `0x1d32ae` (0x100, 0x14d, 0x370) sit where a
  source line number belongs, and the log records carry matching line values;
  that they are line numbers rather than flags is the fitting reading, not a
  proven one.
- Row offsets are used as measured. Which C++ fields they name is not
  established by these bodies — in particular `row+0x88` is a copy destination
  during insert and a comparison operand during screening.
- The byte `VA 0x129a9fd` blocks a join on its own, and a pending migration
  blocks it too; which of the two the engine calls "lockdown" is not separated
  by the code, and both log the same `lockdown` line.
