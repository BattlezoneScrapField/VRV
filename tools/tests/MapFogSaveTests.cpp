// The explored-map save tail (src/shared/MapFogSave.h, T-1105/T-1109):
// "FOG1" + count + Fog::Snapshot words at the end of CpuDirector::SaveTail.
// The read/write stream and IsNetworkOn are stubbed; the block must survive a
// round trip, refuse every malformed tail without touching the live field, and
// write an empty block in a network game (a joined host's explored map is not
// a joiner's). Team and size refusal in the field itself is covered by
// MapFogTests.cpp (MergeSaved).
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
// The fixture links the save stream itself; skip the SDK header and declare
// only the three calls MapFogSave.h uses.
#define _ScripUtils_
bool IsNetworkOn();
bool Read(int*,int);
bool Write(int*,int);
#include "MapFogSave.h"

static int checks = 0;
static void Check(bool ok, const char* what) {
    ++checks;
    if(!ok) { std::fprintf(stderr, "FAIL: %s\n", what); std::exit(1); }
}
static std::vector<int> stream;
static size_t cursor = 0;
static bool network = false;
bool IsNetworkOn() { return network; }
bool Read(int* p, int n) {
    if(n < 0 || cursor + static_cast<size_t>(n) > stream.size()) return false;
    std::memcpy(p, stream.data() + cursor, static_cast<size_t>(n) * sizeof(int));
    cursor += static_cast<size_t>(n);
    return true;
}
bool Write(int* p, int n) {
    if(n < 0) return false;
    stream.insert(stream.end(), p, p + n);
    return true;
}
void VrvLog(const char*, ...) {}

using namespace vrv::mapfog;
static std::vector<int> Packed() {
    Field field;
    field.Reset(64, 64);
    field.seen[10 * 64 + 10] = 1;
    field.seen[20 * 64 + 30] = 1;
    return PackSeen(field, 3);
}
static void ResetStream() { stream.clear(); cursor = 0; }
static std::vector<int> LoadAll() {
    std::vector<int> out = stream;
    cursor = 0;
    return out;
}

int main() {
    // Known bytes: a width/height swap or a bit-order change must not
    // round-trip green against the saves older builds wrote.
    Field tiny;
    tiny.Reset(8, 4);
    tiny.seen[1 * 8 + 3] = 1;
    Check(PackSeen(tiny, 3) == std::vector<int>({3, 8, 4, 0x800}),
        "known FOG1 bytes: team 3, 8x4, pixel (3,1) is bit 11");
    const std::vector<int> packed = Packed();
    const std::vector<int> sentinel = PackSeen([] { Field f; f.Reset(32, 32); f.seen[1] = 1; return f; }(), 7);

    // Current save -> load -> save: byte-identical block.
    ResetStream();
    fog.Restore(packed);
    Check(SaveBlock(), "a current explored map saves");
    const std::vector<int> saved = LoadAll();
    Check(saved.size() == 2 + packed.size() && saved[0] == kSAVE_TAG && saved[1] == static_cast<int>(packed.size()),
        "the block is tag, count and the snapshot words");
    cursor = 0;
    fog.Restore(sentinel);
    Check(LoadBlock(), "the current block loads");
    Check(fog.Snapshot() == packed, "the loaded map is the one that was saved");
    ResetStream();
    Check(SaveBlock() && LoadAll() == saved, "save/load/save is byte-identical");

    // Empty FOG1 (nothing explored): tag + 0, loads to an empty map.
    ResetStream();
    fog.Restore({});
    Check(SaveBlock(), "an empty explored map saves");
    Check(LoadAll() == std::vector<int>({kSAVE_TAG, 0}), "an empty block is tag and a zero count");
    cursor = 0;
    fog.Restore(sentinel);
    Check(LoadBlock() && fog.Snapshot().empty(), "an empty block loads to an empty map");

    // Each malformed tail is refused and leaves the pending map untouched.
    const auto refused = [&](const std::vector<int>& bad, const char* what) {
        ResetStream();
        fog.Restore(sentinel);
        stream = bad;
        cursor = 0;
        Check(!LoadBlock(), what);
        Check(fog.Snapshot() == sentinel, "a refused block leaves the loaded map untouched");
    };
    refused({0x31474f47, 0}, "a wrong tag is refused");
    refused({kSAVE_TAG, -1}, "a negative count is refused");
    refused({kSAVE_TAG, kSAVE_MAX + 1}, "an oversized count is refused");
    refused({kSAVE_TAG, 4, 3, 64}, "a truncated payload is refused");
    refused({kSAVE_TAG}, "a cut header is refused");
    refused({}, "an empty stream is refused");

    // Unsupported dimensions are carried by Fog and refused at the field
    // (MergeSaved), like a wrong team; the block itself still reads.
    {
        ResetStream();
        fog.Restore(sentinel);
        std::vector<int> huge = {kSAVE_TAG, 4, 3, 5000, 5000, 0};
        stream = huge;
        cursor = 0;
        Check(LoadBlock() && fog.Snapshot() == std::vector<int>({3, 5000, 5000, 0}), "a dimension it cannot use still reads as data");
        unsigned pixels = 0;
        int savedTeam = 0;
        Check(fog.TakeRestore(pixels, savedTeam) == 0, "and is not applied before a repaint");
    }

    // Network: the host's explored map is not a joiner's, so the block stays
    // empty in the save regardless of what the host explored.
    ResetStream();
    fog.Restore(packed);
    network = true;
    Check(SaveBlock(), "a network save writes the block");
    Check(LoadAll() == std::vector<int>({kSAVE_TAG, 0}), "a network save writes an empty explored map");
    network = false;
    cursor = 0;
    fog.Restore(sentinel);
    Check(LoadBlock() && fog.Snapshot().empty(), "a join reads no other player's explored map");

    std::printf("PASS: %d explored-map save tail checks.\n", checks);
    return 0;
}
