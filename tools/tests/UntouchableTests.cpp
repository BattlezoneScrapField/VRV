#include "Untouchable.h"
#include <cmath>
#include <cstdio>

static int checks = 0, failures = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; printf("FAIL: %s\n", what); }
}

static bool Near(float a, float b, float eps = 1e-4f) { return std::fabs(a - b) <= eps; }

int main()
{
	using namespace vrv::untouchable;

	// 1. Classification covers all combat + service units using exact BZCC Get_GOClass names,
	//    and excludes buildings & Camera Pods.
	Check(Classify("CLASS_HOVER", true, false) == UnitKind::Hover, "hover craft is Hover");
	Check(Classify("CLASS_WINGMAN", true, false) == UnitKind::Hover, "wingman is Hover");
	Check(Classify("CLASS_TURRETTANK", true, false) == UnitKind::Hover, "turret tank is Hover");
	Check(Classify("CLASS_CONSTRUCTIONRIG", true, false) == UnitKind::Hover, "constructor rig is Hover");
	Check(Classify("CLASS_SCAVENGERH", true, false) == UnitKind::Hover, "hover scavenger is Hover");
	Check(Classify("CLASS_SERVICEH", true, false) == UnitKind::Hover, "hover service truck is Hover");
	Check(Classify("CLASS_TUG", true, false) == UnitKind::Hover, "tug is Hover");
	Check(Classify("CLASS_ASSAULTTANK", true, false) == UnitKind::Tracked, "assault tank is Tracked");
	Check(Classify("CLASS_CONSTRUCTIONRIGT", true, false) == UnitKind::Tracked, "tracked constructor is Tracked");
	Check(Classify("CLASS_SCAVENGER", true, false) == UnitKind::Tracked, "tracked scavenger is Tracked");
	Check(Classify("CLASS_SERVICE", true, false) == UnitKind::Tracked, "tracked service truck (CLASS_SERVICE) is Tracked");
	Check(Classify("CLASS_RECYCLERVEHICLE", true, false) == UnitKind::Tracked, "mobile recycler is Tracked");
	Check(Classify("CLASS_WALKER", true, false) == UnitKind::Other, "walker is Other (eligible)");
	Check(Classify("CLASS_PERSON", false, true) == UnitKind::Other, "pilot is Other (eligible)");
	Check(Classify("CLASS_POWERPLANT", false, false) == UnitKind::None, "building excluded");
	Check(Classify("CLASS_COMMVEHICLE", true, false) == UnitKind::None, "camera pod excluded");
	Check(Classify("CLASS_COMMVEHICLEH", true, false) == UnitKind::None, "hover camera pod excluded");

	// 1b. Air-glide gravity reduction strictly applies to airborne HoverCraft only;
	//     TrackedVehicles (Service Trucks, Scavengers, Assault Tanks), Walkers, and
	//     grounded/pad-parked HoverCraft must NEVER receive upward lift.
	Check(!AirborneGlideEligible(UnitKind::Tracked, 20.0f, 5.0f, 2.0f, 4.0f), "Tracked vehicle never receives air-glide lift");
	Check(!AirborneGlideEligible(UnitKind::Tracked, 20.0f, 5.0f, 2.0f, -4.0f), "Tracked vehicle never receives falling glide lift");
	Check(!AirborneGlideEligible(UnitKind::Other, 20.0f, 5.0f, 2.0f, 4.0f), "Walker/Other never receives hover air-glide lift");
	Check(!AirborneGlideEligible(UnitKind::Hover, 7.0f, 5.0f, 2.0f, 2.0f), "Hover on its normal cushion receives no lift");
	Check(!AirborneGlideEligible(UnitKind::Hover, 15.0f, 5.0f, 2.0f, 0.0f), "Hover parked on elevated pad receives no lift");
	Check(!AirborneGlideEligible(UnitKind::Hover, 15.0f, 5.0f, 2.0f, 0.5f), "Hover gently bobbing on elevated pad receives no lift");
	Check(AirborneGlideEligible(UnitKind::Hover, 10.0f, 5.0f, 2.0f, 3.0f), "Airborne Hover rising from jump/jet gets lighter gravity");
	Check(AirborneGlideEligible(UnitKind::Hover, 10.0f, 5.0f, 2.0f, -2.0f), "Airborne Hover gliding down gets lighter gravity");

	// 2. Stationary & hover jitter do not accumulate.
	State s;
	Step(s, 10.0f, 5.0f, 20.0f, 0.1);
	for(int i = 0; i < 600; ++i)
		Step(s, 10.0f + ((i & 1) ? 0.05f : 0.0f), 5.0f, 20.0f, 0.1); // 0.5 m/s jitter < 1.25 m/s
	Check(Near(Bonus(s), 0.0f) && Near(GravityFactor(s), 1.0f), "stationary unit with hover jitter gains 0 bonus");
	int full = -1, charging = -1;
	HudSegments(s, full, charging);
	Check(full == 0 && charging == 0, "HUD at 0% shows 0 full and 0 charging segments");

	// 3. Actual movement builds linearly over 300 s (5 min) to +25%, pausing preserves charge.
	float x = 10.0f;
	for(int i = 0; i < 30; ++i) { x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5); } // 15 s = 5%
	Check(Near(Bonus(s), 0.0125f, 1e-3f), "15 s of movement yields 1.25% bonus (5% of max)");
	HudSegments(s, full, charging);
	Check(full == 0 && charging == 1, "HUD at 5% shows segment 1 charging");
	for(int i = 0; i < 30; ++i) { x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5); } // 30 s = 10%
	HudSegments(s, full, charging);
	Check(full == 1 && charging == 0, "HUD at exact 10% shows 1 full segment");
	// Standing still holds charge without decay or gain.
	const double held = s.moveSeconds;
	for(int i = 0; i < 100; ++i) Step(s, x, 5.0f, 20.0f, 0.5);
	Check(std::fabs(s.moveSeconds - held) < 1e-9, "standing still preserves accumulated charge");
	// Complete remaining 270 s to reach 300 s cap.
	for(int i = 0; i < 600; ++i) { x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5); }
	Check(Near(Bonus(s), 0.25f) && Near(GravityFactor(s), 0.75f), "5 minutes of movement reaches +25% bonus and 0.75x gravity");
	HudSegments(s, full, charging);
	Check(full == 10 && charging == 0, "HUD at 100% shows all 10 full #3932FF segments");

	// 4. HoverParameters scaling, non-compounding, external change capture, and damage reset.
	float hover[kHOVER_FIELDS] = { 2.0f, 5.0f, 1.0f, 20.0f, 8.0f, 0.2f, 0.1f, 0.1f, 0.1f,
		30.0f, 20.0f, 16.0f, 24.0f, 40.0f, 3.0f, 2.5f, 6.0f, 15.0f };
	ApplyHover(s, hover);
	Check(Near(hover[0], 2.0f) && Near(hover[2], 1.0f), "Hover setAltitude and accelDragFull stay baseline");
	Check(Near(hover[9], 37.5f) && Near(hover[10], 25.0f) && Near(hover[11], 20.0f) &&
		Near(hover[12], 30.0f) && Near(hover[14], 3.75f) && Near(hover[15], 3.125f) && Near(hover[17], 18.75f),
		"Hover mobility/agility/jump fields scale by exact 1.25x at max bonus");
	// Repeated application never compounds.
	for(int i = 0; i < 10; ++i) ApplyHover(s, hover);
	Check(Near(hover[9], 37.5f) && Near(hover[17], 18.75f), "repeated ApplyHover never compounds");

	// 5. TrackedParameters scaling, non-compounding, and pilot-switch re-capture.
	float tracked[kTRACKED_FIELDS] = { 2.0f, 1.6f, 4.0f, 12.0f, 8.0f, 10.0f };
	ApplyTracked(s, tracked);
	Check(Near(tracked[0], 2.5f) && Near(tracked[3], 15.0f) && Near(tracked[5], 12.5f),
		"Tracked spin/turn/speed/thrust scale by exact 1.25x at max bonus");
	for(int i = 0; i < 10; ++i) ApplyTracked(s, tracked);
	Check(Near(tracked[3], 15.0f), "repeated ApplyTracked never compounds");
	tracked[3] = 16.0f; // simulate engine resetting speed on pilot switch
	ApplyTracked(s, tracked);
	Check(Near(tracked[3], 20.0f), "external engine speed change re-captures baseline cleanly");

	// 6. Any damage resets bonus immediately to 0 and locks accumulation for 30 s.
	NoteDamage(s);
	Check(Near(Bonus(s), 0.0f) && Near(GravityFactor(s), 1.0f), "damage resets Untouchable bonus immediately to 0");
	ApplyHover(s, hover);
	ApplyTracked(s, tracked);
	Check(Near(hover[9], 30.0f) && Near(hover[17], 15.0f) && Near(tracked[3], 16.0f),
		"damage reset restores exact baseline physics values");
	// Move continuously for 29.5 s -> still locked out at 0.
	for(int i = 0; i < 59; ++i) { x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5); }
	Check(Near(Bonus(s), 0.0f) && s.lockout > 0.0, "29.5 s after damage: still locked out at 0%");
	// One more 0.5 s tick expires the 30 s lockout; next moving ticks resume accumulation!
	x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5);
	Check(s.lockout == 0.0 && Near(Bonus(s), 0.0f), "at exact 30.0 s lockout expires");
	for(int i = 0; i < 10; ++i) { x += 5.0f; Step(s, x, 5.0f, 20.0f, 0.5); }
	Check(Bonus(s) > 0.004f, "movement after 30 s lockout resumes Untouchable accumulation");

	// 7. Global handle store isolation, NoteDamage(handle), Forget, Reset.
	Reset();
	Step(States()[42], 0.0f, 0.0f, 0.0f, 0.1);
	Step(States()[42], 10.0f, 0.0f, 0.0f, 1.0);
	Check(BonusOf(42) > 0.0f && Near(BonusOf(99), 0.0f), "global store tracks handles independently");
	NoteDamage(42);
	Check(Near(BonusOf(42), 0.0f), "NoteDamage(handle) resets handle immediately");
	Forget(42);
	Check(States().count(42) == 0, "Forget removes handle cleanly");
	Reset();
	Check(States().empty(), "Reset clears all handles");

	// 8. T-1025: Save/join baseline recovery prevents double-compounding native-saved
	//    boosted Hover/Tracked physics floats on load, and restores stock values on hit.
	{
		State loadedHover;
		loadedHover.moveSeconds = kRAMP_SECONDS; // +25% bonus
		loadedHover.loadedAppliedBonus = 0.25f;
		// Native save serialized already-boosted (+25%) HoverParameters:
		float savedHover[kHOVER_FIELDS] = { 2.0f, 6.25f, 1.0f, 25.0f, 10.0f, 0.2f, 0.1f, 0.1f, 0.1f,
			37.5f, 25.0f, 20.0f, 30.0f, 50.0f, 3.75f, 3.125f, 7.5f, 18.75f };
		ApplyHover(loadedHover, savedHover);
		Check(Near(savedHover[9], 37.5f) && Near(savedHover[17], 18.75f) && Near(loadedHover.hoverBase[9], 30.0f),
			"loaded Hover parameters recover exact unboosted baseline without double-compounding");
		NoteDamage(loadedHover);
		ApplyHover(loadedHover, savedHover);
		Check(Near(savedHover[9], 30.0f) && Near(savedHover[17], 15.0f),
			"post-load damage resets Hover parameters back to original stock baseline");

		State loadedTracked;
		loadedTracked.moveSeconds = kRAMP_SECONDS; // +25% bonus
		loadedTracked.loadedAppliedBonus = 0.25f;
		float savedTracked[kTRACKED_FIELDS] = { 2.5f, 2.0f, 5.0f, 15.0f, 10.0f, 12.5f };
		ApplyTracked(loadedTracked, savedTracked);
		Check(Near(savedTracked[3], 15.0f) && Near(savedTracked[5], 12.5f) && Near(loadedTracked.trackedBase[3], 12.0f),
			"loaded Tracked parameters recover exact unboosted baseline without double-compounding");
		NoteDamage(loadedTracked);
		ApplyTracked(loadedTracked, savedTracked);
		Check(Near(savedTracked[3], 12.0f) && Near(savedTracked[5], 10.0f),
			"post-load damage resets Tracked parameters back to original stock baseline");

		// T-1025: Reset() clears live state without wiping Pending() loaded between LoadTail and PostLoadTail.
		Pending().clear();
		SavedState p; p.handle = 77; p.state.moveSeconds = 60.0;
		Pending().push_back(p);
		States()[77].moveSeconds = 10.0;
		Reset();
		Check(States().empty() && Pending().size() == 1 && Pending()[0].handle == 77 && Pending()[0].state.moveSeconds == 60.0,
			"Reset clears live Untouchable state while preserving Pending save/join records");
		Pending().clear();
	}

	// 9. Per-ship persistence across pilot exit and re-entry:
	//    exiting a ship pauses accumulation without losing progress, resets hasPos
	//    so unpiloted drift adds no free charge, ticks lockout while empty, keeps
	//    two ships independent, and re-applies the ship's bonus cleanly on re-entry
	//    even if the engine reset physics parameters to ODF defaults.
	{
		Reset();
		State &shipA = States()[101];
		State &shipB = States()[102];
		shipA.kind = UnitKind::Hover;
		shipB.kind = UnitKind::Hover;
		float ax = 0.0f;
		Step(shipA, ax, 0.0f, 0.0f, 0.5);
		for(int i = 0; i < 300; ++i) { ax += 5.0f; Step(shipA, ax, 0.0f, 0.0f, 0.5); } // 150 s -> +12.5%
		Check(Near(Bonus(shipA), 0.125f, 1e-3f) && Near(Bonus(shipB), 0.0f),
			"ship A accumulates +12.5% independently of ship B");

		float hoverA[kHOVER_FIELDS] = { 2.0f, 5.0f, 1.0f, 20.0f, 8.0f, 0.2f, 0.1f, 0.1f, 0.1f,
			30.0f, 20.0f, 16.0f, 24.0f, 40.0f, 3.0f, 2.5f, 6.0f, 15.0f };
		ApplyHover(shipA, hoverA);
		Check(Near(hoverA[9], 33.75f, 1e-2f), "ship A gets +12.5% forward speed before pilot exits");

		// Pilot exits ship A: PauseUnpiloted preserves progress, clears hasPos, marks lastPiloted=false.
		for(int i = 0; i < 60; ++i)
			PauseUnpiloted(shipA, 0.5);
		Check(Near(Bonus(shipA), 0.125f, 1e-3f) && !shipA.hasPos && !shipA.lastPiloted,
			"exiting ship A preserves its Untouchable bonus while pausing accumulation");

		// Pilot drives ship B for 60 s (+5%): ship A stays untouched at +12.5%.
		float bx = 0.0f;
		Step(shipB, bx, 0.0f, 0.0f, 0.5);
		for(int i = 0; i < 120; ++i) { bx += 5.0f; Step(shipB, bx, 0.0f, 0.0f, 0.5); }
		Check(Near(Bonus(shipA), 0.125f, 1e-3f) && Near(Bonus(shipB), 0.05f, 1e-3f),
			"ship A and ship B retain independent cumulative Untouchable progress");

		// Pilot re-enters ship A after engine reset hoverA back to stock baseline (30.0f),
		// and ship A drifted 50m while empty -> first Step after re-entry must NOT add free charge,
		// and ApplyHover must immediately restore the +12.5% speed without compounding.
		hoverA[9] = 30.0f;
		hoverA[17] = 15.0f;
		const double savedSec = shipA.moveSeconds;
		Step(shipA, ax + 50.0f, 0.0f, 0.0f, 0.5);
		Check(std::fabs(shipA.moveSeconds - savedSec) < 1e-9,
			"first tick after re-entry does not award free charge for empty-hull drift");
		ApplyHover(shipA, hoverA);
		Check(Near(hoverA[9], 33.75f, 1e-2f) && Near(hoverA[17], 16.875f, 1e-2f),
			"re-entering ship A restores its preserved Untouchable physics bonus cleanly");

		// Damage to an empty ship still resets its Untouchable progress, and lockout ticks down while empty.
		NoteDamage(101);
		Check(Near(Bonus(shipA), 0.0f) && Near(static_cast<float>(shipA.lockout), 30.0f),
			"damage to an unpiloted ship still resets its Untouchable bonus");
		for(int i = 0; i < 20; ++i)
			PauseUnpiloted(shipA, 0.5);
		Check(Near(static_cast<float>(shipA.lockout), 20.0f, 1e-2f),
			"damage lockout counts down while ship remains unpiloted");
		Reset();
	}

	printf("%s: %d Untouchable checks, %d failed\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
