#pragma once
// Satellite-only atmosphere (T-615): the view may remove fog and choose a
// 700..2000 m sight range. Pure policy, so the native wrapper has no logic
// that tests cannot reach.
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace vrv { namespace satfog {

struct Values {float minFog=99999.f,maxFog=99999.f,visibility=99999.f;};

inline bool Same(const Values&a,const Values&b) {
    return a.minFog==b.minFog&&a.maxFog==b.maxFog&&a.visibility==b.visibility;
}

struct State {Values saved;bool savedValid=false;};

struct Output {bool write=false;Values values;};

// Entering Satellite remembers the game's own three values once. While there,
// only the visibility changes unless fog is switched off: then both fog
// limits move beyond the sight range, which removes the wash without changing
// the map. Leaving restores exactly the remembered values.
inline Output Apply(bool satellite,bool fogOn,int distance,const Values& current,State& state) {
    if(!satellite) {
        if(!state.savedValid) return {};
        state.savedValid=false;
        return {true,state.saved};
    }
    if(!state.savedValid) {
        if(!std::isfinite(current.minFog)||!std::isfinite(current.maxFog)||
           !std::isfinite(current.visibility)) return {};
        state.saved=current;state.savedValid=true;
    }
    if(!std::isfinite(distance)) distance=2000;
    const float range=std::clamp(static_cast<float>(distance),700.f,2000.f);
    Values next=current;
    next.visibility=range;
    if(!fogOn) {next.minFog=99999.f;next.maxFog=99999.f;}
    else {next.minFog=state.saved.minFog;next.maxFog=state.saved.maxFog;}
    if(Same(next,current)) return {};
    return {true,next};
}

// The map's own fog and sight range are the sky's state (TRN NormalView or
// .SKY), not the gameprefs above, which only cap it. The game's console
// commands change the live sky: entering Satellite saves it under kSkyName
// (<profile>\addon\<name>.SKY), fog off pushes the fog past the Satellite
// draw distance, every setting sets the sight range, switching fog back on and
// leaving load the saved sky again. At mission end the next map loads its own
// sky, so nothing is sent then. Checked in game (T-615 probe).
constexpr const char* kSkyName="vrvsatellite";
// Far past any Satellite view: the camera's far plane can be 20 km, and fog
// that starts at the sight range still washed the map when zoomed out.
constexpr int kFogFar=30000;
struct Sky {bool saved=false;bool fogOn=true;int range=0;};
struct SkyOutput {int count=0;char line[3][48]={};};

inline int Range(int distance) {return std::clamp(distance,700,2000);}

inline void Add(SkyOutput& out,const char* format,int a=0,int b=0) {
    if(out.count<3) std::snprintf(out.line[out.count++],sizeof out.line[0],format,a,b);
}

inline SkyOutput SkyCommands(bool satellite,bool fogOn,int distance,Sky& sky,bool missionEnd=false) {
    SkyOutput out;
    if(!satellite) {
        if(sky.saved&&!missionEnd) {
            std::snprintf(out.line[out.count++],sizeof out.line[0],"sky.load %s",kSkyName);
        }
        sky=Sky();
        return out;
    }
    const int range=Range(distance);
    const bool first=!sky.saved;
    if(!first&&fogOn==sky.fogOn&&range==sky.range) return out;
    if(first) std::snprintf(out.line[out.count++],sizeof out.line[0],"sky.save %s",kSkyName);
    else if(fogOn&&!sky.fogOn) std::snprintf(out.line[out.count++],sizeof out.line[0],"sky.load %s",kSkyName);	if(!fogOn && (first || sky.fogOn)) Add(out,"sky.fogRange %d %d",kFogFar,kFogFar);
	Add(out,"sky.visibilityRange %d",range);
    sky.saved=true;sky.fogOn=fogOn;sky.range=range;
    return out;
}

} }
