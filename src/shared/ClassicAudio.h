#pragma once

// public185 has 60 native spatial voices, but old profiles keep their
// hidden channel count at zero. Those sounds then use 2D buffers without
// Doppler. Let the engine clamp this request to its own available count.
namespace vrv { namespace classic_audio {

const int kSPATIAL_CHANNELS = 60;
const char kCHANNELS[] = "options.audio.channels3D";
const char kMIX[] = "options.audio.mix3d";

template<class Read, class Write>
int Restore(bool enabled, Read read, Write write)
{
    const int current = read(kCHANNELS);
    if(!enabled || current < 0) return current;
    // Legacy profiles also have a zero hidden spatial master gain. Merely
    // allocating voices would mute the sounds moved out of the 2D path.
    // Per-source/category volumes still apply through the native mixer.
    if(read(kMIX) == 0) write(kMIX, 100);
    if(current == 0) write(kCHANNELS, kSPATIAL_CHANNELS);
    return read(kCHANNELS);
}

} }
