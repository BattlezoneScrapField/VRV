> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xef0f`
> Historical page: `CONTAINER-LIST24-ERASE-0xef0f.md`
> Historical page SHA-256: `6b643a884ac01ab78065be19c51b1f7c26d3b9d8f828fac3252a10d7bd365f53`
> Revision ticket: T-610

# Twenty-four-byte list node erase at `0xef0f`

37 instructions in an 82-byte body (`FUN_00deef0f`, RVA `0xef0f`, VA `0xdeef0f`). `ecx` supplies a head/count object; two stack arguments supply output-iterator storage and the node; `ret 8` removes them. 4 inbound sites: `0xbffb1`, `0xc0590`, `0xc0682`, `0xc086a`. 2 callee sites (2 unique): `0xb26e`, `0x72e4c`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `6847f1819f2b1b9db181d2e251d23221193c0b6c2755bff6fbf7c15f9cdea99e`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xef0f.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xef0f.json); [cookie helper and caller context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xef0f -->

## Contract

Save `successor=[node]` into a stack argument slot. Set `[[node+4]]=successor`, then set `[successor+4]=[node+4]`, unlinking the node from its neighboring links. Decrement the dword count at `[object+4]`. Call `0xb26e(node, 0x18)` to release twenty-four bytes. No payload destructor appears in this body.

After deallocation, store the saved successor at `[output_iterator]` and return `output_iterator` in `eax`. Thus the return value is the caller-provided iterator-storage address, not the successor pointer itself. The successor is retained before freeing the node, avoiding a post-free read of its forward link.

The prologue saves global cookie XOR `ebp`; the epilogue reverses that XOR and calls `0x72e4c` (`__security_check_cookie`). This is cookie instrumentation, not a local node-validation mechanism. Retained callers pass stack addresses for iterator output and use the helper during list traversal/removal.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xef0f`. It binds all 37 independently decoded instructions and four direct callers, verifies both neighbor-link stores, count decrement, twenty-four-byte release, successor preservation and output-storage return. The cookie helper and caller windows are independently capture-bound. Full validation is shared by the twelve-page family.

## What remains unknown

- Original list specialization, payload type and ownership are unknown. The body does not destroy payloads before releasing the node.
- Node, both neighbors and output storage must be valid; erasing a sentinel or decrementing zero count is not guarded locally. Repeated erase of the same node is not safe by this body alone.
- No installed-runtime or allocator behavior is observed; direct-call census is a static lower bound.
- No GPU candidate contributed to accepted semantics.
