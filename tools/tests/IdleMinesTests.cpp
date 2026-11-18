// T-335: the pure rules of the idle mine planner (IdleMines.h) without the
// engine: the traffic table, the site choice, the batch size, the drop points
// and the job steps. Test-IdleMines.ps1 builds it in debug and release.
#include <stdio.h>
#include <math.h>
#include "IdleMines.h"

using namespace vrv::idlemines;

static int checks, failures;

static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok)
	{
		++failures;
		printf("FAIL: %s\n", what);
	}
}

// `passes` craft drive through (x, z) along (dx, dz).
static void Drive(Traffic &t, float x, float z, float dx, float dz, int passes)
{
	for(int i = 0; i < passes; ++i)
		Note(t, x, z, 12.f * dx, 12.f * dz);
}

static int CellOf(const Traffic &t, float x, float z)
{
	const int key = Key(x, z);
	for(int i = 0; i < kCELLS; ++i)
		if(t.heat[i] > 0.f && t.key[i] == key)
			return i;
	return -1;
}

static SiteQuery Home(float x, float z)
{
	SiteQuery q;
	q.x = x; q.z = z;
	q.ownBase = true; q.ownX = 0.f; q.ownZ = 0.f;
	q.enemyBase = true; q.enemyX = 0.f; q.enemyZ = 1200.f;
	return q;
}

static void TrafficTable(void)
{
	Traffic t;
	Clear(t);
	Note(t, 100.f, 100.f, 1.f, 0.f);
	Check(CellOf(t, 100.f, 100.f) < 0, "a craft slower than 3 m/s is not traffic");
	Drive(t, 100.f, 100.f, 1.f, 0.f, 6);
	const int road = CellOf(t, 100.f, 100.f);
	Check(road >= 0 && fabsf(t.heat[road] - 6.f) < 1e-4f && Sure(t, road) == 6.f, "six passes make heat 6, all of it sure");
	Check(Coherence(t, road) > 0.99f && !Crossing(t, road), "one road one way is coherent, not a crossing");
	Drive(t, 100.f, 100.f, -1.f, 0.f, 4);
	Check(Coherence(t, road) > 0.99f, "both ways along the same road are still one line");
	Drive(t, 300.f, 300.f, 1.f, 0.f, 5);
	Drive(t, 300.f, 300.f, 0.f, 1.f, 5);
	const int cross = CellOf(t, 300.f, 300.f);
	Check(cross >= 0 && Crossing(t, cross), "east-west and north-south through one cell make a crossing");
	// The table holds the busy cells when one-off passes flood it.
	for(int i = 0; i < 4 * kCELLS; ++i)
		Note(t, 2000.f + 40.f * (float)i, -2000.f, 0.f, 10.f);
	const int kept = CellOf(t, 100.f, 100.f), keptCross = CellOf(t, 300.f, 300.f);
	Check(kept >= 0 && keptCross >= 0, "a flood of one-off cells does not push the busy ones out");
	int unsure = 0;
	for(int i = 0; i < kCELLS; ++i)
		if(t.heat[i] > 0.f && i != kept && i != keptCross && Sure(t, i) >= kMIN_HEAT)
			++unsure;
	Check(unsure == 0, "a cell taken over from another counts the inherited heat as error, never as sure traffic");
	Traffic d;
	Clear(d);
	Drive(d, 0.f, 0.f, 1.f, 0.f, 10);
	for(int i = 0; i < 139; ++i)
		Decay(d);
	Check(d.heat[0] > 4.9f && d.heat[0] < 5.1f, "the heat halves in about 139 samples (4.6 min at 2 s)");
	for(int i = 0; i < 2000; ++i)
		Decay(d);
	Check(d.heat[0] == 0.f && d.key[0] == 0, "old traffic fades out of the table");
	// Deterministic: the same notes give the same table.
	Traffic a, b;
	Clear(a); Clear(b);
	for(int i = 0; i < 300; ++i)
	{
		const float x = (float)((i * 37) % 900), z = (float)((i * 53) % 700);
		Note(a, x, z, 5.f, (float)(i % 7) - 3.f);
		Note(b, x, z, 5.f, (float)(i % 7) - 3.f);
	}
	Check(memcmp(&a, &b, sizeof(a)) == 0, "the same observations in the same order give the same table");
}

