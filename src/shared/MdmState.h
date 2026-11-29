#pragma once
#include <ScriptUtils.h>
#include <vector>

namespace vrv { namespace mdm {

static constexpr int kMAX_SAVED = 256;

struct Bomb
{
	Handle handle = 0;
	int team = 0;
	int ticks = 0;
	float closestDist = 1e9f;
	Vector lastPos{0.0f, 0.0f, 0.0f};
	bool isAi = true;
};

inline std::vector<Bomb>& ActiveBombs()
{
	static std::vector<Bomb> bombs;
	return bombs;
}

// Saved bombs waiting between LoadTail and PostLoadTail for handle conversion.
// Intentionally untouched by Reset(), which session teardown/begin may run.
inline std::vector<Bomb>& PendingBombs()
{
	static std::vector<Bomb> pending;
	return pending;
}

inline void Reset()
{
	ActiveBombs().clear();
}

} }
