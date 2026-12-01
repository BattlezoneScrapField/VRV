#pragma once
// Runtime normalizer for oversized craft wireframe HUD icons (wire_*.dds).
// Stock ISDF/Scion 256x256 wireframes occupy only the bottom-right strip
// (x 124..252, y 140..216), staying below Tactical Radar's APD/TAD panels.
// Mod packs (Hadean/Cerberi) often ship full-bleed 128x128 wireframes that
// fill 80-100% of StatusIcon and collide with APD/TAD. This header decodes
// uncompressed RGBA/BGRA and BC1/BC2/BC3 (DXT1/DXT3/DXT5) DDS textures,
// detects full-bleed wireframes, and repacks their cropped silhouette into
// the stock bottom-right target box while leaving stock icons untouched.
#include "Hitmarker.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace vrv::wireicon {

struct Image {
    int width = 0, height = 0;
    std::vector<std::uint8_t> rgba;
};

inline std::uint32_t ReadU32(const unsigned char *p) {
    std::uint32_t v = 0;
    std::memcpy(&v, p, 4);
    return v;
}
inline std::uint16_t ReadU16(const unsigned char *p) {
    std::uint16_t v = 0;
    std::memcpy(&v, p, 2);
    return v;
}

inline void UnpackRgb565(std::uint16_t c, std::uint8_t out[3]) {
    const int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    out[0] = static_cast<std::uint8_t>((r << 3) | (r >> 2));
    out[1] = static_cast<std::uint8_t>((g << 2) | (g >> 4));
    out[2] = static_cast<std::uint8_t>((b << 3) | (b >> 2));
}

inline void DecodeColorBlock(const unsigned char *blk, bool dxt1Alpha, std::uint8_t colors[4][4]) {
    const std::uint16_t c0 = ReadU16(blk), c1 = ReadU16(blk + 2);
    UnpackRgb565(c0, colors[0]); colors[0][3] = 255;
    UnpackRgb565(c1, colors[1]); colors[1][3] = 255;
    if (!dxt1Alpha || c0 > c1) {
        for (int k = 0; k < 3; ++k) {
            colors[2][k] = static_cast<std::uint8_t>((2 * colors[0][k] + colors[1][k] + 1) / 3);
            colors[3][k] = static_cast<std::uint8_t>((colors[0][k] + 2 * colors[1][k] + 1) / 3);
        }
        colors[2][3] = 255;
        colors[3][3] = 255;
    } else {
        for (int k = 0; k < 3; ++k) {
            colors[2][k] = static_cast<std::uint8_t>((colors[0][k] + colors[1][k]) / 2);
            colors[3][k] = 0;
        }
        colors[2][3] = 255;
        colors[3][3] = 0;
    }
}