static void SiteChoice(void)
{
	Traffic t;
	Clear(t);
	Drive(t, 100.f, 300.f, 1.f, 0.f, 3);      // too quiet
	Drive(t, 140.f, 300.f, 1.f, 0.f, 9);      // the road
	float score = 0.f;
	const SiteQuery q = Home(0.f, 0.f);
	int best = BestSite(t, q, &score);
	Check(best == CellOf(t, 140.f, 300.f) && score > 0.f, "the busy road wins, a cell with three passes is never mined");
	Traffic quiet;
	Clear(quiet);
	Drive(quiet, 100.f, 300.f, 1.f, 0.f, 3);
	Check(BestSite(quiet, q) < 0, "no cell the enemy seldom uses: no site at all");
	{
		Traffic far;
		Clear(far);
		Drive(far, 100.f, 800.f, 1.f, 0.f, 20);   // 240 m from a craft at (0, 600), nearer their base
		SiteQuery mid = q;
		mid.z = 600.f;
		Check(BestSite(far, mid) < 0, "a road on the enemy's half of the map is never mined");
		mid.enemyZ = 2400.f;
		Check(BestSite(far, mid) == 0, "the same road on our half is");
		Traffic base;
		Clear(base);
		Drive(base, 20.f, 20.f, 1.f, 0.f, 20);
		Check(BestSite(base, q) < 0, "not inside our own base");
		Traffic out;
		Clear(out);
		Drive(out, 600.f, 100.f, 1.f, 0.f, 20);
		Check(BestSite(out, q) < 0, "not 600 m from the craft");
	}
	{
		Traffic two;
		Clear(two);
		Drive(two, 140.f, 300.f, 1.f, 0.f, 11);
		Drive(two, -140.f, 300.f, 1.f, 0.f, 4);
		Drive(two, -140.f, 300.f, 0.f, 1.f, 4);
		Check(Crossing(two, CellOf(two, -140.f, 300.f)), "eight passes two ways cross");
		Check(BestSite(two, q) == CellOf(two, -140.f, 300.f), "a crossing beats a somewhat busier straight road");
	}
	{
		Traffic two;
		Clear(two);
		Drive(two, 140.f, 300.f, 1.f, 0.f, 9);
		Drive(two, 140.f, 500.f, 1.f, 0.f, 9);
		SiteQuery between = q;
		between.x = 140.f; between.z = 400.f;   // 100 m from both
		Check(BestSite(two, between) == CellOf(two, 140.f, 300.f), "of two equal roads the one on the ring round the base wins");
	}
	{
		const Spot fight[] = { { 150.f, 250.f } };
		SiteQuery f = q;
		f.dangers = fight; f.numDangers = 1;
		Check(BestSite(t, f) < 0, "a visible enemy near the site: no mining there");
		const Spot mined[] = { { 160.f, 310.f } };
		SiteQuery m = q;
		m.mines = mined; m.numMines = 1;
		Check(BestSite(t, m) < 0, "a live mine of the side already on the site");
		const Spot taken[] = { { 140.f, 300.f } };
		SiteQuery c = q;
		c.claimed = taken; c.numClaimed = 1;
		Check(BestSite(t, c) < 0, "another craft already mines this site");
	}
	t.batches[CellOf(t, 140.f, 300.f)] = kSITE_BATCHES;
	Check(BestSite(t, q) < 0, "a cell mined twice is not mined a third time");
	{
		Traffic n;
		Clear(n);
		Drive(n, 140.f, 300.f, 1.f, 0.f, 9);
		SiteQuery nb;
		nb.x = 0.f; nb.z = 0.f;
		nb.enemyBase = true; nb.enemyX = 0.f; nb.enemyZ = 400.f;
		Check(BestSite(n, nb) < 0, "without a base of its own the craft stays out of the enemy base's reach");
		nb.enemyZ = 1200.f;
		Check(BestSite(n, nb) == CellOf(n, 140.f, 300.f), "without a base of its own it still mines a road far from the enemy");
	}
}

static void Batches(void)
{
	Check(BatchSize(3000.f, 3000.f, 200.f, 4.f, false) == 2, "a quiet site gets two mines");
	Check(BatchSize(3000.f, 3000.f, 200.f, 9.f, false) == 3, "a busier one three");
	Check(BatchSize(3000.f, 3000.f, 200.f, 15.f, false) == 4, "a busy road four");
	Check(BatchSize(3000.f, 3000.f, 200.f, 15.f, true) == 5, "a busy crossing five, never more");
	Check(BatchSize(1500.f, 3000.f, 200.f, 15.f, true) == 3, "the reserve (30 % of the maximum) is never laid");
	Check(BatchSize(1250.f, 3000.f, 200.f, 15.f, true) == 0, "under two spare mines: no batch at all");
	Check(BatchSize(10.f, 0.f, 0.f, 9.f, false) == 3, "mines that cost no ammo: as many as the site asks");
}

