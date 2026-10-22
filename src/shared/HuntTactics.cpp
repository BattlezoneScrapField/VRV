#include "HuntTactics.h"
#include "UnitDefense.h"
#include "MapUtils.h"
#include "VrvLog.h"
#include <AiCmds.h>
#include <algorithm>
#include <limits.h>
#include <math.h>
#include <string.h>
#include <set>

static Vector HuntPosition(Handle h) { Vector p(0,0,0); GetPosition(h,p); return p; }
// A hunter on a cliff wall (seen in play: Hunt Chaos scouts 48 m up a canyon
// wall, drawn by a target on the ridge): near the ground where it rises more
// than 1 in 1 (45 degrees) over kWALL_SPAN either way. Down: the way the
// ground falls there.
static const float kWALL_SPAN=8.0f, kWALL_ABOVE=8.0f, kWALL_HIGHER=20.0f;
static bool OnWall(const Vector &Pos,float &DownX,float &DownZ)
{
	if(Pos.y-TerrainFindFloor(Pos.x,Pos.z)>kWALL_ABOVE) return false; // in the air, not on the wall
	const float gx=TerrainFindFloor(Pos.x-kWALL_SPAN,Pos.z)-TerrainFindFloor(Pos.x+kWALL_SPAN,Pos.z);
	const float gz=TerrainFindFloor(Pos.x,Pos.z-kWALL_SPAN)-TerrainFindFloor(Pos.x,Pos.z+kWALL_SPAN);
	const float fall=sqrtf(gx*gx+gz*gz);
	if(fall<=2.0f*kWALL_SPAN) return false;
	DownX=gx/fall; DownZ=gz/fall;
	return true;
}
static bool HuntEnemy(int team,Handle h)
{
	return h && IsAround(h) && IsAlive2(h) && GetTeamNum(h)>0 && GetTeamNum(h)!=team && !IsTeamAllied(team,GetTeamNum(h));
}
static bool HuntClass(const char *c)
{
	return !_stricmp(c,"CLASS_WINGMAN") || !_stricmp(c,"CLASS_HOVER") || !_stricmp(c,"CLASS_ASSAULTTANK") ||
		!_stricmp(c,"CLASS_ASSAULTHOVER") || !_stricmp(c,"CLASS_WALKER") || !_stricmp(c,"CLASS_MORPHTANK") || !_stricmp(c,"CLASS_ARTILLERY");
}
static bool HuntBase(const char *c)
{
	return !_stricmp(c,"CLASS_RECYCLER") || !_stricmp(c,"CLASS_RECYCLERVEHICLE") || !_stricmp(c,"CLASS_FACTORY");
}
static bool HuntPrey(const char *c)
{
	return HuntClass(c) || !_stricmp(c,"CLASS_SCAVENGER") || !_stricmp(c,"CLASS_SCAVENGERH") ||
		!_stricmp(c,"CLASS_EXTRACTOR") || !_stricmp(c,"CLASS_SERVICE") || !_stricmp(c,"CLASS_SERVICEH") ||
		!_stricmp(c,"CLASS_CONSTRUCTIONRIG") || !_stricmp(c,"CLASS_CONSTRUCTIONRIGT") ||
		!_stricmp(c,"CLASS_TURRET") || !_stricmp(c,"CLASS_TURRETTANK");
}
bool HuntTactics::RefreshArea()
{
	float minX=GetTerrainMinX(), maxX=GetTerrainMaxX(), minZ=GetTerrainMinZ(), maxZ=GetTerrainMaxZ();
	const bool terrainValid=maxX>minX && maxZ>minZ && maxX-minX<1000000 && maxZ-minZ<1000000;
	size_t count=0; GetPathPoints("edge_path",count,NULL);
	if(count>=2 && count<=1024)
	{
		std::vector<float> points(2*count);
		if(GetPathPoints("edge_path",count,points.data()))
		{
			float left=points[0], right=points[0], bottom=points[1], top=points[1];
			bool finite=true;
			for(size_t i=0;i<count;++i)
			{
				const float x=points[2*i], z=points[2*i+1];
				if(!(fabsf(x)<1000000 && fabsf(z)<1000000)) { finite=false; break; }
				left=(std::min)(left,x); right=(std::max)(right,x);
				bottom=(std::min)(bottom,z); top=(std::max)(top,z);
			}
			if(finite && right>left && top>bottom)
			{
				if(terrainValid)
				{
					left=(std::max)(left,minX); right=(std::min)(right,maxX);
					bottom=(std::max)(bottom,minZ); top=(std::min)(top,maxZ);
				}
				if(right>left && top>bottom) { minX=left; maxX=right; minZ=bottom; maxZ=top; }
			}
		}
	}
	m_AreaValid=maxX>minX && maxZ>minZ && maxX-minX<1000000 && maxZ-minZ<1000000;
	if(!m_AreaValid) return false;
	const float margin=(std::min)(40.0f,0.1f*(std::min)(maxX-minX,maxZ-minZ));
	m_MinX=minX+margin; m_MaxX=maxX-margin; m_MinZ=minZ+margin; m_MaxZ=maxZ-margin;
	return true;
}
bool HuntTactics::Inside(const Vector &p) const
{
	return m_AreaValid && p.x>=m_MinX && p.x<=m_MaxX && p.z>=m_MinZ && p.z<=m_MaxZ;
}
bool HuntTactics::Ground(const Vector &Want,Vector &Out) const
{
	if(!m_AreaValid) return false;
	const float x=(std::max)(m_MinX,(std::min)(m_MaxX,Want.x));
	const float z=(std::max)(m_MinZ,(std::min)(m_MaxZ,Want.z));
	Out=SafeGroundNear(x,z,45.0f);
	Out.x=(std::max)(m_MinX,(std::min)(m_MaxX,Out.x));
	Out.z=(std::max)(m_MinZ,(std::min)(m_MaxZ,Out.z));
	Out.y=TerrainFindFloor(Out.x,Out.z);
	return Inside(Out) && IsFlatGround(Out.x,Out.z);
}
bool HuntTactics::ChaosGoal(Member &m,const Group &g,int Count,const Vector &From,UnitDefense &Defense,Vector &Out)
{
	// Opposite directions and three overlapping lanes keep a dispersed
	// circulation across the field instead of converging on a base.
	const int direction=((m.slot%2+g.id%2)%2)?1:-1;
	const float radius=0.35f+0.24f*((m.slot%3+g.id%3)%3);
	const float centerX=0.5f*(m_MinX+m_MaxX), centerZ=0.5f*(m_MinZ+m_MaxZ);
	for(int attempt=0;attempt<16;++attempt)
	{
		const int sector=(m.slot*16/(std::max)(Count,1)+g.id%16+direction*(m.searchStep%16)+16)%16;
		const float angle=sector*0.3926990817f;
		const Vector want(centerX+radius*0.5f*(m_MaxX-m_MinX)*cosf(angle),0,
			centerZ+radius*0.5f*(m_MaxZ-m_MinZ)*sinf(angle));
		if(Ground(want,Out) && !Defense.NearEnemyBase(g.team,Out,240.0f) && DistanceXZ(From,Out)>45.0f) return true;
		m.searchStep=(m.searchStep+1)%16;
	}
	return Ground(Vector(centerX,0,centerZ),Out) && !Defense.NearEnemyBase(g.team,Out,240.0f);
}
bool HuntTactics::HasJob(Handle h) const
{
	for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].h==h) return true;
	return false;
}
int HuntTactics::Cohort(Handle h) const
{
	for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].h==h) return m_Members[i].group;
	return 0;
}
void HuntTactics::Cancel(Handle h)
{
	m_Members.erase(std::remove_if(m_Members.begin(),m_Members.end(),[h](const Member&m){return m.h==h;}),m_Members.end());
}
bool HuntTactics::Owns(Handle h,int Cmd,Handle Who) const
{
	for(size_t i=0;i<m_Members.size();++i)
	{
		const Member &m=m_Members[i]; if(m.h!=h) continue;
		if(Cmd==CMD_NONE || Cmd==CMD_DONE) return true;
		if(Cmd==CMD_HUNT && (m.lastCmd==-1 || m_CurrentTurn<=m.graceTurn)) return true;
		if(Cmd==CMD_GO && m.lastCmd==CMD_GO)
		{ const Vector p=GetCurrentCommandWhere(h); return DistanceXZ(p,m.goal)<12.0f; }
		if(Cmd==CMD_ATTACK && m.lastCmd==CMD_ATTACK) return Who==m.lastWho;
		return m.repairSpot && ((Cmd==CMD_GET_REPAIR)||(Cmd==CMD_GET_RELOAD));
	}
	return false;
}
bool HuntTactics::Restore(Handle h)
{
	if(!RefreshArea()) return false;
	for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].h==h)
	{
		Member &m=m_Members[i];
		if(m.lastCmd==CMD_ATTACK && IsAround(m.lastWho) && Inside(HuntPosition(m.lastWho))) Attack(h,m.lastWho,0);
		else { m.lastCmd=-1; Move(m,m.goal,m_CurrentTurn); }
		return true;
	}
	return false;
}
void HuntTactics::Collect(std::vector<Target> &Targets) const
{
	Targets.clear(); size_t count=0; GetAllGameObjectHandles(count,NULL);
	std::vector<Handle> objects(count);
	if(!count || !GetAllGameObjectHandles(count,objects.data())) return;
	for(size_t i=0;i<count;++i)
	{
		const Handle h=objects[i]; if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h)<=0) continue;
		char c[64]=""; GetObjInfo(h,Get_GOClass,c);
		if(!HuntPrey(c) && !HuntBase(c)) continue;
		Target t; t.h=h; t.team=GetTeamNum(h); t.base=HuntBase(c)?1:0; t.claims=0; t.pos=HuntPosition(h);
		for(size_t m=0;m<m_Members.size();++m) if(m_Members[m].target==h) ++t.claims;
		Targets.push_back(t);
	}
}
Handle HuntTactics::Pick(int Team,const Vector &From,const std::vector<Target>&Targets,bool Bases,int MaxClaims,UnitDefense &Defense,float MaxRange,Handle Avoid) const
{
	Handle best=0; float score=1.0e30f;
	for(size_t i=0;i<Targets.size();++i)
	{
		const Target &t=Targets[i];
		if(Avoid && t.h==Avoid) continue;
		if(!Inside(t.pos) || (MaxRange>0 && DistanceXZ(From,t.pos)>MaxRange)) continue;
		if(t.team==Team || IsTeamAllied(Team,t.team) || (t.base!=0)!=Bases || (MaxClaims>0 && t.claims>=MaxClaims)) continue;
		// Field prey first; units still inside their base are part of the assault phase.
		if(!Bases && Defense.NearEnemyBase(Team,t.pos,240.0f)) continue;
		const float value=DistanceXZ(From,t.pos)+180.0f*t.claims;
		if(value<score) { score=value; best=t.h; }
	}
	return best;
}
int HuntTactics::Start(int Team,const std::vector<Handle>&Units,int mode,int Turn,int TPS,UnitDefense &Defense,int RepairPercent)
{
	if(Team<=0 || Team>=MAX_TEAMS || mode<CHAOS || mode>ADAPTIVE || m_NextID==INT_MAX) return 0;
	if(!RefreshArea()) return 0;
	std::vector<Handle> selected;
	for(size_t i=0;i<Units.size();++i)
	{
		const Handle h=Units[i];
		if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h)!=Team || IsPlayer(h)) continue;
		char c[64]=""; GetObjInfo(h,Get_GOClass,c);
		if(HuntClass(c) && std::find(selected.begin(),selected.end(),h)==selected.end()) selected.push_back(h);
	}
	if(selected.empty()) return 0;
	Group g; g.id=m_NextID++; g.team=Team; g.mode=mode;
	for(size_t i=0;i<selected.size();++i)
	{
		Cancel(selected[i]); Defense.Cancel(selected[i]); Member m; m.h=selected[i]; m.group=g.id; m.slot=(int)i;
		m.progress=HuntPosition(m.h); m.goal=m.progress; m.progressTurn=Turn; m.orderTurn=Turn;
		m.graceTurn=Turn+2*((TPS>0)?TPS:10);
		m.speed=CraftSpeed(m.h); if(m.speed<=0) m.speed=24;
		char c[64]=""; GetObjInfo(m.h,Get_GOClass,c); m.heavy=IsHeavyCraft(c,m.speed)?1:0;
		m.role=m.heavy?0:((m.speed>=30 && (i%4)==0)?1:2);
		g.anchor.x+=m.progress.x; g.anchor.z+=m.progress.z;
		m_Members.push_back(m);
	}
	g.anchor.x/=(float)selected.size(); g.anchor.z/=(float)selected.size(); g.anchor.y=TerrainFindFloor(g.anchor.x,g.anchor.z);
	m_Groups.push_back(g); Execute(Turn,TPS,Defense,RepairPercent,true);
	VrvLog("Hunt: team %d cohort %d mode %d accepts all %d craft",Team,g.id,mode,(int)selected.size());
	return (int)selected.size();
}
void HuntTactics::Move(Member &m,const Vector &Wanted,int Turn)
{
	Vector point(0,0,0);
	if(!Ground(Wanted,point)) return;
	const int cmd=GetCurrentCommand(m.h);
	if(cmd==CMD_GO && m.lastCmd==CMD_GO && DistanceXZ(point,m.goal)<18.0f) return;
	Goto(m.h,point,0); m.lastCmd=CMD_GO; m.lastWho=0; m.goal=point; m.orderTurn=Turn;
}
void HuntTactics::Fire(Member &m,Handle target,int Turn)
{
	const bool changed=m.lastCmd!=CMD_ATTACK || m.lastWho!=target;
	if(GetCurrentCommand(m.h)!=CMD_ATTACK || GetCurrentWho(m.h)!=target) Attack(m.h,target,0);
	m.target=target; m.lastCmd=CMD_ATTACK; m.lastWho=target; m.orderTurn=Turn;
	if(changed) { m.progress=HuntPosition(m.h); m.progressTurn=Turn; m.damageTurn=Turn; m.targetHealth=GetHealth(target); m.stalls=0; }
}
bool HuntTactics::Resupply(Member &m,int Team,int Turn,int TPS,UnitDefense &Defense,int RepairPercent)
{
	const bool ammo=GetMaxAmmo(m.h)>0;
	const bool needHealth=RepairPercent>0 && GetHealth(m.h)<RepairPercent/100.0f;
	const bool needAmmo=ammo && GetAmmo(m.h)<=0.08f;
	if(m.repairSpot)
	{
		const bool ready=(!RepairPercent || GetHealth(m.h)>=0.9f) && (!ammo || GetAmmo(m.h)>=0.85f);
		if(ready || !IsAround(m.repairSpot) || !Inside(HuntPosition(m.repairSpot)) || (m.repairDepot!=2 && Turn-m.repairTurn>60*TPS))
		{ m.repairSpot=0; m.repairRetry=ready?0:Turn+20*TPS; m.lastCmd=-1; return false; }
		// Sent home for want of a pod or bay: look again now and then and take
		// the first one there is (Auto pods builds them at the recycler), or
		// the craft would wait at home for good.
		if(m.repairDepot==2 && Turn>=m.repairRetry)
		{
			bool depot=false;
			const bool wantHealth=RepairPercent>0 && GetHealth(m.h)<0.9f, wantAmmo=ammo && GetAmmo(m.h)<0.85f;
			const Handle spot=Defense.RepairSpot(Team,HuntPosition(m.h),750.0f,depot,wantHealth || !wantAmmo,wantAmmo);
			if(spot && spot!=m.repairSpot && Inside(HuntPosition(spot)))
			{
				m.repairSpot=spot; m.repairTurn=Turn; m.repairDepot=depot?1:0;
				UnitDefense::SendForRepair(m.h,spot,depot); m.lastCmd=GetCurrentCommand(m.h); m.lastWho=GetCurrentWho(m.h); m.goal=GetCurrentCommandWhere(m.h);
				return true;
			}
			m.repairRetry=Turn+20*TPS;
		}
		if(m.repairDepot && DistanceXZ(HuntPosition(m.h),HuntPosition(m.repairSpot))>45.0f)
			Move(m,HuntPosition(m.repairSpot),Turn);
		return true;
	}
	if((needHealth || needAmmo) && Turn>=m.repairRetry)
	{
		bool depot=false; const Handle spot=Defense.RepairSpot(Team,HuntPosition(m.h),750.0f,depot,needHealth,needAmmo);
		if(spot && Inside(HuntPosition(spot)))
		{
			m.repairSpot=spot; m.repairTurn=Turn; m.repairDepot=depot?1:0;
			UnitDefense::SendForRepair(m.h,spot,depot); m.lastCmd=GetCurrentCommand(m.h); m.lastWho=GetCurrentWho(m.h); m.goal=GetCurrentCommandWhere(m.h);
			return true;
		}
		m.repairRetry=Turn+20*TPS;
		Handle home=GetObjectByTeamSlot(Team,DLL_TEAM_SLOT_RECYCLER);
		if(!home) home=GetObjectByTeamSlot(Team,DLL_TEAM_SLOT_FACTORY);
		if(home && IsAround(home) && Inside(HuntPosition(home)))
		{ m.repairSpot=home; m.repairTurn=Turn; m.repairDepot=2; Move(m,HuntPosition(home),Turn); return true; }
	}
	return false;
}
void HuntTactics::Execute(int Turn,int TPS,UnitDefense &Defense,int RepairPercent,bool Force)
{
	if(TPS<=0) TPS=10;
	m_CurrentTurn=Turn;
	if(!Force && Turn<m_NextTurn) return;
	if(!RefreshArea()) return;
	m_NextTurn=Turn+TPS;
	// Remove only the craft receiving a new player order, never its entire cohort.
	m_Members.erase(std::remove_if(m_Members.begin(),m_Members.end(),[this](const Member&m){
		if(!IsAround(m.h) || !IsAlive2(m.h) || IsPlayer(m.h)) return true;
		for(size_t g=0;g<m_Groups.size();++g) if(m_Groups[g].id==m.group)
			return GetTeamNum(m.h)!=m_Groups[g].team || (m.lastCmd!=-1 && !Owns(m.h,GetCurrentCommand(m.h),GetCurrentWho(m.h)));
		return true;
	}),m_Members.end());
	std::vector<Target> targets; Collect(targets);
	for(size_t gi=0;gi<m_Groups.size();++gi)
	{
		Group &g=m_Groups[gi]; int count=0; float speed=40;
		for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].group==g.id) { ++count; speed=(std::min)(speed,m_Members[i].speed); }
		if(!count) continue;
		Vector boundedAnchor(0,0,0);
		if(Ground(g.anchor,boundedAnchor)) g.anchor=boundedAnchor;
		if(g.mode==CHAOS) g.target=0;
		else
		{
			Handle field=Pick(g.team,g.anchor,targets,false,0,Defense);
			if(!HuntEnemy(g.team,g.target) || !Inside(HuntPosition(g.target)) || (field && Defense.NearEnemyBase(g.team,HuntPosition(g.target),240.0f))) g.target=field;
			if(!g.target) g.target=Pick(g.team,g.anchor,targets,true,0,Defense);
		}
		// A group explores one shared map sector; Chaos explores per unit.
		const int sector=(g.id+(Turn/(15*TPS)))%25;
		Vector search(m_MinX+(m_MaxX-m_MinX)*(0.1f+0.2f*(sector%5)),0,
			m_MinZ+(m_MaxZ-m_MinZ)*(0.1f+0.2f*(sector/5)));
		const Vector enemy=g.target?HuntPosition(g.target):search;
		float dx=enemy.x-g.anchor.x,dz=enemy.z-g.anchor.z; const float distance=sqrtf(dx*dx+dz*dz);
		if(distance>1) { dx/=distance; dz/=distance; } else { dx=0; dz=1; }
		const float dt=(g.turn<0)?0.0f:(float)(Turn-g.turn)/TPS; g.turn=Turn;
		Vector center(0,0,0);
		for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].group==g.id) { const Vector p=HuntPosition(m_Members[i].h); center.x+=p.x/count; center.z+=p.z/count; }
		const float lead=DistanceXZ(center,g.anchor);
		const float advance=(lead<180.0f)?(std::min)((std::max)(distance-(g.target?160.0f:0.0f),0.0f),speed*0.8f*dt):0;
		g.anchor.x+=dx*advance; g.anchor.z+=dz*advance; g.anchor.y=TerrainFindFloor(g.anchor.x,g.anchor.z);
		const int lanes=(std::max)(2,(int)ceilf(sqrtf((float)count)));
		const float spacing=(std::min)(32.0f,600.0f/lanes);
		int rank=0;
		for(size_t i=0;i<m_Members.size();++i)
		{
			Member &m=m_Members[i]; if(m.group!=g.id) continue;
			const int place=rank++; const Vector pos=HuntPosition(m.h);
			const Handle previous=m.target;
			if(DistanceXZ(pos,m.progress)>12.0f) { m.progress=pos; m.progressTurn=Turn; m.stalls=0; }
			if(!Inside(pos))
			{
				m.target=0; m.flankUntil=0; Move(m,pos,Turn); continue;
			}
			// Off a cliff wall first: down the way the ground falls, and the
			// target that drew it up is left alone while it stands above.
			float downX=0,downZ=0;
			if(OnWall(pos,downX,downZ))
			{
				if(m.target && m.target!=m.avoid)
					VrvLog("Hunt: team %d unit %d on a cliff wall at (%.0f, %.0f, %.0f): leaves target %d, goes down",g.team,m.h,pos.x,pos.y,pos.z,m.target);
				if(m.target) m.avoid=m.target;
				m.target=0; m.flankUntil=0; m.lastCmd=-1;
				Move(m,Vector(pos.x+downX*40.0f,0,pos.z+downZ*40.0f),Turn); continue;
			}
			if(m.avoid && (!IsAround(m.avoid) || !IsAlive2(m.avoid) ||
				TerrainFindFloor(HuntPosition(m.avoid).x,HuntPosition(m.avoid).z)-TerrainFindFloor(pos.x,pos.z)<kWALL_HIGHER)) m.avoid=0;
			if(Resupply(m,g.team,Turn,TPS,Defense,RepairPercent)) continue;
			Handle target=g.target;
			if(g.mode==CHAOS)
			{
				if(!HuntEnemy(g.team,m.target) || !Inside(HuntPosition(m.target)) || Defense.NearEnemyBase(g.team,HuntPosition(m.target),240.0f) || DistanceXZ(pos,HuntPosition(m.target))>450.0f) m.target=0;
				if(m.target==m.avoid) m.target=0;
				if(!m.target) m.target=Pick(g.team,pos,targets,false,2,Defense,350.0f,m.avoid);
				target=m.target;
			}
			// Answer an immediate field threat without pausing unrelated cohorts.
			float close=150.0f; Handle danger=0;
			for(size_t t=0;t<targets.size();++t)
				if(!targets[t].base && targets[t].h!=m.avoid && HuntEnemy(g.team,targets[t].h) && Inside(targets[t].pos) &&
					(g.mode!=CHAOS || !Defense.NearEnemyBase(g.team,targets[t].pos,240.0f)))
				{ const float d=DistanceXZ(pos,targets[t].pos); if(d<close) { close=d; danger=targets[t].h; } }
			if(danger) target=danger;
			if(target && target==m.avoid) target=0;
			for(size_t t=0;t<targets.size();++t)
			{
				if(target!=previous && targets[t].h==target) ++targets[t].claims;
				if(target!=previous && targets[t].h==previous && targets[t].claims>0) --targets[t].claims;
			}
			Vector goal=pos;
			if(target && !Inside(HuntPosition(target))) target=0;
			if(target)
			{
				m.target=target;
				const Vector at=HuntPosition(target); const float range=m.heavy?160.0f:190.0f;
				if(DistanceXZ(pos,at)<=range || danger)
				{
					if(m.flankUntil>Turn && m.lastCmd==CMD_GO && DistanceXZ(pos,m.goal)>10.0f) continue;
					m.flankUntil=0; Vector flank(0,0,0);
					const float health=GetHealth(target);
					if(m.lastWho!=target || health<m.targetHealth-0.001f) m.damageTurn=Turn;
					m.targetHealth=health;
					// Native Attack can stand behind terrain or outside actual weapon
					// reach. Lack of both movement and damage triggers a fresh approach.
					if(m.lastCmd==CMD_ATTACK && Turn-m.progressTurn>6*TPS && Turn-m.damageTurn>6*TPS)
					{
						const float side=((m.slot+m.stalls++)&1)?-1.0f:1.0f;
						Move(m,Vector(pos.x-dz*side*55+dx*35,0,pos.z+dx*side*55+dz*35),Turn);
						m.progressTurn=Turn; m.flankUntil=Turn+3*TPS; continue;
					}
					if(Defense.UnblockLineOfFire(m.h,target,flank))
					{ Move(m,flank,Turn); m.flankUntil=Turn+2*TPS; continue; }
					Fire(m,target,Turn); continue;
				}
				if(g.mode==CHAOS) goal=at;
				else
				{
					float side=((float)(place%lanes)-0.5f*(lanes-1))*spacing;
					float back=(float)(place/lanes)*spacing;
					if(g.mode==ADAPTIVE)
					{
						if(m.role==1) { side=((place&1)?-1.0f:1.0f)*45.0f; back=-130.0f; }
						else if(m.role==2) side=((place&1)?-1.0f:1.0f)*(90.0f+18.0f*(place%4));
						else { side*=0.5f; back+=45.0f; }
					}
					const Vector anchor=(distance<350.0f)?Vector(at.x-dx*110.0f,at.y,at.z-dz*110.0f):g.anchor;
					if(distance<350.0f) back=(std::min)(back,90.0f);
					goal=Vector(anchor.x-dz*side-dx*back,0,anchor.z+dx*side-dz*back);
					// A reached staging point is not permission to remain idle out of battle.
					if(DistanceXZ(pos,goal)<25.0f) goal=Vector(at.x-dz*side*0.4f-dx*80.0f,0,at.z+dx*side*0.4f-dz*80.0f);
				}
			}
			else
			{
				if(g.mode==CHAOS)
				{
					if(!ChaosGoal(m,g,count,pos,Defense,goal)) continue;
				}
				else
				{
					float side=((float)(place%lanes)-0.5f*(lanes-1))*spacing, back=(float)(place/lanes)*spacing;
					if(g.mode==ADAPTIVE && m.role==1) back=-130.0f;
					else if(g.mode==ADAPTIVE && m.role==2) side+=((place&1)?-90.0f:90.0f);
					goal=Vector(g.anchor.x-dz*side-dx*back,0,g.anchor.z+dx*side-dz*back);
				}
			}
			if(Turn-m.progressTurn>6*TPS && DistanceXZ(pos,goal)>35.0f)
			{
				++m.stalls; m.progressTurn=Turn;
				const float sign=((m.slot+m.stalls)&1)?-1.0f:1.0f;
				goal=Vector(pos.x-dz*sign*55.0f+dx*35.0f,0,pos.z+dx*sign*55.0f+dz*35.0f);
				m.lastCmd=-1; if(m.stalls>=3) { m.target=0; ++m.searchStep; }
			}
			Move(m,goal,Turn);
		}
	}
	m_Groups.erase(std::remove_if(m_Groups.begin(),m_Groups.end(),[this](const Group&g){
		for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].group==g.id) return false; return true;
	}),m_Groups.end());
}

