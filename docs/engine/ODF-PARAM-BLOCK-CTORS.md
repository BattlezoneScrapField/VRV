# The ODF-backed parameter-block constructors and their helpers

Static contracts for the constructor chain that fills a 0x670-byte object's
parameter block from the ODF parameter database, recovered by linear decode of
the public 2.0.185 capture. Every number below is read from instruction bytes,
not executed; a consequence the bytes do not force is stated as a hypothesis
rather than a fact.

<!-- procedure-contracts: 0x236660 0x236350 0x234016 0x16979a 0x16b0a5 0x16b037 0x32dd81 0xd980 -->

Capture identity: `public-2.0.185-live.exe`, SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`,
PE32 (x86, 32-bit), image base `0xde0000` (byte map), `.text` mapped at RVA
`0x1000` / VA `0xde1000`. All addresses in this page are RVAs unless stated as
VA; VA = RVA + `0xde0000`. The full retained decode of 0x236660 is kept as
`_BZ_REA/evidence/deep/coverage/capture-disassembly-0x236660.txt`.

## The factory: 0x236350 (VA `0x01016350`, 96 bytes, inventory `FUN_01016350`)

`__thiscall`. Allocates a zero-filled 0x670-byte object and constructs it:

1. `0x236377`-site: `FUN_0110c613` (allocator service) with `ecx` = the allocator
   instance reachable through the dword at `0x186a5b8`, one stack argument
   `0x670`; the bytes do not identify the tool name behind that routine.
2. `memset(dst, 0, 0x670)` via the `0xe5458d` CRT wrapper (`FUN_00e5458d`).
3. Tail construction call to 0x236660 with `ecx` = the new allocation, stack
   arguments `(this, [ebp + 8])`: the factory's own `this` is passed as the
   callee's first stack argument, the factory's stack parameter as the second.
4. The fall-through failure path (`allocation == 0`) returns 0 with the
   structured-exception unwinding reversed; `ret 4`.

## 0x236660 (VA `0x01016660`, 1,832 bytes, 436 instructions, `FUN_01016660`)

`__thiscall`, `ret 8`, two stack parameters: `param1` (a 0x670-class object used
as the value template; each field read from it is the fallback for that field)
and `param2` (passed through to the base constructor at 0x234016 unmodified).
The body writes a derived-class vtable `0x11bfeb4` (VA `0x011bfeb4`, `.rdata`)
into `[this + 0]`; the base constructor had written `0x11bfe20`.

Order of operations, all from the decode:

1. Base constructor 0x234016 with `(param1, param2)`. That base block covers the
   three floats at `+0x5b0/+0x5b4/+0x5b8` and the byte at `+0x5bc` (keys
   `0x337b6a1f`, `0x4d2b4bc9`, `0x49ea567e`, `0x1e3d30ed`, through the float
   getter 0x16b0a5 and the bool getter 0x16b037), zeroing those four fields and
   seeding `+0x5bc = 1` when `param1` is null.
2. `memset(this + 0x5c0, 0, 0x6c)` — the derived float/vector block, i.e. the
   27 consecutive floats from `+0x5c0` to `+0x62b`.
3. `[this + 0] = 0x11bfeb4` — the derived vtable overwrites the base value.
4. Object identity is taken from the CRC-32 (0x32dd81) of the NUL-terminated
   string at `this + 0x60`, initial value 0; the helper chain then reads that
   first argument into every lookup as `edx`.
5. **Vector fields** — keys `0x9bbfb267` (dst `+0x5c4`), `0xf5a8c7f9`
   (`+0x5d0`), `0xacb97245` (`+0x5dc`), `0x8f1e7bcf` (`+0x5e8`): the three
   template floats are copied into the destination first, then when the
   database lookup 0x16979a returns a non-null string the body calls the
   sscanf wrapper 0xd980 with format `"%f %f %f"` (string at VA `0x011a1ed0`)
   and pointers to the same three destination floats, so a parsed triple
   overwrites the template triple and any partial or failed parse leaves the
   template values in place.
6. **Scalar fields** — keys `0x9ec99935` (dst `+0x62c`), `0x14b35493`
   (`+0x630`), `0x61e5fb` (`+0x5c0`), `0x546057e7` (`+0x628`), `0xb61d193c`
   (`+0x634`), `0x5849e751` (`+0x624`), `0x51b9ade5` (`+0x638`): on a hit the
   returned string goes through atof (IAT slot `.rdata` VA `0x011336fc`,
   `atof` from api-ms-win-crt-convert-l1-1-0.dll) and the result is stored in
   the field; on a miss the template's own value is stored instead.
7. Derived tier tables are computed from four of the stored scalars, with the
   bit-exact original always as the third entry:

   | source | first (`x * k1`) | second (`x * k2`) | third | constants |
   |---|---|---|---|---|
   | `+0x62c` | `[+0x5f4] = * 4.0` | `[+0x5f8] = * 2.0` | `[+0x5fc] = x` | `0x11fd4d0 = 4.0` |
   | `+0x630` | `[+0x600] = * 4.0` | `[+0x604] = * 2.0` | `[+0x608] = x` | `0x11fd4d0 = 4.0` |
   | `+0x634` | `[+0x60c] = * 0.6` | `[+0x610] = * 0.8` | `[+0x614] = x` | `0x11fd1f0 = 0.6`, `0x11fd238 = 0.8` |
   | `+0x638` | `[+0x618] = * 2.0` | `[+0x61c] = * 1.5` | `[+0x620] = x` | `0x11fd330 = 1.5` |

8. Tier selection: `tier = byte[*(0x12a2ec0) + 0xcc0]` (the settings object,
   `e:\bigboat\bz2\source\gamelgc`-registered per CORE-GAMELGC.md), then the
   four active fields `[+0x62c]`, `[+0x630]`, `[+0x634]`, `[+0x638]` are
   overwritten with `table[0x5f4][tier]`, `[0x600][tier]`, `[0x60c][tier]`,
   `[0x618][tier]` respectively. The index is a raw byte used against 3-entry
   tables; the decode shows no bound check, so a value above 2 would read the
   next field's float. Whether the engine guarantees `tier <= 2` is not
   established by this pass.
9. Escape path (`param1 == 0`, decoded at `0x236c95`): raw field defaults only —
   `[+0x62c] = 0x7f7fffff` (FLT_MAX bit pattern), `[+0x630] = 0.0f`, the twelve
   vector floats zeroed, `[+0x5c0] = 1.0f`, `[+0x628] = 0.0f`,
   `[+0x634] = 400.0f` (`0x43c80000`), `[+0x624] = -10.0f` (`0xc1200000`),
   `[+0x638] = 0.1f` (`0x3dcccccd`). This path skips the tier tables and the
   tier overwrite; the raw defaults stay as the final values.
10. Shared tail (both paths converge at `0x236d4f`): when the byte `0x126b05d`
    is non-zero and the pointer `0x12f8ccc` is non-null and its first dword is
    zero, the body calls 0x2364a0 (`FUN_010164a0`, 430 bytes — a routine this
    pass did not decode further; its identity is unestablished). Then
    `byte[+0x539] = 1`, and the function returns `this` in `eax` (`mov eax,
    esi; ...; ret 8`).

## Helper contracts recovered in this pass

### 0x32dd81 (VA `0x0110dd81`, 59 bytes, `FUN_0110dd81`) — CRC-32

Two stack arguments: a NUL-terminated byte-string pointer and an initial seed.
This is MSB-first, non-reflected CRC-32, polynomial `0x04c11db7`.
Start with `state = (~seed) & 0xffffffff`; for each
nonzero input byte, fold it and compute
`state = ((state << 8) & 0xffffffff) ^ table[(state >> 24) ^ folded_byte]`.
The 256-dword table is at VA `0x011821c0`; final `~state` returns in `eax`.
`shr eax, 0x18` selects the high byte and `shl edx, 8` advances the state.

Folding uses signed-char indexing: `movsx eax, al` before the byte lookup at
VA `0x011825c0`. The complete signed lookup window is 256 bytes starting at
VA `0x01182540`, indices `-128..127` relative to `0x011825c0`. ASCII `A`-`Z`
maps to `a`-`z`, other ASCII bytes are unchanged. Inputs `0x80..0xff` select
preceding CRC-table bytes, not the forward table's identity folding; no
locale or Unicode normalization is established. At seed zero, `123456789`
gives `0xfc891918`, `DEFAULT` and `default` give `0x8f651465`, and single
bytes `0x80` and `0xff` give `0x738aada3` and `0x0808d082` respectively.

Null input returns seed unchanged without a string read (`test esi, esi`
branches directly to the final complement). An empty string also returns
seed unchanged. Non-null input reads until the first NUL; the routine has no
length bound, so a readable terminator remains required. The full 59-byte
body SHA-256 is `095ebb9de955ca7eeee827bcdeb849400d97b8440aa83f029765ff5d546df019`.
Reproduce: `python -B tests/test_crc_reading.py` in `_BZ_REA`; it checks the
original capture, full body, signed table window and this helper reading.
FUN3D-PARAMETERDB.md cites this routine as the ODF-name normalizer. Static
capture facts only; no runtime equivalence is claimed.

### 0xd980 (VA `0x00e6d980`, 43 bytes, `FUN_00ded980`) — sscanf wrapper

`__cdecl`; arguments `(char *buffer, char *format, ...)`. The body forwards
format and a built va_list through the CRT helper pair and lands on
`__stdio_common_vsscanf` (IAT slot VA `0x011338d0`,
api-ms-win-crt-stdio-l1-1-0.dll). Equivalent to `sscanf(buffer, fmt, ...)`.
Return value: whatever the CRT helper yields; the constructor at 0x236660
ignores it, which is exactly why the vector fields are pre-seeded with the
template values before every parse.

### 0x16979a (VA `0x00f4979a`, 146 bytes, `FUN_00f4979a`) — two-key string get

`__fastcall`-shaped: group/key pair in `(ecx, edx)` plus one stack argument.
`ecx` is the registry handle this object keeps at `+0x1c`, `edx` is the CRC-32
object identity, the stack dword the per-field key CRC. Two STL-style map
finds run in sequence (`FUN_00dfe17b`, then `FUN_00dedb5b` against the node's
`+0x4a0` table and again against the record's `+0x2c` table), each compared
against its container's sentinel; a miss at either point yields `eax = 0`. A
hit copies five dwords from `record + 0xc` to a local and returns the fifth as
the mapped value pointer. FUN3D-PARAMETERDB.md contracts this routine
independently; the two-level `(identity-crc, field-crc)` shape written here is
what 0x236660 and 0x234016 consume.

### 0x16b0a5 (VA `0x00f4b0a5`, 59 bytes, `FUN_00f4b0a5`) — float get with default

`(crc_key, float *dst, float default_value)`. Calls 0x16979a; on a string hit
stores `atof` (VA `0x011336fc` slot) into `*dst` and returns `al = 1`; on a miss
stores `default_value` and returns `al = 0`.

### 0x16b037 (VA `0x00f4b037`, 110 bytes, `FUN_00f4b037`) — bool get with default

`(crc_key, bool *dst, unsigned char default_value)`. On a string hit, the first
character selects: `Y`/`y` and (through the `0x55` path) `T` store 1; `N`/`n`
and `F` store 0; `0` and `1` store 0/1 respectively (the `0x21`-chain decrements
map digit `0x30` and `0x31`); any other first character falls through to
`*dst = default_value` with `al = 0`. No lookup hit also stores the default and
returns 0.

## What this page does not claim

- No field names. Every offset list is the layout as decoded; no symbol was
  recovered for the class, its vtable, or any CRC key. The eleven 32-bit field
  keys are opaque constants here; reversing them into key strings is unfinished
  work and is recorded in OPEN-QUESTIONS.md.
- No runtime claim. Nothing was launched; the `+0x539 = 1` flag, the settings
  object's `+0xcc0` (what the options panel calls it) and the effect of
  calling 0x2364a0 are decode-level facts only.
- The `0x61e5fb` key is a small value compared with the other ten full-sized
  CRC constants; whether that asymmetry is intentional or a key of a different
  algorithm variant is not established.

## Modding surface, bounded by what is proven

- **L1 (config)**: the vector fields are parsed at load/construct time from the
  ODF parameter database with `"%f %f %f"`, so a three-number value string is a
  per-object configuration point; the eleven keys and the object-identity CRC
  chain are reusable facts for building such entries. Which ODF class owns
  which key circle is not established by this pass.
- **L1 (settings)**: the tier byte lives at byte `+0xcc0` of the settings
  object `0x12a2ec0`, the same object the graphics options pages register keys
  on; changing that byte changes which derived multiplier row the constructor
  installs. It is set at construction, so value changes after the fact need
  the constructors or the tier logic re-run — a hypothesis, not verified.
- **L6/L7 (hook)**: the constructor chain is a single direct call
  (`0x2363ac -> 0x1016660`) out of the 0x236350 factory, so a native hook has a
  clean seam; version-specific and beyond the scope of this pass.

## Verification

Reproduce: `python - <<…` linear decode of 0x236660 via `tools/gap_top.py`'s
image/decoder helpers (same capture, image base `0xde0000`), confirm the string
at VA `0x011a1ed0` is `"%f %f %f"`, the float constants at the four addresses
listed in the tier table, the ato-f/sscanf IAT identity, and that 0x236350's
construction call is at site `0x2363ac`. A verifier refusing a drifted copy of
those checks is recorded in `.saipen/intake/coverage/SRC-028.json` work.
