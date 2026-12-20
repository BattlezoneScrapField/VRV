> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x21f3e7`
> Historical page: `MENU-LANGUAGE-STRING-ACCESSOR-0x21f3e7.md`
> Historical page SHA-256: `185bbf982f3ba4aae2094c1ca19d8af0ad87acdb08be7ca6d4dc82b0e8e3a190`
> Revision ticket: T-610

# MENU language string accessor at `0x21f3e7`

29 instructions in a 94-byte body (`FUN_00fff3e7`, RVA `0x21f3e7`, VA `0x00fff3e7`). No parameters; returns a `char*` in `eax` that points at the global string `0x1257154` (or at its heap buffer when the string is long). Two inbound sites: `0x1d2a50` in `FUN_00fb2a49` and `0x1dc4dd` in `FUN_00fbc4c2`. Six callee sites: the prologue `0xe539f5`, the provider `0xfe7695`, a virtual dispatch through `[edx+0x18]`, the `strlen` import pointer `[0x11338f4]`, the string assignment `0xdf21d8`, the temporary dtor `0xdf20ed`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `073ced752e780980fc7b0ef39c558f399373b428d56ac78504727bda0160987a`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21f3e7.txt` (29 lines); census `evidence/deep/coverage/scout-t111-0x21f3e7.json`.

<!-- procedure-contracts: 0x21f3e7 -->

## Contract

**Fetch from the provider.** `0x21f3f3` calls `0xfe7695`, which returns an object in `eax`. The body then loads that object's vtable (`edx = [eax]`), copies the object pointer into `ecx`, pushes the address of a local string handle `[ebp-0x28]`, and calls the virtual slot at `[edx+0x18]`. The local handle receives the provider's current language string; `eax` becomes that string.

**Normalise to the raw characters.** `0xfff405`–`0xfff411` tests the MSVC string capacity field `[esi+0x14]` against `0x10`; when it is at least `0x10` the body replaces `esi` with the heap pointer `[esi]`, so the pointer always addresses the character data itself.

**Copy into the shared global.** `0xfff411`–`0xfff422` measures the string with the `strlen` import pointer `[0x11338f4]` and assigns it into the global string object `0x1257154` through `0xdf21d8`. `0xfff427` destroys the temporary handle with `0xdf20ed`.

**Return the character pointer.** `0xfff42f` compares the global capacity `[0x1257168]` with `0x10`; when it is at least `0x10` the body loads the heap pointer from `[0x1257154]`, otherwise `esi` already holds the SSO buffer address. `eax = esi` at `0xfff43d`, so callers receive a NUL-terminated `char*` that stays valid until the next call.

## Acceptance

`python tools/research_batch.py --rva 0x21f3e7 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 29 instructions with 0 undecoded bytes. The two inbound sites are the census `callers` list and the six callee sites are the census `calls` list.

## What remains unknown

- `0xfe7695` and its virtual slot `[edx+0x18]` are outside this batch; the accessor's "language string" meaning is an inference from the copy target and from its callers, not from the provider's body.
- The global at `0x1257154` is written here and read by the return path; whether another procedure reads it directly (and would see the intermediate state) is not enumerated.
- The returned pointer aliases a global, so the lifetime claim ("valid until the next call") is a property of this body only; callers that cache it across calls are not checked.
- The capacity constant `0x10` is the MSVC SSO threshold; the field at `+0x14` is read as capacity, which matches the rest of this batch but is not proved from this body alone.
- No GPU candidate contributed to any claim here.