static void Points(void)
{
	Traffic t;
	Clear(t);
	Drive(t, 140.f, 300.f, 1.f, 0.f, 9);   // east-west road
	const int road = CellOf(t, 140.f, 300.f);
	Spot p[kMAX_BATCH];
	const int count = DropPoints(t, road, 3, 40.f, p);
	const float cx = CentreX(t.key[road]), cz = CentreZ(t.key[road]);
	bool across = count == 3;
	for(int i = 0; i < count; ++i)
		across = across && fabsf(p[i].x - cx) < 0.01f;
	Check(across, "an east-west road is mined across it: the points share its x");
	Check(fabsf(p[1].z - cz) < 0.01f && fabsf(fabsf(p[0].z - p[1].z) - 40.f) < 0.01f && fabsf(fabsf(p[2].z - p[1].z) - 40.f) < 0.01f,
		"three points centred on the road, a mine's spacing apart");
	Drive(t, 140.f, 300.f, 0.f, 1.f, 9);
	const int five = DropPoints(t, road, 5, 30.f, p);
	bool spaced = five == 5;
	for(int i = 0; i < five; ++i)
		for(int k = i + 1; k < five; ++k)
			spaced = spaced && Distance(p[i].x, p[i].z, p[k].x, p[k].z) > 29.9f;
	Check(spaced && Distance(p[0].x, p[0].z, cx, cz) < 0.01f, "a crossing gets a cross, its centre first, no two mines closer than the spacing");
	Check(DropPoints(t, road, 9, 30.f, p) == kMAX_BATCH, "never more than five points");
}

static Seen At(float x, float z, int command = kIDLE, int ammo = 3000)
{
	Seen s;
	s.alive = true; s.command = command; s.x = x; s.z = z; s.ammo = ammo; s.maxAmmo = 3000;
	return s;
}

