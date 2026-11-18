#include "ClassicAudio.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <vector>

static int checks = 0;
static void Check(bool ok, const char *message)
{
    ++checks;
    if(!ok) { std::fprintf(stderr, "FAIL: %s\n", message); std::exit(1); }
}

int main()
{
    using vrv::classic_audio::Restore;
    int channels = 0, mix = 0, notifications = 0, capacity = 60;
    const auto read = [&](const char *key) { return !std::strcmp(key, vrv::classic_audio::kCHANNELS) ? channels : mix; };
    const auto write = [&](const char *key, int wanted) {
        ++notifications;
        if(!std::strcmp(key, vrv::classic_audio::kCHANNELS)) {
            Check(mix > 0, "spatial gain is restored before allocating voices");
            channels = (std::min)(capacity, wanted);
        } else mix = wanted;
    };
    Check(Restore(true, read, write) == 60 && mix == 100 && notifications == 2,
        "a zero-channel profile enables the native spatial allocator");
    Check(Restore(true, read, write) == 60 && mix == 100 && notifications == 2,
        "another preparation or mission preserves existing allocation without another notification");
    channels = 16;
    mix = 65;
    Check(Restore(true, read, write) == 16 && mix == 65 && notifications == 2,
        "an existing positive channel choice is retained");
    channels = 0;
    mix = 0;
    Check(Restore(false, read, write) == 0 && mix == 0 && notifications == 2,
        "the player's explicit 3D sound Off is retained");
    capacity = 8;
    Check(Restore(true, read, write) == 8 && mix == 100 && notifications == 4,
        "the engine's lower available capacity determines the effective count");
    channels = capacity = 0;
    Check(Restore(true, read, write) == 0 && notifications == 5,
        "an unavailable spatial backend is not reported as restored");
    channels = -1;
    mix = 0;
    Check(Restore(true, read, write) == -1 && mix == 0 && notifications == 5,
        "invalid native state is not overwritten");
    channels = 24;
    Check(Restore(true, read, write) == 24 && mix == 100 && notifications == 6,
        "an already allocated but muted legacy spatial path gets its gain back without changing channel choice");
    mix = 120;
    Check(Restore(true, read, write) == 24 && mix == 120 && notifications == 6,
        "an existing positive spatial gain is preserved");
    mix = 0;
    Check(Restore(false, read, write) == 24 && mix == 0 && notifications == 6,
        "explicit Off prevents gain restoration even with existing voices");

    // T-854: the mixer reads its own byte of the options record. A pilot load
    // zeroes the byte and leaves the variable at 100 (measured live: 60 voices,
    // variable 100, byte 0, every world sound silent).
    using vrv::classic_audio::MixerGain;
    using vrv::classic_audio::RepairMixer;
    using vrv::classic_audio::MixerRepair;
    static_assert(sizeof(void *) == 4, "the fixture models the x86 game image");
    std::vector<unsigned char> image(vrv::classic_audio::kOPTIONS + 16, 0x90);
    std::vector<unsigned char> record(0x1000, 0);
    unsigned char *options = record.data();
    const auto place = [&](std::uint32_t at, std::initializer_list<unsigned char> bytes) { std::copy(bytes.begin(), bytes.end(), image.begin() + at); };
    const std::uint32_t slot = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image.data() + vrv::classic_audio::kOPTIONS));
    place(vrv::classic_audio::kMIXER_LOAD, {0xa1});
    std::memcpy(image.data() + vrv::classic_audio::kMIXER_LOAD + 1, &slot, 4);
    place(vrv::classic_audio::kMIXER_GAIN, {0x0f, 0xb6, 0x80, 0xc9, 0x08, 0x00, 0x00});
    place(vrv::classic_audio::kNOTIFY_GAIN, {0x88, 0x86, 0xc9, 0x08, 0x00, 0x00});
    std::memcpy(image.data() + vrv::classic_audio::kOPTIONS, &options, sizeof(options));
    unsigned char *gain = MixerGain(image.data());
    Check(gain == options + 0x8c9, "the mixer's byte is found through the reviewed code");
    Check(MixerGain(nullptr) == nullptr, "no image, no byte");
    image[vrv::classic_audio::kMIXER_GAIN + 3] = 0xca;
    Check(MixerGain(image.data()) == nullptr, "another build's mixer read is refused");
    image[vrv::classic_audio::kMIXER_GAIN + 3] = 0xc9;
    image[vrv::classic_audio::kNOTIFY_GAIN] = 0x89;
    Check(MixerGain(image.data()) == nullptr, "another build's notification is refused");
    image[vrv::classic_audio::kNOTIFY_GAIN] = 0x88;
    const std::uint32_t elsewhere = slot + 4;
    std::memcpy(image.data() + vrv::classic_audio::kMIXER_LOAD + 1, &elsewhere, 4);
    Check(MixerGain(image.data()) == nullptr, "a mixer reading another record is refused");
    std::memcpy(image.data() + vrv::classic_audio::kMIXER_LOAD + 1, &slot, 4);
    unsigned char *none = nullptr;
    std::memcpy(image.data() + vrv::classic_audio::kOPTIONS, &none, sizeof(none));
    Check(MixerGain(image.data()) == nullptr, "no options record yet, no byte");
    std::memcpy(image.data() + vrv::classic_audio::kOPTIONS, &options, sizeof(options));

    // The live state: the variable's restoration alone leaves the byte muted.
    channels = 60; mix = 100; *gain = 0; notifications = 0;
    bool notify = true;
    const auto readNative = [&](const char *key) { return !std::strcmp(key, vrv::classic_audio::kCHANNELS) ? channels : mix; };
    const auto writeNative = [&](const char *key, int wanted) {
        ++notifications;
        if(!std::strcmp(key, vrv::classic_audio::kMIX)) { mix = wanted; if(notify) *gain = static_cast<unsigned char>(wanted); }
        else channels = wanted;
    };
    Check(Restore(true, readNative, writeNative) == 60 && *gain == 0 && notifications == 0,
        "the variable reads 100, so the old restoration leaves the zeroed mixer byte alone");
    Check(RepairMixer(gain, 1, readNative, writeNative) && *gain == 100 && mix == 100 && notifications == 2,
        "a zeroed mixer under a variable of 100 is repaired through the engine's notification");
    Check(!RepairMixer(gain, 1, readNative, writeNative) && notifications == 2,
        "a mixer with its gain is left alone");
    *gain = 0; notify = false;
    Check(RepairMixer(gain, 1, readNative, writeNative) && *gain == 100,
        "without a notification the byte itself gets the gain");
    notify = true; *gain = 0; mix = 0;
    Check(RepairMixer(gain, 1, readNative, writeNative) && *gain == 100 && mix == 100,
        "a zero variable and a zero byte both come back");
    *gain = 0; mix = 0; notifications = 0;
    Check(!RepairMixer(gain, 0, readNative, writeNative) && *gain == 0 && notifications == 0,
        "VRV's 3D sound Off keeps a muted mixer");
    Check(!RepairMixer(gain, -1, readNative, writeNative) && *gain == 0,
        "unreadable preferences change nothing");
    channels = 0;
    Check(!RepairMixer(gain, 1, readNative, writeNative) && *gain == 0,
        "without spatial voices the mixer's gain does not matter");
    channels = 60;
    Check(!RepairMixer(nullptr, 1, readNative, writeNative), "no byte, no repair");
    *gain = 37;
    Check(!RepairMixer(gain, 1, readNative, writeNative) && *gain == 37, "a player's own positive gain stays");
    Check(MixerRepair(1, 60, 0) == 100 && MixerRepair(1, 60, 1) == -1 && MixerRepair(1, -1, 0) == -1,
        "the repair decision");
    std::printf("PASS: %d classic audio allocation checks\n", checks);
}
