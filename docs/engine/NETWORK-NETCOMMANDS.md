# Console commands: joining, the multiplayer shell and its dialogs

Six complete recorded bodies in `netcommands.cpp` — **3,380 bytes** — cover the
console/shell side of multiplayer: running a join command with its mod, map
and download checks, building the multiplayer shell, choosing between a
map-select tail and a session start, dispatching the shell by role, closing it
again and routing a join dialog. Three of the six leave their own span. Nothing
here was executed.

<!-- procedure-contracts: 0x1cce1e 0x1cdd80 0x1c9ebd 0x1c9df9 0x1c6d3b 0x1ce0c3 -->

Evidence: `_BZ_REA/evidence/deep/network/netcommands-contracts.json`, generated
by `_BZ_REA/tools/network_netcommands.py` and verified by
`_BZ_REA/tools/verify_network_netcommands.py`. Each entry retains its exact
inventory span, bytes, SHA-256, every decoded instruction, direct calls, string
operands and the branches that leave it. This is file-backed Capstone
extraction, **not REA Evidence** and not a runtime trace. Capture SHA-256:
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Addresses are RVAs; explicit VAs name globals in the
[public185 carrier](BINARY-CARRIERS.md). Labels describe bounded behavior.

Read [the network model](NETWORK.md) for the session vocabulary,
[the player-manager contracts](NETWORK-PLAYERMGR.md) for the `0xf70` roster
these bodies index, and [the session-end contracts](NETWORK-LIFECYCLE.md) for
`0x1d29ed`, `0x1ea3f3` and registry key `0x8dc276a9`.

## Shared frame and state

Only `0x1cce1e` uses the MSVC exception pair: it opens with
`__EH_prolog3_GS` — `push 0x254`, `mov eax, 0x112454e`, `call 0x73a29` — and
closes with `0x739d3`, the cookie check that tails into `__EH_epilog3`
(`0x739be`). The other five open with ordinary register saves, and none of
the six uses the plain `__EH_prolog3` row (`0x739f5`).

Every log line goes through the record at `VA 0xb642054` — file pointer `+4`,
line `+8`, severity `+0x10`, flag `+0x15` — and logger `0x32d6a8`, with file
string `VA 0x11af764` (`e:\bigboat\bz2\source\network\netcommands.cpp`) and
timestamp string `VA 0x11af794` (`Thu May  2 23:36:01 2019`).

| Global | Measured use in these bodies |
| --- | --- |
| `VA 0x12a229a` | gate read by four of the six before any shell work |
| `VA 0x129aa0d` | server mode; selects the server or client branch in three bodies |
| `VA 0x123d734` | join state dword, written `3`, `5` or `2` here |
| `VA 0x129a9fc` | roster-dirty byte, set to 1 by `0x1cdd80` |
| `VA 0xb673b1b` | counter byte written `1` by both `0x1cdd80` and `0x1cce1e` |
| `VA 0x129a615` | byte cleared by `0x1c9df9` and `0x1ce0c3`, set by `0x1c6d3b` |
| `VA 0x12a21e1` | byte cleared by `0x1c9ebd`, tested by `0x1c6d3b` |
| `VA 0x12a21e4` | dword tested against `0xa` by `0x1c6d3b` |
| `VA 0x123da00`, `VA 0x129aa58` | local slot and roster count bounding a slot arithmetic |
| `VA 0x123d9fc` | upstream slot, multiplied by `0xf70` to reach its roster row |
| `VA 0x129a614`, `VA 0xb673b20`, `VA 0xb673b24` | set by `0x1c9ebd` and `0x1cce1e` |
| `VA 0xb673c30` | `0x100`-byte destination for an `http://` or `https://` prefix |

`0x1cce1e` walks `VA 0x129b910`..`VA 0x129bf10` — **384** dwords at a 4-byte
stride, the same loop `0x1dea82` runs in
[the player-manager page](NETWORK-PLAYERMGR.md) — clearing bit 0 of dword
`+0x18` of each object returned by `0x33344a`.

## Running a join

### `0x1cce1e` — run_join_command (2,196 bytes)

CL and DL are saved on the stack, `VA 0x123d734` is written **3**, and a set
`VA 0x12a229a` jumps straight past the work to the epilog at `0x739d3`. The
body then copies `Autojoined Game` (16 bytes from `VA 0x11afad8`), zeroes
`0xf2` bytes of stack, clears `VA 0x125703c`, runs the 384-object loop above
and raises the counter byte `VA 0xb673b1b`.

With DL set it hashes key **`0xdd18227a`** through `0x24170` and logs
`JoinIP to '%s'` (line 0x836, 2,102); with DL clear it resolves the object at
`VA 0x12a21a4` through `0x1e7c2b` and logs `Join to '%s' / %s`
(line 0x846, 2,118) or `Join to '%s' / %s not found. Will fail`
(line 0x84a, 2,122). Either way the resulting address string is measured: if
its length is below **1** the body hands `VA 0xb65cd60` to `0x1d29ed` and
leaves, which is the same teardown helper
[the session-end page](NETWORK-LIFECYCLE.md) records.

What follows is a chain of gates, each exit named:

