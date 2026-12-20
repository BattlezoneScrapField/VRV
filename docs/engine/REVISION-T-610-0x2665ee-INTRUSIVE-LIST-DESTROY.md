> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2665ee`
> Historical page: `INTRUSIVE-LIST-DESTROY-0x2665ee.md`
> Historical page SHA-256: `a682565e94cbbc0d6e1d62b9284e3a5df321956215074083047f71d5afb11ece`
> Revision ticket: T-610

# Intrusive list destroy at `0x2665ee`

This body walks an intrusive **circular** list whose head pointer lives at
`0x629f504`, destroys each node through `0xdf650f`, and stops when the cursor
returns to the head. It is the only member of the T-97 batch that reaches another
procedure through a data reference: its VA `0x10465ee` occurs in `.text` at
`0x266a5a` and `0x26725f`, both direct call sites.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `83e03f6cb676d57b4e29f1f3a1997914444da0a310ffc1214cc1da2779ea5517`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x2665ee.txt` (25 lines), census at
`evidence/deep/coverage/scout-t97-0x2665ee.json`.

<!-- procedure-contracts: 0x2665ee -->

## Contract

#### RVA `0x2665ee` (VA `0x10465ee`) — circular list teardown

**Frame.** `0x10465f3` reads the stack cookie from `0x123c034`, xors it with
`ebp` and stores the result at `[ebp - 4]`; `0x1046620` re-reads it, xors with
`ebp` and calls `0xe52e4c`, the cookie check. The body therefore has a protected
frame even though it allocates only eight bytes of locals.

**Walk.**

| site | instruction | effect |
|---|---|---|
| `0x10465fe` | `mov esi, dword ptr [0x629f504]` | head; kept in `esi` for the whole walk |
| `0x1046604` | `mov eax, dword ptr [esi]` | first node is the head's own target |
| `0x1046606` | `mov dword ptr [ebp - 8], eax` | cursor in a stack slot, so `0xdf650f` can take its address |
| `0x1046609` | `jmp 0x104661c` | the loop tests before its first body, so an empty list is safe |
| `0x104660b` | `mov eax, dword ptr [eax + 0x10]` | next pointer is at node `+0x10` |
| `0x104660e` | `lea ecx, [ebp - 8]` | `this` for the destroy call is the cursor slot |
| `0x1046611` | `and dword ptr [eax], 0` | the successor's first dword is cleared |
| `0x1046614` | `call 0xdf650f` | node destroy; the callee is outside this batch |
| `0x1046619` | `mov eax, dword ptr [ebp - 8]` | reload the cursor after the call |
| `0x104661c` | `cmp eax, esi` / `jne 0x104660b` | terminates when the cursor equals the head |

Because the stop condition is equality with the head rather than null, the list is
circular and the destroy is bounded by the ring, not by a null terminator. The
clear at `0x1046611` happens **before** the destroy call and on the successor, so
the successor's first field is already zero when its own iteration begins.

## Callers

| caller | site |
|---|---|
| `0x266a5a` | in `.text`, owner not classified as a procedure in this batch |
| `0x26725f` | in `.text`, owner not classified as a procedure in this batch |

The census records zero callers in the inventory, which is consistent with both
sites lying inside procedures the inventory does not start at that address.

## What remains unknown

- `0xdf650f` is not documented, so "destroy" is inferred from the call site and
  the cleared successor field, not from the callee.
- `0x629f504` is written by a low-address initialiser at `0xde6cd2` from the
  result of `0xdf6a37`; that producer is outside this batch and its contract is not
  established here.
- The node layout beyond `+0x10` is not measured by this body.
- No gameplay effect is claimed.
