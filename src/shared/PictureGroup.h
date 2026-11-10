#pragma once
#include <string>

// Pictures in their own colours (T-802). IFace draws a control's Image()
// multiplied by its colour group. The stock GROUPICON is white, but VRV's
// HUD colours tint it with the player's look (unit icons, GamePrefs.h
// LookGroup), so every preview drawn in it lied: the radar sprite's preview
// showed the theme's gold over a white sprite that the radar drew white.
// VRVPICTURE is white in every state; a cfg that uses it defines it first,
// as the stock bzgame_scrap.cfg defines its groups before its controls.
namespace vrv { namespace ui {
static const char *const kPICTURE_GROUP = "VRVPICTURE";
static inline std::string PictureGroupCfg()
{
	std::string out = "ConfigureInterface()\r\n{\r\n\tDefineColorGroup(\"VRVPICTURE\")\r\n\t{\r\n";
	for(int state = 0; state < 4; ++state)
	{
		const std::string n = std::to_string(state);
		out += "\t\tForeground(" + n + ", 255, 255, 255, 255);\r\n";
		out += "\t\tBackground(" + n + ", 255, 255, 255, 255);\r\n";
		out += "\t\tGradient(" + n + ", 255, 255, 255, 255);\r\n";
	}
	return out + "\t}\r\n}\r\n";
}
}}
