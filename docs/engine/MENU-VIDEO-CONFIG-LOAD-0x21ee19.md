# MENU video-config load at `0x21ee19`

297 instructions in a 1035-byte body (`FUN_00ffee19`, RVA `0x21ee19`, VA `0x00ffee19`). Calling convention: thiscall, `ecx` unused by the body; the procedure loads and populates the global video-settings object at `0xb6db200`. Two inbound sites: `0x21f884` inside the lazy initialiser `0x21f83f`, and an external site `0x2b30ea`. Twenty-nine callees: `0xe529a5` (default-value helper for an empty section name), `0xe05c2a`/`0xe074df`/`0xe05d10` (string construction and INI open), `0xe124bb` (get-string), `0xdf21d8`/`0xdf78c0` (string assign/append), `0xe19db0`/`0xe19e67`/`0xe19f01` (typed value getters), `0xdf8ce7` (`%dx%d` parse), `0x10938e0` (fallback block), `0xe05c82` (string dtor), and the cookie check.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21ee19.txt` (297 lines); census `evidence/deep/coverage/scout-t111-0x21ee19.json`.

<!-- procedure-contracts: 0x21ee19 -->

## Contract

**Default state first.** `0x21ee25`–`0x21ee94` writes the whole `0xb6db200` block before touching the file. Three MSVC `std::string` objects are zero-sized (size `0`, capacity `0xf`, first byte `0`): headers at `0xb6db208`, `0xb6db220`, `0xb6db238`. `loginSlot` at `0xb6db254` becomes `-1` (`or dword ptr [0xb6db254], 0xffffffff` at `0x21ee71`), the byte at `0xb6db200` and the byte at `0xb6db260` become `0`, the dword at `0xb6db204` becomes `0`, and `refreshRate` at `0xb6db278` becomes `0x3c` (60). `0x21ee94` compares the word at `0x12621c0` against `cx`; if the path prefix is empty it calls `0xe529a5` and keeps the defaults.

**Path and section.** `0x21eeac`–`0x21eee3` builds a string at `[ebp-0x34]` from the wide prefix object at `0x12621c0`, appends the wide literal `0x11b1c50` = `launch.ini`, and passes that to `0xe05d10`. Every value read then passes `0x11bbe04` = `config` as the section; two keys pass `0x11be4d0` = `video`, and two pass `0x11be4f0` = `mpSort`.

**Keys read, with sink in the global block.**

- `globalConfigWorkshopId` `0x11be4d8` → string `0xb6db208`; absent value falls back to `0x11870d8` = `0` (branch at `0x21ef24`).
- `selectedConfigWorkshopId` `0x11be508` → string `0xb6db220`; absent value is copied from `0xb6db208` through `0xdf78c0` (`0x21ef72`).
- `activeAddons` `0x11be4f8` → string `0xb6db238`; default `0x1185e00` (empty literal).
- `language` `0x11be530` → dword `0xb6db250`; the result is clamped to `0..3` by `cmp eax, 3` / `cmovbe` at `0x21efc0`.
- `loginSlot` `0x11be524` → dword `0xb6db254`, default `-1`.
- `hudScale` `0x11be544` → double getter `0xe19e67` with default `5.0` (`0x11fd438`); the body computes `int(2*v - 2.0)` (`0x11fd3e0` = `1.0`) into `0xb6db284` and `0xb6db288`, then stores `eax*0.5 + 1.0` (`0x11fd1d4`, `0x11fd27c`) as a double at `0xb6db290`.
- `adapter` `0x11be53c` → dword `0xb6db258`.
- `display` `0x11be55c` → dword `0xb6db25c`.
- `windowed` `0x11be550` → byte `0xb6db260`.
- `tripleBuffered` `0x11be56c` → byte `0xb6db261`.
- `VSync` `0x11be564` → byte `0xb6db262`.
- `specular` `0x11be590` → byte `0xb6db298`.
- `environmentMapping` `0x11be57c` → byte `0xb6db299`.
- `resolution` `0x11be5a4`, parsed with `%dx%d` `0x11be59c` through `0xdf8ce7` → dwords `0xb6db264` and `0xb6db268`; any parse count other than 2, or a non-positive dimension, zeroes both (`0x21f11a`–`0x21f135`).
- `multiSampleType` `0x11be5c0` → dword `0xb6db26c`.
- `samplerFilter` `0x11be5b0` → dword `0xb6db270`.
- `refreshRate` `0x11be5e4` → dword `0xb6db278`.
- `textureReduction` `0x11be5d0` → dword `0xb6db274`; the default comes from `0x10938e0` (`0x21f191`), matching the fallback used for `multiSampleQuality` below.
- `sortKey` `0x11be600` → dword `0xb6db27c`, section `mpSort` (`0x11be4f0`).
- `sortDirection` `0x11be5f0` → byte `0xb6db280`, section `mpSort`.

**Two literal fields and the final copy.** `0x21f181` writes `0x1d` into `0xb6db29c` and `0` into `0xb6db2a0` (the `multiSampleQuality` slot is not read from the file by this body). `0x21f1df` reads `byte [0x12a2ec0 + 0xc]`; when it is non-zero the body forces resolution `0x0`, `0x0` and `refreshRate` `8`, otherwise it copies the `specular` byte `0xb6db298` into `0x13dc3c4`.

**Return.** `eax = 0xb6db200` at `0x21f219`.

## Acceptance

`python tools/research_batch.py --rva 0x21ee19 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 297 instructions with 0 undecoded bytes. The two inbound sites `0x21f884` and `0x2b30ea` are the census `callers` list; all 31 callee sites are the census `calls` list.

## What remains unknown

- The getter family `0xe19db0`/`0xe19e67`/`0xe19f01` is classified by the shape of its arguments and return register, not by its own body; "int getter" and "bool getter" are inferences that would need those three procedures documented to become exact.
- `0x10938e0` is a fallback block outside this batch; its field layout is assumed to match `0xb6db200` but is not verified here.
- The flag byte at `0x12a2ec0 + 0xc` is read but its writer is outside this procedure, so the "safe mode" interpretation of the forced 8 Hz refresh is an inference.
- `0x11fd1d4` and `0x11fd27c` are read as `0.5` and `1.0` from their 32-bit halves; the double interpretations at `0x11fd438` and `0x11fd3e0` are `5.0` and `1.0`. Whether these are debuggable compiler artefacts or intentional design constants is not established.
- The `0xb6db2a0` dword written to zero is never read by this body; no page in this batch identifies its reader.
- No GPU candidate contributed to any claim here.
