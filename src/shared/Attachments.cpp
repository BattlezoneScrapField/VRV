#include "Attachments.h"
#include "MathUtils.h"
#include "ObjectScan.h"

#include <AiCmds.h>

#include <stdio.h>
#include <string.h>

static const float kDEG_TO_RAD = 3.14159265f / 180.0f;
static const int kMAX_TAPS = 8;
// Independent taps look at their targets every this many turns.
static const int kRETARGET_TURNS = 20;
// Range a tap looks for another target in, when its ODF gives none.
static const float kDEFAULT_TAP_RANGE = 200.0f;

Attachments::Attachments(void)
{
	Init();
}

void Attachments::Init(void)
{
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

void Attachments::AddObject(Handle h, const char *ODFName)
{
	if((ODFName == NULL) || (ODFName[0] == '\0'))
		return;
	char file[96];
	sprintf_s(file, "%s.odf", ODFName);
	if(!OpenODF(file))
		return;

	for(int n = 1; n <= kMAX_TAPS; ++n)
	{
		char key[48];
		char child[64];
		child[0] = '\0';
		sprintf_s(key, "AttachedObject%d", n);
		if(!GetODFString(file, "GameObjectClass", key, sizeof(child), child, "") || (child[0] == '\0') ||
			(strlen(child) >= 32) || !DoesODFExist(child))
			continue;

		int a = 0;
		while((a < m_NumAttached) && (m_Host[a] != 0))
			++a;
		if(a >= MAX_ATTACHED)
			break;
		if(a == m_NumAttached)
			++m_NumAttached;

		bool independent = false;
		bool coordinate = false;
		int deployState = -1;
		Vector offset(0.0f, 0.0f, 0.0f);
		Vector rotation(0.0f, 0.0f, 0.0f);
		sprintf_s(key, "AttachedIndependent%d", n);
		GetODFBool(file, "GameObjectClass", key, &independent, false);
		sprintf_s(key, "AttachedCoordinateFire%d", n);
		GetODFBool(file, "GameObjectClass", key, &coordinate, false);
		sprintf_s(key, "AttachedDeployState%d", n);
		GetODFInt(file, "GameObjectClass", key, &deployState, -1);
		sprintf_s(key, "AttachedOffset%d", n);
		GetODFVector(file, "GameObjectClass", key, &offset, Vector(0.0f, 0.0f, 0.0f));
		sprintf_s(key, "AttachedRotation%d", n);
		GetODFVector(file, "GameObjectClass", key, &rotation, Vector(0.0f, 0.0f, 0.0f));

		m_Host[a] = h;
		m_Child[a] = 0; // built by Execute(), not inside AddObject()
		m_Flags[a] = (independent ? A_INDEPENDENT : 0) | (coordinate ? A_COORDINATE_FIRE : 0);
		m_DeployState[a] = deployState;
		m_Offset[3 * a + 0] = offset.x;
		m_Offset[3 * a + 1] = offset.y;
		m_Offset[3 * a + 2] = offset.z;
		m_Rotation[3 * a + 0] = rotation.x;
		m_Rotation[3 * a + 1] = rotation.y;
		m_Rotation[3 * a + 2] = rotation.z;
		strcpy_s(reinterpret_cast<char *>(&m_ODFInts[8 * a]), 32, child);
	}
	CloseODF(file);
}

// The child's place: the host's matrix, then the tap's offset and turn
// (yaw about y, then pitch about x, then roll about z, in degrees).
Matrix Attachments::ChildMatrix(int a) const
{
	Matrix host;
	Handle h = m_Host[a];
	GetPosition(h, host);

	Matrix local = Build_Identity_Matrix(Vector(m_Offset[3 * a + 0], m_Offset[3 * a + 1], m_Offset[3 * a + 2]));
	const float *rot = &m_Rotation[3 * a];
	if(rot[1] != 0.0f)
		local = Matrix_Multiply(Build_Axis_Rotation_Matrix(rot[1] * kDEG_TO_RAD, Vector(0.0f, 1.0f, 0.0f)), local);
	if(rot[0] != 0.0f)
		local = Matrix_Multiply(Build_Axis_Rotation_Matrix(rot[0] * kDEG_TO_RAD, Vector(1.0f, 0.0f, 0.0f)), local);
	if(rot[2] != 0.0f)
		local = Matrix_Multiply(Build_Axis_Rotation_Matrix(rot[2] * kDEG_TO_RAD, Vector(0.0f, 0.0f, 1.0f)), local);
	local.posit = Vector(m_Offset[3 * a + 0], m_Offset[3 * a + 1], m_Offset[3 * a + 2]);

	Matrix world;
	world.right = Vector_Rotate(host, local.right);
	world.up = Vector_Rotate(host, local.up);
	world.front = Vector_Rotate(host, local.front);
	world.posit = Vector_Transform(host, local.posit);
	world.rightw = 0.0f;
	world.upw = 0.0f;
	world.frontw = 0.0f;
	world.positw = 1.0f;
	return world;
}

void Attachments::Execute(void)
{
	for(int a = 0; a < m_NumAttached; ++a)
	{
		const Handle host = m_Host[a];
		if(host == 0)
			continue;
		if(!IsAround(host))
		{
			// The tap goes with its host.
			if((m_Child[a] != 0) && IsAround(m_Child[a]))
				RemoveObject(m_Child[a]);
			m_Host[a] = 0;
			m_Child[a] = 0;
			continue;
		}

		const bool deployed = IsDeployed(host);
		const bool wanted = (m_DeployState[a] < 0) || ((m_DeployState[a] == 1) == deployed);
		const bool present = (m_Child[a] != 0) && IsAround(m_Child[a]);
		if(!wanted)
		{
			if(present)
				RemoveObject(m_Child[a]);
			m_Child[a] = 0;
			continue;
		}

		const int team = GetTeamNum(host);
		Matrix m = ChildMatrix(a);
		if(!present)
		{
			m_Child[a] = BuildObject(ChildODF(a), team, m);
			if(m_Child[a] == 0)
				continue;
		}
		const Handle child = m_Child[a];
		if(GetTeamNum(child) != team)
			SetTeamNum(child, team);
		SetPosition(child, m);
		SetLastCurrentPosition(child, m, m);
		SetVelocity(child, GetVelocity(host));

		// Fight what the host fights; a dependent tap fights nothing else.
		const Handle target = GetTarget(host);
		if(target != 0)
		{
			if((GetCurrentCommand(child) != CMD_ATTACK) || (GetCurrentWho(child) != target))
				Attack(child, target, 0);
		}
		else if(!(m_Flags[a] & A_INDEPENDENT))
		{
			if(GetCurrentCommand(child) == CMD_ATTACK)
				Stop(child, 0);
		}
		else if(((m_TurnCounter + a) % kRETARGET_TURNS) == 0)
			PickOwnTarget(a);
	}
	++m_TurnCounter;

	while((m_NumAttached > 0) && (m_Host[m_NumAttached - 1] == 0))
		--m_NumAttached;
}

// An independent tap while its host targets nothing: share the first
// sibling tap's target (AttachedCoordinateFire), or move off a target a
// sibling already fires at when another enemy is in range.
void Attachments::PickOwnTarget(int a)
{
	const Handle host = m_Host[a];
	const Handle child = m_Child[a];
	Handle mine = (GetCurrentCommand(child) == CMD_ATTACK) ? GetCurrentWho(child) : 0;
	if(mine == 0)
		mine = GetTarget(child);

	Handle sibling = 0;
	for(int b = 0; b < a; ++b)
	{
		if((m_Host[b] != host) || (m_Child[b] == 0) || !IsAround(m_Child[b]) || !(m_Flags[b] & A_INDEPENDENT))
			continue;
		sibling = (GetCurrentCommand(m_Child[b]) == CMD_ATTACK) ? GetCurrentWho(m_Child[b]) : GetTarget(m_Child[b]);
		if(sibling != 0)
			break;
	}
	if(sibling == 0)
		return;

	if(m_Flags[a] & A_COORDINATE_FIRE)
	{
		if(mine != sibling)
			Attack(child, sibling, 0);
		return;
	}
	if(mine != sibling)
		return;

	float range = kDEFAULT_TAP_RANGE;
	char file[48];
	sprintf_s(file, "%s.odf", ChildODF(a));
	if(OpenODF(file))
	{
		GetODFFloat(file, "CraftClass", "engageRange", &range, kDEFAULT_TAP_RANGE);
		CloseODF(file);
	}
	Vector pos;
	GetPosition(child, pos);
	const Handle other = EnemyNear(GetTeamNum(host), pos, range, sibling, false);
	if(other != 0)
		Attack(child, other, 0);
}


// --------------------------------------------------------------------------
// Load / save

bool Attachments::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Attachments::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Attachments::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
