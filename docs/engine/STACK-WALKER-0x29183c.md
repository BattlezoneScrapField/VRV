# DbgHelp stack walk: `0x29183c`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is the `StackWalker::Walk` method of the crash-report path: it lazily initialises DbgHelp, walks
one frame of a thread's call stack through `StackWalk64`, resolves the frame's address to a module,
a symbol and a source line through DbgHelp, formats the result into a caller-supplied buffer and
hands it to a callback the caller installed. A companion method at `0x1071471` initialises the
symbol engine and `0x107180c` destroys the walker.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x29183c.txt` (409 lines),
census record at `evidence/deep/coverage/scout-t65-0x29183c.json`.
Regenerate both with `python evidence/deep/coverage/scout-t65-capture.py`.

<!-- procedure-contracts: 0x29183c -->

## Contract

#### `0x29183c` — DbgHelp stack-walk frame reporter (1,814 bytes)

Inventory name `FUN_0107183c`; body SHA-256 `d5d4202257630bd0bbeaedf153ef0d8dba869556579176cdd47fd4fdda28407c`;
409 decoded instructions over 1,810 of 1,814 bytes. The last four bytes are the truncated first
half of a `call __security_check_cookie` (`e8`, `rel32`, no `leave`/`ret` inside the row): the
inventory size stops one instruction short of the epilogue, so the body's last decoded instruction
is the `xor ecx, ebp` at `0x1071f4c` that builds the cookie argument. No string operand decodes
inside the body other than the fourteen recorded below, each reached as a direct `push` immediate.
13 direct call sites over 6 distinct direct targets (1 `__alloca_probe`, 1 `FUN_01071471`, 5
`memset`, 1 self `push eax; pop eax`, 4 `FUN_00e05d6e`, 1 `FUN_00e2741b`), 25 indirect calls,
23 conditional jumps, 24 direct jumps, one indirect jump (the symbol-type dispatch at `0x1071d9e`).

**Class identity (pinned).** The method is a member of `StackWalker`: the vtable at `0x11ca968` is
preceded by its complete-object-locator at `0x11ca964` (`0x120f470`), whose type descriptor at
`0x125b428` reads `.?AVStackWalker@@`. This is the open-source `StackWalker` crash-handler class
(its sibling `.?AVStackWalkerBZ2@@` is also present), not a game-simulation routine. The walker's
destructor `0x107180c` installs the same vtable (`mov dword ptr [esi], 0x11ca968` at `0x1071813`)
and frees the heap block at `[esi+0x14]` through the `free` import, which fixes the owning object.

**Calling convention (pinned).** This is a `__cdecl` function, not a `this`-call: the first stack
argument `[ebp+8]` is the thread handle, `[ebp+0xc]` a pointer to the caller's `CONTEXT` (or null),
`[ebp+0x10]` / `[ebp+0x14]` are two `DWORD`s saved to the globals `0xb6b9f84` / `0xb6b9f88` (the
suspend counts the watchdog passes in), and `[ebp+0x18]` is a callback function pointer. The `ECX`
passed by callers is *not* `this`; it is the walker object the body caches at `[ebp-0x1e64]`
(`0x1071855`) and dereferences as `[ecx+0x10]` (lazy-init test), `[ecx+4]` (the symbol-handler
pointer) and `[ecx+8]` (a callback-context pointer). Frame `0x1e80` with `__alloca_probe`
(`0xe54530`); stack cookie from `[0x123c034]` verified by `0xe52e4c` at `0x1071f4e`.

**Lazy initialisation (pinned).** At `0x1071876` `[ecx+0x10]` is tested; when zero the body calls
`0x1071471` (`SymInitialize`-style setup). When `[handler+4]` is null after that, it sets the last
error to `0x45a` (`push 0x45a; call SetLastError`) and returns 0.

**Thread-context capture (pinned).** When `[ebp+0xc]` (the supplied `CONTEXT`) is null the body
takes the thread's own context: `GetCurrentThread()` at `0x10718c2`, compared against `[ebp+8]`; if
equal it fills a local `CONTEXT` (`size 0x2cc`) and performs an in-line `push eax; pop eax` no-op
(`0x10718ed`) — otherwise it `SuspendThread`s the target, fills the same local `CONTEXT` with
`GetThreadContext`, and on failure `ResumeThread`s and returns 0. When the caller *did* supply a
`CONTEXT`, 0xb3 dwords (0x2cc bytes) are copied from it by `rep movsd` at `0x1071958`.

**Frame walk (pinned).** A `STACKFRAME64`-shaped local (`0x108` bytes zeroed) is filled and
`StackWalk64` is called through the handler's own dispatch table `call dword ptr [eax+0x38]` at
`0x1071acc`, with `MachineType` `0x14c` (IMAGE_FILE_MACHINE_I386) at `[ebp-0x1e80]`. A zero return
prints `StackWalk64` (string `0x11ca49c`) through `[itf+0x10]` and exits. The walk is guarded by a
repeat loop (`0x1071a77`) with a depth counter at `[ebp-0x1e74]`; a self-recursion check compares
the frame's address pair against the previous one and, when the walker's frame limit `[ecx+0x1c]`
is exceeded, prints `StackWalk64-Endless-Callstack!` (`0x11ca76c`).

**Symbol resolution (pinned).** Per frame the body resolves the module and the symbol:
`[handler+0x28]` (SymGetModuleInfo64-shaped) fills a module record into `[ebp-0x1258]`; on success
`0xe05d6e` copies the module name (`+0x1c`, 0x1000-byte destination `[ebp-0x1a58]`) and a second
`copy` fills `[ebp-0x1658]`. The symbol path calls `[handler+0x18]` into `[ebp-0x638]` and copies
the symbol name; the source-line path calls `0xe2741b` into `[ebp-0x620]`. A 9-way jump table at
`0x1071f58` (entries `0x1071da5`…`0x1071e05`) selects a `SymTagEnum` name string from `.rdata`
by the tag at `[ebp-0x600]`: `-nosymbols-` (`0x11ca654`), `COFF` (`0x11ca64c`), `CV` (`0x11ca664`),
`PDB` (`0x11ca660`), `-exported-` (`0x11ca674`), `-deferred-` (`0x11ca668`), `SYM` (`0x11ca684`),
`DIA` (`0x11ca680`), `Virtual` (`0x11ca68c`), else 0 (`0x1071e11`). The addresses formatted on the
failure paths are the diagnostic strings `SymGetLineFromAddr64` (`0x11ca4d4`), `SymGetSymFromAddr64`
(`0x11ca548`) and `SymGetModuleInfo64` (`0x11ca508`).

**Result handoff (pinned).** When the caller supplied no `CONTEXT` the frame is resumed with
`ResumeThread([ebp+8])` at `0x1071f3e`. The named frame is passed to the callback pointer at
`[ecx]` slot `+0xc` — called twice, once with the frame record and once, when the loop terminated
normally, with `2`. Missing DbgHelp symbols are reported through `[handler]` slot `+0x10` with the
string `SymGetModuleInfo64` etc.; the module-not-found path calls `GetLastError` (`0x1133164`, three
sites) and passes the result to the callback for formatting. The `0x11ca49c`…`0x11ca508` strings and the whole
symbol-name table are quoted by their own addresses in the `.rdata` window `0x11ca48c`–`0x11ca6fc`.

**Imports (pinned by IAT resolution).** `StackWalk64` and the DbgHelp surface
(`SymInitialize`/`SymGetSymFromAddr64`/`SymGetLineFromAddr64`/`SymGetModuleInfo64`,
`SymSetOptions`/`SymGetOptions`, `SymCleanup`, `SymLoadModule64`, `SymGetSearchPath`,
`UnDecorateSymbolName`) are resolved dynamically and named only as strings; the *statically*
imported functions this body calls are `SetLastError`, `GetCurrentThread`, `SuspendThread`,
`GetThreadContext`, `ResumeThread` (all KERNEL32) and `malloc`/`free` through the walker's
`__alloca_probe` frame. `GetLastError` is read on the error paths; the walker itself never calls
`FormatMessageA` (the framework's callback at `0x107140f` does).

**What the bytes do not settle.** The walker object is identified as `StackWalker` from RTTI alone;
the owner `ECX` at entry is not loaded by this body, so which caller's instance it belongs to is
read from its members (`[ecx+4]`, `[ecx+8]`, `[ecx+0x10]`, `[ecx+0x1c]`) and not from a symbol.
The exact DbgHelp symbol-handler type behind `[ecx+4]` (the object whose vtable provides the
`+0x18`/`+0x28`/`+0x38` slots) is not named in this body; the slot offsets are observed, not typed.
The `CONTEXT` byte count 0x2cc and `MachineType` 0x14c are the only architecture constants read
here; a 64-bit walk would differ.

## Bound addresses

| VA | role |
|---|---|
| `0x107183c` | entry (`[ebp+8]` thread handle, `[ebp+0xc]` CONTEXT or null, `[ebp+0x10]/+0x14` suspend counts, `[ebp+0x18]` callback) |
| `0x1071855` | cache the walker object (`ECX`) at `[ebp-0x1e64]` |
| `0x1071876` / `0x107187c` | lazy-init test `[ecx+0x10]`; `FUN_01071471` symbol-engine setup |
| `0x1071896` | `SetLastError` (`0x1133224`) with `0x45a` |
| `0x10718c2` / `0x107190e` / `0x107193e` | `GetCurrentThread` / `SuspendThread` / `GetThreadContext` |
| `0x1071958` | copy supplied CONTEXT (0x2cc bytes via `rep movsd`) |
| `0x1071acc` | `StackWalk64` through `[handler+0x38]` |
| `0x1071a9e` / `0x1071aa3` | callback pointer `0x107140f` and `&[ebp-0x3d8]` (`STACKFRAME64`) |
| `0x1071c36` | `[handler+0x28]` module-info query |
| `0x1071d02` | `[handler+0x18]` symbol query |
| `0x1071d76` | `FUN_00e2741b` source-line query |
| `0x1071d9e` | indirect jump through the 9-entry tag table `0x1071f58` |
| `0x1071eb9` / `0x1071ee8` | callback through `[itf+0xc]`, first with the frame, then with `2` |
| `0x10719e9` / `0x1071f09` | `malloc` (`0x1133774`) the 0x420-byte frame block / `free` (`0x1133770`) it |
| `0x1071f3e` | `ResumeThread` (`0x1133220`) when no CONTEXT was supplied |
| `0x1071f4e` | `__security_check_cookie` (`0xe52e4c`), truncated by the row boundary |

## Referenced strings and tables

| VA | text |
|---|---|
| `0x11ca49c` | `StackWalk64` |
| `0x11ca76c` | `StackWalk64-Endless-Callstack!` |
| `0x11ca4d4` | `SymGetLineFromAddr64` |
| `0x11ca508` | `SymGetModuleInfo64` |
| `0x11ca548` | `SymGetSymFromAddr64` |
| `0x11ca64c` / `0x11ca654` | `COFF` / `-nosymbols-` |
| `0x11ca660` / `0x11ca664` | `PDB` / `CV` |
| `0x11ca668` / `0x11ca674` | `-deferred-` / `-exported-` |
| `0x11ca680` / `0x11ca684` / `0x11ca68c` | `DIA` / `SYM` / `Virtual` |
| `0x11ca968` | walker vtable (COL `0x11ca964` → `0x120f470`, type `.?AVStackWalker@@`) |
| `0x1071f58` | 9-entry symbol-tag dispatch table → `0x1071da5`…`0x1071e05` |
| `0xb6b9f84` / `0xb6b9f88` | global suspend-count pair written from `[ebp+0x10]`/`[ebp+0x14]` |
| `0x1133224` / `0x11331c4` / `0x1133218` / `0x113321c` / `0x1133220` | `SetLastError` / `GetCurrentThread` / `SuspendThread` / `GetThreadContext` / `ResumeThread` |

## Direct call edges

| site | target | inventory name |
|---|---|---|
| `0x1071844` | `0xe54530` | __alloca_probe |
| `0x1071882` | `0x1071471` | FUN_01071471 |
| `0x10718db` | `0xe5458d` | memset |
| `0x10718ed` | `0x10718f2` | self (`push eax; pop eax` no-op) |
| `0x1071922` / `0x1071978` / `0x1071a16` / `0x1071a5c` | `0xe5458d` | memset |
| `0x1071c4c` / `0x1071d21` / `0x1071e24` / `0x1071e4d` | `0xe05d6e` | FUN_00e05d6e |
| `0x1071d76` | `0xe2741b` | FUN_00e2741b |

## Direct callers

| site | owner |
|---|---|
| `0xf9173` | FUN_00ed8e57 |
| `0x224d49` / `0x224e6b` | FUN_01004c35 (the watchdog deadlock reporter) |
| `0x32d5e5` | FUN_0110d53a |

## Regenerate

```
python evidence/deep/coverage/scout-t65-capture.py
python tools/coverage_ledger.py
```
