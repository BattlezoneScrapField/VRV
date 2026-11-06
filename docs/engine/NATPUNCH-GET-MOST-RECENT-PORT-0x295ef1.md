# `ID_NAT_GET_MOST_RECENT_PORT` handler at `0x295ef1`

A 1,646-byte, 517-instruction `thiscall` body that decodes a 16-bit port and a
16-bit session id from a bitstream built over the packet body, looks the sender's
address up in the list at `this+0x18`, and then either logs an ignore or builds
and sends two replies that repeat a 20-byte address record ten times each.
The handler is reached from the message dispatcher at `0x1076e00`, which routes
packet data byte `0x3c` here.

Capture SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x295ef1.txt`
(517 lines); census at `evidence/deep/coverage/scout-t104-0x295ef1.json`, body
SHA-256 `7a0136666bbf341cce88f4b772dfeeea23ecbe8f7da59d85b45c36ebd2408339`.

<!-- procedure-contracts: 0x295ef1 -->

## Contract

### Entry, frame and calling convention

`thiscall`: `ecx` is the client object, saved to `[ebp-0x2c]`
(`0x1075f2f`). One stack argument sits at `[ebp+0x348]` and is the packet
pointer (`0x1075f2f`); the body ends with `ret 4` at `0x107655c`. The frame is
`0x340` bytes with an SEH record (`0x112ac24`) and the image security cookie
read from `0x123c034` and checked through `0x1072e4c` on both exits
(`0x1075f10`–`0x1075f17`, `0x1076548`–`0x1076550`).

### Decode

A bitstream is constructed at `[ebp]` over the packet's data pointer
`[packet+0x30]` and length `[packet+0x28]` through `FUN_01073bb3`
(`0x1075f35`–`0x1075f3f`). Two 16-bit reads through `FUN_00e2768c` land in
`[ebp-0x24]` and `[ebp-0x20]` (`0x1075f49`–`0x1075f5d`). The format string
argument order below fixes their roles: `[ebp-0x24]` is the port and
`[ebp-0x20]` is the session id.

`FUN_00e27b89` is then called with the list at `this+0x18`, the 20-byte record
at `packet+0x18` and a byte output at `[ebp-0xd]` (`0x1075f62`–`0x1075f73`);
its return value is the list index kept at `[ebp-0x1c]`.

### Not-found path

When `[ebp-0xd]` is zero the body jumps to `0x10764a9`: if the logger at
`this+0x28` is non-null it formats and emits
`Ignoring ID_NAT_GET_MOST_RECENT_PORT from systemAddress %s guid %s`
(`0x11cb6a0`, pushed at `0x10764ed`) and then falls through to the shared
teardown at `0x1076532`.

### Found path

`list[index]` is loaded from the list's data pointer (`0x1076029`–`0x107602e`)
and the session id is written to `entry+0x24` as a word (`0x1076031`–`0x1076035`).

The clock is read through `FUN_0108be32` and divided by `0x3e8` through
`__aulldiv` (`0x339000`, called at `0x1076048`), so the working value is the
64-bit counter in seconds. It is kept in `[ebp-0x28]`/`[ebp-0x24]`
(`0x107616d`–`0x1076183`).

### Target scan

The entry's array at `entry+0x34` is walked for `entry+0x38` elements
(`0x107605a`–`0x10760a0`). A candidate qualifies when its `+0x18` field is one,
the pointer at its `+4` has a non-zero word at `+0x24`, and the first word of the
20-byte record at its `+8` equals the decoded port (`0x1076078`–`0x1076096`).
Four 20-byte records are then copied from the element and its neighbours into
`[ebp-0x58]`, `[ebp-0x6c]`, `[ebp-0x44]` and `[ebp+0x228]`
(`0x10760a7`–`0x10760db`).

### Delay

The peer interface at `[this+4]` is asked through vtable slot `0xa4` twice, once
with `[ebp-0x44]` and once with `[ebp-0x58]` (`0x1076116`–`0x107613e`). If
either answer is `-1` the body adds `0x5dc` (1,500) to the clock; otherwise it
adds `0x64` (100) when four times the larger answer is below `0x64`, and four
times that answer otherwise (`0x1076147`–`0x107617a`).

### Replies

Both replies are built in a second bitstream at `[ebp+0x114]`
(`0x1076213`, `0x1076395`). Each writes byte `0x1b`, byte `0x3b` and the index
`[ebp-0x1c]` through the bitstream writers `FUN_010739f5` and `FUN_00e27644`,
then appends ten pairs: a copied 20-byte record through `FUN_00e27a3a` and the
result of peer vtable slot `0xc0` called with that record by value and a scratch
buffer at `[ebp+0x228]` (`0x1076220`–`0x10762bb`, `0x1076395`–`0x107643d`).
After the loop each reply appends the word at `[entry]` or `[entry+4]` plus the
helper `FUN_01073676` or `FUN_01073647`, and is sent through peer vtable slot
`0x4c` with `(bitstream, 1, 3, 0, 0)` (`0x10762f0`–`0x1076300`,
`0x1076483`–`0x1076485`). The body then calls `FUN_01076a12`/`FUN_01076a2d`
and destroys the stream through `FUN_010738fe`.

### Logging

Every log is gated on the logger at `this+0x28` and formatted by the chain
`FUN_0107220e` (address to text), `FUN_01071f7c` (guid to text),
`FUN_01072e14` (format), `FUN_01072fd0` and `FUN_010725e4`, then written through
logger vtable slot `4`. The four strings and their sites are
`0x11cb510` (`Got ID_NAT_GET_MOST_RECENT_PORT ...`, `0x1075fd2`),
`0x11cb608` (`Sending ID_NAT_CONNECT_AT_TIME ... recipient`, `0x10761ce`),
`0x11cb5c0` (`... sender`, `0x107634c`) and `0x11cb6a0` (ignore, `0x10764ed`).
The first formats `port`, `sessionId` and `userFound` in that order
(`0x1075fb2`–`0x1075fd8`).

### Caller

The only direct call site is `0x1076fe7` (`push edi; mov ecx, esi; call`), in
the uninventoried dispatcher that begins at `0x1076e00`. That dispatcher reads
the packet data byte through `[packet+0x30]` and dispatches it with cumulative
subtractions: `0xa` exits, `0xd`, `0x3a`, `0x3c`, `0x3d` and `0x70` select
handlers, and `0x3c` reaches this body (`0x1076e4a`–`0x1076e7e`).

### Callees

56 direct call sites reach 22 distinct targets; 12 further calls are indirect.
The named helpers are `FUN_01073bb3` (bitstream construction), `FUN_010739f5`
and `FUN_00e27644` (writes), `FUN_00e2768c` (reads), `FUN_00e278ee`,
`FUN_00e27a3a` and `FUN_00e27b89`, `FUN_00e2768c`, `AddressOrGUID`
(`0x102b5`), `FUN_0107220e`, `FUN_01071f7c`, `FUN_01072e14`, `FUN_01072fd0`,
`FUN_010725e4`, `FUN_010738e3`, `FUN_010738fe`, `FUN_01073676`,
`FUN_01073647`, `FUN_01076a12`, `FUN_01076a2d`, `FUN_0108be32`, `__aulldiv`
and `__security_check_cookie`. The global function pointer at `0x113366c` is
called twice with the port and the session id (`0x10760dd`–`0x10760fd`).

## What remains unknown

- Which RakNet message id `0x1b` or `0x3b` names; the log line names
  `ID_NAT_CONNECT_AT_TIME` but does not tie the name to a byte.
- Why each reply repeats the same 20-byte record ten times; the loop count is
  measured, the protocol intent is not.
- The contract of peer vtable slots `0xa4`, `0xc0` and `0x4c` beyond the call
  shapes stated above.
- What the function pointer at `0x113366c` computes from the 16-bit inputs.
- The layout and ownership of the list at `this+0x18`, and the identity of the
  uninventoried dispatcher at `0x1076e00`.
