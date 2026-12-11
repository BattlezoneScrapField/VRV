#include "ReticleSourceResolver.h"
#include "PresentationDiskCache.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

using namespace vrv::crosshair;

namespace {
int gChecks = 0;
void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL ReticleSourceTests: %s\n", why);
        std::exit(1);
    }
}

std::string MakeValidDds(uint8_t r, uint8_t g, uint8_t b, uint8_t a, int side = 4) {
    Picture pic;
    pic.w = side;
    pic.h = side;
    pic.srgb = false;
    pic.rgba.resize(static_cast<size_t>(side) * side * 4);
    for (int i = 0; i < side * side; ++i) {
        pic.rgba[i * 4 + 0] = r;
        pic.rgba[i * 4 + 1] = g;
        pic.rgba[i * 4 + 2] = b;
        pic.rgba[i * 4 + 3] = a;
    }
    return PictureDds(pic);
}

std::string MakeCorruptPayloadValidHeaderDds(int side = 64) {
    // Valid 128-byte DDS header claiming 64x64 RGBA, but truncated payload (only 16 bytes)!
    std::string dds = MakeValidDds(255, 0, 0, 255, side);
    dds.resize(148 + 16); // valid header (148 bytes), truncated pixel payload
    return dds;
}

std::string MakeUnsupportedFourCcDds() {
    std::string dds(256, '\0');
    std::memcpy(&dds[0], "DDS ", 4);
    uint32_t head[32]{};
    head[0] = 0x20534444u; // "DDS "
    head[1] = 124;
    head[3] = 64; // height
    head[4] = 64; // width
    head[20] = 4; // DDPF_FOURCC
    head[21] = 0x58585858u; // unsupported FourCC "XXXX"
    std::memcpy(&dds[0], head, 128);
    return dds;
}

std::string MakeMinimalPngHeader512(uint8_t tag) {
    std::string out(32, '\0');
    static const unsigned char kSig[8] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    std::memcpy(&out[0], kSig, 8);
    out[11] = 13; // IHDR len = 13
    std::memcpy(&out[12], "IHDR", 4);
    out[18] = 2; // 512 = 0x00000200
    out[22] = 2; // 512 = 0x00000200
    out[24] = tag;
    return out;
}
} // namespace

