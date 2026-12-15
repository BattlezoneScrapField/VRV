#ifndef EXTRACTOR_REGEN_HOST_H__
#define EXTRACTOR_REGEN_HOST_H__

#include <ScriptUtils.h>

// T-972 (SRC-852): a Scion extractor (CLASS_EXTRACTOR) slowly mends itself
// once nobody has attacked it for a while. An attack only means hull damage:
// repair, capture and harmless shield hits never postpone the timer.
//
// The clock starts at the first damage. 90 s after the last damage the hull
// recovers 1% of its maximum every 30 s, capped at full health. Another hit
// resets the wait, so the next step comes 90 s after that hit.
//
// T-980: an upgraded extractor (one whose ODF provides
// virtual_class_extractor_upgraded) becomes a restoration aura instead. Its
// own hull recovers 2% every 30 s from the first turn, unconditionally: no
// damage wait, every controller agrees on it. Every allied object around it,
// buildings included, regains 2% of hull and ammunition over each 30 s
// window, dripped continuously second by second; the window's phase carries
// the rounding, so nothing jumps. The rate falls off with distance: the full
// 2% up to 100 m, then linearly to nothing at 500 m. Only the upgraded
// extractors themselves stay tracked; a plain extractor keeps the old T-972
// timer behavior.
//
// Lockstep-safe: every controller watches the same PreDamage callback, uses
// the same saved turn counter and acts only in world 0. The small table of
// tracked extractors is written into the save and its handles are converted
// on load, so a restored game keeps the timers.
class ExtractorRegenHost
{
public:
	enum { MAX_EXTRACTORS = 128 };

	ExtractorRegenHost(void) { Init(); }
	void Init(void);

	// Called from CpuDirector::AddObject for a CLASS_EXTRACTOR.
	// ODFName is the class name the object was built from.
	void AddObject(Handle h, const char *ODFName);
	// Called from the mission's PreDamage for the world-0 damage boundary.
	void ObserveDamage(Handle h, int TPS);
	// Called every CpuDirector turn in the lockstep world.
	void Execute(int TPS);

	// more: another block follows this one (T-1105: the explored map radar);
	// the tag says so ("REX3" instead of "REX2"), and More() tells the loader.
	bool Save(bool more = false);
	bool Load(void);
	bool More(void) const { return m_More; }
	void PostLoad(void);

private:
	bool Find(Handle h, int &slot) const;

	Handle m_Handle[MAX_EXTRACTORS];
	// Turn of the last damaging hit; -1 means never hit (or not tracked).
	int m_LastHit[MAX_EXTRACTORS];
	// Turns waited since the last step, only counted past the 90 s silence.
	int m_Elapsed[MAX_EXTRACTORS];
	// T-980: this extractor provides virtual_class_extractor_upgraded.
	bool m_Upgraded[MAX_EXTRACTORS];
	int m_Turn;
	bool m_More; // the loaded block said another block follows (not saved)
};

#endif // EXTRACTOR_REGEN_HOST_H__
