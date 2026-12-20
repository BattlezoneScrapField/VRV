> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x265a70`
> Historical page: `ENVCMD-PARAM-LOAD-0x265a70.md`
> Historical page SHA-256: `483c36516dbb46e72be1e798393672da01501a5a34f382992b6c99fc66b66ce0`
> Revision ticket: T-610

# Environment command parameter load at `0x265a70`

The body that **feeds** the parameter blocks. It builds a section name from the
command line, truncates it at the first `.`, appends a fixed suffix, opens the
configuration object, calls the commit member `0x265780` at `0x1045b05`, and then
reads a fixed list of tagged values straight into the destination blocks that
`0x265670` later copies back out. This is the producer the rest of the batch was
missing: the destinations `0x629f430`, `0x629f580` and `0x63551d8` are written
here, and one read lands inside the receiver at `0x12fa7b8`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `a0b228ca2b7b57b02f6a0fb59f40027f2596a60201a7af068a0c4a930239696c`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x265a70.txt` (230 lines), census at
`evidence/deep/coverage/scout-t97-0x265a70.json`.

<!-- procedure-contracts: 0x265a70 -->

## Contract

#### RVA `0x265a70` (VA `0x1045a70`) — parameter load from the config section

**Name build.**

| site | instruction | effect |
|---|---|---|
| `0x1045a70` | `push 0x12c; mov eax, 0x1129ec9; call 0xe53a29` | initialises a 300-byte local string from the literal at `0x1129ec9` |
| `0x1045a87` | `lea eax, [ebp - 0x11c]` with `esi = 0x104` | 260-byte buffer, the same count `0x264e50` uses |
| `0x1045a8f` | `call dword ptr [0x1133958]` | the string import the batch already uses twice |
| `0x1045a9e` | `call dword ptr [0x11335f0]` with `0x2e` | searches for `.` |
| `0x1045aab`/`0x1045aad` | `test eax, eax` / `mov byte ptr [eax], bl` | the name is **truncated at the first dot**; if there is no dot, nothing is cut |
| `0x1045abe` | `call dword ptr [0x1133900]` with literal `0x11c4918` | appends the fixed suffix |

**Handle.** `0x1045ac6`..`0x1045aee` zero sixteen bytes at `[ebp - 0x134]`
(`stosd` ×4) plus `[ebp - 0x134]`, `[ebp - 0x130]`, `[ebp - 0x12c]` and
`[ebp - 4]`. `0x1045af8` calls `0x110ee40` with `(handle = &[ebp-0x134], name,
0xa, 0)`; the boolean return in `al` is tested at `0x1045afd`, and a failure jumps
straight to the close at `0x1045e60`.

**Commit.** `0x1045b05 call 0x1045780` — the batch member `0x265780` — is called
**before** any value is read, so the commit runs against whatever the previous
load left behind.

**Value reads.** Thirteen reads follow the same four-call shape per entry: store a
four-byte key dword at `[ebp - 0x124]` and a length at `[ebp - 0x120]`, call
`0x110f2d0` with `(handle, key, index, 8)`, then call `0x110f2d0` again with
`(handle, destination, index, length)`. `edi` is the index, incremented once before
the first entry, and `esi` is 8 throughout.

| # | key dword | bytes as stored | length | destination | site |
|---|---|---|---|---|---|
| 1 | `0x534b595f` | `_YKS` | 4 | `[ebp - 0x138]`, pre-set to `0x10000` at `0x1045b10` | `0x1045b3d` |
| 2 | `0x534b5931` | `1YKS` | `0xd4` (212) | `0x629f430` | `0x1045b56` |
| 3 | `0x444f4d45` | `EMOD` | `0x710` (1,808) | `0x629f580` | `0x1045b95` |
| 4 | `0x5241494e` | `NIAR` | `0x74` (116) | `0x63551d8` | `0x1045c13` |
| 5 | `0x53504c54` | `TLPS` | `0x168` (360) | `[0x12fa7b8] + 0x3620` | `0x1045c58` |
| 6 | `0x464f4720` | ` GO F` | `0x1e8` (488) | `0x629fc90` | `0x1045c97` |
| 7 | `0x4d495252` | `RRIM` | 8 (`esi`) | `[0x126aed8] + 0x38` | `0x1045cd6` |
| 8 | `0x53544152` | `RATS` | `0x40` (64) | `0x63692b8` | `0x1045d15` |
| 9 | `0x53505254` | `TRPS` | `0xe0c` (3,596) | `0x6369340` | `0x1045d54` |
| 10 | `0x57415452` | `RTAW` | `0x24` (36) | `0x16bbadc` | `0x1045d93` |
| 11 | `0x424f4c54` | `TLOB` | `0xe0` (224) | `0x12e8a30` | `0x1045dd2` |
| 12 | `0x454e565f` | `_VNE` | `0x20` (32) | `0x126aef0` | `0x1045e11` |
| 13 | `0x454e5643` | `CVNE` | `0x10` (16) | `0x126aee0` | `0x1045e50` |

Two of the reads are not into globals: entry 5 writes into the receiver at
`+0x3620` and entry 7 into an object held at `0x126aed8`, `+0x38`.

**Cross-member check on the receiver.** Entry 5 writes `0x168` bytes at
`[0x12fa7b8] + 0x3620`, and `0x3620 + 0x168 = 0x3788` — the exact size `0x2658d0`
allocates with `0xe52e5d` and `0x2664c0` releases with `0xe52e8d`. The top of this
read is the top of the allocation, so `0x12fa7b8` is confirmed as the 14,216-byte
object and this body writes into its final field.

**Close.** `0x1045e55` calls `0x110f29f` on the success path and `0x1045e60`
calls it again for both paths, so a successful load closes the handle twice.
`0x1045e6b call 0xe539d3` runs before `ret`.

## What remains unknown

- `0x110ee40`, `0x110f2d0`, `0x110f29f`, `0xe53a29`, `0xe539d3` and the two
  string imports at `0x11335f0` and `0x1133900` are not resolved to names; the
  "configuration read" reading rests on the key/tag/limit shape of the thirteen
  entries and the paired open/close calls, not on a symbol.
- The key bytes are reported as stored. Their field boundaries — several look like
  reversed or split names — are not established, and the tag names are not
  asserted to be human-readable identifiers.
- `0x10000` pre-set for entry 1 with a four-byte length suggests a version or flag
  word, not a buffer, but that is not proven.
- That the double close on success is intentional rather than a redundant call is
  not established.
- No gameplay effect is claimed.