inline bool DecodeDds(const std::string &bytes, Image &out) {
    out = {};
    if (bytes.size() < 128 || std::memcmp(bytes.data(), "DDS ", 4) != 0) return false;
    const auto *p = reinterpret_cast<const unsigned char *>(bytes.data());
    if (ReadU32(p + 4) != 124) return false;
    const std::uint32_t h = ReadU32(p + 12), w = ReadU32(p + 16);
    if (w == 0 || h == 0 || w > 2048 || h > 2048) return false;
    const std::uint32_t pfFlags = ReadU32(p + 80);
    const std::uint32_t fourCC = ReadU32(p + 84);
    const std::uint32_t bitCount = ReadU32(p + 88);
    const std::uint32_t rMask = ReadU32(p + 92), gMask = ReadU32(p + 96), bMask = ReadU32(p + 100), aMask = ReadU32(p + 104);
    const unsigned char *data = p + 128;
    const size_t avail = bytes.size() - 128;

    out.width = static_cast<int>(w);
    out.height = static_cast<int>(h);
    out.rgba.assign(static_cast<size_t>(w) * h * 4, 0);

    // Uncompressed 32-bit RGBA/BGRA.
    if ((pfFlags & 0x40u) && bitCount == 32) {
        if (avail < static_cast<size_t>(w) * h * 4) return false;
        const auto shiftOf = [](std::uint32_t mask) -> int {
            if (!mask) return -1;
            int s = 0;
            while ((mask & 1u) == 0u) { mask >>= 1; ++s; }
            return s;
        };
        const int rs = shiftOf(rMask), gs = shiftOf(gMask), bs = shiftOf(bMask), as = shiftOf(aMask);
        if (rs < 0 || gs < 0 || bs < 0) return false;
        for (size_t i = 0; i < static_cast<size_t>(w) * h; ++i) {
            const std::uint32_t px = ReadU32(data + i * 4);
            out.rgba[i * 4 + 0] = static_cast<std::uint8_t>((px & rMask) >> rs);
            out.rgba[i * 4 + 1] = static_cast<std::uint8_t>((px & gMask) >> gs);
            out.rgba[i * 4 + 2] = static_cast<std::uint8_t>((px & bMask) >> bs);
            out.rgba[i * 4 + 3] = (as >= 0) ? static_cast<std::uint8_t>((px & aMask) >> as) : 255;
        }
        return true;
    }

    // Compressed BC1/BC2/BC3 (DXT1/DXT3/DXT5) or DX10 (RGBA/BGRA/BC1/BC2/BC3).
    if (!(pfFlags & 0x4u)) return false;
    bool isDxt1 = std::memcmp(&fourCC, "DXT1", 4) == 0;
    bool isDxt3 = std::memcmp(&fourCC, "DXT3", 4) == 0;
    bool isDxt5 = std::memcmp(&fourCC, "DXT5", 4) == 0;
    size_t blockAvail = avail;
    if (std::memcmp(&fourCC, "DX10", 4) == 0) {
        if (bytes.size() < 148) return false;
        const std::uint32_t dxgi = ReadU32(p + 128);
        const bool isRgba = dxgi == 28 || dxgi == 29; // R8G8B8A8_UNORM / _SRGB
        const bool isBgra = dxgi == 87 || dxgi == 91; // B8G8R8A8_UNORM / _SRGB
        if (isRgba || isBgra) {
            const size_t pixelBytes = static_cast<size_t>(w) * h * 4;
            if (bytes.size() - 148 < pixelBytes) return false;
            const unsigned char *src = p + 148;
            if (isRgba) {
                std::memcpy(out.rgba.data(), src, pixelBytes);
            } else {
                for (size_t i = 0; i < static_cast<size_t>(w) * h; ++i) {
                    out.rgba[i * 4 + 0] = src[i * 4 + 2];
                    out.rgba[i * 4 + 1] = src[i * 4 + 1];
                    out.rgba[i * 4 + 2] = src[i * 4 + 0];
                    out.rgba[i * 4 + 3] = src[i * 4 + 3];
                }
            }
            return true;
        }
        isDxt1 = (dxgi == 71 || dxgi == 72); // BC1_UNORM / _SRGB
        isDxt3 = (dxgi == 74 || dxgi == 75); // BC2_UNORM / _SRGB
        isDxt5 = (dxgi == 77 || dxgi == 78); // BC3_UNORM / _SRGB
        if (!isDxt1 && !isDxt3 && !isDxt5) return false;
        data = p + 148;
        blockAvail = bytes.size() - 148;
    }
    if (!isDxt1 && !isDxt3 && !isDxt5) return false;
    const size_t bxCount = (w + 3) / 4, byCount = (h + 3) / 4;
    const size_t blockSize = isDxt1 ? 8 : 16;
    if (blockAvail < bxCount * byCount * blockSize) return false;

    for (size_t by = 0; by < byCount; ++by) {
        for (size_t bx = 0; bx < bxCount; ++bx) {
            const unsigned char *blk = data + (by * bxCount + bx) * blockSize;
            const unsigned char *cblk = isDxt1 ? blk : (blk + 8);
            std::uint8_t palette[4][4] = {};
            DecodeColorBlock(cblk, isDxt1, palette);
            const std::uint32_t cidx = ReadU32(cblk + 4);

            std::uint8_t aPal[8] = {};
            std::uint64_t aBits = 0;
            if (isDxt5) {
                aPal[0] = blk[0]; aPal[1] = blk[1];
                if (aPal[0] > aPal[1]) {
                    for (int k = 0; k < 6; ++k)
                        aPal[2 + k] = static_cast<std::uint8_t>(((6 - k) * aPal[0] + (k + 1) * aPal[1] + 3) / 7);
                } else {
                    for (int k = 0; k < 4; ++k)
                        aPal[2 + k] = static_cast<std::uint8_t>(((4 - k) * aPal[0] + (k + 1) * aPal[1] + 2) / 5);
                    aPal[6] = 0; aPal[7] = 255;
                }
                for (int b = 0; b < 6; ++b) aBits |= static_cast<std::uint64_t>(blk[2 + b]) << (b * 8);
            }

            for (size_t py = 0; py < 4; ++py) {
                const size_t y = by * 4 + py;
                if (y >= h) continue;
                for (size_t px = 0; px < 4; ++px) {
                    const size_t x = bx * 4 + px;
                    if (x >= w) continue;
                    const int i = static_cast<int>(py * 4 + px);
                    const int ci = (cidx >> (i * 2)) & 3;
                    std::uint8_t alpha = palette[ci][3];
                    if (isDxt3) {
                        const int nibble = (blk[i / 2] >> ((i & 1) * 4)) & 0xf;
                        alpha = static_cast<std::uint8_t>(nibble * 17);
                    } else if (isDxt5) {
                        alpha = aPal[(aBits >> (i * 3)) & 7];
                    }
                    auto *dst = out.rgba.data() + (y * w + x) * 4;
                    dst[0] = palette[ci][0];
                    dst[1] = palette[ci][1];
                    dst[2] = palette[ci][2];
                    dst[3] = alpha;
                }
            }
        }
    }
    return true;
}

