#ifndef VRV_MESSAGES_H__
#define VRV_MESSAGES_H__
#include <ScriptUtils.h>

// IA routes AddToMessagesBox into an objective list without a useful
// expiry. Use the native timed objective API, retaining its history.
inline void ShowVrvMessage(const char *Text)
{
	if(IsNetworkOn()) AddToMessagesBox(Text);
	else AddObjective(Text, WHITE, 7.0f);
}
#endif
