#pragma once

// Solo filming control: suspend VRV's AI decisions without stopping the
// world, the player's orders or camera. Never admit a local pause into MPI.
namespace vrv { namespace aiscript {
inline bool paused=false;
inline bool Paused(bool network){return !network && paused;}
inline bool Toggle(bool network){if(network){paused=false;return false;}paused=!paused;return true;}
inline void Reset(){paused=false;}
template<class Player> bool Hold(bool network,Player player){
    if(!Paused(network))return false;
    player();return true;
}
} }
