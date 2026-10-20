// Entry point of Instant.dll.
#include "InstantMission.h"
#include "../shared/WorkshopBootstrap.h"

DLLBase * BuildMission(void)
{
	PrepareWorkshopRuntimeData();
	return new instantMission();
}