- hash **`0xa67172f8`** resolved; the byte at `[ebp-0x23e]` set, a null object,
  or `0x1e8681` returning 0 takes the `0x1cd772` precheck and leaves;
- byte `[esi+0xd9]` set takes the `0x1cd72a` precheck and leaves;
- `dword VA 0x129b324 == 1` selects the mod path: the string at `VA 0x129b0c0`
  is tested against `VA 0x160db7c`, a copy is formatted into `VA 0x129aa60`
  (line 0x846) and cleared through `0x1f9f1e2`;
- the mod list is built at `[ebp-0x224]` from `0x1e8699`/`0x1fea096` as
  **`0x18`**-byte entries, and its count is `(end - begin) / 0x18` — zero
  entries log `Mod list returned from pServerInfo->GetWSModList has size 0,
  error` (line 0x8b4, 2,228) and hand `VA 0xb65cd60` to `0x1d29ed`;
- the string at `VA 0x11870d8` is looked up twice, through `0x20b477` and
  through `+0x1c` of its result, and a hit on both logs line 0x8e4 (2,276) and
  skips the dialog;
- otherwise lines 0x8bb (2,235) and 0x8bc (2,236) quote the first entry and the
  UI object's `+0x1c`, then the virtual call `[edx+4]` and `0x1fea317` decide
  between the dialog and the fall-through.

The dialog itself localises `ShellError`, `missingModForMP` and `buttonOk`
through `0xffdb72` over tables `VA 0x1193328` and `VA 0x119758c`, allocates
**`0x38`** bytes with `0x72e5d`, and calls `0x10fbaa8` and `0x10fb9b1`.

The map branch compares the copied map name with `* No Map *` across **`0xb`**
(11) bytes; a mismatch calls `0x1fc86f7` and, when the result has no
`http://` (7 bytes) or `https://` (8 bytes) prefix through import
`VA 0x1133904`, falls through to the map path. A matching prefix copies the
URL into `VA 0xb673c30` with the `0x1133958` import and raises
`MultiWarningDownloadMap` through `0x326e78`, storing the object in
`VA 0xb673b20` and `VA 0x12a8e18`'s `+0x78` tick in `VA 0xb673b24`.

The tail passes `RESTART` (`VA 0x1194344`) to `0x725d6` with object
`VA 0x1263568` — the helper the CLEANUP branch uses on
[the migration page](NETWORK-PLAYERMGR.md) — and finally calls `0x1ea6d5`
with the chosen target before `0x739d3` closes the frame. The last instruction
of the span is an in-span `jmp 0xfad1fd`, a loop back into this body.

## The multiplayer shell

### `0x1cdd80` — build_multiplayer_shell (442 bytes)

No arguments. It sets `VA 0xb673b1b` to 1, sets the roster-dirty byte
`VA 0x129a9fc` to 1, and calls `0x1df166` with source line **0x651** (1,617)
and state 1. With the object at `VA 0x129aa00` present it formats into
`VA 0xb6745a8` through `0x318e53`, clears a message through `0x1f9f1e2`, then
drives that object with the virtual calls `[eax+0x38]` and `[eax+0x34]`, each
with `1`, followed by `0x1f8847` with `0`.

The upstream slot `VA 0x123d9fc` is then used as a roster index when it is not
negative: `imul ecx, eax, 0xf70` reaches the row, byte `+0x13` selects between
the two strings at `VA 0xb65cc28 + 0x2c8` and `+ 0x2c4`, and the chosen one is
formatted and cleared. `VA 0x129a988` gates the widget work: `ShellMultiJoin.Select`,
`Communications`, `ShellMultiServerInfo`, `ShellMultiIrc`, `ShellMultiVehicle`,
`MapButt` and `NetworkScanning` are each resolved through `0x326e78` and shown
or hidden with `[+0x38]`/`[+0x34]` and `1`. `VA 0x125703d` is set to 1 and
`VA 0x129a570` is zeroed before `0x1c0c68` runs.

**The body then leaves its span**: after `pop edi; pop esi; pop ebx` the last
instruction is `jmp 0x1c0c68`, an unconditional tail transfer whose target sits
in another inventory row. Where that transfer goes is not claimed here.

### `0x1c9ebd` — enter_map_select_or_start_session (253 bytes)

`0x1ca27e` runs first and its boolean lands in `bl`; `0x1c81a4` runs next.
When `bl` is clear the body only chooses what to hand to a tail call: a zero
`VA 0x129a9e4` passes `VA 0xb65cdf8`, byte `VA 0xb673d30 == 1` localises
`Select Map` (`VA 0x11b0588`) in table `VA 0x119758c`, and anything else
passes `VA 0xb65cd98` — all three converge on **`jmp 0x1d29ed`**, which leaves
this span.

