#ifndef VRV_MPI_PROBE_H__
#define VRV_MPI_PROBE_H__

#include <ScriptUtils.h>
#include "VrvLog.h"
#include "MpiChatEnvelope.h"
#include <string.h>

// Local diagnostic state only. It never changes or enters mission snapshots.
// Record duplicate arrivals too: deduplication would conceal transport evidence.
class MpiProbe
{
public:
	MpiProbe() : m_Observed(0) {}
	bool Observe(int Sender, long SentTurn, const char *Message)
	{
		if(IFace_GetInteger("vrv.mpi.probe") != 1 || !IsNetworkOn() || m_Observed >= 512) return false;
		if(Sender<1 || Sender>=MAX_TEAMS) return false;
		unsigned int sequence=0;long encodedTurn=-1;
		if(!vrv::chat::Decode(Message,encodedTurn,sequence)) return false;
		if(encodedTurn>=0) {
			if(SentTurn>=0 && SentTurn!=encodedTurn) return false;
			SentTurn=encodedTurn;
		}
		++m_Observed;
		VrvLog("MPIProbe v=1 ordinal=%d sender=%d sent=%ld receive=%ld world=%d local=%d host=%d seq=%u crc=%08lx",
			m_Observed,Sender,SentTurn,GetLockstepTurn(),GetCurWorld(),GetLocalPlayerTeamNumber(),ImServer()?1:0,sequence,CalcCRC(Message));
		return true;
	}
private:
	int m_Observed;
};
#endif