static bool HuntVector(bool load,Vector &v)
{
	float xyz[3]={v.x,v.y,v.z};
	const bool ok=load?Read(xyz,3):Write(xyz,3);
	if(load && ok) { v=Vector(xyz[0],xyz[1],xyz[2]); return fabsf(v.x)<1000000 && fabsf(v.y)<1000000 && fabsf(v.z)<1000000; }
	return ok;
}
bool HuntTactics::Transfer(bool load)
{
	int header[5]={0x31544748,(int)m_Groups.size(),(int)m_Members.size(),m_NextID,m_NextTurn};
	if(!(load?Read(header,5):Write(header,5))) return false;
	if(header[0]!=0x31544748 || header[1]<0 || header[1]>1000000 || header[2]<0 || header[2]>1000000 || header[3]<1) return false;
	if(load) { m_Groups.resize(header[1]); m_Members.resize(header[2]); m_NextID=header[3]; m_NextTurn=header[4]; }
	std::set<int> groupIDs;
	for(size_t i=0;i<m_Groups.size();++i)
	{
		Group &g=m_Groups[i]; int data[5]={g.id,g.team,g.mode,g.turn,g.target};
		if(!(load?Read(data,5):Write(data,5)) || !HuntVector(load,g.anchor)) return false;
		if(load) { g.id=data[0]; g.team=data[1]; g.mode=data[2]; g.turn=data[3]; g.target=data[4]; }
		if(g.id<1 || g.id>=m_NextID || !groupIDs.insert(g.id).second || g.team<1 || g.team>=MAX_TEAMS || g.mode<CHAOS || g.mode>ADAPTIVE) return false;
	}
	std::set<Handle> members;
	for(size_t i=0;i<m_Members.size();++i)
	{
		Member &m=m_Members[i]; int data[20]={m.h,m.target,m.lastWho,m.repairSpot,m.group,m.slot,m.lastCmd,m.orderTurn,
			m.progressTurn,m.stalls,m.searchStep,m.repairTurn,m.repairRetry,m.repairDepot,m.heavy,m.graceTurn,m.flankUntil,m.role,m.damageTurn,m.avoid};
		if(!(load?Read(data,20):Write(data,20)) || !HuntVector(load,m.goal) || !HuntVector(load,m.progress)) return false;
		if(!(load?Read(&m.speed,1):Write(&m.speed,1))) return false;
		if(!(load?Read(&m.targetHealth,1):Write(&m.targetHealth,1))) return false;
		if(load) { m.h=data[0]; m.target=data[1]; m.lastWho=data[2]; m.repairSpot=data[3]; m.group=data[4]; m.slot=data[5]; m.lastCmd=data[6];
			m.orderTurn=data[7]; m.progressTurn=data[8]; m.stalls=data[9]; m.searchStep=data[10]; m.repairTurn=data[11]; m.repairRetry=data[12]; m.repairDepot=data[13]; m.heavy=data[14]; m.graceTurn=data[15]; m.flankUntil=data[16]; m.role=data[17]; m.damageTurn=data[18]; m.avoid=data[19]; }
		bool group=false; for(size_t g=0;g<m_Groups.size();++g) if(m_Groups[g].id==m.group) group=true;
		if(!m.h || !members.insert(m.h).second || !group || m.slot<0 || m.slot>1000000 || m.searchStep<0 || m.searchStep>10000000 ||
			!(m.speed>0 && m.speed<=1000) || !(m.targetHealth>=0 && m.targetHealth<=1) || m.repairDepot<0 || m.repairDepot>2 || m.heavy<0 || m.heavy>1 || m.role<0 || m.role>2) return false;
	}
	return true;
}
void HuntTactics::PostLoad()
{
	for(size_t i=0;i<m_Groups.size();++i) ConvertHandles(&m_Groups[i].target,1);
	for(size_t i=0;i<m_Members.size();++i)
	{ Member &m=m_Members[i]; ConvertHandles(&m.h,1); ConvertHandles(&m.target,1); ConvertHandles(&m.lastWho,1); ConvertHandles(&m.repairSpot,1); ConvertHandles(&m.avoid,1); }
}
