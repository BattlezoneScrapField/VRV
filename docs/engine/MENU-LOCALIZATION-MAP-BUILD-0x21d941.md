# MENU LocalizationItems map builder at `0x21d941`

82 instructions in a 296-byte body (`FUN_00ffd941`, RVA `0x21d941`, VA `0x00ffd941`). No register arguments; the body takes no parameters and returns nothing. One inbound site: `0x21d05f` inside `0x21cf79`, reached only on the first unresolved config key. Twelve callee sites: the prologue `0xe53a29`, the wide-string constructor `0xdf8738`, the `wcslen` import pointer `[0x113394c]`, the wide-string append `0xe074df`, `memset` `0xe5458d` (0xb0 bytes), the container constructor `0xe18f28`, the comparator `0xdf5f56` with dispatch pointer `[0x113327c]`, the iterator/advance helpers `0xdf5fc1`/`0xdf650f`, the container dtor `0xe183e7`, `0xe18408` with dispatch `[0x113334c]`, string dtor `0xdeb2b8`, the `0x110f29f` epilogue helper and the cookie check `0xe539d3`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21d941.txt` (82 lines); census `evidence/deep/coverage/scout-t111-0x21d941.json`.

<!-- procedure-contracts: 0x21d941 -->

## Contract

**Path.** `0x21d950`–`0x21d961` zeroes three dwords at `[ebp-0x24]` (a container header), then `0x21d964`–`0x21d98a` constructs a wide string at `[ebp-0x3c]` from the path prefix object at `0x1261fb8` and appends the wide literal `0x11be0f8` = `LocalizationItems.txt`; the length for the append comes from the import pointer `[0x113394c]`.

**Load.** `0x21d98f`–`0x21d99c` clears a 0xb0-byte frame region at `[ebp-0xf0]` with `memset` `0xe5458d`. `0x21d9a1`–`0x21d9b3` selects the string body (`[ebp-0x3c]` or its heap pointer when the SSO capacity at `[ebp-0x28]` is at least 8) and passes it to `0xe18f28`. That call is the only one that receives the filename, so it is the read/parse step; its result is the container whose header lives at `[ebp-0xf0]`.

**Two seed nodes.** `0x21d9b8`–`0x21d9d8` reads the header's next pointer at `[ebp-0xf0]` then `[eax+4]`, and writes two dwords into the frame: the literal `0x11be1fc` at `[ebp+eax-0xf0]` and `eax-0x68` at `[ebp+eax-0xf4]`. In the reader's output `0x11be1fc` is the three-byte sequence `60 9d e1`, i.e. a key/value pair's payload pointer rather than printable text; the body is wiring header slots, not copying a string.

**Copy into the global map.** `0x21d9e3`–`0x21da2f` walks the global map at `0x16bb6c8`: `esi = [0x16bb6c8]`, `eax = [esi]` is the first node, and the loop compares each node against `esi` until it wraps. Each iteration takes the node's string at `[edx+0x10]`, picks the heap pointer when `[edx+0x14]` is at least `0x10`, pushes the comparator `0xdf5f56` and the string, calls `0xdf5fc1`, then dispatches through `[0x113327c]` and advances with `0xdf650f`. This is a range-insert from the persistent localisation map into the temporary one.

**Teardown.** `0x21da31` calls `0xe183e7` on the temporary container, `0x21da3c`–`0x21da4d` runs `0xe18408` then dispatch `[0x113334c]` on a second temporary at `[ebp-0x88]`, and `0x21da53`–`0x21da5e` destroys the two string objects (`0xdeb2b8` then `0x110f29f`). The body ends at `0x21da68` with a plain `ret`; no value is returned.

## Acceptance

`python tools/research_batch.py --rva 0x21d941 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 82 instructions with 0 undecoded bytes. The single inbound site `0x21d05f` is the census `callers` list and the twelve callee sites are the census `calls` list.

## What remains unknown

- `0xe18f28` is called with the filename and is read here as the loader; its body is outside this batch and the file format of `LocalizationItems.txt` is not established by this procedure.
- The container at `[ebp-0xf0]` is treated as a map-like header (copy at `[+4]`, node stride `0x68`) from the two stores at `0x21d9c1` and `0x21d9d8`; the field names are not proved.
- `0x11be1fc` is not printable in this capture; whether it is a key, a value, or a sentinel is not resolved, and the page deliberately does not guess a string.
- The two temporaries at `[ebp-0xf0]` and `[ebp-0x88]` have different teardown helpers (`0xe183e7` vs `0xe18408`+`[0x113334c]`); whether they are two container types or two instances of one is not established.
- The dispatch pointer `[0x113327c]` is an import/vtable slot with no name in this capture.
- No GPU candidate contributed to any claim here.