static void Steps(void)
{
	const int tps = 20, cost = 200;
	Jobs j;
	Clear(j);
	Watch(j, 0, 77, 1, 100);
	Check(Step(j, 0, At(0.f, 0.f), 100 + 14 * tps, tps, (float)cost) == kNOTHING, "idle for 14 s: still watched");
	Check(Step(j, 0, At(0.f, 0.f), 100 + 15 * tps, tps, (float)cost) == kPLAN, "idle for 15 s: a site is looked for");
	Watch(j, 1, 78, 1, 100);
	Seen busy = At(0.f, 0.f, kOTHER);
	Step(j, 1, busy, 120, tps, (float)cost);
	Check(j.phase[1] == kFREE, "an order while watched: the craft is let go");
	Watch(j, 1, 78, 1, 100);
	Seen threatened = At(0.f, 0.f);
	threatened.enemyNear = true;
	Step(j, 1, threatened, 120, tps, (float)cost);
	Check(j.phase[1] == kFREE, "an enemy near while watched: not calm, let go");

	const Spot points[3] = { { 100.f, 300.f }, { 100.f, 340.f }, { 100.f, 380.f } };
	Start(j, 0, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 1000);
	Check(Out(j, 0) && Working(j, 1) == 1, "a started batch counts as out");
	int turn = 1000;
	Check(Step(j, 0, At(0.f, 0.f, kIDLE), turn += 10, tps, (float)cost) == kNOTHING && j.phase[0] == kGO, "a fresh Go To that still reads idle is not given up");
	Check(Step(j, 0, At(50.f, 150.f, kOURS), turn += 10, tps, (float)cost) == kNOTHING, "on the way");
	Check(Step(j, 0, At(100.f, 294.f, kOURS), turn += 10, tps, (float)cost) == kNOTHING, "6 m short and still driving: not yet");
	Check(Step(j, 0, At(99.f, 298.f, kOURS), turn += 10, tps, (float)cost) == kFIRE && j.phase[0] == kDROP, "at the point: the mine goes out");
	Check(Step(j, 0, At(99.f, 298.f, kIDLE, 3000), turn += 10, tps, (float)cost) == kFIRE && j.tries[0] == 1, "no ammo spent yet: tried again");
	Check(Step(j, 0, At(99.f, 298.f, kIDLE, 2800), turn += 10, tps, (float)cost) == kGOTO && j.laid[0] == 1 && j.next[0] == 1,
		"200 spent: one laid, on to the next point");
	Check(Target(j, 0).z == 340.f, "the next Go To leads to the second point");
	// The second point cannot be reached: the Go To ends far from it.
	for(int i = 0; i <= kGRACE_STEPS; ++i)
		Step(j, 0, At(98.f, 300.f, kOURS, 2800), turn += 10, tps, (float)cost);
	Check(Step(j, 0, At(98.f, 300.f, kIDLE, 2800), turn += 10, tps, (float)cost) == kGOTO && j.next[0] == 2 && j.laid[0] == 1,
		"a Go To that ended 40 m short: that point is passed over");
	Check(Step(j, 0, At(100.f, 377.f, kOURS, 2800), turn += 10, tps, (float)cost) == kFIRE, "the third point");
	Check(Step(j, 0, At(100.f, 377.f, kIDLE, 2600), turn += 10, tps, (float)cost) == kGOTO && j.phase[0] == kHOME && j.laid[0] == 2,
		"the batch is through: home");
	Check(Target(j, 0).x == 0.f && Target(j, 0).z == 0.f, "home is where the craft stood");
	Step(j, 0, At(10.f, 10.f, kOURS, 2600), turn += 10, tps, (float)cost);
	Check(j.phase[0] == kREST, "back home: a rest");
	Check(Find(j, 77) == 0 && !Out(j, 0), "resting, the craft is still known and not taken again");
	Step(j, 0, At(10.f, 10.f), turn + (kREST_SECONDS - 1) * tps, tps, (float)cost);
	Check(j.phase[0] == kREST, "the rest lasts");
	Step(j, 0, At(10.f, 10.f), turn + kREST_SECONDS * tps, tps, (float)cost);
	Check(j.phase[0] == kFREE && Find(j, 77) < 0, "after the rest the craft can be watched again");

	// Given up: another order, an enemy, the reserve, a mine that never goes out.
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Step(j, 2, At(30.f, 60.f, kOTHER), 2010, tps, (float)cost);
	Check(j.phase[2] == kREST, "another order on the way ends the batch; the craft obeys it");
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Seen enemy = At(30.f, 60.f, kOURS);
	enemy.enemyNear = true;
	Step(j, 2, enemy, 2010, tps, (float)cost);
	Check(j.phase[2] == kREST, "an enemy on the way ends the batch: the craft's own AI fights");
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Seen airborne = At(30.f, 60.f, kOURS);
	airborne.airborne = true;
	Step(j, 2, airborne, 2010, tps, (float)cost);
	Check(j.phase[2] == kREST, "a craft in the air ends the batch: no mine dropped in mid-air");
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Seen highDrop = At(100.f, 300.f, kOURS);
	highDrop.airborne = true;
	Check(Step(j, 2, highDrop, 2020, tps, (float)cost) == kNOTHING && j.phase[2] == kREST,
		"no fire while airborne, even right over a drop point");
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Check(Step(j, 2, At(30.f, 60.f, kOURS, 1000), 2010, tps, (float)cost) == kGOTO && j.phase[2] == kHOME,
		"ammo down to the reserve: home without laying");
	Start(j, 2, Key(100.f, 300.f), points, 3, 3, 0.f, 0.f, 2000);
	Step(j, 2, At(100.f, 300.f, kOURS), 2010, tps, (float)cost);
	int fires = 0;
	Act act = kFIRE;
	for(int i = 0; i < 40 && act == kFIRE; ++i)
	{
		act = Step(j, 2, At(100.f, 300.f, kIDLE), 2020 + 10 * i, tps, (float)cost);
		fires += act == kFIRE ? 1 : 0;
	}
	Check(act == kGOTO && j.next[2] == 1 && j.laid[2] == 0 && fires == kFIRE_TRIES - 1, "a mine that never goes out is tried for 8 s, then the next point");
	Start(j, 3, Key(100.f, 300.f), points, 2, 3, 0.f, 0.f, 3000);
	Step(j, 3, At(100.f, 300.f, kOURS), 3010, tps, 0.f);
	Check(Step(j, 3, At(100.f, 300.f, kIDLE), 3020, tps, 0.f) == kGOTO && j.laid[3] == 1, "a mine that costs no ammo is laid on the first try");
	Start(j, 3, Key(100.f, 300.f), points, 2, 3, 0.f, 0.f, 3000);
	Step(j, 3, At(30.f, 60.f, kOURS), 3010, tps, (float)cost);
	Check(Step(j, 3, At(30.f, 60.f, kOURS), 3010 + kLEG_SECONDS * tps, tps, (float)cost) == kGOTO && j.next[3] == 1,
		"a point not reached in 60 s is passed over");
	Seen dead;
	Step(j, 3, dead, 9000, tps, (float)cost);
	Check(j.phase[3] == kFREE && j.handle[3] == 0, "a lost craft frees its slot");
	Clear(j);
	for(int n = 0; n < kTEAM_JOBS; ++n)
	{
		Watch(j, n, 100 + n, 4, 0);
		Start(j, n, Key(100.f, 300.f), points, 2, 3, 0.f, 0.f, 0);
	}
	Check(Working(j, 4) == kTEAM_JOBS && Working(j, 5) == 0, "out-laying craft are counted per side");
}

int main(void)
{
	TrafficTable();
	SiteChoice();
	Batches();
	Points();
	Steps();
	printf("%d checks, %d failed\n", checks, failures);
	return failures ? 1 : 0;
}
