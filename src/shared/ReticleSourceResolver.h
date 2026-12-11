#pragma once
// P1-C03: Common reticle sheet source resolver shared by ReticleSheetSourceSignature
// and ReticleSheet so cache signatures always match the exact selected and decoded
// source bytes while preserving zero WIC decodes on warm cache hits.
#include "Crosshair.h"
#include "CrosshairColour.h"
#include "CrosshairSize.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>

namespace vrv { namespace crosshair {

// Bump this tag whenever PictureDds / Colour / reticle raster output encoding changes
// so cached sheets invalidate deterministically.
inline constexpr const char *kRETICLE_RASTER_GEN = "rg1";
inline constexpr size_t kMAX_RETICLE_SOURCE_BYTES = 16u * 1024u * 1024u;

enum class ReticleSourceKind {
    None = 0,
    ExternalDds,
    BuiltInPng,
    StockDds
};

struct ResolvedReticleSource {
    ReticleSourceKind kind = ReticleSourceKind::None;
    std::string bytes;
    int stockIndex = -1;
};

struct ReticleSourceIO {
    std::function<bool(const std::string &fileName, std::string &outBytes)> readVfs;
    std::function<bool(const std::string &fileName, const std::string &vfsBytes)> isOwnGenerated;
    std::function<bool(const std::string &itemName, std::string &outBytes)> readPackPng;
    std::function<bool(int stockIndex, std::string &outBytes)> readStockDds;
};

inline bool ValidatePngHeader512(const std::string &bytes) {
    // 8-byte PNG signature + 4-byte IHDR length (13) + "IHDR" + 4-byte W + 4-byte H = 24 bytes.
    if (bytes.size() < 24 || bytes.size() > kMAX_RETICLE_SOURCE_BYTES) return false;
    static const unsigned char kSig[8] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    if (std::memcmp(bytes.data(), kSig, 8) != 0) return false;
    if (std::memcmp(bytes.data() + 12, "IHDR", 4) != 0) return false;
    const auto readBe32 = [&](size_t off) -> uint32_t {
        const auto *p = reinterpret_cast<const unsigned char *>(bytes.data() + off);
        return (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    };
    const uint32_t ihdrLen = readBe32(8);
    const uint32_t w = readBe32(16);
    const uint32_t h = readBe32(20);
    return ihdrLen == 13u && w == 512u && h == 512u;
}

inline bool ResolveReticleSource(int pack, const std::string &name, const ReticleSourceIO &io, ResolvedReticleSource &out) {
    out = ResolvedReticleSource{};
    pack = Clamp(pack);

    const auto tryExternal = [&](std::string &extBytes) -> bool {
        extBytes.clear();
        if (name.empty() || name.size() > 8 ||
            name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") != std::string::npos) {
            return false;
        }
        if (!io.readVfs) return false;
        const std::string file = name + ".dds";
        if (!io.readVfs(file, extBytes)) { extBytes.clear(); return false; }
        if (extBytes.size() < 128 || extBytes.size() > kMAX_RETICLE_SOURCE_BYTES) { extBytes.clear(); return false; }
        if (io.isOwnGenerated && io.isOwnGenerated(file, extBytes)) { extBytes.clear(); return false; }
        // Validate BOTH header AND full DDS payload format/bounds so an invalid
        // DDS payload with a valid header falls back identically in signature
        // lookup and decoding.
        if (!ValidateDds(extBytes, 2048)) { extBytes.clear(); return false; }
        return true;
    };

    int stockIndex = -1;
    for (int r = 0; r < kRETICLE_COUNT; ++r) {
        if (name == kRETICLES[r]) { stockIndex = r; break; }
    }

    if (stockIndex >= 0) {
        if (!Carries(pack, stockIndex)) {
            std::string extBytes;
            if (tryExternal(extBytes)) {
                out.kind = ReticleSourceKind::ExternalDds;
                out.bytes = std::move(extBytes);
                out.stockIndex = stockIndex;
                return true;
            }
            // Fallback to stock resource when no valid external DDS overrides it.
            if (!io.readStockDds) return false;
            std::string stockBytes;
            if (!io.readStockDds(stockIndex, stockBytes)) return false;
            if (stockBytes.size() < 128 || stockBytes.size() > kMAX_RETICLE_SOURCE_BYTES) return false;
            if (!ValidateDds(stockBytes, 8192)) return false;
            out.kind = ReticleSourceKind::StockDds;
            out.bytes = std::move(stockBytes);
            out.stockIndex = stockIndex;
            return true;
        }
        // Explicit built-in pack carrying this reticle: lossless PNG source.
        if (!io.readPackPng) return false;
        const std::string item = std::string(kPACKS[pack].prefix) + kRETICLES[stockIndex] + ".png";
        std::string pngBytes;
        if (!io.readPackPng(item, pngBytes)) return false;
        if (!ValidatePngHeader512(pngBytes)) return false;
        out.kind = ReticleSourceKind::BuiltInPng;
        out.bytes = std::move(pngBytes);
        out.stockIndex = stockIndex;
        return true;
    }

    // Non-stock reticle sheet: external VFS DDS only.
    std::string extBytes;
    if (!tryExternal(extBytes)) return false;
    out.kind = ReticleSourceKind::ExternalDds;
    out.bytes = std::move(extBytes);
    out.stockIndex = -1;
    return true;
}

inline std::string FormatReticleSourceSignature(
    const ResolvedReticleSource &src,
    const Tint &effective,
    const char *rasterGen = kRETICLE_RASTER_GEN) {
    if (src.kind == ReticleSourceKind::None || src.bytes.empty()) return {};
    const char *kindTag = (src.kind == ReticleSourceKind::ExternalDds) ? "ext"
                        : (src.kind == ReticleSourceKind::BuiltInPng)  ? "png"
                        : "dds";
    uint64_t h = 14695981039346656037ULL;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(src.bytes.data());
    const size_t n = src.bytes.size();
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        uint32_t w = 0;
        std::memcpy(&w, p + i, 4);
        h ^= w;
        h *= 1099511628211ULL;
    }
    for (; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    char buf[128];
    std::snprintf(buf, sizeof(buf), "%s:%s:%u:%016llx:%d:%d:%d:%d",
        kindTag,
        (rasterGen && *rasterGen) ? rasterGen : kRETICLE_RASTER_GEN,
        static_cast<unsigned>(n),
        static_cast<unsigned long long>(h),
        effective.mode, effective.hue, effective.saturation, effective.light);
    return buf;
}

} }