// Normalizes an oversized wireframe DDS to match stock ISDF/Scion HUD bounds
// (bottom-right box x 124..252, y 148..216 on a 256x256 canvas). Returns an
// empty string when the input is already stock-sized or unreadable.
inline std::string NormalizeDds(const std::string &bytes) {
    Image img;
    if (!DecodeDds(bytes, img) || img.width < 16 || img.height < 16) return {};
    int minX = img.width, minY = img.height, maxX = -1, maxY = -1;
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            const auto *px = img.rgba.data() + (static_cast<size_t>(y) * img.width + x) * 4;
            if (px[3] > 16 && (px[0] > 8 || px[1] > 8 || px[2] > 8)) {
                if (x < minX) minX = x;
                if (y < minY) minY = y;
                if (x > maxX) maxX = x;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX < minX || maxY < minY) return {};
    const int bboxW = maxX - minX + 1;
    const int bboxH = maxY - minY + 1;
    // Stock ISDF/Scion icons sit in the bottom half (minY >= 0.50*h, bboxH <= 0.35*h).
    // Only repack oversized/full-bleed icons whose content rises into the upper area.
    if (minY * 100 >= img.height * 42 && bboxH * 100 <= img.height * 42) return {};

    constexpr int kOutW = 256, kOutH = 256;
    constexpr int kBoxX0 = 124, kBoxW = 128, kBoxY1 = 216, kBoxH = 68;
    const double scale = (std::min)(static_cast<double>(kBoxW) / bboxW, static_cast<double>(kBoxH) / bboxH);
    const int dstW = (std::max)(1, static_cast<int>(std::lround(bboxW * scale)));
    const int dstH = (std::max)(1, static_cast<int>(std::lround(bboxH * scale)));
    const int ox = kBoxX0 + (kBoxW - dstW) / 2;
    const int oy = kBoxY1 - dstH;

    std::vector<std::uint8_t> out(static_cast<size_t>(kOutW) * kOutH * 4, 0);
    // Area/box-filtered premultiplied-alpha resample to preserve thin wireframe strokes cleanly.
    for (int dy = 0; dy < dstH; ++dy) {
        const double sy0 = minY + (dy * static_cast<double>(bboxH)) / dstH;
        const double sy1 = minY + ((dy + 1) * static_cast<double>(bboxH)) / dstH;
        const int iy0 = std::clamp(static_cast<int>(std::floor(sy0)), minY, maxY);
        const int iy1 = std::clamp(static_cast<int>(std::ceil(sy1)) - 1, iy0, maxY);
        for (int dx = 0; dx < dstW; ++dx) {
            const double sx0 = minX + (dx * static_cast<double>(bboxW)) / dstW;
            const double sx1 = minX + ((dx + 1) * static_cast<double>(bboxW)) / dstW;
            const int ix0 = std::clamp(static_cast<int>(std::floor(sx0)), minX, maxX);
            const int ix1 = std::clamp(static_cast<int>(std::ceil(sx1)) - 1, ix0, maxX);
            double sumR = 0.0, sumG = 0.0, sumB = 0.0, sumA = 0.0, weight = 0.0;
            for (int sy = iy0; sy <= iy1; ++sy) {
                const double wy = (std::min)(sy1, static_cast<double>(sy + 1)) - (std::max)(sy0, static_cast<double>(sy));
                if (wy <= 0.0) continue;
                for (int sx = ix0; sx <= ix1; ++sx) {
                    const double wx = (std::min)(sx1, static_cast<double>(sx + 1)) - (std::max)(sx0, static_cast<double>(sx));
                    if (wx <= 0.0) continue;
                    const double w = wx * wy;
                    const auto *src = img.rgba.data() + (static_cast<size_t>(sy) * img.width + sx) * 4;
                    const double a = src[3] / 255.0;
                    sumR += src[0] * a * w;
                    sumG += src[1] * a * w;
                    sumB += src[2] * a * w;
                    sumA += src[3] * w;
                    weight += w;
                }
            }
            if (weight <= 0.0 || sumA <= 0.0) continue;
            const double avgA = sumA / weight;
            const double aNorm = avgA / 255.0;
            auto *dst = out.data() + (static_cast<size_t>(oy + dy) * kOutW + (ox + dx)) * 4;
            dst[0] = static_cast<std::uint8_t>(std::clamp(std::lround((sumR / weight) / aNorm), 0L, 255L));
            dst[1] = static_cast<std::uint8_t>(std::clamp(std::lround((sumG / weight) / aNorm), 0L, 255L));
            dst[2] = static_cast<std::uint8_t>(std::clamp(std::lround((sumB / weight) / aNorm), 0L, 255L));
            dst[3] = static_cast<std::uint8_t>(std::clamp(std::lround(avgA), 0L, 255L));
        }
    }
    return hitmarker::Dds(kOutW, kOutH, out);
}

} // namespace vrv::wireicon
