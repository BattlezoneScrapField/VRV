> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xcfcc`
> Historical page: `CONTAINER-VECTOR8-REALLOCATE-INSERT-0xcfcc.md`
> Historical page SHA-256: `0edf7f7627d07ae84d8576f7abd367f4060d33cb01fffdd4d59b933d68356180`
> Revision ticket: T-610

# Eight-byte vector-like reallocate insertion at `0xcfcc`

116 instructions in a 291-byte body (`FUN_00decfcc`, RVA `0xcfcc`, VA `0xdecfcc`). `ecx` supplies base/end/limit; two stack arguments are insertion position and a pointer to an eight-byte record; `ret 8` removes them. 5 inbound sites; examples `0x1cb68`, `0x1cbf1`, `0xaa751`, with complete census below. 3 callee sites (3 unique): `0xb0d9`, `0xb26e`, `0xae90`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `69c52f85ada50109276cef222b4ccf39ae8da094c5c5eee5770739cbed00b807`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xcfcc.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xcfcc.json); [allocation and caller context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xcfcc -->

## Contract

Save insertion index `(position-base)>>3`; compute old size `(end-base)>>3`. Size equal to `0x1fffffff` calls `0xae90`, whose capture-bound diagnostic is `vector<T> too long`. Required size is old size plus one. Choose at least required and normally capacity plus its half; unsafe growth falls back to required. Allocate eight times chosen capacity through `0xb0d9`, substituting `0xffffffff` for an out-of-range allocation count.

Convert the saved index back to byte offset by shifting left three. Load source dword 0 and dword 1 and store both at `new_buffer+offset` and `+4` before copying old records. If position equals old end, copy all old records to the beginning of the new buffer. Otherwise copy `[old_base,position)` to the prefix, then `[position,old_end)` to `new_buffer+offset+8`. Each copy loop transfers two dwords and advances eight bytes; no `memmove` or element destructor is called here.

After all copies, deallocate nonnull old storage through `0xb26e(old_base, (old_limit-old_base) & 0xfffffff8)`. Publish new base, end for required size and limit for chosen capacity. Return the new inserted-record address `new_base+offset`. Retained callers include capacity-full append and interior-insertion paths.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xcfcc`. It re-hashes and re-decodes the exact 116-instruction body, checks five inbound sites and three direct targets, then verifies eight-byte limits, two-dword insertion, prefix/suffix loop strides, release ordering, eight-byte deallocation mask and returned offset. The full gate runs once for the family.

## What remains unknown

- The two dwords' source types and ownership/lifetime semantics are not established; an eight-byte record is not automatically a pointer pair or scalar number.
- Position must be aligned, within valid old storage and reachable by eight-byte increments. Equality-based copy loops provide no protection against a malformed endpoint.
- Valid readable source and successful allocation are caller/helper obligations. No local null recovery or original exception guarantee is established.
- Static capture only; indirect reachability and installed-runtime equivalence remain unknown. No GPU candidate is accepted as semantics.
