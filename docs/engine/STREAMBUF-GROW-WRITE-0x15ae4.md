# Stream-buffer overflow-style write and growth at `0x15ae4`

`FUN_00df5ae4`, RVA `0x15ae4`, VA `0x00df5ae4`: 308 bytes, 116 instructions. `ECX` supplies the object; one integer stack argument is consumed by `ret 4`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `4e02b7b4b82147ee550bb56e8b0355fd6c8c78e61298bdec770dc37c60136626`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x15ae4.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x15ae4.json), [captured imports and allocator helper](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x15ae4 -->

## Observed contract

The fields at object offsets `+0xc`, `+0x10`, `+0x1c`, `+0x20`, `+0x2c`, `+0x30` are pointers to other fields, not the buffer values themselves. The imported `std::basic_streambuf<char>::_Pninc` supports reading the `+0x20` and `+0x30` pointees as the put position and remaining count. All addresses below use that extra indirection.

If flag `2` at `object+0x3c` is set, return `-1` without writing. Otherwise input `-1` returns zero without writing. This ordering matters: flag `2` wins even for the no-character input.

Let `P = *[object+0x20]`, `R = *[object+0x30]`. When `P != 0` and unsigned `P < P+R`, call `_Pninc` through VA `0x01133338`, store the argument's low byte through its returned pointer, set `object+0x38 = P+1`, and return the original integer argument. The rest of the integer is not normalized to an unsigned byte.

## Growth path

Let `B = *[object+0xc]` and old capacity `C = (P+R-B)` when `P != 0`, otherwise zero. Choose new byte capacity as follows: 32 if `C < 32`; `2*C` if `32 <= C < 0x3fffffff`; `0x7fffffff` if `0x3fffffff <= C < 0x7fffffff`; otherwise return `-1`.

Allocate through `0xb0d9`, then call captured `memcpy(new, B, C)` at `0x15b7b`. The copied length is capacity, not an independently measured live-data length. Before the final character write, set `object+0x38 = new+C+1`, put-begin to `new`, put-position to `new+C`, and remaining put count to `new_capacity-C`.

The flag-`4` branch at `0x15ba4` has distinct literal stores: `*[object+0xc] = new`, `*[object+0x1c] = 0`, `*[object+0x2c] = new`. The last value is the new address, not zero or the capacity; assigning a stronger source-level meaning would conceal what the binary does.

Without flag `4`, preserve the old get-position's displacement from `B`: set get-begin to `new`, get-position to `old_get_position-B+new`, and its count to `(new+C+1)-new_get_position`. If ownership flag `1` was set, call `0xb26e(B, C)`; otherwise leave old storage unreleased. Set flag `1`, call `_Pninc`, store the input's low byte and return the original integer.

## Call evidence

No inbound direct site appears in the census; a virtual-table slot is not identified here. Two outgoing direct sites: `0x15b6e` to `0xb0d9`, `0x15bef` to `0xb26e`. Three indirect sites resolve to `_Pninc` twice (`0x15b1e`, `0x15c01`) and `VCRUNTIME140.dll!memcpy` once (`0x15b7b`). These support an overflow-style stream-buffer method, not complete recovered class identity.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) retains independent branch-by-branch review and body/page hashes. `python tools/check_t120.py` reproduces structural checks. The twelve-page boundary gate is shared and separate from semantic review.

## Limits and unknowns

The class, flag names, pointer-field aliasing constraints and imported `_Pninc` implementation are not recovered. This body alone does not prove a particular update to the put fields inside that import. Caller invariants must prevent invalid pointer/count arithmetic. No execution, exception-safety guarantee or GPU-derived semantics is claimed.
