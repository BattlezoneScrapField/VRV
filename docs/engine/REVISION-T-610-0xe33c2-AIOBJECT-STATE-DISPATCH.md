> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe33c2`
> Historical page: `AIOBJECT-STATE-DISPATCH-0xe33c2.md`
> Historical page SHA-256: `5a904c6cc21609a1f7667f5cd6e23e73894532ed4ef36734dca55bb59d97d780`
> Revision ticket: T-610

# AIOBJECT state dispatch at `0xe33c2`

115 instructions in a 458-byte body (`FUN_00ec33c2`, RVA `0xe33c2`, VA `0x00ec33c2`). Thiscall: `ecx` = `ebx` (object). No inbound sites in census. 11 callee sites: `0x156ad3` (`FUN_00f36ad3`), `0xb37d` (`FUN_00deb37d`), `0xc9d6` (`FUN_00dec9d6`), `0xe358c` (`FUN_00ec358c`), `0xe7c2b` (`FUN_00ec7c2b`), `0x156c88` (`FUN_00f36c88`), `0xa1bb7` (`FUN_00e81bb7`), `0xe6069` (`FUN_00ec6069`), `0xe6212` (`FUN_00ec6212`), `0xc8c33` (`FUN_00ea8c33`), `0xa5dbd` (`FUN_00e85dbd`).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6e82db1023e12e647f9d6ee1f21e143682809f480801a8ee61afb0651ea10634`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe33c2.txt` (115 lines); census `evidence/deep/coverage/scout-T-113-0xe33c2.json`.

<!-- procedure-contracts: 0xe33c2 -->

## Contract

**State switch on `[ebx+0x11c]`.** `0xec33ca` loads the state word, subtracts 4 (`je 0xec34e1` -> state 4 path), then decrements and subtracts one more: `jne 0xec3588` returns through the epilogue, so only `[ebx+0x11c]==6` falls through to the state 6 path at `0xec33e2`. The dispatcher handles exactly those two values; every other state returns without action.

**State 6 path (`0xec33e2`).** Reads `ecx = [ebx+0x14]`. If `[ecx+0x4b8]` is zero, jumps to `0xec34d3`. Otherwise loads `clock=[0x12a8e18]` and compares `cvttss2si([clock+0xc8] + [0x11fd1d4]) + [ecx+0x53c]` with `[clock+0x60]`; the operands inside the conversion are scalar floats, and no scaling is applied to `[clock+0xc8]`. When the computed deadline is greater, calls `0x156ad3`/`0xb37d`/`0xc9d6`; a nonzero `al` sets `[ebx+0x124]=esi` and `[ebx+0x12c]=4`. Both outcomes of this branch reach `0xec34d3`. When the deadline is not greater, a clock value no greater than `[ebx+0xd4]` also reaches `0xec34d3`; otherwise `0xe358c` receives `xmm1` from `[[ecx+0x478]+0x32ac]`. A nonzero return sets `[ebx+0x124]=[eax+0x2e0]`, `[ebx+0x12c]=4`, and `[ebx+0xd4]=cvttss2si([clock+0xc8] * [0x11fd5e4] + [0x11fd1d4]) + [clock+0x60]`, then jumps directly to the epilogue at `0xec34a7`, bypassing `0xe7c2b`. A zero return stores the alternate deadline `cvttss2si(2*[clock+0xc8] + [0x11fd1d4]) + [clock+0x60]` and falls through. At `0xec34d3`, `push 1; call 0xe7c2b` precedes the epilogue.

**State 4 path (`0xec34e1`).** Uses `esi=&[ebx+0x124]` and `edi=&[ebx+0xb4]`, not the stored values. Calls `0x156c88` on `[esi]`, stores its result in `[edi]`, and calls `0xe81bb7` with `ecx=[ebx+0x14]`, `edx=edi`, and the pushed address `esi`. A zero `[edi]` or a clock value greater than `[ebx+0xd4]` sets `[ebx+0x12c]=6` and clears `[ebx+0xd4]`. Otherwise calls `0xe6069` and `0xe6212`, storing the first return byte at `[ebx+0x14c]`. When that byte is nonzero, `0xea8c33` selects the next predicate: its zero return permits the path; its nonzero return permits it only when `[ecx+0x590]==2`. If permitted, loads `xmm2=[ebx+0x114]` and `edx=[ebx+0xc0]`, calls `0xe85dbd`, pops `edi`/`esi`, stores `al` at `[ebx+0x151]`, pops `ebx`, and tail-jumps to `0xec6978`.

## Acceptance

`python tools/research_batch.py --rva 0xe33c2 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 115 instructions with 0 undecoded bytes. 11 callee sites match census `calls`; 0 inbound sites match census `callers`.

## What remains unknown

- State values 4 and 6 semantics inferred from the dispatcher only; the enumeration is not in the capture, and every other state value returns without action.
- `0x12a8e18` global structure fields (`+0x60`, `+0xc8`) are timing-related by usage but field names unknown.
- Callee semantics (`0x156ad3`, `0xb37d`, `0xc9d6`, `0xe358c`, `0xe7c2b`, `0x156c88`, `0xa1bb7`, `0xe6069`, `0xe6212`, `0xc8c33`, `0xa5dbd`, `0xec6978`) not established here.
- No inbound callers in census; reachability path unknown.
- No GPU candidate contributed to any claim here.
