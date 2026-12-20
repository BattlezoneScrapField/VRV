> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe358c`
> Historical page: `AIOBJECT-TARGET-ACQUIRE-0xe358c.md`
> Historical page SHA-256: `ff323411452f8b8dca7555cead9d519af46422576bbbe8b63dc8a70bc5f523e5`
> Revision ticket: T-610

# AIOBJECT target acquire helper at `0xe358c`

57 instructions in a 184-byte body (`FUN_00ec358c`, RVA `0xe358c`, VA `0x00ec358c`). Thiscall with SSE arg: `ecx` = object (`esi`), `xmm1` = threshold (saved to `[ebp-4]`). 2 inbound sites: `0xe294e`, `0xe3461` (`FUN_00ec33c2`). 5 callee sites: `0x156ad3`, `0xb37d`, `0xc9d6`, `0x11749`, `0xa4a0e`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `096f37649bf0b8178e57e2c114157a2fda7767348af73a7d014d1c8e435c8b5d`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe358c.txt` (57 lines); census `evidence/deep/coverage/scout-T-113-0xe358c.json`.

<!-- procedure-contracts: 0xe358c -->

## Contract

**Time-gated fast path.** Loads `clock=[0x12a8e18]` and computes `cvttss2si([clock+0xc8] * float32[0x11fd588] + float32[0x11fd1d4]) + [esi+0x53c]`. If `[clock+0x60]` is less than that deadline, calls `0x156ad3` and passes its result in `ecx` to `0xb37d`, keeping the latter result in `edi`. A nonzero `edi` is pushed to `0xc9d6` with `ecx=esi`; a nonzero `al` returns `edi` in `eax`. Otherwise the fallback runs.

**Fallback search.** Calls `0x11749` with `ecx=esi`. A zero return loads `xmm0=float32[0x11fd674]`; otherwise `xmm0=float32[eax+0x10]`. Restores the supplied threshold into `xmm1`. An ordered `xmm1>xmm0` retains `xmm0`; otherwise `movaps xmm0,xmm1` copies `xmm1` into it, including the unordered comparison case. `xmm1` itself is not clamped. Squares `xmm0` and stores it at `[ebp-4]`. With `config=[esi+0x478]`, pushes the zero-extended flag `byte[config+0x2fc0]==0x41`, then zero-extended `byte[config+0x33b1]`; `0xa4a0e` receives `ecx=esi` and `edx=&[ebp-4]`. Returns its result.

## Acceptance

`python tools/research_batch.py --rva 0xe358c --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 57 instructions with 0 undecoded bytes. 2 inbound sites and 5 callee sites match census.

## What remains unknown

- `0x156ad3`/`0xb37d`/`0xc9d6` form a candidate-validation chain; exact semantics unknown.
- `0x11749` return object layout (`+0x10` float) unknown.
- `0xa4a0e` is the fallback search; parameter semantics inferred from passed flags/threshold only.
- `byte [ecx+0x2fc0] == 0x41` ('A') flag meaning unknown.
- No GPU candidate contributed to any claim here.
