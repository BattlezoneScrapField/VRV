> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe6cb5`
> Historical page: `AIOBJECT-TASK-STATE-EXPORT-0xe6cb5.md`
> Historical page SHA-256: `c4a2cd0f669e473042446c46af1c969c5c6c6fe160c88e5b9339457c57e94ce5`
> Revision ticket: T-610

# AIOBJECT task-state export at `0xe6cb5`

530 instructions in a 1522-byte body (`FUN_00ec6cb5`, RVA `0xe6cb5`, VA `0x00ec6cb5`). Thiscall: `ecx` = `edi` (AI object); one stack argument `[ebp+8]` = `esi`, the receiving interface. Most slots consume `(name, size, pointer)` triples; slot `+0xd8` consumes `(name, resolved value)`. 21 inbound sites; 8 direct call sites across 6 callees: `0xb37d`, `0x156c88`, `0xbee3` (3 sites), `0x134818`, `0xe3e85`, `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `799adf4e296285b1708d990ac4c25739b02bf61b0a9ec4d360047dd241634ac0`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe6cb5.txt` (530 lines); census `evidence/deep/coverage/scout-T-113-0xe6cb5.json`.

<!-- procedure-contracts: 0xe6cb5 -->

## Contract

**Prologue and handle preparation.** Builds a `0x14`-byte frame, saves `ebx`/`esi`/`edi`, and seeds the stack cookie from `[0x123c034]` xored with `ebp`; no exception-registration frame is installed here, because the body never writes `fs:[0]` and pushes no handler. If `[edi+0x98]` is non-null, it dereferences it once and calls `0xdeb37d` on that pointer, keeping the result in `[ebp-8]`; `[ebp-8]` is passed through `0xdebee3` at `0xec6f36` and the result emitted as `attackTarget` through slot `+0xd8`. `lea ebx,[edi+0x124]` makes `ebx` the address of the `himHandle` slot, and the 4-byte value at `[edi+0x124]` is validated by `0xf36c88`, cleared to zero when that call returns zero.

**Field-emission shape.** The census contains 61 indirect calls through `[esi]`. Fifty-eight use `(name, size, pointer)` arguments: the body pushes the name literal, byte size, and source pointer, then sets `ecx=esi` and calls the selected slot. Three calls through `+0xd8` instead take `(name, resolved value)` for `me`, `plan`, and `attackTarget`. Slot `+0x24` receives 12-byte fields; `+0x4c` receives 1-byte fields; `+0x8`, `+0x30`, `+0x34`, `+0x38`, and `+0x3c` receive 4-byte fields. Distinct slots and sizes are observed, but size alone cannot prove float, integer, handle, or pointer types.

**Fields written unconditionally (first group).** `curState` `[edi+0x11c]` (4), `nextState` `[edi+0x12c]` (4), `me` (resolved), `himHandle` `[edi+0x124]` (4), `wasInTransition` `[edi+0x152]` (1), `saveState` `[edi+0x138]` (4), `saveHandle` `[edi+0x134]` (4), `isSubTask` `[edi+0x14e]` (1), `taskMsg` `[edi+0x140]` (4), `gotoPoint` `[edi+0x1c]` (12), `plan` (resolved), `planPoint` `[edi+0x130]` (4), `m_GotoForce` `[edi+0x4c]` (12), `m_GotoDir` `[edi+0x40]` (12), `braccelFactor` `[edi+0xdc]` (4), `steerFactor` `[edi+0x108]` (4), `strafeFactor` `[edi+0x10c]` (4), `avoidSkip` `[edi+0x118]` (4), `lastStuck` `[edi+0x34]` (12), `pitch` `[edi+0x100]` (4), `m_PrevDirX` `[edi+0xfc]` (4), `targetArea` `[edi+0xbc]` (4, slot `+0x8`), `blastDist` `[edi+0xd8]` (4), `fireConeX` `[edi+0xe8]` (4), `fireConeY` `[edi+0xec]` (4), `fireAngle` `[edi+0xe4]` (4), `switchDist` `[edi+0x110]` (4), `attackStart` `[edi+0xc8]` (4), `attackTarget` (resolved), `noHitTime` `[edi+0xd0]` (4), `noAvoidTime` `[edi+0xcc]` (4), `m_HealthChangeLevel` `[edi+0xf8]` (4), `m_HealthChanged` `[edi+0x150]` (1), `strafeDir` `[edi+0x13c]` (4), `jumping` `[edi+0x14f]` (1), `chargeLevel` `[edi+0xe0]` (4), `lockTime` `[edi+0xf4]` (4).

**Conditional group on `[esi+8]`.** When `[esi+8]` is non-zero, `threatOrd` `[edi+0x148]` (4) and `evadeForce` `[edi+0x88]` (12) are added. The stream then continues with `fleeFrom` `[edi+0x18]` (4), `followGroup` `[edi+0x9c]` (4, slot `+0x8`), `timeOut` `[edi+0xd4]` (4), `firstPoint` `[edi+0x14d]` (1), `followHandle` `[edi+0x120]` (4), `followDist` `[edi+0xf0]` (4).

**Path queue export.** `followQueueSize` is the 4-byte stack temporary `[ebp-0xc]`, loaded from `[edi+0xb0]`. A loop starts at `[edi+0xac]` and stops when the index equals `[edi+0xac]+[edi+0xb0]`. The pointer saved at `0xec70ba` is initially zero; non-null values at `[edi+0xa0]` and `[[edi+0xa0]]` permit loading `[[[edi+0xa0]]]`. Each iteration reads descriptor `D=[saved pointer]`, table base `[D+4]`, and count `[D+8]`, then emits the dword pointer `table[((count-1) & index)]` with byte size 12 under the name `v`. The mask uses the descriptor count, not `followQueueSize`. If the saved pointer is zero and an iteration is required, the code sets `D=0` and attempts `[8]` before `[4]`; it does not supply a null-safe entry. `lastPoint` follows from `[edi+0x28]` with size 12.

**Weapon state.** `wpnSlot` `[edi+0x144]` is first set to `-1`. When the container at `[[edi+0x14]+0x4b8]` is non-null and `[edi+0xc0]` is non-zero, the slot is set to `0` and up to five attempts call `0xf14818(container, index)`; each failed attempt stores the next index into the slot and the loop exits as soon as the return value equals `[edi+0xc0]`. On failure the loop falls out after the fifth increment, so the slot holds `5` rather than a valid index; on success it holds the matching index. `rangeSq` `[edi+0x104]` (4) is emitted at `0xec7166` immediately before `wpnSlot` is written, so the weapon block is: slot search, `rangeSq`, `wpnSlot`, `weaponCheck`. `weaponCheck` is computed, not read: `0xec3e85([edi+0x14])` is compared with the stored `[edi+0xc4]`, and the byte written is `setne` of that comparison, widened to 4 bytes on the stack temporary `[ebp-0x10]`.

**Targeting group on `[esi+8] == 2 or 3`.** Only when the mode word equals 2 or 3 does the body emit `targetAcc` `[edi+0x58]` (12), `targetDiff` `[edi+0x64]` (12), `targetDir` `[edi+0x70]` (12), `targetVel` `[edi+0x7c]` (12), a second `weaponCheck` write of `[edi+0xc4]` (4), `targetDistSq` `[edi+0x114]` (4), `AmmoNear` `[edi+0x128]` (4), `ableToHit` `[edi+0x14c]` (1), `mayHitFriend` `[edi+0x151]` (1), and `skipObjHandle`, which is `[[edi+0xb8]+0x2e0]` when `[edi+0xb8]` is non-null and zero otherwise.

**Epilogue.** Checks the stack cookie by calling `__security_check_cookie` at VA `0xe52e4c` (RVA `0x72e4c`), restores `ebx/esi/edi`, and returns with `ret 4`, so the receiver pointer is the only stack argument.

## Acceptance

`python tools/research_batch.py --rva 0xe6cb5 --allow-described --full`: local PASS — the start is an inventory procedure start, the slice re-hashes to the census `body_sha256` (`799adf4e296285b1708d990ac4c25739b02bf61b0a9ec4d360047dd241634ac0`), it decodes to 530 instructions with 0 undecoded bytes of 1522. The 21 inbound sites and 8 callee sites named here match the census `callers` and `calls` lists.

## What remains unknown

- The receiving interface behind `[esi]` is not identified. Call sites establish two argument shapes and per-slot byte sizes, not the declaration or the types of all exported values.
- `[esi+8]` is read as a mode word because it gates two field groups; its enumeration and owner are not established.
- Field names come from the string literals the body points at; they label the exported fields, not the AI task class that will consume them.
- Callee semantics (`0xdeb37d`, `0xf36c88`, `0xdebee3`, `0xf14818`, `0xec3e85`) are not contracted here; `0xdeb37d` and `0xdebee3` are only observed as handle/source resolvers by call shape.
- The ring-buffer mask `(count-1)` implies a power-of-two capacity; that invariant is inferred from the masking instruction, not checked.
- VA `0xe52e4c` (RVA `0x72e4c`) is treated as the stack-cookie check by its position in the epilogue and its argument; its body was not examined.
- No GPU candidate contributed to any claim here.
