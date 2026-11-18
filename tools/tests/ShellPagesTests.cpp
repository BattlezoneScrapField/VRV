// VRV's Options page out of addon (src/shared/ShellPages.h, T-848): the old
// copy goes only once this start's index holds the new one, and the
// first-start defaults never put a game page into addon.
#include "ShellPages.h"
#include <cstdio>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}

int main()
{
	using namespace vrv::shellpages;
	// The old copy: only with the marker indexed and the new page on disk.
	Check(MayDropOld(true, true, true), "indexed marker and the new page: the old copy goes");
	Check(!MayDropOld(true, false, true), "the first start with VRV Shell: the index still holds the old copy");
	Check(!MayDropOld(true, true, false), "the new page gone from disk: the old copy stays");
	Check(!MayDropOld(false, true, true), "no old copy: nothing to drop");
	Check(!MayDropOld(true, false, false), "an older config without VRV Shell: the old copy stays");

	// Game pages under addon\VRV Menu, as the defaults list names them.
	Check(GamePageInAddon("addon\\VRV Menu\\bzshell_option.cfg"), "the old Options page");
	Check(GamePageInAddon("addon/VRV Menu/BZSHELL_Single.CFG"), "any case and slash");
	Check(GamePageInAddon("addon\\VRV Menu\\bzshell_single_archive.cfg"), "a keyboard-era copy of a game page");
	Check(!GamePageInAddon("addon\\VRV Menu\\vrv_menu_values.cfg"), "VRV's values stay");
	Check(!GamePageInAddon("addon\\VRV Menu\\vrv_shell_prefs.cfg"), "VRV's shell prefs stay");
	Check(!GamePageInAddon("addon\\VRV Menu\\vrv_play_pools.txt"), "map pools stay");
	Check(!GamePageInAddon("VRV Shell\\bzshell_option.cfg"), "VRV Shell is not addon");
	Check(!GamePageInAddon("addon\\VRV Menu\\sub\\bzshell_option.cfg"), "only the folder itself");
	Check(!GamePageInAddon("addon\\VRV Boxes\\bzgame_stats.cfg"), "another folder");
	Check(!GamePageInAddon("addon\\VRV Menu\\bzshell_.cfg"), "a bare prefix is no page");
	Check(!GamePageInAddon("addon\\VRV Menu\\bzshell_option.cfg.tmp"), "a temporary is not a page");

	if(failures) { std::printf("FAIL: %d of %d shell page checks\n", failures, checks); return 1; }
	std::printf("PASS: %d shell page checks\n", checks);
	return 0;
}