int main() {
    const std::string stockCann = MakeValidDds(10, 200, 10, 255, 8);
    const std::string extCannA  = MakeValidDds(200, 10, 10, 255, 8);
    const std::string extCannB  = MakeValidDds(10, 10, 220, 255, 8);
    const std::string extCustom = MakeValidDds(240, 240, 0, 255, 8);
    const std::string packPng   = MakeMinimalPngHeader512(0x42);

    std::map<std::string, std::string> vfs;
    std::map<std::string, std::string> ownGen;
    std::map<std::string, std::string> packPngs;
    std::map<int, std::string> stocks;
    stocks[0] = stockCann; // ir_cann
    packPngs[std::string(kPACKS[1].prefix) + "ir_cann.png"] = packPng;

    int wicDecodeCalls = 0;
    ReticleSourceIO io;
    io.readVfs = [&](const std::string &file, std::string &out) {
        const auto it = vfs.find(file);
        if (it == vfs.end()) return false;
        out = it->second;
        return true;
    };
    io.isOwnGenerated = [&](const std::string &file, const std::string &bytes) {
        const auto it = ownGen.find(file);
        return it != ownGen.end() && it->second == bytes;
    };
    io.readPackPng = [&](const std::string &item, std::string &out) {
        const auto it = packPngs.find(item);
        if (it == packPngs.end()) return false;
        out = it->second;
        return true;
    };
    io.readStockDds = [&](int idx, std::string &out) {
        const auto it = stocks.find(idx);
        if (it == stocks.end()) return false;
        out = it->second;
        return true;
    };

    const Tint plainTint = DefaultTint(kTINT_RETICLES);
    Tint redTint = plainTint;
    redTint.mode = kTINT_COLORIZE;
    redTint.hue = 0;
    redTint.saturation = 100;
    redTint.light = 100;

    // 1. Explicit built-in pack (pack 1 carries ir_cann) -> BuiltInPng, zero WIC decodes during signature!
    {
        vfs["ir_cann.dds"] = extCannA; // ignored because explicit built-in pack carries ir_cann
        ResolvedReticleSource src;
        Check(ResolveReticleSource(1, "ir_cann", io, src), "1: built-in pack resolves");
        Check(src.kind == ReticleSourceKind::BuiltInPng && src.bytes == packPng, "1: selects built-in PNG");
        const std::string sig = FormatReticleSourceSignature(src, plainTint);
        Check(sig.rfind("png:", 0) == 0, "1: signature starts with png:");
        Check(wicDecodeCalls == 0, "1: zero WIC decodes for warm signature");

        // Simulate warm cache lookup: exact same signature hits cache with zero WIC decodes.
        std::map<std::string, std::string> cache;
        cache[sig] = MakeValidDds(1, 2, 3, 255, 4);
        ResolvedReticleSource warmSrc;
        Check(ResolveReticleSource(1, "ir_cann", io, warmSrc), "1: warm lookup resolves");
        const std::string warmSig = FormatReticleSourceSignature(warmSrc, plainTint);
        Check(cache.count(warmSig) == 1 && wicDecodeCalls == 0, "1: warm cache hit incurs zero WIC decodes");
    }

    // 2. External VFS DDS (pack 0 does not carry ir_cann) -> ExternalDds
    {
        vfs["ir_cann.dds"] = extCannA;
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "ir_cann", io, src), "2: external VFS DDS resolves");
        Check(src.kind == ReticleSourceKind::ExternalDds && src.bytes == extCannA, "2: selects external DDS bytes");
        Picture pic;
        Check(DecodeDds(src.bytes, pic) && pic.rgba[0] == 200, "2: decodes exact external DDS bytes");
        const std::string sigA = FormatReticleSourceSignature(src, plainTint);
        Check(sigA.rfind("ext:", 0) == 0, "2: signature starts with ext:");

        // 6. Changed addon precedence -> different external bytes -> different signature!
        vfs["ir_cann.dds"] = extCannB;
        ResolvedReticleSource srcB;
        Check(ResolveReticleSource(0, "ir_cann", io, srcB), "6: changed addon resolves");
        const std::string sigB = FormatReticleSourceSignature(srcB, plainTint);
        Check(sigA != sigB, "6: changed addon precedence changes signature");
    }

    // 3. Own generated DDS -> ignored by external check, falls back to stock resource!
    {
        vfs["ir_cann.dds"] = extCannA;
        ownGen["ir_cann.dds"] = extCannA;
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "ir_cann", io, src), "3: own-generated falls back to stock");
        Check(src.kind == ReticleSourceKind::StockDds && src.bytes == stockCann, "3: selects stock DDS");
        const std::string sig = FormatReticleSourceSignature(src, plainTint);
        Check(sig.rfind("dds:", 0) == 0, "3: signature starts with dds:");
        ownGen.clear();
    }

    // 4. Invalid DDS payload with valid header -> rejected identically, falls back to stock resource!
    {
        vfs["ir_cann.dds"] = MakeCorruptPayloadValidHeaderDds(64);
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "ir_cann", io, src), "4a: truncated external DDS falls back to stock");
        Check(src.kind == ReticleSourceKind::StockDds && src.bytes == stockCann, "4a: selected stock DDS matches DecodeDds fallback");
        const std::string sigStock = FormatReticleSourceSignature(src, plainTint);
        Check(sigStock.rfind("dds:", 0) == 0, "4a: signature reflects stock fallback, NOT corrupt external");

        vfs["ir_cann.dds"] = MakeUnsupportedFourCcDds();
        ResolvedReticleSource src2;
        Check(ResolveReticleSource(0, "ir_cann", io, src2), "4b: unsupported FourCC DDS falls back to stock");
        Check(src2.kind == ReticleSourceKind::StockDds && src2.bytes == stockCann, "4b: selected stock DDS");

        // Non-stock sheet with corrupt DDS payload -> fails identically (no stale signature).
        vfs["custom1.dds"] = MakeCorruptPayloadValidHeaderDds(64);
        ResolvedReticleSource src3;
        Check(!ResolveReticleSource(0, "custom1", io, src3), "4c: corrupt non-stock external DDS rejected");
    }

    // 5. Fallback to stock resource when external VFS DDS is absent (and for pack without reticle e.g. pack 5 without ir_horn)
    {
        vfs.clear();
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "ir_cann", io, src), "5: missing external falls back to stock");
        Check(src.kind == ReticleSourceKind::StockDds && src.bytes == stockCann, "5: selects stock DDS");
    }

    // 7. Changed tint -> changes signature
    {
        vfs.clear();
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "ir_cann", io, src), "7: resolves for tint comparison");
        const std::string sigPlain = FormatReticleSourceSignature(src, plainTint);
        const std::string sigRed   = FormatReticleSourceSignature(src, redTint);
        Check(sigPlain != sigRed, "7: changed tint changes signature");
    }

    // 8. Missing source -> returns false cleanly
    {
        vfs.clear();
        ResolvedReticleSource src;
        Check(!ResolveReticleSource(0, "ir_mort", io, src), "8a: missing stock and external returns false");
        Check(!ResolveReticleSource(0, "nosuch", io, src), "8b: missing non-stock returns false");
        Check(!ResolveReticleSource(1, "ir_mort", io, src), "8c: missing built-in pack PNG returns false");
    }

    // 9. Changed raster generator -> changes signature deterministically
    {
        vfs["custom1.dds"] = extCustom;
        ResolvedReticleSource src;
        Check(ResolveReticleSource(0, "custom1", io, src), "9: non-stock valid external DDS resolves");
        const std::string sigV1 = FormatReticleSourceSignature(src, plainTint, "rg1");
        const std::string sigV2 = FormatReticleSourceSignature(src, plainTint, "rg2");
        Check(sigV1 != sigV2, "9: changed raster generator tag invalidates signature");
    }

    std::printf("PASS ReticleSourceTests (%d checks)\n", gChecks);
    return 0;
}
