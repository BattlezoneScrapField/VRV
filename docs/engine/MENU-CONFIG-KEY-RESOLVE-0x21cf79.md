# MENU config-key resolve at `0x21cf79`

144 instructions in a 439-byte body (`FUN_00ffcf79`, RVA `0x21cf79`, VA `0x00ffcf79`). Two register arguments: `ecx` = first key part (`ebx`), `edx` = second key part (`edi`); both are `char*` and both must be non-null with a non-zero first byte, otherwise the body returns the empty static string object `0x1257230`. Two inbound sites: `0x21dab2` in `FUN_00ffda99` and `0x21db8b` in `FUN_00ffdb72`. Twenty-two callee sites — the prologue `0xe53a29`, the string hash `0x21da69`, a map lookup `0xe182e4`, the `strlen` import pointer `[0x11338f4]`, string assign/append `0xdf21d8`/`0xdf6406`/`0xdf6338`, map probes `0xe04ad0`/`0xe19570`/`0xe19b41`/`0xe198f5`/`0xe19690`/`0xe18d18`, the string-copy helper `0x21dac4`, record-append `0xe19486`/`0xe1923f`, the record accessor `0x21dba5`, the localisation-map builder `0x21d941`, string dtors `0xdf20ed`/`0xdeb2b8`, and the cookie check `0xe539d3`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21cf79.txt` (144 lines); census `evidence/deep/coverage/scout-t111-0x21cf79.json`.

<!-- procedure-contracts: 0x21cf79 -->

## Contract

**Argument guard.** `0x21cf89`–`0x21cfa5` reject a null first part, a null second part, an empty first part or an empty second part, jumping to `0xffd125` which loads `0x1257230` into `eax` and returns it. `0x1257230` is an empty static `std::string` image, so the caller gets an empty string rather than a failure code.

**Hashed lookup.** `0x21cfab` calls `0x21da69`, a nine-instruction string-hash fold, and stores the result at `[ebp-0x18]`. `0x21cfb7`–`0x21cfbb` probes the global map with `0xe182e4` and compares the returned iterator (`esi`) with the map's end sentinel `0xb6917a4`; a hit jumps to `0xffd117`, the record-access path.

**Miss: build the composite key.** `0x21cff0`–`0x21d01f` copies the second part into a string at `[ebp-0x48]` via the `strlen` import pointer `[0x11338f4]` and `0xdf21d8`, then builds the composite key at `[ebp-0x60]`: the first part (`0xdf6406`), the one-byte separator `0x11af830` = `:`, and the second part (`0xdf6338` twice).

**Miss: populate the localisation map.** `0x21d032`–`0x21d05a` probes the map at `0x16bb6c8` with `0xe04ad0`; if the probe lands on that map's own head the body calls `0xe19570` and then `0x21d941`, the `LocalizationItems.txt` map builder. So the first unresolved key name triggers the localisation-table build.

**Miss: insert.** `0x21d073`–`0x21d0b3` inserts into the two global maps: `0xb6917a4` receives the hashed entry (`0xe19b41` allocate, `0xe198f5` link) and `0xb6917a0` receives the composite-key entry (`0xe19690` returns the node whose `[+0xc]` is the record vector base).

**Seven records, then one.** `0x21d0c6`–`0x21d0f9` loops seven times (`push 7; pop ebx`, `sub ebx, 1; jne`), each iteration copying the string at `[ebp-0x48]` through `0x21dac4` and appending a 0x30-byte element to the vector at `[esi+0xc]`: when `[esi+0x14]` (capacity) equals `[esi+0x10]` (end) it grows via `0xe1923f`, otherwise it constructs in place via `0xe19486` and advances the end pointer by `0x30`.

**Record access.** `0x21d117` calls `0x21dba5`, which returns a small index (clamped to `1..3` inside that body), then `dec eax`, multiplies by `0x30` and adds the vector base `[esi+0xc]`. The returned pointer is therefore element `n-1` of the 0x30-byte record vector, with `n` fixed by the video-config singleton rather than by either argument.

## Acceptance

`python tools/research_batch.py --rva 0x21cf79 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 144 instructions with 0 undecoded bytes. The two inbound sites `0x21dab2`/`0x21db8b` are the census `callers` list; all 22 callee sites are the census `calls` list.

## What remains unknown

- The nine-instruction hash at `0x21da69` is documented only as a fold over the two arguments; its exact mixing constants are outside this body and are not restated here, so cache-key collisions cannot be reasoned about from this page.
- The record layout (0x30 bytes) is inferred from the append stride and the `imul 0x30` in the return; which fields the seven copies populate is not established.
- `0x21dba5` reads a field from the video-config singleton at offset `+0x50` and clamps it to `1..3`; what writes that field is outside this procedure and outside this batch.
- The map at `0x16bb6c8` and the two maps at `0xb6917a4`/`0xb6917a0` are global; their other users are not enumerated by this page.
- The composite separator `0x11af830` is read as `:`; a second argument containing `:` would make the composite key ambiguous, and this body does not escape it.
- No GPU candidate contributed to any claim here.