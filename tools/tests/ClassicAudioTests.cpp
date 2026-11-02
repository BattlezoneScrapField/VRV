#include "ClassicAudio.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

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
    std::printf("PASS: %d classic audio allocation checks\n", checks);
}
