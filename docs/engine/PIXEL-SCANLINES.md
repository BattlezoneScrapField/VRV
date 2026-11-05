# Pixel scanline loading, storage and dithering

<!-- procedure-contracts: 0x7a280 0x7d360 0x80100 0x79060 0x790a0 -->

Three large numeric procedures implement the DirectXTex family of pixel-row
conversions. The identification is an **inference from matching interfaces,
dispatch cases and constants**, not recovered debug symbols or proof of an
exact library commit. It explains why these large procedures contain no useful
engine strings: their inputs are numeric pixel formats and arrays of four floats.

The native carrier is the recorded public **2.0.185** capture,
`public-2.0.185-live.exe`, SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`,
base `0xde0000`. Code locations below are capture RVAs; explicitly marked data
VAs use that base. No new game run was performed. The
[carrier convention](BINARY-CARRIERS.md) remains authoritative.

## Source identification and its limits

The comparison edition is Microsoft's MIT-licensed
[DirectXTex at commit c7261a0](https://github.com/microsoft/DirectXTex/blob/c7261a095121bc4e483df64d3dfb1fa74e0e48d7/DirectXTex/DirectXTexConvert.cpp),
dated 2019-04-16. Its retained header supplies the three interfaces; its code
supplies the format case sets and ordered-dither constants. The source edition,
original license, file hashes and retrieval record are preserved once in
`_BZ_REA/corpus/github/directxtex/c7261a095121bc4e483df64d3dfb1fa74e0e48d7/`
and registered in the [source catalog](SOURCES.md).

Independent capture measurements agree on:

- all **74** nondefault load format cases;
- all **70** nondefault ordinary-store format cases;
- all **40** specialized dither format cases;
- all **32 float constants** in the ordered-dither table;
- five, six and nine stack arguments for the three respective functions,
  including the mutable source/error arrays in the dither path.

This is stronger than a similar-looking loop, but it still does not establish
the exact source revision or equality of every format's rounding edge cases.
The descriptions below separate native control-flow facts from that source-family
interpretation. No comparison source was compiled into VRV.

## Native function contracts

| Inferred role | RVA | Inventory body | Machine interface and effect |
| --- | --- | ---: | --- |
| Load a scanline into float vectors, `_LoadScanline` family | `0x7a280` | 11,447 B | Five x86 stack arguments: destination vector array, vector capacity/count, source bytes, source byte extent, format code. Reads supported packed pixels and writes four-float vectors. A vector occupies 16 bytes. Returns success/failure in **AL**. |
| Store float vectors as packed pixels, `_StoreScanline` family | `0x7d360` | 11,207 B | Six stack arguments: destination bytes, destination byte extent, format code, source vector array, vector count, threshold float. Packs supported formats and returns **AL**. The threshold is part of this interface, not a sixth integer. |
| Store with dithering, `_StoreScanlineDither` family | `0x80100` | 15,387 B | Nine stack arguments: the six ordinary-store inputs, row coordinate, slice coordinate, optional diffusion-error vector array. Source vectors are mutable. Specialized format branches dither before packing; other formats forward to ordinary store. Returns **AL**. |
| Four-lane rounding helper | `0x79060` | 57 B | Incoming/outgoing four-float vector in **XMM0**; uses XMM2–XMM4 as temporaries. No memory output or scalar return is established. See the measured formula below. |
| Four-lane clamp helper | `0x790a0` | 15 B | Incoming/outgoing vector in **XMM0**. Applies `MAXPS` against four zeros at VA `0x1193250`, then `MINPS` against four ones at VA `0x1193260`. For ordinary finite inputs this clamps each lane to **0..1**. Exceptional operands follow the SSE instructions' rules. No scale multiplication or memory result. |

The first three bodies use stack-aligned prologues but still take ordinary
32-bit stack slots in the order above. Do not pass a vector by value in place
of a vector-array pointer, or treat AL-returning boolean results as fully
defined EAX values. No source-level name has been applied to the binary.

## Format dispatch

The load and ordinary-store dispatchers subtract 2 and accept a switch index
through 188, covering numeric formats **2..190** before selecting a branch.
Dither subtracts 11 and accepts an index through 179, covering **11..190**.
Those are switch-table bounds, not a promise that every integer in them is
supported.

Each function uses a byte selector table followed by a DWORD code-pointer
table. `_BZ_REA/tools/pixel_scanline_map.py` decodes every selector and target
from the capture and compares the complete nondefault format set with the
pinned source. The tables lie after the recorded code-body endpoints; they
are data, not missing sequential instructions to append to the functions.

| Dispatcher | Byte selector table RVA | Target table RVA | Default behavior |
| --- | --- | --- | --- |
| Load | `0x7d050` | `0x7cf38` | RVA `0x7cf2c`: clears AL and returns false through its epilogue. |
| Ordinary store | `0x80030` | `0x7ff28` | RVA `0x7ff1c`: clears AL and returns false through its epilogue. |
| Dither | `0x83db0` | `0x83d1c` | RVA `0x83cd4`: forwards the six ordinary-store inputs to the store procedure. This is a fallback conversion, not an immediate unsupported-format error. |

The historical extension names matter. Numeric **189/190** in the comparison
edition are Xbox-specific packed formats, respectively
`R10G10B10_SNORM_A2_UNORM` and `R4G4_UNORM`. A newer Windows SDK assigns these
numbers different names. The measurement explicitly overrides newer SDK labels
with the pinned historical header's definitions; interpreting the capture's
189/190 branches as modern sampler-feedback formats would be incorrect.

## Buffer bounds and success

Native load explicitly rejects a null destination-vector pointer. Store
explicitly rejects a null source-vector pointer. These checks do not establish
validation of every other pointer, buffer extent or vector alignment.

Load's format-2 float-vector branch copies the smaller of source byte extent
and `16 * destination_count`, then returns true. It is not a guarantee that
the entire requested vector array was filled. The inspected integer-conversion
loops process complete input pixels while checking the destination end. The
inspected store loops bound packed writes by destination extent and source count.
Successful conversion is not an independently returned processed-pixel count.

The source edition uses assertions for assumptions such as valid format,
alignment and nonzero extents. Those source assertions are not evidence that
equivalent release-build checks exist in the capture. Integer overflow in
size/count arithmetic, deliberately invalid buffers and all exceptional floating
inputs have not been tested here.

## Dither state and fallback side effects

With a nonnull diffusion-error pointer, the native entry adds error vectors
starting at **error element 1** into each source vector, **overwriting the
source array**. It then clears `16 * (count + 2)` bytes of the error array.
These operations occur **before** format dispatch and its ordinary-store
fallback. Therefore even a format that takes the fallback path can have its
source/error buffers changed first.

With a null error pointer, it loads four consecutive floats from the ordered
table at data **VA `0x11388c0`**, starting at index
`(slice & 3) + 8 * (row & 3)`. It broadcasts those four values into four
vectors used cyclically by pixel index. All 32 stored floats match the pinned
source. This identifies the ordered-dither pattern independently of the
function-name inference.

The comparison source describes the error-spreading path as Floyd–Steinberg.
The binary's individual spreading weights, row direction and per-format
rounding/clamping paths still need focused instruction checks before claiming
bit-identical behavior for every supported format.

## Four-lane rounding helper

The 57-byte helper reads three constant vectors: sign-bit mask, absolute-value
mask and `2^23`. Per lane it constructs a sign-matched `2^23` value, evaluates
`(input + signed_magic) - signed_magic`, and selects that result only when
the input magnitude compares at most `2^23`. Larger or unordered lanes retain
the input through bitwise masking. It does not set the floating-point rounding
mode; results depend on the incoming MXCSR state. Exceptional values and signed
zero require the actual SSE semantics, not a host-language `round()` substitute.

## Reproduction and remaining work

`_BZ_REA/evidence/deep/pixel-scanline-185/dispatch-map.json` records all 558
selector entries, code targets, table hashes, source comparison sets and the
ordered constants. The enum header used for names is retained there as
`dxgiformat-10.0.26100.0.h`; its historical-name overrides come from the pinned
DirectXTex header. Source hashes, the native carrier hash and SDK enum hash
are part of the record. `python tools/pixel_scanline_map.py` regenerates it;
`python tools/verify_pixel_scanlines.py` checks the five bodies, all selector
entries, source-case agreement, constants and actual default-exit instructions.

The initial REA dossier request reached the provider's startup deadline before
yielding a function dossier. That failure is retained in its journal; it is
not evidence of successful decompilation. A separate provider attempt uses the
reported longer-startup remedy. Until its results are retained and checked,
the current native claims rest on file-backed instruction and dispatch-table
inspection, not a completed new REA dossier.

Remaining work: compare per-format packing
and saturation details, identify the texture pipeline callers, recover all
conversion helpers, validate row-pitch/partial-buffer behavior with fixtures,
and establish which texture/resource paths actually call these routines.
Their presence does not prove that every listed format is exposed by the game.
