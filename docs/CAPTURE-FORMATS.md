# Capture formats: PNG, TIFF, EXR, PIX24 or DPX (T-905)

The capture writes two very different kinds of image, and the format question
has a different answer for each. This study measured the writers the recorder
actually uses, on a synthetic 1920x1080 frame, and checked which formats the
installed After Effects 2024 can import. The short answer is that capture stays
on PNG for the displayed 8-bit frames and linear float EXR for the ordered
smart masks: no other AE-friendly format is faster for either job without a
cost that defeats the purpose.

## What capture writes today

- **Composite**: always `PngWriter`, WIC `GUID_ContainerFormatPng`, BGRA8, even
  when HDR layers are on (`Settings::Floating` excludes Composite). Lossless,
  AE-native.
- **Ordered semantic passes** (the default): one `color`, one `emission` and
  one `transmission` image per slot and frame, written as single-part scanline
  `RGBA32F` EXR by `ExrWriter`. The recorder always constructs it with ZIP16;
  the writer can also emit `None`, but no capture setting selects it.
- **Depth** when enabled: `RGBA32F` EXR, data values.
- The export class can write non-ordered separated 8-bit layers, but the
  capture settings refuse separate layers without ordered passes, so the
  composite is the only 8-bit file a normal take produces.
- AE import accepts exactly `png_bgra8`, `exr_rgba32f_linear` and
  `exr_rgba32f_data` (manifest schema 4). A new container is not just a writer
  change; it also needs a manifest format id and the AE importer's format check.

Ordered slots are true linear float because emission is added and transmission
multiplied during recomposition, and both are HDR-capable. The masks
themselves are 0/1 coverage, but the contract carries them as float so the
same compositing math works at any exposure.

## Method

The harness is `.saipen/evidence/T-905/FormatBench.cpp`, built by
`build-bench.cmd` with MSVC 2019 (`/O2 /MT /std:c++17`). It links the product
headers and uses the same WIC calls as `PngWriter` and the product `ExrWriter`,
with zlib from the installed game directory. Data: 15 frames per row at
1920x1080 on an AMD Ryzen 7 5800X, Windows 10 22H2, warm OS cache.

Two contents are measured:

- **busy** — gradient, checker and per-pixel noise: a worst case for any
  compressor, and the upper bound for an ordered color slot.
- **mask** — solid 0/1 shapes on a zero background (about a quarter of the
  frame set): what emission/transmission helpers actually contain.

PNG and TIFF are decoded back through WIC and compared pixel by pixel. EXR has
no WIC decoder, so its row is marked `n/a` rather than claiming a round trip;
the ordered EXR path is covered by the product tests and the AE importer, not
by this harness.

## Measured cost

From `bench.txt` (1920x1080, 15 frames, milliseconds per frame, MB per frame):

| format | data | encode | decode | MB/frame | WIC pixels |
|---|---|---|---|---|---|
| png | busy | 75.465 | 19.546 | 2.087 | exact |
| tiff-default (LZW) | busy | 74.429 | 42.239 | 2.916 | exact |
| tiff-none | busy | 10.655 | 8.803 | 7.919 | exact |
| tiff-lzw | busy | 63.744 | 55.024 | 5.434 | exact |
| tiff-zip | busy | 216.554 | 37.984 | 4.553 | exact |
| exr-zip16 | busy | 382.452 | n/a | 11.164 | n/a |
| exr-none | busy | 23.070 | n/a | 31.657 | n/a |
| exr-zip16 | mask | 123.132 | n/a | 0.231 | n/a |
| exr-none | mask | 24.741 | n/a | 31.657 | n/a |

Single-threaded encode capacity follows directly: PNG 13.3 images/s,
TIFF-none 93.9, TIFF-LZW 15.7, TIFF-ZIP 4.6, EXR ZIP16 2.6 on busy data and
8.1 on masks, EXR None 43.3 on busy data and 40.4 on masks.

Three results decide the question:

1. **TIFF is only faster uncompressed.** TIFF-none encodes 7.1x faster than PNG
   and decodes 2.2x faster, but a frame is 3.8x larger: 7.92 MB against
   2.09 MB. At 60 fps the uncompressed path asks for 475 MB/s of disk instead
   of 125 MB/s: the top of what a SATA SSD sustains, and well beyond a hard
   disk, so the encode win becomes an I/O problem. TIFF's compressed modes do
   not offer a free win either: LZW encodes 18% faster than PNG but decodes
   2.8x slower at 2.6x the bytes, and TIFF-ZIP is slower than PNG in both
   directions.
2. **EXR ZIP16 is the cost center, not PNG.** A busy float frame costs
   382 ms to encode; a mask frame costs 123 ms and only 0.23 MB. ZIP16
   compresses the mask 137x against EXR None (31.66 MB), so None is not a
   serious option for masks. The default ordered take writes three EXRs per
   slot per frame plus one PNG, so at 60 fps the writer cost alone exceeds the
   16.7 ms frame interval by a wide margin. That is a throughput property of
   ordered float output on this CPU, not a reason to change the 8-bit
   container: no AE-importable lossless 8-bit format removes the EXR work.
3. **PNG remains the best 8-bit compromise.** It is the smallest lossless
   AE-native container measured and decodes 2.8x faster than TIFF-LZW; its
   encode is within 18% of TIFF-LZW at 38% of the bytes. The composite is one
   image per frame; it is not what makes a default ordered take slow.

## After Effects 2024 support

Checked against the installed application, not recalled from documentation:

| format | AE 2024 | evidence | VRV writer | depth |
|---|---|---|---|---|
| PNG | import + export | `Plug-ins/Format/PNGIO.aex`, `(Media Core PlugIns)/Common/ImporterPNG.prm` | yes, current 8-bit path | 8-bit |
| TIFF | import + export | `ImporterTiff.prm`, `ExporterTIFF.prm` | no | 8/16/32-bit, float in AE |
| OpenEXR | import + export | `Plug-ins/Format/OpenEXR.aex` | yes, current float path | 16/32-bit float, single part |
| DPX | import | `ImporterDPX.prm` (no DPX exporter is installed) | no | 10/12-bit integer |
| PIX24 | not importable | no AE handler; BZ2's own image container | engine-only | engine image |

PIX24 is a Battlezone image format, not an interchange format. DPX could carry
the 8-bit composite at 10 bits, but it is integer, has no float masks, and
needs a writer, manifest id and AE validation for no measured benefit over PNG.
TIFF float would be an alternative mask carrier, but its uncompressed size is
again 31.7 MB per 1920x1080 frame, and its compressed modes were slower than
EXR ZIP16 on this machine's WIC.

## Decision

Capture keeps its current formats.

- **PNG BGRA8** for the composite and any separated 8-bit layers.
- **EXR RGBA32F ZIP16** for ordered color/emission/transmission slots and
  depth, because it is the only container in the AE contract that carries
  linear float with sensible mask sizes.
- **No TIFF, DPX or PIX24 writer** is added. None is faster for the job that
  needs speed (the masks), and the only measured 8-bit win costs 3.8x the disk
  for a file that is not the bottleneck.
- If ordered capture throughput becomes its own ticket, the measured levers
  are writing 0/1 masks in a cheaper lossless form and reducing `ExrWriter`'s
  per-sample gather and byte shuffle — not replacing PNG for the composite.

Limits: one CPU, synthetic content, warm cache, no AE import timing (AE was not
driven here), and EXR decode is not measured at all. The numbers are a
format-choice comparison, not a promise about a particular machine's disk.

Reproduce with `build-bench.cmd`, then run `FormatBench.exe`; the checked-in
output is `bench.txt` in the same directory.
