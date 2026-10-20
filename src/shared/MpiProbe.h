#ifndef VRV_MPI_PROBE_H__
#define VRV_MPI_PROBE_H__

#include <ScriptUtils.h>
#include "VrvLog.h"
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
		static const char prefix[] = "!VRV-PROBE/1:";
		if(!Message || strncmp(Message,prefix,sizeof(prefix)-1) || Sender<1 || Sender>=MAX_TEAMS) return false;
		const char *number=Message+sizeof(prefix)-1;
		unsigned int sequence=0;
		int digits=0;
		for(; *number; ++number)
		{
			if(*number<'0' || *number>'9' || ++digits>10) return false;
			const unsigned int digit=(unsigned int)(*number-'0');
			if(sequence>(2147483647u-digit)/10u) return false;
			sequence=sequence*10u+digit;
		}
		if(!digits || !sequence) return false;
		++m_Observed;
		VrvLog("MPIProbe v=1 ordinal=%d sender=%d sent=%ld receive=%ld world=%d local=%d host=%d seq=%u crc=%08lx",
			m_Observed,Sender,SentTurn,GetLockstepTurn(),GetCurWorld(),GetLocalPlayerTeamNumber(),ImServer()?1:0,sequence,CalcCRC(Message));
		return true;
	}
private:
	int m_Observed;
};
#endif
