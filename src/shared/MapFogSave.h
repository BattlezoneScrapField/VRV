#pragma once
// T-1105: the explored map radar (EngineMapFog.h) in a saved game. The block
// comes last in CpuDirector::SaveTail, after the extractor regen block, whose
// "REX3" tag says it follows; a save with "REX2" ends before it. Layout: tag
// "FOG1", a count, then that many ints (Fog::Snapshot: team, width, height,
// the seen pixels a bit each). The fog takes a block only for the team it was
// seen for. T-1106 (audit VI, wave XI): a network join receives the host's
// save, and the host's explored map is no joiner's (every player has his own
// team), so in a network game the block is written empty: the layout stays,
// nothing the host explored reaches another machine. Nothing here reaches the
// simulation, so the block may differ between machines.
#include <ScriptUtils.h>
#include <cstdint>
#include <vector>
#include "EngineMapFog.h"
#include "VrvLog.h"

namespace vrv { namespace mapfog {

constexpr int kSAVE_TAG = 0x31474f46; // "FOG1"
constexpr int kSAVE_MAX = 3 + (kMAX_SIDE * kMAX_SIDE + 31) / 32;

inline bool SaveBlock()
{
	const bool network = IsNetworkOn();
	std::vector<std::int32_t> data = network ? std::vector<std::int32_t>() : fog.Snapshot();
	if(network)
		VrvLog("Map radar fog: network game, the explored map is not saved (a join would carry it to other players)");
	else
		VrvLog("Map radar fog: saving the explored map (%d ints, %u pixels seen)", static_cast<int>(data.size()), fog.Seen());
	int head[2] = { kSAVE_TAG, static_cast<int>(data.size()) };
	return Write(head, 2) && (data.empty() || Write(reinterpret_cast<int *>(data.data()), static_cast<int>(data.size())));
}

inline bool LoadBlock()
{
	int head[2] = {};
	if(!Read(head, 2) || head[0] != kSAVE_TAG || head[1] < 0 || head[1] > kSAVE_MAX)
		return false;
	std::vector<std::int32_t> data(static_cast<size_t>(head[1]));
	if(head[1] > 0 && !Read(reinterpret_cast<int *>(data.data()), head[1]))
		return false;
	VrvLog("Map radar fog: the save holds an explored map (%d ints)", head[1]);
	fog.Restore(std::move(data));
	return true;
}

} }