With `bl` set the body sets `VA 0x129a614` to 1, writes **3** into join state
`VA 0x123d734` when byte `[0x12a2ec0] + 0xda` is zero and keeps the existing
value otherwise, and then branches on server mode: server calls `0x1df166`
with state **5** and source line **0x136a** (4,970), client with state **2**
and line **0x136c** (4,972). Four registry sets are written under key
**`0x8dc276a9`** with values **0, 1, 0, 1** — the complement of the 1, 0, 1, 0
`0x1d501e` writes on [the session-end page](NETWORK-LIFECYCLE.md) — through
`0x33344a` and `0x334225`. `0x24fe6`, `0x1df143` and `0x1cfde5` follow,
`VA 0x12a21e1` is cleared, and the span ends with **`jmp 0x1e7c82`**, a second
tail transfer out of this body, carrying `VA 0x12a21a4` in ECX.

### `0x1c9df9` — dispatch_multiplayer_shell (196 bytes)

No arguments. It clears `VA 0x129a615`. With `VA 0x12a229a` clear it
localises the `|ShellMulti` prefix (`VA 0x1198f08`), logs through `0x1df166`
with source line **0x1383** (5,011) and state 0, calls `0x20b477` and
`0x20a1ce` and returns.

With `VA 0x12a229a` set the body dispatches: server mode runs `0x1cdac6`,
client mode runs `0x1cdd80` — the builder above — and both continue through
`0x1c29f`, `0x1ce88a` on `VA 0x129b31c`, and `0x1cca41`. Server mode then adds
`0x1cbc24`; client mode instead runs `0x1c65ca` with `-1` when `VA 0x129a9b4`
is set, followed by `0x1f8847` with 0 and `0x1cb59f`. A local slot inside
`[0, VA 0x129aa58)` is turned into `slot * 16 + 0x81` for `0x1fa6fe`.

The span's last instruction is `ret`, but one conditional branch — `je
0x1d7f96` — leaves it; that destination is named and not described.

## Closing the shell

### `0x1c6d3b` — close_multiplayer_shell (165 bytes)

It starts with `0x20b477` and `0x20a38e`. When their result is true and
`VA 0x12a229a` is set it calls `0x1ea3f3` — the leave-lobby helper
`0x1d5b1a` uses — localises `|ShellMulti` and returns.

With `VA 0x12a21e1` set it localises `|ShellMultiEnd`, calls `0x1d323d`,
sets the background `shell.background multip_end.tga` through `0x3333aa`,
raises `VA 0x129a615` to 1 and logs with source line **0x1df7** (7,671) and
state 0. With `VA 0x12a229a` set instead it localises `|ShellMultiOption` and
`|Communications` and logs line **0x1dff** (7,679) with state 1. Otherwise it
localises `|ShellMulti` and, when `VA 0x12a21e4` equals **`0xa`**, calls
`0x1eae0a`.

## The join dialog

### `0x1ce0c3` — route_join_dialog_choice (128 bytes)

It asks `0x20b477` for a widget, `0x20ab23` for an argument and `0x20ab8c`
whether the choice applies. When it does, three CRC keys are resolved through
`0x24170` — **`0x57e344d7`**, **`0xa67172f8`** and **`0x8a330bf3`** — and
`0x20b083` is called with six arguments: `3`, the third key's value, `0`, the
first, the second and `0`. When it does not, `VA 0x129a615` is cleared,
`0x1cd8b5` runs, and `0x1df166` logs with source line **0x594** (1,428) and
state 1.

## What this establishes, and what it does not

- The bodies prove the `VA 0x12a229a` gate, the `0x18`-byte mod-entry stride and
  its `(end - begin) / 0x18` count, the `* No Map *` eleven-byte compare, the
  seven- and eight-byte URL prefixes, the `0x38`-byte dialog allocation, the
  `0x136a`/`0x136c` state lines, the `0, 1, 0, 1` registry writes under
  `0x8dc276a9`, and the three CRC keys of the dialog router.
- They do **not** prove that a join succeeds, that a shell opens, that a dialog
  is accepted or that a session starts. No join, shell, dialog or session start
  was executed.
- Three spans leave their own rows: `0x1cdd80` tails to `0x1c0c68`, `0x1c9ebd`
  tails to `0x1d29ed` and `0x1e7c82`, and `0x1c9df9` conditionally branches to
  `0x1d7f96`. The destinations are recorded as targets only; what they do is
  outside this page's contract list.
- `0x1df166`, `0x1d29ed`, `0x1ea3f3`, `0x1ea6d5`, `0x1cdac6`, `0x1c29f`,
  `0x1cca41`, `0x1cbc24`, `0x1c65ca`, `0x1cb59f`, `0x1ca6fe`, `0x1ce88a`,
  `0x1cd8b5`, `0x1cd772`, `0x1cd72a`, `0x1cd7ba`, `0x1cfde5`, `0x1df143`,
  `0x1d323d`, `0x1eae0a` and the imports at `VA 0x1133904` and
  `VA 0x1133958` are cited for their measured call shape only and are **not**
  in this page's procedure-contracts list.
- The record loaded before `__EH_prolog3_GS` (`VA 0x112454e`), the CRC keys
  `0xdd18227a` and `0xa67172f8`, and the widget and screen names behind the
  `|ShellMulti` strings name no recovered class.
- Row offsets `+0x13`, `+0x34`, `+0x38`, `+0x4c`, `+0x50`, `+0xd9` and `+0xdc`
  are used as measured; which C++ fields they name is not established here.
