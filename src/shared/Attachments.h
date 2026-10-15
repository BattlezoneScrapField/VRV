#ifndef ATTACHMENTS_H__
#define ATTACHMENTS_H__

#include <ScriptUtils.h>

// VSR-style attached objects ("vehicle taps"), written from VSR's public
// changelog (BEHAVIOR_SPEC.md section 4). Any object whose ODF has
// [GameObjectClass] AttachedObject1..8 = "<odf>" carries those objects:
//
// - each is built on the host's team and kept on the host every turn, at
//   AttachedOffset<n> (local x y z) turned by AttachedRotation<n> (degrees
//   about x, y, z);
// - AttachedDeployState<n>: -1 always there, 0 only while the host is not
//   deployed, 1 only while it is deployed;
// - it attacks what the host targets; with AttachedIndependent<n> = false it
//   only ever fights the host's target. Independent taps pick their own
//   targets while the host has none: with AttachedCoordinateFire<n> = true
//   they all fire at the first tap's target, with false (the default) a tap
//   that shares a target with another tap of the same host switches to a
//   different enemy within its range when there is one;
// - it goes when the host goes.
//
// Lockstep-safe: game state and ODF data only.
class Attachments
{
public:
	enum { MAX_ATTACHED = 128 };

	Attachments(void);
	void Init(void);

	void AddObject(Handle h, const char *ODFName);
	void Execute(void);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	enum { A_INDEPENDENT = 1, A_COORDINATE_FIRE = 2 };

	Matrix ChildMatrix(int a) const;
	void PickOwnTarget(int a);
	const char *ChildODF(int a) const { return reinterpret_cast<const char *>(&m_ODFInts[8 * a]); }

	float
		f_first,
		m_Offset[3 * MAX_ATTACHED],
		m_Rotation[3 * MAX_ATTACHED], // degrees
		f_last;

	Handle
		h_first,
		m_Host[MAX_ATTACHED],
		m_Child[MAX_ATTACHED],
		h_last;

	int
		i_first,
		m_NumAttached,
		m_TurnCounter,
		m_Flags[MAX_ATTACHED],
		m_DeployState[MAX_ATTACHED],
		m_ODFInts[8 * MAX_ATTACHED], // child ODF names, 32 bytes each
		i_last;
};

#endif // ATTACHMENTS_H__
