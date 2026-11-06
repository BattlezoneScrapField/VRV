# MENU video-config save at `0x21f53a`

204 instructions in a 773-byte body (`FUN_00fff53a`, RVA `0x21f53a`, VA `0x00fff53a`). Thiscall: `ecx` = the settings object being persisted; `esi` keeps it for the whole body. 35 inbound sites — 10 in `FUN_00edd806` (`0xfd845`…`0xfd97f`), 5 in `FUN_01092230` (`0x2b22b4`…`0x2b2504`), 2 in `FUN_00eff08b`, 2 in `FUN_00fc7cdb`, plus single sites in `FUN_00df6453`, `FUN_00df64b3`, `FUN_00df64cc`, `FUN_00df64e8`, `FUN_00e4bf57`, `FUN_00e511e1`, `FUN_00ede9a9`, `FUN_00eff08b`, `FUN_00f0368d`, `FUN_00fe90b1`, `FUN_00fe9a82`, `FUN_00ff71df`, `FUN_00ff7494` and `FUN_010f538a`. 30 callees, dominated by the paired setter family `0xe0667b` (string), `0xe19f7a` (int), `0xe1a095` (bool) and `0xe1a004` (double), plus `0xe05c2a`/`0xe05c82` (INI object), `0xdf8738`/`0xe074df`/`0xe05d10` (path construction and open), `0xdeac68` (`sprintf`), `0xe1244d` (flush), `0xdeb2b8` (string dtor).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21f53a.txt` (204 lines); census `evidence/deep/coverage/scout-t111-0x21f53a.json`.

<!-- procedure-contracts: 0x21f53a -->

## Contract

**Deferred-write gate.** `0x21f54d` tests `dword [esi+4]` against zero. If it is greater than zero the body stores `1` at `byte [esi]` (`0x21f552`) and returns through the cookie epilogue at `0x21f839` without opening any file — the caller has asked for the write to be deferred and the byte at `[esi]` records that. If `[esi+4]` is zero or negative the body stores `0` at `byte [esi]` (`0x21f55f`) and performs the write.

**File.** `0x21f577`–`0x21f5c3` builds the path from the wide prefix object at `0x12621c0` plus the wide literal `0x11b1c50` = `launch.ini`, then calls `0xe05d10` to open it.

**Keys written, section `config` (`0x11bbe04`).**

- `globalConfigWorkshopId` `0x11be4d8` ← `[esi+8]` (string, `0xe0667b`)
- `selectedConfigWorkshopId` `0x11be508` ← `[esi+0x20]` (string)
- `activeAddons` `0x11be4f8` ← `[esi+0x38]` (string)

**Keys written, section `video` (`0x11be4d0`).**

- `loginSlot` `0x11be524` ← `[esi+0x54]` (int, `0xe19f7a`)
- `language` `0x11be530` ← `[esi+0x50]` (int)
- `adapter` `0x11be53c` ← `[esi+0x58]` (int)
- `display` `0x11be55c` ← `[esi+0x5c]` (int)
- `windowed` `0x11be550` ← `byte [esi+0x60]` (bool, `0xe1a095`)
- `tripleBuffered` `0x11be56c` ← `byte [esi+0x61]`
- `VSync` `0x11be564` ← `byte [esi+0x62]`
- `specular` `0x11be590` ← `byte [esi+0x98]`
- `environmentMapping` `0x11be57c` ← `byte [esi+0x99]`
- `resolution` `0x11be5a4` ← `sprintf("%dx%d")` `0x11be59c` over `[esi+0x64]`, `[esi+0x68]` (`0xdeac68` at `0x21f713`)
- `multiSampleType` `0x11be5c0` ← `[esi+0x6c]` (int)
- `multiSampleQuality` `0x11be61c` ← literal `0` via `0xe06bbe` at `0x21f75a` — this body never reads a stored quality value
- `samplerFilter` `0x11be5b0` ← `[esi+0x70]` (int)
- `refreshRate` `0x11be5e4` ← `[esi+0x78]` (int)
- `textureReduction` `0x11be5d0` ← `[esi+0x74]` (int)

**Keys written, section `mpSort` (`0x11be4f0`).**

- `sortKey` `0x11be600` ← `[esi+0x7c]` (int)
- `sortDirection` `0x11be5f0` ← `byte [esi+0x80]` (bool)

**Last key, section `video`.** `0x21f7cd`–`0x21f7fc` loads the int at `[esi+0x84]`, converts to double (`cvtdq2pd`), multiplies by `0x11fd3a0`, adds `0x11fd3e0` (`1.0`), converts to float then back to double, and calls the double setter `0xe1a004` with key `hudScale` `0x11be544`.

**Flush and teardown.** `0x21f801`–`0x21f81e` calls `0xe1244d` with a `1` flag after the last setter, then destroys the path strings (`0xdeb2b8` at `0x21f829` and again at `0x21f834`) and the INI object (`0xe05c82`). The body ends at `0x21f83e` with a plain `ret`; no value is returned.

## Acceptance

`python tools/research_batch.py --rva 0x21f53a --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 204 instructions with 0 undecoded bytes. The 35 inbound sites are the census `callers` list and the 30 callee sites are the census `calls` list.

## What remains unknown

- `[esi+4]` is described as a defer counter because a positive value suppresses the write and sets `[esi]`; no writer in this batch sets it, so the "counter" reading is an inference from the gate alone.
- The object at `esi` is not the global video-config block: its field offsets (`+0x50`, `+0x54`, `+0x98`, …) differ from the global block that the loader fills. No page in this batch establishes the adapter that copies between the two layouts.
- The double constant at `0x11fd3a0` is not decoded here; only `0x11fd3e0` is read as `1.0`, so the `hudScale` scale factor is unresolved.
- `multiSampleQuality` is written as a literal `0` (key `0x11be61c`), while the loader never reads that key; the field is symmetric only by absence.
- The `1` passed to the flush function at `0x21f80e` is read as a flush flag; its meaning would need that procedure's body.
- No GPU candidate contributed to any claim here.