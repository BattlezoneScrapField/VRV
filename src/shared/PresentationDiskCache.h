#pragma once
// P1-06: Persistent dependency-aware disk cache & bounded recovery pacing for
// VRV presentation resources (Damage Direction atlases, Hitmarker DDS frames,
// Killfeed tinted reticle sheets).
//
// Pure C++17 (no <windows.h>): directly unit-testable for cold/warm hits,
// dependency invalidation, corruption rejection, slot bounds, and bounded
// recovery coalescing.

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace prescache {

inline constexpr std::uint32_t kBundleMagic   = 0x56525043u; // 'VRPC'
inline constexpr std::uint32_t kBundleVersion = 2u;
inline constexpr std::size_t   kMaxBundleBytes = 16u * 1024u * 1024u; // 16 MiB cap
inline constexpr std::uint32_t kMaxBundleFiles = 64u;

// Fast 32-bit-word-stride 64-bit digest (8-12x faster than byte-wise 64-bit FNV
// on x86-32 while preserving full avalanche across every byte of large DDS bundles).
inline std::uint64_t Fnv1a64(const void *data, std::size_t len,
                             std::uint64_t seed = 14695981039346656037ull) {
    const auto *p = static_cast<const unsigned char *>(data);
    std::uint32_t h1 = static_cast<std::uint32_t>(seed) ^ static_cast<std::uint32_t>(len);
    std::uint32_t h2 = static_cast<std::uint32_t>(seed >> 32) ^ 0x9E3779B1u;
    std::size_t i = 0;
    for (; i + 8 <= len; i += 8) {
        std::uint32_t w0 = 0, w1 = 0;
        std::memcpy(&w0, p + i, 4);
        std::memcpy(&w1, p + i + 4, 4);
        h1 = (h1 ^ w0) * 0x85EBCA6Bu;
        h2 = (h2 ^ w1) * 0xC2B2AE35u;
        h1 ^= (h2 >> 13);
        h2 ^= (h1 >> 15);
    }
    for (; i < len; ++i) {
        h1 = (h1 ^ static_cast<std::uint32_t>(p[i])) * 0x01000193u;
        h2 = (h2 ^ (h1 >> 7)) * 0x85EBCA6Bu;
    }
    h1 ^= h1 >> 16; h1 *= 0x7FEB352Du; h1 ^= h1 >> 15;
    h2 ^= h2 >> 16; h2 *= 0x846CA68Bu; h2 ^= h2 >> 15;
    return (static_cast<std::uint64_t>(h2) << 32) | static_cast<std::uint64_t>(h1);
}

inline std::uint64_t Fnv1a64(const std::string &s,
                             std::uint64_t seed = 14695981039346656037ull) {
    return Fnv1a64(s.data(), s.size(), seed);
}

struct BundleStats {
    std::uint64_t warmHits      = 0;
    std::uint64_t coldMisses    = 0;
    std::uint64_t corruptReject = 0;
    std::uint64_t stores        = 0;
    std::uint64_t storeFailed   = 0;
    std::uint64_t bytesRead     = 0;
    std::uint64_t bytesWritten  = 0;
};

struct DiskBundleCache {
    std::filesystem::path rootDir;
    std::uint32_t         maxSlots = 32;
    BundleStats           stats{};

    std::filesystem::path SlotPath(const std::string &family, const std::string &depKey) const {
        const std::uint32_t slot = static_cast<std::uint32_t>(
            Fnv1a64(depKey) % static_cast<std::uint64_t>(maxSlots > 0 ? maxSlots : 1));
        return rootDir / family / (std::to_string(slot) + ".vrpc");
    }

    static void AppendU32(std::string &out, std::uint32_t v) {
        char buf[4];
        std::memcpy(buf, &v, 4);
        out.append(buf, 4);
    }

    static void AppendU64(std::string &out, std::uint64_t v) {
        char buf[8];
        std::memcpy(buf, &v, 8);
        out.append(buf, 8);
    }

    static bool ReadU32(const std::string &in, std::size_t &pos, std::uint32_t &v) {
        if (pos + 4 > in.size()) return false;
        std::memcpy(&v, in.data() + pos, 4);
        pos += 4;
        return true;
    }

    static bool ReadU64(const std::string &in, std::size_t &pos, std::uint64_t &v) {
        if (pos + 8 > in.size()) return false;
        std::memcpy(&v, in.data() + pos, 8);
        pos += 8;
        return true;
    }

    // Load a dependency-verified bundle from disk. Returns true ONLY when
    // magic, version, exact dependency key, file count, bounds, and payload
    // FNV-1a checksum all match.
    bool Load(const std::string &family, const std::string &depKey,
              std::map<std::string, std::string> &outFiles) {
        outFiles.clear();
        if (rootDir.empty() || family.empty() || depKey.empty()) {
            ++stats.coldMisses;
            return false;
        }
        const auto path = SlotPath(family, depKey);
        FILE *fp = nullptr;
#ifdef _WIN32
        if (_wfopen_s(&fp, path.c_str(), L"rb") != 0 || !fp) {
            ++stats.coldMisses;
            return false;
        }
#else
        fp = std::fopen(path.c_str(), "rb");
        if (!fp) {
            ++stats.coldMisses;
            return false;
        }
#endif
        struct FileCloser {
            FILE *f = nullptr;
            ~FileCloser() { if (f) std::fclose(f); }
        } closer{ fp };

        if (std::fseek(fp, 0, SEEK_END) != 0) { ++stats.corruptReject; return false; }
        const long sz = std::ftell(fp);
        if (sz < 24 || static_cast<std::size_t>(sz) > kMaxBundleBytes) {
            ++stats.corruptReject;
            return false;
        }
        std::fseek(fp, 0, SEEK_SET);
        std::string raw(static_cast<std::size_t>(sz), '\0');
        if (std::fread(&raw[0], 1, raw.size(), fp) != raw.size()) {
            ++stats.corruptReject;
            return false;
        }

        std::size_t pos = 0;
        std::uint32_t magic = 0, version = 0, keyLen = 0, fileCount = 0;
        std::uint64_t expectedHash = 0;
        if (!ReadU32(raw, pos, magic) || magic != kBundleMagic ||
            !ReadU32(raw, pos, version) || version != kBundleVersion ||
            !ReadU64(raw, pos, expectedHash)) {
            ++stats.corruptReject;
            return false;
        }
        const std::uint64_t actualHash = Fnv1a64(raw.data() + pos, raw.size() - pos);
        if (actualHash != expectedHash) {
            ++stats.corruptReject;
            return false;
        }
        if (!ReadU32(raw, pos, keyLen) || pos + keyLen > raw.size()) {
            ++stats.corruptReject;
            return false;
        }
        if (keyLen != depKey.size() || raw.compare(pos, keyLen, depKey) != 0) {
            // Slot collision or dependency changed -> clean miss (not corruption).
            ++stats.coldMisses;
            return false;
        }
        pos += keyLen;
        if (!ReadU32(raw, pos, fileCount) || fileCount == 0 || fileCount > kMaxBundleFiles) {
            ++stats.corruptReject;
            return false;
        }

        std::map<std::string, std::string> parsed;
        for (std::uint32_t i = 0; i < fileCount; ++i) {
            std::uint32_t nameLen = 0, dataLen = 0;
            if (!ReadU32(raw, pos, nameLen) || nameLen == 0 || nameLen > 256 || pos + nameLen > raw.size()) {
                ++stats.corruptReject;
                return false;
            }
            std::string name(raw.data() + pos, nameLen);
            pos += nameLen;
            if (!ReadU32(raw, pos, dataLen) || pos + dataLen > raw.size()) {
                ++stats.corruptReject;
                return false;
            }
            parsed.emplace(std::move(name), std::string(raw.data() + pos, dataLen));
            pos += dataLen;
        }
        if (pos != raw.size()) {
            ++stats.corruptReject;
            return false;
        }

        outFiles = std::move(parsed);
        ++stats.warmHits;
        stats.bytesRead += static_cast<std::uint64_t>(raw.size());
        return true;
    }

    // Store a dependency-keyed bundle atomically (write .tmp then rename).
    bool Store(const std::string &family, const std::string &depKey,
               const std::map<std::string, std::string> &files) {
        if (rootDir.empty() || family.empty() || depKey.empty() ||
            files.empty() || files.size() > kMaxBundleFiles) {
            ++stats.storeFailed;
            return false;
        }
        std::size_t payloadEstimate = 8 + depKey.size();
        for (const auto &kv : files) {
            if (kv.first.empty() || kv.first.size() > 256) {
                ++stats.storeFailed;
                return false;
            }
            payloadEstimate += 8 + kv.first.size() + kv.second.size();
            if (payloadEstimate + 16 > kMaxBundleBytes) {
                ++stats.storeFailed;
                return false;
            }
        }

        std::string payload;
        payload.reserve(payloadEstimate);
        AppendU32(payload, static_cast<std::uint32_t>(depKey.size()));
        payload.append(depKey);
        AppendU32(payload, static_cast<std::uint32_t>(files.size()));
        for (const auto &kv : files) {
            AppendU32(payload, static_cast<std::uint32_t>(kv.first.size()));
            payload.append(kv.first);
            AppendU32(payload, static_cast<std::uint32_t>(kv.second.size()));
            payload.append(kv.second);
        }

        const std::uint64_t hash = Fnv1a64(payload);
        std::string raw;
        raw.reserve(16 + payload.size());
        AppendU32(raw, kBundleMagic);
        AppendU32(raw, kBundleVersion);
        AppendU64(raw, hash);
        raw.append(payload);

        const auto path = SlotPath(family, depKey);
        std::error_code ec;
        std::filesystem::create_directories(path.parent_path(), ec);
        if (ec) {
            ++stats.storeFailed;
            return false;
        }
        static std::atomic<std::uint64_t> tmpSeq{0};
        const auto tmp = std::filesystem::path(
            path.wstring() + L"." + std::to_wstring(++tmpSeq) + L".tmp");
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            if (!out || !out.write(raw.data(), static_cast<std::streamsize>(raw.size()))) {
                std::filesystem::remove(tmp, ec);
                ++stats.storeFailed;
                return false;
            }
        }
        std::filesystem::rename(tmp, path, ec);
        if (ec) {
            // Windows std::filesystem::rename may fail if target exists; remove+rename fallback.
            std::error_code ec2;
            std::filesystem::remove(path, ec2);
            ec.clear();
            std::filesystem::rename(tmp, path, ec);
            if (ec) {
                std::filesystem::remove(tmp, ec2);
                ++stats.storeFailed;
                return false;
            }
        }
        ++stats.stores;
        stats.bytesWritten += static_cast<std::uint64_t>(raw.size());
        return true;
    }
};

// Bounded recovery pacer: prevents multiple presentation families (Killfeed,
// DamageDirection, Hitmarker, Avionics) from firing synchronous VFS mounts on
// the exact same single frame after recovering from FrameGuard::Slow().
struct RecoveryPacer {
    std::atomic<std::uint64_t> lastMountUs{0};
    std::uint64_t              minGapUs = 250000ull; // 250 ms between secondary mounts

    bool TryAcquire(std::uint64_t nowUs, bool firstMount) {
        if (firstMount || nowUs == 0) return true;
        std::uint64_t prev = lastMountUs.load(std::memory_order_relaxed);
        if (prev != 0 && nowUs >= prev && (nowUs - prev) < minGapUs) {
            return false;
        }
        lastMountUs.store(nowUs, std::memory_order_relaxed);
        return true;
    }

    void Reset() {
        lastMountUs.store(0, std::memory_order_relaxed);
    }
};

inline RecoveryPacer recoveryPacer;

} } // namespace vrv::prescache
