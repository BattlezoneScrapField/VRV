# Input: the RAWINPUT/`WM_INPUT` keyboard + mouse conduit (`FUN_010f3bf9`)

The [coverage ledger](COVERAGE.md) previously ranked this 1,862-byte
uncited procedure at the head of the gap worklist (`0x313bf9`, inventory name `FUN_010f3bf9`).
This page reads the body from its own bytes and sets the whole measured contract.

Everything here is byte-level evidence from `public-2.0.185-live.exe`; the retained full-body linear
decode lives at `evidence/deep/coverage/capture-disassembly-0x313bf9.txt`, with the capture SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7` and byte map
`d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42` from
[BLOCK-CTORS](ODF-PARAM-BLOCK-CTORS.md) unchanged (same build snapshot).
The full record re-decodes the body with the same `tools/gap_top.py` helpers that
[byte-map](BYTE-MAP.md) uses today (record header lists the SHA-256 pair).

All addresses below are given in the capture VA space. The descent uses byte
offsets `+0x` matching the offsets in the retained record blocks (anding / image
base `0xde0000` in [RECON 0x313bf9](#the-descent)). Nothing is executed;
a purpose the bytes do not establish is stated as **unestablished**.

## Procedure identity

| field | value |
|---|---|
| inventory name | `FUN_010f3bf9` |
| entry RVA | `0x313bf9` |
| bytes | 1,862 |
| decoded instructions | 560 (record count) |
| direct callers | 1: `FUN_00e4b48f` at site `0x6b5a5` |
| direct callees | `FUN_00e38ad3`, `FUN_010f3213`, `FUN_010f325b`, `FUN_010f433f`, `FUN_010f647a`, `FUN_010f648d`, `__security_check_cookie` (via `(0x1133568/IAT)`), plus 8 through .rdata indirection (see imports below) |

## The window-message caller

`FUN_00e4b48f` is a classic Win32 window procedure: it finishes with
`ret 0x10` (four stack arguments: `hWnd`, `uMsg`, `wParam`, `lParam`) and
dispatches `uMsg` via a compare chain. The site `0x6b5a5` handles one
exact message value:

| `uMsg` | branch instruction | callee |
|---|---|---|
| `0xff` (=`WM_INPUT`) | `cmp eax,ecx` at `0xe4b54d` / `cmp eax,ecx` at `0xe4b54b` → `0x10f3bf9` | `FUN_010f3bf9` |
| anything else handled | see [the descent] | `FUN_010f43c7` at `0x6b594` |

At the call site the caller pushes `lParam`, `wParam`, `uMsg`, `hWnd` in that argument order
(`0x6b59b`–`0x6b5a4`), i.e. exactly the four Win32 arguments.

## Import surface

Every `.rdata` dispatch in the body resolves to one User32 / CRT import
(names read from the PE import table in the same capture):

| IAT slot | import | use in this body |
|---|---|---|
| `[0x11334f0]` | `USER32!GetCursorPos` | copies the cursor state pair |
| `[0x1133588]` | `USER32!ScreenToClient` | client-space conversion |
| `[0x1133568]` | `USER32!GetKeyboardState` | 256-byte key-state buffer |
| `[0x1133578]` | `USER32!MapVirtualKeyA` | scan-code → virtual key (arg 2 = `3` = `MAPVK_VSC_TO_VK_EX`) |
| `[0x113357c]` | `USER32!GetKeyboardLayout` | layout handle, cached on first use |
| `[0x1133580]` | `USER32!GetRawInputData` | the two-call RAWINPUT fetch |
| `[0x113358c]` | `USER32!ToAsciiEx` | keyboard event → one ANSI char |
| `[0x11339c0]` | `api-ms-win-crt-utility!labs` | magnitude of cursor delta |

## The RAWINPUT fetch

The body follows the canonical two-call `GetRawInputData` pattern with `hRawInput`
(lParam) held in `ecx`:

1. First call at `0x10f3cb7` passes `pData = NULL` so the API reports the
   required size (`uiCommand = 0x10000003` = `RID_INPUT`, 5 arguments as pushed
   `0x10` for the standard `.RAWINPUTDATA` header size).
2. The returned size is pushed into the ring allocator `FUN_00e38ad3`
   (site `0x10f3cc3`), whose base pointer ends up at global `[0x1259208]`.
3. Second call at `0x10f3cd2` passes the Resulting buffer pointer as `pData`
   and the returned size as `cbSize`; by the return value must equal the
   `pcbSize` stored at `[esp+0x3c]` or the body returns.

The fetch enum is directly visible: both calls push `0x10000003` then call
`[0x1133580]` = `GetRawInputData`.

## The descent

The body splits on two external state bytes:

| gate | instruction | meaning |
|---|---|---|
| `byte [0xb6cdf65]` | `0x10f3c13`, `cmp …,0` | `0` → pre-initialization branch |
| `byte [0x13dc3ef]` | `0x10f3c8e`, `cmp …,0` | non-`0` → the body returns immediately (state already consumed elsewhere) |
| `uMsg == 0xff` | `0x10f3c26` | any other message exits immediately |

### Pre-init cursor branch (`byte [0xb6cdf65] == 0`)

Only when the engine *has not yet* taken over keyboard state does the body
populate a cursor pair *without* touching RAWINPUT:

1. `[0x11334f0]` `GetCursorPos(&pt)` with `pt` at `[esp+0x34]`; test with `test eax,eax; je`.
2. `[0x1133588]` `ScreenToClient([0xb6ce278], &pt)`, same test.
3. `FUN_010af980(&pt)` returns whether the point is inside the engine rect; `test al,al; je`.
4. On success the 8 bytes at `[esp+0x34]` and `[esp+0x38]` — the two `LONG`
   members of the `POINT` struct — are stored raw:

```
0xb640394 = pt.x       ; [esp+0x34]
0xb640398 = pt.y       ; [esp+0x38]
```

5. Store failure anywhere → `[0xb640394]` and `[0xb640398]` are zeroed:
at `0x10f3c7b` the same two globals receive `and …,0`.

So `0xb640394` / `0xb640398` are the *cursor position workspace pair*
and `0xb6ce278` is the engine window handle. `FUN_010af980` itself is the
hit test (described in [helpers] below).

### The dispatch pair — `dwType == 0` (mouse) and `dwType == 1` (keyboard)

After the RAWINPUT fetch, `esi = [0x1259208]` is a pointer to the
`RAWINPUT` struct inside the ring buffer. The body branches:

* `cmp [edi], 1` → **keyboard path** (`0x10f3ceb`)
* else, with `ebx == 0`, `cmp [edi], ebx` → **mouse path** (`0x10f3f5b`)

Exactly the Win32 `RAWINPUTHEADER.dwType` values (`RIM_TYPEMOUSE = 0`,
`RIM_TYPEKEYBOARD = 1`).

## Mouse path

The RAWMOUSE fields the body reads, in the Win32 sense (captured
before/after the dispatch):

| field | Win32 member | site | use |
|---|---|---|---|
| `[edi+0x1c]`, `[edi+0x20]` | `lLastX`, `lLastY` | `0x10f3f63`, `0x10f3f66` | raw deltas |
| `word [edi+0x14]` | `usButtonFlags` | `0x10f4004`, `0x10f4114`, `0x10f4262` | button / wheel bitmask |
| `word [edi+0x16]` | `usButtonData` | `0x10f400e` | wheel delta (sign-extended at `0x10f401a`) |

### Movement

The deltas flow down two different routes at once, and the accumulated
absolute totals live in the engine's own globals:

```
0xb6403f8 += lLastX        ; 0x10f3f84  (delta sum, site 1)
0xb6403fc += lLastY        ; 0x10f3fa0  (delta sum, site 2)
```

Then the current cursor `0xb640394` / `0xb640398` pair follows *either*
(the pre-set stored pair — if possible — when the fresh
`GetCursorPos` / `ScreenToClient` / `FUN_010af980` probe succeeds), *or*
the add of the still-fresh deltas at `0x10f3fee` (`add eax,[esp+0x1c]`);
`add ecx,esi` adds the second delta — the two fresh deltas land in the
cursor pair by exactly the same routes the pre-init branch uses.

### Wheel

At `0x10f4004`: `test word ptr [edi+0x14], dx` with `dx = 0x400` →
`RI_MOUSE_WHEEL`. On a match the `usButtonData` word at `[edi+0x16]` is
sign-extended by the compiler with the pair of instructions at
`0x10f4018`–`0x10f4025` (`or edx,0xffff0000` / `and eax,0x8000` /
`cmove edx,ecx`), and the extended value is pushed into the queue helper
`FUN_010f3213` with the small code `2` (event kind constant, see
[helpers] below).

### The five mouse-button records

A fixed loop `esi = 0 … 4` walks five 16-byte records anchored at
`0xb6403a0` (`add ecx,0x10` at `0x10f431a`, `cmp esi,5; jb 0x10f4114`),
one per Win32 mouse button. Each record is structured as:

| offset | field |
|---|---|
| `+0` | 32-bit time |
| `+4` | button state byte (repeat counter) |
| `+8` | cursor `x` at that time |
| `+0xc` | cursor `y` |

The two bitmask tables at `0x1181c80` and `0x1181ca0` are five `dword`
masks each, generated from the same Win32 constants: the first two reads
of the table region, backing Win's `RI_MS_B1_DOWN`-family
`0x0001 / 0x0002 / …` (the differences are the Win32 constants
`RI_MOUSE_BUTTON_{1..5}_{DOWN,UP}`). The loop pattern:

* `[0x1181c80 + esi*4]` — **button-down** arm (site `0x10f411a`)
* `[0x1181ca0 + esi*4]` — **button-up** arm (site `0x10f4277`)

The five dwords of each table start at the Win32 constants matching
`RI_MOUSE_BUTTON_{1..5}_{DOWN,UP}` (first read: `0x0001` at `0x1181c80`
and `0x0002` at `0x1181ca0`, sites `0x10f411a` and `0x10f4277`).

| gate | site | meaning |
|---|---|---|
| `sub eax, [ecx]` → `cmp … [0xb6ce2d0]` → `ja` | `0x10f4149` | stored time delta vs global interval cap |
| `labs(dxCur - rec.x)` → `cmp [0xb6403f0]` → `jge` | `0x10f4170` | absolute pixel x window |
| `labs(dyCur - rec.y)` → `cmp [0xb6403f4]` → `jge` | `0x10f4189` | absolute pixel y window |

Together: the record stores the previous click's state and gates the
click-on-click with a *double-click* condition: interval cap `0xb6ce2d0`
and position manifolds `0xb6403f0` / `0xb6403f4`. A time or pixel unit
is **not** visible in the bytes; the values match a Win32 double-click
pattern, but that reading stays inference.

The five records each end up with either `FUN_010f3213` (event queue node)
or `FUN_010f325b` (queue helper with payload words), with
`sie à la` *state→command table* of codes `2 / 3 / 4 / 5 / 6 / 7 / 8`
pushed as the queue action (see [helpers]).

At `0x10f4269` and `0x10f4312`, `or byte ptr [esi + 0xb6cdf5c], 0x80` /
`and byte ptr [esi + 0xb6cdf5c], 0x7f` are set around the same
5-button walk, a separate per-button shadow bitmap distinct from the
RAWMOUSE state (state bits per button in a 5-slot array).

## Keyboard path

When `dwType == 1` the body runs:

1. `cmp esi, 0xff; je return` where `esi = word [edi+0x16]`
   (RAWKEYBOARD `VKey`, site `0x10f3cf4`) — the vendor skip value.
2. `MakeCode = word [edi+0x10]`, `Flags = word [edi+0x12]` are read at
   `0x10f3cf8` / `0x10f3cfc`, and `edi = [0x1133578]` = `MapVirtualKeyA`
   is taken (skip).
3. `MakeCode` is pushed with `uMapType = 3`, and the result replaces the
   `si`/`esi` working value (sites `0x10f3d22`, `0x10f3d33`, `0x10f3d62`).
4. A switch chain maps that value onward: the push-immediate list at the
   `jmp 0x10f3de0`-target sites is:

```
0x61 'a'  0x63 'c'  0x69 'i'  0x6c 'l'  0x65 'e'  0x67 'g'
0x64 'd'  0x62 'b'  0x6e 'n'  0x60      0x66 'f'  0x68 'h'
```

plus two offset branches `esi += 0xa4` and `esi += 0xa2`
(sites `0x10f3dc7`, `0x10f3dbc`). All of those feed the *common path*
`0x10f3e3b`, so the ASCII-style codes are what the body treats as the
canonical "button identity" going forward. The mapping beyond "these
literals arrive here" is **unestablished**: no string or direct structure
labels the table, and the sites hold no display name.

5. `byte [0xb6d9064]` is the *keyboard-layout handle* cache: on the first
   hit (`cmp …,0; jne`) the body calls `GetKeyboardLayout(0)` and stores
   the result into `[0xb6dea8c]` (sites `0x10f3e44`–`0x10f3e53`).
6. `[0x1133568]` `GetKeyboardState(&state[256])` fills a 256-byte buffer
   at `[esp+0x48]`; then `ToAsciiEx(vk, scan, state, &word, 0, [0xb6dea8c])`
   (sites `0x10f3e5c`–`0x10f3e7b`).
7. `ToAsciiEx` result `> 0` → `edi = the produced ANSI char`
   (`movzx edi, byte ptr [esp+0x34]`, site `0x10f3e85`).
   Result `<= 0` → fallback `edi = byte ptr [flag + 0xb6ce078]`, where
   `flag` is one bit of the RAWKEYBOARD `Flags` byte (sites
   `0x10f3e8c`–`0x10f3e8f`).this global is a char table with an entry per raw-flag index;**unestablished** whether that's a
dead-key/artifact table (Win32 `KEYEVENTF_*` flag values).
8. Every event ends up in `0x10f3f12`.
9. `byte [esi + 0xb6cdf78]` is the *keyboard state shadow*: on
   key-down the bit `0x80` is `or`-set into the row at `0x10f3ec3` /
   `and`-cleared with `0x7f` at `0x10f3f24` — the write sites are exact
   complements of each other, matching a Win32 pressed/released pattern.

Between the shadow-flag maintenance the body consults two plain
predicate helpers, both called at the same two sites (down path,
up path):

```
call 0x10f647a     ; pred 1
call 0x10f648d     ; pred 2
```

and if either returns true the `FUN_010f3213` queue call is skipped for
the keys they veto (sites `0x10f3eca`, `0x10f3ed3`), instead of being
dispatched with code `0x80`/`0x8000` as event-data. Their exact
predicates are what the helpers do (see [helpers] below).

## Event queue call shapes

Both helpers are called with the queue action array {codes} and some
payload:

| calling form | event set | example sites |
|---|---|---|
| `FUN_010f3213(ecx=a1, edx=a2, [arg2], [arg3])` | one 16-byte code+x/y or key/x/y record | `0x10f3ee9` (`0x80`/`key`), `0x10f4135` (`0x80`), `0x10f428e` (`3`), `0x10f3f7b` (`4`, `dx`), `0x10f3f9b` (`4`, `dy`) |
| `FUN_010f325b(code2…8, edx=…, [rva ptr])` | same 4 words but with payload `edi` = the produced ANSI char or `flag`-table fallback | `0x10f3f0a` (char), `0x10f4096` (`8`), `0x10f410 1` (`7`), `0x10f425a` (`5`, `3`) |

where `[esp+0xc]` — never written inside the body — is a 32-bit value
that threads through every one of those pushes; in the mouse-button
detector the same slot value is subtracted from the record's stored
time and the difference is compared against the global cap
`0xb6ce2d0` (site `0x10f4149`), i.e. the caller-supplied time-slot.
Its producer is outside this body: `unestablished`.

## Helpers (contracted from their own bytes)

### `FUN_010f3213` (72 bytes) — ring event enqueue, 16-byte node

Head (see record `0x10f3213`):

```
mov  word ptr [ebp - 2], cx          ; low code
call FUN_00e38dd2                    ; allocate RAWINPUT-node slot
and  dword ptr [edi + 0x10], 0       ; node tail set to zero
mov  word ptr [edi + 2], ax          ; code
mov  word ptr [edi], si              ; type flag (from [0x148c204])
mov  dword ptr [edi + 4], ebx        ; second code (key or small const)
mov  dword ptr [edi + 8], ecx        ; payload word 1
mov  dword ptr [edi + 0xc], eax      ; payload word 2
call FUN_00e38da0                    ; publish/enqueue
```

with `esi` reads `word ptr [0x148c204]` at the entry
Ɪ`FUN_00e38dd2` / `FUN_00e38da0` are the allocator and the
publisher of the same 16-byte-node ring family (neutral ded — see
`0x10f3213` / `0x10f325b` sites). `FUN_010f325b` (91 bytes, shape in the
record) is identical apart from *storing* two heap fields per node
(`word ptr [esi]` from `[0x148c208]`, one of the two type tags) and
packing two halfwords into one dword at `+4` (`shl edx,0x10` /
`movzx ecx,di` / `add edx,ecx` at `0x10f328c`), plus `dword [esi+8]` =
the caller's last stack arg — the "paired coordinates" shape.

### `FUN_010f433f` (136 bytes) — local `dwType`-independent VKey gate

Returns `al = 1` when its `ecx` argument (held in the compare chain
`0x10f433f`–`0x10f43c4`) matches a fixed list:

```
cmp ecx, 0x39 ; ja.. ; je -> true
cmp ecx, 0x26 ; ja.. ; je -> true
cmp ecx, 1    ; je     -> true
cmp ecx, 0xd  ; jbe    -> false  (0x0..0xd)
cmp ecx, 0xf  ; jbe    -> true   (0xe..0xf)
cmp ecx, 0x1c ; jne    -> false
cmp ecx, 0x29 ; je     -> true
```

*Purpose* beyond "it is the exact whitelist controlling the
`FUN_010f325b` queue call at `0x10f3eff`" is unestablished.

### `FUN_010af980` (313 bytes) — cursor hit test

Called `FUN_010b6710`; the global at `0x1245d01` gates a secondary
debug path that calls `EnterCriticalSection` (`[0x1133140]`) and
`LeaveCriticalSection` (`[0x1133144]`) around the same object fetch
(`0x10af9ac`, `0x10af9c5`). The result consuming the argument is
`test al, al; je` in the caller, so the caller — whose semantics are
documented above as the same *point kept inside the engine rect* —
determines the bool. What `buffer + 0x58` (site `0x10af9b9`) is, is
**unestablished**.

### `FUN_010f647a` (19 bytes), `FUN_010f648d` (39 bytes) — two one-property predicates

`FUN_010f647a` is one of the smallest procedures in the `input` module
range: it reads a single pointer global `0xb6ce2e0`, returns `0` when
null and otherwise `byte ptr [eax + 0x2b8]`. So it is a *flag read*.
`FUN_010f648d` calls `FUN_00df6fb9` twice with the globals
`0x18691bc` / `0x18691c4` and `xor`s the results together; these
two calls are visible at sites `0x10f6492` and `0x10f649b`. Neither
predicate is sunk into a doc; their names stay `unestablished`.

### `FUN_00e38ad3` — the bounded RAWINPUT ring allocator

Head (record `0x58ad3`):

```
mov  esi, dword ptr [0x125920c]     ; write cursor
add  esi, dword ptr [ebp + 8]       ; += requested bytes
and  esi, dword ptr [0x1259210]     ; ring mask
cmp  esi, dword ptr [0x1259204]     ; ring high-water mark
```

so the allocator advances `[0x125920c]` by the request size, wraps it
by the mask, and refuses to proceed when the write cursor passes the
mark `[0x1259204]` — an arena with `ReadPointer`s `0x1259208` holding
the current frame's `pData`. The consumer (the RAWINPUT fetch above)
uses the same `[0x1259208]` to hold the fetch.

## Modding relevance

* `0xb640394` / `0xb640398` are the canonical cursor pair every
  iteration of the engine consumes; they are the practical patch point
  for any custom cursor-invalidation logic.
* The five mouse-button records + their three double-click condition
  globals give direct control over Win32 double-click cadence/zone
  without touching the system.
* Shadow state globals `0xb6cdf78` (keyboard) and
`0xb6cdf5c` (mouse buttons) are the bitmaps the rest of
the engine reads; keeping them consistent is what makes L5-style
native dispatch hooks (see [CAPABILITY-MATRIX](CAPABILITY-MATRIX.md))
stable.

## Unestablished list

1. Which engine input event (`type` field from `[0x148c204]`/`[0x148c208]`)
   names which of the codes `0x80 / 2 / 3 / 4 / 5 / 6 / 7 / 8` — no
   string evidence to link them.
2. The purpose of the ASCII-values branch and of `esi += 0xa4` / `0xa2`.
3. The unit of the divisor pair `[0x1246518]` and `[0x1246514]` (the
   two divisors the `[0x186194c] & 0x800` scaled-cursor path uses):
   their float values are `2.1955504417419434` (applied to cursor x,
   at `0x10f4060`) and `2.195833444595337` (applied to cursor y, at
   `0x10f4077`); what those scaled values are measured in is
   not in the body.
4. The semantic for `FUN_010f647a`, `FUN_010f648d` (see above).
5. Whether `[0x1259208]`'s RAWINPUT ring buffer is the same arena the
   Win32 allocator family uses elsewhere; a conclusive answer needs
   reading `FUN_00e38ad3`/`FUN_00e38dd2`/`FUN_00e38da0` end-to-end
   (open question, also in [OPEN-QUESTIONS](OPEN-QUESTIONS.md)).

## Cross-references

* [CORE-INPUT.md](CORE-INPUT.md) — the same `input` module's
  `gamekeys.cpp` dispatcher and `inputevent.cpp` setters that sit
  downstream of the queue nodes this body produces.
* [COVERAGE.md](COVERAGE.md) — the ledger whose `described`/`anchored`
  counts this page contributes to.
* [FEATURE-TO-CODE-MAP.md](FEATURE-TO-CODE-MAP.md) — index that routes
  gameplay feature names into engine procedures like this one.
