#include "HuntTactics.h"
#include "WorldObjectIndex.h"
#include "HostPolicy.h"
#include "UnitDefense.h"
#include "HealAll.h"
#include "MapUtils.h"
#include "VrvLog.h"
#include "MotionTrace.h"
#include "TerrainEscape.h"
#include <AiCmds.h>
#include <algorithm>
#include <cmath>
#include <limits.h>
#include <math.h>
#include <string.h>
#include <set>

static Vector HuntPosition(Handle h) { Vector p(0,0,0); GetPosition(h,p); return p; }
static void TraceHuntOrder(Handle h,int turn,vrv::motion::Order kind,Handle who,const Vector& goal)
{
	if(!vrv::motion::trace.Enabled()) return;
	const Vector previous=GetCurrentCommandWhere(h);
	vrv::motion::trace.Issued(h,turn,kind,GetCurrentCommand(h),GetCurrentWho(h),who,
		{previous.x,previous.y,previous.z},{goal.x,goal.y,goal.z});
}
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
	// A craft at the foot of a wall is already on the floor. Sending it
	// backwards there made Group alternate between approach and recovery.
	const float floor=TerrainFindFloor(Pos.x,Pos.z);
	const float low=(std::min)((std::min)(TerrainFindFloor(Pos.x-kWALL_SPAN,Pos.z),TerrainFindFloor(Pos.x+kWALL_SPAN,Pos.z)),
		(std::min)(TerrainFindFloor(Pos.x,Pos.z-kWALL_SPAN),TerrainFindFloor(Pos.x,Pos.z+kWALL_SPAN)));
	if(floor-low<4.0f) return false;
	DownX=gx/fall; DownZ=gz/fall;
	return true;
}
// Flat endpoints can sit on opposite sides of a canyon wall. Sample the
// local leg as well; formation steering uses a 128 m local lookahead.
static bool HuntLeg(const Vector &From,const Vector &To,Vector* Obstruction=nullptr)
{
	const float distance=DistanceXZ(From,To);
	if(!std::isfinite(distance) || distance>2048.0f) return false;
	const int samples=(std::max)(1,(int)ceilf(distance/8.0f));
	float previous=TerrainFindFloor(From.x,From.z);
	if(!std::isfinite(previous)) return false;
	for(int step=1;step<=samples;++step) {
		const float t=(float)step/samples;
		const float height=TerrainFindFloor(From.x+(To.x-From.x)*t,From.z+(To.z-From.z)*t);
		if(!std::isfinite(height) || fabsf(height-previous)>distance/samples+2.0f) {
			if(Obstruction) *Obstruction=Vector(From.x+(To.x-From.x)*t,height,From.z+(To.z-From.z)*t);
			return false;
		}
		previous=height;
	}
	return true;
}
static bool HuntFloorPrey(const Vector &From,const Vector &To)
{
	return TerrainFindFloor(To.x,To.z)-TerrainFindFloor(From.x,From.z)<=kWALL_HIGHER || HuntLeg(From,To);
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
bool HuntTactics::FormationGoal(const Vector &From,const Vector &Wanted,int Cohort,Vector &Out) const
{
	const float distance=DistanceXZ(From,Wanted);
	if(!std::isfinite(distance)) return false;
	const float dx=distance>1?(Wanted.x-From.x)/distance:0;
	const float dz=distance>1?(Wanted.z-From.z)/distance:1;
	const float length=(std::min)(128.0f,distance);
	const bool grounded=Ground(Vector(From.x+dx*length,0,From.z+dz*length),Out);
	Vector obstruction=Out;
	const bool direct=HuntLeg(From,Out,&obstruction);
	if(grounded && direct) return true;
	const float bias=(Cohort&1)?1.0f:-1.0f;
	// Follow the obstacle's contour in one cohort-wide direction instead of
	// greedily steering back toward the blocked line on each following tick.
	const float nx=TerrainFindFloor(obstruction.x+8,obstruction.z)-TerrainFindFloor(obstruction.x-8,obstruction.z);
	const float nz=TerrainFindFloor(obstruction.x,obstruction.z+8)-TerrainFindFloor(obstruction.x,obstruction.z-8);
	const float normal=sqrtf(nx*nx+nz*nz);
	if(normal>8.0f) for(float scale:{1.0f,0.5f,0.25f}) {
		const float reach=(std::max)(32.0f,length)*scale;
		Vector candidate;
		if(Ground(Vector(From.x-bias*nz*reach/normal,0,From.z+bias*nx*reach/normal),candidate) &&
			DistanceXZ(From,candidate)>=2.0f && HuntLeg(From,candidate)) {Out=candidate;return true;}
	}
	const float angles[]={0,0.52359878f,-0.52359878f,1.04719755f,-1.04719755f,1.57079633f,-1.57079633f};
	float best=1.0e30f;
	for(float scale:{1.0f,0.5f,0.25f}) for(float angle:angles) {
		const float reach=(std::max)(32.0f,length)*scale;
		const float c=cosf(angle*bias),s=sinf(angle*bias);
		Vector candidate;
		if(!Ground(Vector(From.x+(dx*c-dz*s)*reach,0,From.z+(dz*c+dx*s)*reach),candidate) ||
			DistanceXZ(From,candidate)<2.0f || !HuntLeg(From,candidate)) continue;
		const float score=DistanceXZ(candidate,Wanted)+0.15f*DistanceXZ(From,candidate);
		if(score<best) {best=score;Out=candidate;}
	}
	return best<1.0e30f;
}
bool HuntTactics::ChaosGoal(Member &m,const Group &g,int Count,const Vector &From,UnitDefense &Defense,Vector &Out)
{
	// Opposite directions and three overlapping lanes keep a dispersed
	// circulation across the field instead of converging on a base.
	const int direction=((m.slot%2+g.id%2)%2)?1:-1;
	const float centerX=0.5f*(m_MinX+m_MaxX), centerZ=0.5f*(m_MinZ+m_MaxZ);
	const float homeRadius=(std::min)(300.0f,0.2f*(std::min)(m_MaxX-m_MinX,m_MaxZ-m_MinZ));
	const Handle homes[]={GetObjectByTeamSlot(g.team,DLL_TEAM_SLOT_RECYCLER),
		GetObjectByTeamSlot(g.team,DLL_TEAM_SLOT_FACTORY)};
	const auto field=[&](const Vector& point) {
		if(Defense.NearEnemyBase(g.team,point,240.0f)) return false;
		for(Handle home:homes) if(home && IsAround(home) && DistanceXZ(point,HuntPosition(home))<homeRadius) return false;
		return true;
	};
	// Explore other lanes as well if an entire inner circuit lies inside
	// our base. Combat interception and resupply have their own branches.
	for(int attempt=0;attempt<48;++attempt)
	{
		const float radius=0.35f+0.24f*((m.slot%3+g.id%3+attempt/16)%3);
		const int sector=(m.slot*16/(std::max)(Count,1)+g.id%16+direction*(m.searchStep%16)+16)%16;
		const float angle=sector*0.3926990817f;
		const Vector want(centerX+radius*0.5f*(m_MaxX-m_MinX)*cosf(angle),0,
			centerZ+radius*0.5f*(m_MaxZ-m_MinZ)*sinf(angle));
		if(Ground(want,Out) && field(Out) && DistanceXZ(From,Out)>45.0f) return true;
		m.searchStep=(m.searchStep+1)%16;
	}
	return Ground(Vector(centerX,0,centerZ),Out) && field(Out);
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
		if(Cmd==CMD_STOP && m.lastCmd==CMD_STOP) return true;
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
		if(m.lastCmd==CMD_ATTACK && IsAround(m.lastWho) && Inside(HuntPosition(m.lastWho))) {
			if(vrv::motion::trace.Enabled()) TraceHuntOrder(h,m_CurrentTurn,vrv::motion::Order::Restore,m.lastWho,HuntPosition(m.lastWho));Attack(h,m.lastWho,0);
		}
		else { m.lastCmd=-1; Move(m,m.goal,m_CurrentTurn); }
		return true;
	}
	return false;
}
// Prey at an equal distance are ranked by synchronized state, never by a
// local handle or enumeration order. Kind and health separate overlapping
// craft; indistinguishable keys cannot name a new target on every peer.
static bool TargetKeyLess(const Vector &a,int aTeam,int aBase,const char *aClass,float aHealth,
	const Vector &b,int bTeam,int bBase,const char *bClass,float bHealth)
{
	if(aTeam!=bTeam) return aTeam<bTeam;
	if(aBase!=bBase) return aBase<bBase;
	if(a.x!=b.x) return a.x<b.x;
	if(a.z!=b.z) return a.z<b.z;
	if(a.y!=b.y) return a.y<b.y;
	const int kind=strcmp(aClass,bClass);
	return kind!=0 ? kind<0 : aHealth<bHealth;
}
void HuntTactics::Collect(std::vector<Target> &Targets,bool Buildings) const
{
	Targets.clear();
	std::vector<Handle> objects;
	if(!vrv::worldindex::CopyHandles(objects, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return;
	const size_t count = objects.size();
	for(size_t i=0;i<count;++i)
	{
		const Handle h=objects[i]; if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h)<=0) continue;
		char c[64]=""; GetObjInfo(h,Get_GOClass,c);
		if(!HuntPrey(c) && !HuntBase(c) && !(Buildings && IsBuilding(h))) continue;
		Target t={}; t.h=h; t.team=GetTeamNum(h); t.base=HuntBase(c)?1:0; t.pos=HuntPosition(h);
		t.building=Buildings && IsBuilding(h);
		if(!std::isfinite(t.pos.x) || !std::isfinite(t.pos.y) || !std::isfinite(t.pos.z)) continue;
		strcpy_s(t.cls,c); const float health=GetHealth(h); t.health=std::isfinite(health)?health:0.0f;
		for(size_t m=0;m<m_Members.size();++m) if(m_Members[m].target==h) ++t.claims;
		Targets.push_back(t);
	}
	const auto before=[](const Target &a,const Target &b){
		return TargetKeyLess(a.pos,a.team,a.base,a.cls,a.health,b.pos,b.team,b.base,b.cls,b.health); };
	std::sort(Targets.begin(),Targets.end(),before);
	for(size_t i=0;i<Targets.size();++i)
		Targets[i].unique=(i==0 || before(Targets[i-1],Targets[i])) &&
			(i+1==Targets.size() || before(Targets[i],Targets[i+1]));
}
Handle HuntTactics::Pick(int Team,const Vector &From,const std::vector<Target>&Targets,bool Bases,int MaxClaims,UnitDefense &Defense,float MaxRange,Handle Avoid,bool Formation) const
{
	Handle best=0; float score=1.0e30f;
	for(size_t i=0;i<Targets.size();++i)
	{
		const Target &t=Targets[i];
		if(!t.unique) continue; // Retain existing valid targets; defer new ambiguous identities.
		if(Avoid && t.h==Avoid) continue;
		if(!Inside(t.pos) || (MaxRange>0 && DistanceXZ(From,t.pos)>MaxRange)) continue;
		if(Formation && !HuntFloorPrey(From,t.pos)) continue;
		if(t.team==Team || IsTeamAllied(Team,t.team) || (t.base!=0)!=Bases || (MaxClaims>0 && t.claims>=MaxClaims)) continue;
		// Field prey first; units still inside their base are part of the assault phase.
		if(!Bases && Defense.NearEnemyBase(Team,t.pos,240.0f)) continue;
		const float value=DistanceXZ(From,t.pos)+180.0f*t.claims;
		// Collect already orders equal scores by the complete canonical key.
		if(value<score) { score=value; best=t.h; }
	}
	return best;
}
// A seat in a new cohort, taken from the craft's own synchronized state.
struct HuntSeat
{
	Handle h; char cls[64];
	float x,y,z, fx,fz, speed,health,ammo;
	int heavy;
};
static float SeatNumber(float v) { return (v==v && v<1.0e9f && v>-1.0e9f) ? v : 0.0f; }
// Every peer seats the same cohort the same way. The order an enumeration hands
// the craft over is peer-local, so it may not choose a seat: two clients that
// list the same fighters differently used to give them different sectors, flank
// sides and Adaptive roles. Class, place, heading and condition are synchronized
// world state and settle every realistic pair. Remaining ties are craft identical
// in all of it, i.e. coincident twins; they share one seat so both peers give
// them the same orders. No peer-local value (handle, world slot, enumeration
// index) and no unproven cross-peer identity may break a tie, because a
// different winner there puts two different objects on two paths.
static bool HuntSeatBefore(const HuntSeat &a,const HuntSeat &b)
{
	const int c=strcmp(a.cls,b.cls);
	if(c!=0) return c<0;
	if(a.x!=b.x) return a.x<b.x;
	if(a.z!=b.z) return a.z<b.z;
	if(a.y!=b.y) return a.y<b.y;
	if(a.fx!=b.fx) return a.fx<b.fx;
	if(a.fz!=b.fz) return a.fz<b.fz;
	if(a.speed!=b.speed) return a.speed<b.speed;
	if(a.health!=b.health) return a.health<b.health;
	return a.ammo<b.ammo;
}
static bool HuntSeatSame(const HuntSeat &a,const HuntSeat &b)
{
	return !HuntSeatBefore(a,b) && !HuntSeatBefore(b,a);
}
int HuntTactics::Start(int Team,const std::vector<Handle>&Units,int mode,int Turn,int TPS,UnitDefense &Defense,int RepairPercent,const HealAll *Medics)
{
	vrv::motion::Scope timing(vrv::motion::Phase::HuntStart,vrv::motion::trace.Enabled()?GetCurWorld():-1,Turn);
	if(vrv::motion::trace.Enabled()) vrv::motion::trace.Request(vrv::motion::RequestStage::HuntStart,GetCurWorld(),Turn,
		Team,6,static_cast<int>(Units.size()),mode,Units.empty()?0:Units[0]);
	if(Team<=0 || Team>=MAX_TEAMS || mode<CHAOS || mode>DESTROY || m_NextID==INT_MAX) return 0;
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
	// Seat order: class, then place and heading on the field, then the craft's
	// own numbers. Nothing here is a caller's array index or a local handle.
	std::vector<HuntSeat> seats(selected.size());
	for(size_t i=0;i<selected.size();++i)
	{
		HuntSeat &s=seats[i]; s.h=selected[i];
		char c[64]=""; GetObjInfo(s.h,Get_GOClass,c); strcpy_s(s.cls,c);
		Vector p(0,0,0); GetPosition(s.h,p);
		s.x=SeatNumber(p.x); s.y=SeatNumber(p.y); s.z=SeatNumber(p.z);
		Vector front(0,0,1); GetFront(s.h,front);
		s.fx=SeatNumber(front.x); s.fz=SeatNumber(front.z);
		s.speed=CraftSpeed(s.h); if(s.speed<=0) s.speed=24;
		s.health=SeatNumber(GetHealth(s.h)); s.ammo=SeatNumber(GetAmmo(s.h));
		s.heavy=IsHeavyCraft(s.cls,s.speed)?1:0;
	}
	std::sort(seats.begin(),seats.end(),HuntSeatBefore);
	Group g; g.id=m_NextID++; g.team=Team; g.mode=mode;
	g.repair=(RepairPercent>=1 && RepairPercent<=50)?RepairPercent:0;
	int seat=-1;
	for(size_t i=0;i<seats.size();++i)
	{
		const HuntSeat &s=seats[i];
		if((i==0) || !HuntSeatSame(seats[i-1],s)) ++seat;
		Cancel(s.h); Defense.Cancel(s.h); Member m; m.h=s.h; m.group=g.id; m.slot=seat;
		m.progress=Vector(s.x,s.y,s.z); m.goal=m.progress; m.progressTurn=Turn; m.orderTurn=Turn;
		m.graceTurn=Turn+2*((TPS>0)?TPS:10);
		m.speed=s.speed; m.heavy=s.heavy;
		m.role=m.heavy?0:((s.speed>=30 && (seat%4)==0)?1:2);
		g.anchor.x+=m.progress.x; g.anchor.z+=m.progress.z;
		m_Members.push_back(m);
		vrv::motion::trace.Track(m.h,Team,g.id,mode,Turn);
	}
	g.anchor.x/=(float)seats.size(); g.anchor.z/=(float)seats.size(); g.anchor.y=TerrainFindFloor(g.anchor.x,g.anchor.z);
	m_Groups.push_back(g); Execute(Turn,TPS,Defense,true,Medics);
	VrvLog("Hunt: team %d cohort %d mode %d accepts all %d craft",Team,g.id,mode,(int)selected.size());
	return (int)selected.size();
}
void HuntTactics::Move(Member &m,const Vector &Wanted,int Turn,bool Formation)
{
	Vector point(0,0,0);
	if(Formation?!FormationGoal(HuntPosition(m.h),Wanted,m.group,point):!Ground(Wanted,point)) {
		const int cmd=GetCurrentCommand(m.h);
		if(Formation && (cmd==CMD_GO || cmd==CMD_ATTACK) && Owns(m.h,cmd,GetCurrentWho(m.h))) {
			Stop(m.h,0);m.lastCmd=CMD_STOP;m.lastWho=0;m.orderTurn=Turn;
		}
		return;
	}
	const int cmd=GetCurrentCommand(m.h);
	if(cmd==CMD_GO && m.lastCmd==CMD_GO && DistanceXZ(point,m.goal)<18.0f) return;
	TraceHuntOrder(m.h,Turn,vrv::motion::Order::Move,0,point);
	Goto(m.h,point,0); m.lastCmd=CMD_GO; m.lastWho=0; m.goal=point; m.orderTurn=Turn;
}
void HuntTactics::Fire(Member &m,Handle target,int Turn)
{
	const bool changed=m.lastCmd!=CMD_ATTACK || m.lastWho!=target;
	if(GetCurrentCommand(m.h)!=CMD_ATTACK || GetCurrentWho(m.h)!=target) {
		if(vrv::motion::trace.Enabled()) TraceHuntOrder(m.h,Turn,vrv::motion::Order::Attack,target,HuntPosition(target));Attack(m.h,target,0);
	}
	m.target=target; m.lastCmd=CMD_ATTACK; m.lastWho=target; m.orderTurn=Turn;
	if(changed) { m.progress=HuntPosition(m.h); m.progressTurn=Turn; m.damageTurn=Turn; m.targetHealth=GetHealth(target); m.stalls=0; }
}
bool HuntTactics::Resupply(Member &m,int Team,int Turn,int TPS,UnitDefense &Defense,int RepairPercent,const HealAll *Medics)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair)) RepairPercent=0;
	const bool ammo=GetMaxAmmo(m.h)>0;
	const bool needHealth=RepairPercent>0 && GetHealth(m.h)<=RepairPercent/100.0f;
	const bool needAmmo=ammo && GetAmmo(m.h)<=0.08f;
	const Handle medic=(m.heavy && Medics && Turn>=m.medicRetry)?Medics->FieldMedic(m.h):0;
	if(m.repairDepot==3 && m.repairSpot)
	{
		const bool full=(!RepairPercent || GetHealth(m.h)>=0.9f) && (!ammo || GetAmmo(m.h)>=0.85f);
		if(full) { m.repairSpot=0; m.repairDepot=0; m.lastCmd=-1; return false; }
		if(medic && !needHealth && Turn-m.repairTurn<=60*TPS) { m.repairSpot=medic; return true; }
		// Lost or unsuccessful support returns to the normal service route.
		m.repairSpot=0; m.repairDepot=0; m.repairRetry=0; m.lastCmd=-1;
		m.medicRetry=Turn+60*TPS;
	}
	else if(medic && needAmmo && !needHealth)
	{
		// Hold this ground while the assigned medic catches up and rearms it.
		// The original cohort and target remain available after the refill.
		m.repairSpot=medic; m.repairDepot=3; m.repairTurn=Turn;
		m.lastCmd=-1; Move(m,HuntPosition(m.h),Turn);
		VrvLog("Hunt: heavy %d rearms in the field with medic %d",m.h,medic);
		return true;
	}
	if(m.repairSpot)
	{
		char spotCls[64]="";
		if(IsAround(m.repairSpot)) GetObjInfo(m.repairSpot,Get_GOClass,spotCls);
		const bool armorySpot=!_stricmp(spotCls,"CLASS_ARMORY");
		const bool ready=(armorySpot || !RepairPercent || GetHealth(m.h)>=0.9f) && (!ammo || GetAmmo(m.h)>=0.85f);
		if(ready || !IsAround(m.repairSpot) || !Inside(HuntPosition(m.repairSpot)) || (m.repairDepot!=2 && Turn-m.repairTurn>60*TPS))
		{
			if(!ready) Stop(m.h,0);
			m.repairSpot=0; m.repairDepot=0; m.repairRetry=ready?0:Turn+20*TPS; m.lastCmd=-1;
			if(ready || !needAmmo) return false;
		}
		else
		{
			// Sent home for want of a pod or bay: look again now and then and take
			// the first one there is (Auto pods builds them at the recycler), or
			// the craft would wait at home for good.
			if(m.repairDepot==2 && Turn>=m.repairRetry)
			{
				bool depot=false;
				const bool wantHealth=RepairPercent>0 && GetHealth(m.h)<0.9f, wantAmmo=ammo && GetAmmo(m.h)<0.85f;
				Handle spot=Defense.RepairSpot(Team,HuntPosition(m.h),750.0f,depot,wantHealth || !wantAmmo,wantAmmo);
				if(!spot && wantAmmo) spot=Defense.RepairSpot(Team,HuntPosition(m.h),1000000.0f,depot,wantHealth || !wantAmmo,wantAmmo);
				if(spot && spot!=m.repairSpot && Inside(HuntPosition(spot)))
				{
					m.repairSpot=spot; m.repairTurn=Turn; m.repairDepot=depot?1:0;
					if(vrv::motion::trace.Enabled()) TraceHuntOrder(m.h,Turn,vrv::motion::Order::Repair,spot,HuntPosition(spot));
					UnitDefense::SendForRepair(m.h,spot,depot); m.lastCmd=GetCurrentCommand(m.h); m.lastWho=GetCurrentWho(m.h); m.goal=GetCurrentCommandWhere(m.h);
					return true;
				}
				m.repairRetry=Turn+20*TPS;
			}
			if(m.repairDepot==1)
			{
				if(DistanceXZ(HuntPosition(m.h),HuntPosition(m.repairSpot))>45.0f)
					Move(m,HuntPosition(m.repairSpot),Turn);
				else if(GetCurrentCommand(m.h)!=CMD_GET_REPAIR && GetCurrentCommand(m.h)!=CMD_GET_RELOAD)
				{
					UnitDefense::SendForRepair(m.h,m.repairSpot,true);
					m.lastCmd=GetCurrentCommand(m.h); m.lastWho=GetCurrentWho(m.h); m.goal=GetCurrentCommandWhere(m.h);
				}
			}
			else if(m.repairDepot==2 && DistanceXZ(HuntPosition(m.h),HuntPosition(m.repairSpot))>45.0f)
				Move(m,HuntPosition(m.repairSpot),Turn);
			return true;
		}
	}
	if(needAmmo || (needHealth && Turn>=m.repairRetry))
	{
		bool depot=false;
		Handle spot=Defense.RepairSpot(Team,HuntPosition(m.h),750.0f,depot,needHealth,needAmmo);
		if(!spot && needAmmo) spot=Defense.RepairSpot(Team,HuntPosition(m.h),1000000.0f,depot,needHealth,needAmmo);
		if(spot && Inside(HuntPosition(spot)))
		{
			m.repairSpot=spot; m.repairTurn=Turn; m.repairDepot=depot?1:0;
			if(vrv::motion::trace.Enabled()) TraceHuntOrder(m.h,Turn,vrv::motion::Order::Repair,spot,HuntPosition(spot));
			UnitDefense::SendForRepair(m.h,spot,depot); m.lastCmd=GetCurrentCommand(m.h); m.lastWho=GetCurrentWho(m.h); m.goal=GetCurrentCommandWhere(m.h);
			return true;
		}
		m.repairRetry=Turn+20*TPS;
		Handle home=GetObjectByTeamSlot(Team,DLL_TEAM_SLOT_RECYCLER);
		if(!home) home=GetObjectByTeamSlot(Team,DLL_TEAM_SLOT_FACTORY);
		if(home && IsAround(home) && Inside(HuntPosition(home)))
		{ m.repairSpot=home; m.repairTurn=Turn; m.repairDepot=2; Move(m,HuntPosition(home),Turn); return true; }
		if(needAmmo)
		{
			m.target=0; m.lastWho=0;
			if(GetCurrentCommand(m.h)!=CMD_STOP) Stop(m.h,0);
			m.lastCmd=CMD_STOP; m.orderTurn=Turn;
			return true;
		}
	}
	return false;
}
void HuntTactics::Destroy(Group &g,const std::vector<Target> &targets,int Turn,int TPS,UnitDefense &Defense,const HealAll *Medics)
{
	Vector center(0,0,0); int count=0;
	for(const auto& member:m_Members) if(member.group==g.id) ++count;
	for(const auto& member:m_Members) if(member.group==g.id) {
		const Vector pos=HuntPosition(member.h);
		center.x+=SeatNumber(pos.x)/count;center.z+=SeatNumber(pos.z)/count;
	}
	g.anchor=center;g.turn=Turn;
	// Keep one strategic objective until it dies or changes side. Bases take
	// priority; remaining infrastructure and craft are the cleanup phases.
	const Target* objective=nullptr;int priority=3;float distance=1.0e30f;
	for(const auto& target:targets) {
		if(target.team==g.team || IsTeamAllied(g.team,target.team)) continue;
		const int kind=target.base?0:target.building?1:2;
		const float range=DistanceXZ(center,target.pos);
		if(kind>priority || (!target.unique && target.h!=g.target)) continue;
		if(kind<priority || target.h==g.target ||
			(!objective || objective->h!=g.target) && range<distance) {
			objective=&target;priority=kind;distance=range;
		}
	}
	g.target=objective?objective->h:0;
	for(auto& member:m_Members) if(member.group==g.id) {
		vrv::motion::trace.Track(member.h,g.team,g.id,g.mode,Turn);
		if(Resupply(member,g.team,Turn,TPS,Defense,g.repair,Medics)) continue;
		Handle target=g.target;
		if(objective) {
			const Vector pos=HuntPosition(member.h);
			const float length=DistanceXZ(pos,objective->pos);
			float nearest=1.0e30f;
			// Fight only enemies ahead in the assault corridor. A mobile target
			// leaving it cannot turn the advance into a map-wide chase.
			if(length>1) for(const auto& blocker:targets) {
				if(blocker.h==g.target || !blocker.unique || blocker.team==g.team || IsTeamAllied(g.team,blocker.team)) continue;
				const float x=blocker.pos.x-pos.x,z=blocker.pos.z-pos.z;
				const float ahead=(x*(objective->pos.x-pos.x)+z*(objective->pos.z-pos.z))/length;
				const float side=fabsf(x*(objective->pos.z-pos.z)-z*(objective->pos.x-pos.x))/length;
				const float range=DistanceXZ(pos,blocker.pos);
				if(ahead>=0 && ahead<length && side<=110.0f && range<=210.0f && range<nearest) {
					nearest=range;target=blocker.h;
				}
			}
		}
		member.repairSpot=0;member.repairDepot=0;member.flankUntil=0;member.avoid=0;
		if(target) Fire(member,target,Turn);
		else {
			member.target=0;member.lastWho=0;
			if(GetCurrentCommand(member.h)!=CMD_STOP) Stop(member.h,0);
			member.lastCmd=CMD_STOP;member.orderTurn=Turn;
		}
	}
}
static bool HuntClearShot(const Vector &From,const Vector &To)
{
	const float distance=DistanceXZ(From,To);
	const int steps=1+(int)(distance/16.0f);
	for(int i=1;i<steps;++i) {
		const float t=(float)i/steps;
		if(TerrainFindFloor(From.x+t*(To.x-From.x),From.z+t*(To.z-From.z))>From.y+5.0f+t*(To.y-From.y)) return false;
	}
	return true;
}
void HuntTactics::HeavyMoveFire()
{
	const auto isReposition=[](int cmd) {
		return cmd==CMD_GO || cmd==CMD_FOLLOW || cmd==CMD_FORMATION || cmd==CMD_DEFEND;
	};
	bool any=false;
	for(const Member& m:m_Members) {
		if(m.heavy && !m.repairSpot && !m.repairDepot && m.h && IsAround(m.h) && IsAlive2(m.h) && !IsPlayer(m.h) &&
			isReposition(GetCurrentCommand(m.h)) && (GetMaxAmmo(m.h)<=0.0f || GetAmmo(m.h)>0.08f)) { any=true; break; }
	}
	if(!any) return;
	if(m_HeavyTargetsTurn!=m_CurrentTurn) {
		m_HeavyTargetsTurn=m_CurrentTurn;
		m_HeavyTargets.clear();
		Collect(m_HeavyTargets,true);
	}
	const auto& targets=m_HeavyTargets;
	if(targets.empty()) return;
	for(const Member& m:m_Members) {
		if(!m.heavy || m.repairSpot || m.repairDepot || !m.h || !IsAround(m.h) || !IsAlive2(m.h) || IsPlayer(m.h)) continue;
		if(!isReposition(GetCurrentCommand(m.h)) || (GetMaxAmmo(m.h)>0.0f && GetAmmo(m.h)<=0.08f)) continue;
		int team=0;
		for(const Group& g:m_Groups) if(g.id==m.group) { team=g.team; break; }
		if(team<=0) continue;
		const Vector pos=HuntPosition(m.h);
		const float range=200.0f;
		Handle chosen=0;
		if(m.target && HuntEnemy(team,m.target)) {
			const Vector tp=HuntPosition(m.target);
			if(DistanceXZ(pos,tp)<=range && HuntClearShot(pos,tp)) chosen=m.target;
		}
		if(!chosen) {
			float bestScore=0.0f;
			for(const Target& t:targets) {
				if(!t.unique) continue;
				if(t.team==team || IsTeamAllied(team,t.team)) continue;
				const float d=DistanceXZ(pos,t.pos);
				if(d>range || !HuntClearShot(pos,t.pos)) continue;
				const float score=d-(t.building?20.0f:0.0f);
				if(!chosen || score<bestScore) { chosen=t.h; bestScore=score; }
			}
		}
		if(chosen) FireAt(m.h,chosen,true);
	}
}
void HuntTactics::Execute(int Turn,int TPS,UnitDefense &Defense,bool Force,const HealAll *Medics)
{
	vrv::motion::Scope timing(vrv::motion::Phase::Hunt,vrv::motion::trace.Enabled()?GetCurWorld():-1,Turn);
	if(TPS<=0) TPS=10;
	m_CurrentTurn=Turn;
	if(!RefreshArea()) return;
	if(!Force && Turn<m_NextTurn) { HeavyMoveFire(); return; }
	m_NextTurn=Turn+TPS;
	// Remove only the craft receiving a new player order, never its entire cohort.
	m_Members.erase(std::remove_if(m_Members.begin(),m_Members.end(),[this](const Member&m){
		if(!IsAround(m.h) || !IsAlive2(m.h) || IsPlayer(m.h)) return true;
		for(size_t g=0;g<m_Groups.size();++g) if(m_Groups[g].id==m.group)
			return GetTeamNum(m.h)!=m_Groups[g].team || (m.lastCmd!=-1 && !Owns(m.h,GetCurrentCommand(m.h),GetCurrentWho(m.h)));
		return true;
	}),m_Members.end());
	// Canonical member order: cohort, then seat. Every peer walks the same
	// sequence, so floating-point sums (the cohort centre) and the order in
	// which targets are claimed cannot depend on how a list happened to be
	// built. Coincident twins share a seat and stay adjacent.
	std::stable_sort(m_Members.begin(),m_Members.end(),[](const Member&a,const Member&b){
		return (a.group!=b.group) ? (a.group<b.group) : (a.slot<b.slot); });
	std::vector<Target> targets; Collect(targets);
	std::vector<Target> assaultTargets;
	for(const auto& group:m_Groups) if(group.mode==DESTROY) {Collect(assaultTargets,true);break;}
	std::vector<int> claimDelta(targets.size(),0);
	auto targetIndex=[&targets](Handle h)->size_t
	{
		for(size_t t=0;t<targets.size();++t) if(targets[t].h==h) return t;
		return targets.size();
	};
	// Claims gather while a seat decides and land when the next seat starts:
	// every member of a seat sees the same counts, so identical craft make the
	// same choice, while seats still spread across targets one after another.
	auto flushClaims=[&]()
	{
		for(size_t t=0;t<targets.size();++t)
		{
			targets[t].claims+=claimDelta[t];
			if(targets[t].claims<0) targets[t].claims=0;
			claimDelta[t]=0;
		}
	};
	for(size_t gi=0;gi<m_Groups.size();++gi)
	{
		flushClaims();
		Group &g=m_Groups[gi]; int count=0; float speed=40;
		for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].group==g.id) { ++count; speed=(std::min)(speed,m_Members[i].speed); }
		if(!count) continue;
		// Native Attack advances from any range. Destroy never enters the
		// formation, health-repair, wall recovery, exploration or flank branches.
		if(g.mode==DESTROY) {Destroy(g,assaultTargets,Turn,TPS,Defense,Medics);continue;}
		Vector boundedAnchor(0,0,0);
		if(Ground(g.anchor,boundedAnchor)) g.anchor=boundedAnchor;
		if(g.mode!=CHAOS) {
			Vector physical=g.anchor;float nearest=1.0e30f;
			for(const auto& member:m_Members) if(member.group==g.id) {
				const Vector pos=HuntPosition(member.h);float downX=0,downZ=0;
				const float distance=DistanceXZ(pos,g.anchor);
				if(distance<nearest && !OnWall(pos,downX,downZ)) {nearest=distance;physical=pos;}
			}
			if(!HuntLeg(physical,g.anchor)) g.anchor=physical;
		}
		if(g.mode==CHAOS) g.target=0;
		else
		{
			Handle field=Pick(g.team,g.anchor,targets,false,0,Defense,0,0,true);
			if(!HuntEnemy(g.team,g.target) || !Inside(HuntPosition(g.target)) ||
				!HuntFloorPrey(g.anchor,HuntPosition(g.target)) ||
				(field && Defense.NearEnemyBase(g.team,HuntPosition(g.target),240.0f))) g.target=field;
			if(!g.target) g.target=Pick(g.team,g.anchor,targets,true,0,Defense,0,0,true);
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
		const Vector wantedAnchor(g.anchor.x+dx*advance,0,g.anchor.z+dz*advance);
		if(g.mode==CHAOS) {g.anchor=wantedAnchor;g.anchor.y=TerrainFindFloor(g.anchor.x,g.anchor.z);}
		else if(advance>0 && FormationGoal(g.anchor,wantedAnchor,g.id,boundedAnchor)) g.anchor=boundedAnchor;
		const int lanes=(std::max)(2,(int)ceilf(sqrtf((float)count)));
		const float spacing=(std::min)(32.0f,600.0f/lanes);
		for(size_t i=0;i<m_Members.size();++i)
		{
			Member &m=m_Members[i]; if(m.group!=g.id) continue;
			vrv::motion::trace.Track(m.h,g.team,g.id,g.mode,Turn);
			// A seat's claims land before the next seat decides; twins inside one
			// seat see the same counts and so make the same choice.
			if((i==0) || (m_Members[i-1].group!=m.group) || (m_Members[i-1].slot!=m.slot)) flushClaims();
			// The formation place is the member's canonical seat, not the order
			// this list happens to hold: a saved or joined cohort keeps its
			// places, and interchangeable twins share one rather than letting a
			// peer-local tie choose who takes the left lane. A craft lost in
			// battle leaves its seat empty instead of shifting every other
			// flank.
			const int place=m.slot; const Vector pos=HuntPosition(m.h);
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
				vrv::aijet::Vec escape;
				if(vrv::terrainescape::Find({pos.x,pos.y,pos.z},escape,
					[](float x,float z) {return TerrainFindFloor(x,z);}))
					Move(m,Vector(escape.x,escape.y,escape.z),Turn);
				continue;
			}
			if(m.avoid && (!IsAround(m.avoid) || !IsAlive2(m.avoid) ||
				TerrainFindFloor(HuntPosition(m.avoid).x,HuntPosition(m.avoid).z)-TerrainFindFloor(pos.x,pos.z)<kWALL_HIGHER)) m.avoid=0;
			if(Resupply(m,g.team,Turn,TPS,Defense,g.repair,Medics)) continue;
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
				if((targets[t].unique || targets[t].h==target) && !targets[t].base && targets[t].h!=m.avoid && HuntEnemy(g.team,targets[t].h) && Inside(targets[t].pos) &&
					(g.mode==CHAOS || HuntFloorPrey(pos,targets[t].pos)) &&
					(g.mode!=CHAOS || !Defense.NearEnemyBase(g.team,targets[t].pos,240.0f)))
				{ const float d=DistanceXZ(pos,targets[t].pos); if(d<close) { close=d; danger=targets[t].h; } }
			if(danger) target=danger;
			if(target && target==m.avoid) target=0;
			// Claims are tallied against the snapshot taken before this tick and
			// applied to it afterwards, so the order members happen to be visited
			// in cannot change which twin of a coincident pair is pushed onto a
			// second target.
			if(target!=previous)
			{
				const size_t t=targetIndex(target), p=(previous!=0)?targetIndex(previous):targets.size();
				if(t<targets.size()) ++claimDelta[t];
				if(p<targets.size() && targets[p].claims>0) --claimDelta[p];
			}
			Vector goal=pos;
			if(target && !Inside(HuntPosition(target))) target=0;
			if(target)
			{
				m.target=target;
				const Vector at=HuntPosition(target); const float range=m.heavy?195.0f:190.0f;
				// A native Attack may drive to a ridge even inside the nominal
				// weapon radius. Approach along the floor before handing it over.
				if(!HuntLeg(pos,at)) {Move(m,at,Turn,true);continue;}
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
						Move(m,Vector(pos.x-dz*side*55+dx*35,0,pos.z+dx*side*55+dz*35),Turn,g.mode!=CHAOS);
						m.progressTurn=Turn; m.flankUntil=Turn+3*TPS; continue;
					}
					if(Defense.UnblockLineOfFire(m.h,target,flank))
					{ Move(m,flank,Turn,g.mode!=CHAOS); m.flankUntil=Turn+2*TPS; continue; }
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
					if(m.flankUntil>Turn && m.lastCmd==CMD_GO && DistanceXZ(pos,m.goal)>10.0f) continue;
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
				if(g.mode==CHAOS) m.flankUntil=Turn+3*TPS;
			}
			// Open-field Chaos keeps long native routes. Across a cliff it uses
			// the same checked local contour steering as the formation modes.
			Move(m,goal,Turn,g.mode!=CHAOS || !HuntLeg(pos,goal));
		}
	}
	m_Groups.erase(std::remove_if(m_Groups.begin(),m_Groups.end(),[this](const Group&g){
		for(size_t i=0;i<m_Members.size();++i) if(m_Members[i].group==g.id) return false; return true;
	}),m_Groups.end());
	HeavyMoveFire();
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
	// HGT2 adds each cohort's repair threshold. An HGT1 save (before it) is
	// read without that field and its cohorts keep the old default.
	static const int kTag = 0x31544748;  // "HGT1"
	static const int kTag2 = 0x32544748; // "HGT2"
	static const int kTag3 = 0x33544748; // "HGT3": field-medic repair destination
	static const int kTag4 = 0x34544748; // "HGT4": synchronized field-medic retry turn
	int header[5]={kTag4,(int)m_Groups.size(),(int)m_Members.size(),m_NextID,m_NextTurn};
	if(!(load?Read(header,5):Write(header,5))) return false;
	const int tag = header[0];
	if((tag!=kTag && tag!=kTag2 && tag!=kTag3 && tag!=kTag4) || header[1]<0 || header[1]>1000000 || header[2]<0 || header[2]>1000000 || header[3]<1) return false;
	const bool extended = (tag!=kTag);
	if(load) { m_Groups.resize(header[1]); m_Members.resize(header[2]); m_NextID=header[3]; m_NextTurn=header[4]; }
	std::set<int> groupIDs;
	for(size_t i=0;i<m_Groups.size();++i)
	{
		Group &g=m_Groups[i]; int data[5]={g.id,g.team,g.mode,g.turn,g.target};
		int repair=g.repair;
		if(!(load?Read(data,5):Write(data,5))) return false;
		if(extended && !(load?Read(&repair,1):Write(&repair,1))) return false;
		if(!HuntVector(load,g.anchor)) return false;
		if(load) { g.id=data[0]; g.team=data[1]; g.mode=data[2]; g.turn=data[3]; g.target=data[4]; g.repair=repair; }
		if(g.id<1 || g.id>=m_NextID || !groupIDs.insert(g.id).second || g.team<1 || g.team>=MAX_TEAMS || g.mode<CHAOS || g.mode>DESTROY) return false;
		if(extended && ((g.repair<0) || (g.repair>50))) return false;
	}
	std::set<Handle> members;
	for(size_t i=0;i<m_Members.size();++i)
	{
		Member &m=m_Members[i]; int data[20]={m.h,m.target,m.lastWho,m.repairSpot,m.group,m.slot,m.lastCmd,m.orderTurn,
			m.progressTurn,m.stalls,m.searchStep,m.repairTurn,m.repairRetry,m.repairDepot,m.heavy,m.graceTurn,m.flankUntil,m.role,m.damageTurn,m.avoid};
		if(!(load?Read(data,20):Write(data,20)) || !HuntVector(load,m.goal) || !HuntVector(load,m.progress)) return false;
		if(!(load?Read(&m.speed,1):Write(&m.speed,1))) return false;
		if(!(load?Read(&m.targetHealth,1):Write(&m.targetHealth,1))) return false;
		if(tag==kTag4) {if(!(load?Read(&m.medicRetry,1):Write(&m.medicRetry,1)) || m.medicRetry<0) return false;}
		else if(load) m.medicRetry=0;
		if(load) { m.h=data[0]; m.target=data[1]; m.lastWho=data[2]; m.repairSpot=data[3]; m.group=data[4]; m.slot=data[5]; m.lastCmd=data[6];
			m.orderTurn=data[7]; m.progressTurn=data[8]; m.stalls=data[9]; m.searchStep=data[10]; m.repairTurn=data[11]; m.repairRetry=data[12]; m.repairDepot=data[13]; m.heavy=data[14]; m.graceTurn=data[15]; m.flankUntil=data[16]; m.role=data[17]; m.damageTurn=data[18]; m.avoid=data[19]; }
		bool group=false; for(size_t g=0;g<m_Groups.size();++g) if(m_Groups[g].id==m.group) group=true;
		if(!m.h || !members.insert(m.h).second || !group || m.slot<0 || m.slot>1000000 || m.searchStep<0 || m.searchStep>10000000 ||
			!(m.speed>0 && m.speed<=1000) || !(m.targetHealth>=0 && m.targetHealth<=1) || m.repairDepot<0 || m.repairDepot>((tag==kTag3 || tag==kTag4)?3:2) || m.heavy<0 || m.heavy>1 || m.role<0 || m.role>2) return false;
	}
	return true;
}
void HuntTactics::PostLoad()
{
	for(size_t i=0;i<m_Groups.size();++i) ConvertHandles(&m_Groups[i].target,1);
	for(size_t i=0;i<m_Members.size();++i)
	{ Member &m=m_Members[i]; ConvertHandles(&m.h,1); ConvertHandles(&m.target,1); ConvertHandles(&m.lastWho,1); ConvertHandles(&m.repairSpot,1); ConvertHandles(&m.avoid,1); }
}
