> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x21db12`
> Historical page: `MENU-LOCALIZATION-TABLE-RELOAD-0x21db12.md`
> Historical page SHA-256: `243cbc638080c0afbb868b02aa9ba1930195b64cca850934ce04d5aa3ea0a009`
> Revision ticket: T-610

# MENU localization table reload at `0x21db12`

26 instructions in a 96-byte body (`FUN_00ffdb12`, RVA `0x21db12`, VA `0x00ffdb12`). No parameters, no return value. One inbound site: `0xfc276` in `FUN_00edc20e`. Six callee sites: the prologue `0xe539f5`, the map destructor `0xe18ce2`, the size-carrying free `0xdeb4bb`, the CSV loader `0x21d130`, the per-entry worker `0x21d7d2`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `a63eedf748a85308625ebe7233176e75a88512c4fb1f8d6356f08b5a3762050b`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21db12.txt` (26 lines); census `evidence/deep/coverage/scout-t111-0x21db12.json`.

<!-- procedure-contracts: 0x21db12 -->

## Contract

**Destroy the cached key map.** `0x21db22` loads `ecx = 0xb6917a4` and calls `0xe18ce2`, the same global map that the config-key resolver inserts hashed keys into. `0x21db2c` then pushes `8` and calls `0xdeb4bb` with `ecx = 0xb6917a0`, the companion map node, freeing the eight-byte object. So this entry point invalidates the config-key cache before reloading the tables.

**Load the table file.** `0x21db3c` sets `ecx = 0x11be13c` and calls `0x21d130`. The literal at `0x11be13c` is `localization_table.csv`; `0x21d130` opens it as a file and, when the open fails, reports the missing table before returning. So this entry point re-reads the table after dropping the cache.

**Walk the module list.** `0x21db46` loads `eax = [0x14b8550]` and jumps into the loop at `0x21db64`. Each iteration computes `esi = eax - 0x1c` (the container start), checks the string capacity field at `[eax-8]` against `8`, selects the heap pointer when the capacity is at least 8, reads the byte flag at `[eax-4]` into `dl`, and calls `0x21d7d2` with `ecx = esi`, `dl = flag`. Then `eax = esi` and `0x21db64` compares `[0x14b854c]` with `eax`, continuing while it is below. In other words the loop runs from the list head at `0x14b8550` down to the sentinel at `0x14b854c`, one 0x1c-byte entry at a time.

**Return.** The epilogue at `0x21db6c` restores the EH frame and the body ends with a plain `ret` at `0x21db71`; `eax` is whatever the last callee left.

## Acceptance

`python tools/research_batch.py --rva 0x21db12 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 26 instructions with 0 undecoded bytes. The inbound site `0xfc276` is the census `callers` list and the six callee sites are the census `calls` list.

## What remains unknown

- `0xe18ce2` and `0xdeb4bb` are read as map-destroy and sized-free from their arguments; their bodies are outside this batch.
- The pairing of `0xb6917a4` (destroyed by `0xe18ce2`) with `0xb6917a0` (freed with size 8) is taken from the two adjacent calls; whether they are one cache object or two is not established.
- `0x21d130` is documented here only by its role as the CSV loader and its failure report; the `localization_table.csv` column layout is not covered.
- The list at `0x14b854c`/`0x14b8550` is walked but not enumerated; which module records it holds and who adds them is outside this procedure.
- The byte read at `[eax-4]` is passed as `dl`; its meaning (a reload flag?) is not established.
- No GPU candidate contributed to any claim here.