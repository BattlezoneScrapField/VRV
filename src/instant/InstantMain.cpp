// Entry point of Instant.dll.
#include "InstantMission.h"

DLLBase * BuildMission(void)
{
	return new instantMission();
}
