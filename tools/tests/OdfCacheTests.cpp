// Executes the production ODF cache (src/shared/MapUtils.h GetCachedODFInfo)
// against an in-memory ODF set: the build lists of recyclers ([FactoryClass])
// and of constructors ([ConstructionRigClass]), through ODF inheritance.
#include <map>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static std::map<std::string, std::map<std::string, std::string>> odfs; // name -> "Block.key" -> value
static int checks;

static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}

static std::string Bare(const char *Name)
{
	std::string s(Name);
	if((s.size() >= 4) && (_stricmp(s.c_str() + s.size() - 4, ".odf") == 0))
		s.resize(s.size() - 4);
	return s;
}
static bool DoesODFExist(const char *Name) { return odfs.count(Bare(Name)) != 0; }
static bool OpenODF(const char *Name) { return DoesODFExist(Name); }
static bool CloseODF(const char *) { return true; }
static int GetODFString(const char *File, const char *Block, const char *Key, size_t Size, char *Out, const char *Default)
{
	strcpy_s(Out, Size, Default ? Default : "");
	const auto odf = odfs.find(Bare(File));
	if(odf == odfs.end())
		return 0;
	const auto value = odf->second.find(std::string(Block) + "." + Key);
	if(value == odf->second.end())
		return 0;
	strcpy_s(Out, Size, value->second.c_str());
	return 1;
}

#include "odf_cache.inc"

static void Odf(const char *Name, std::map<std::string, std::string> Keys) { odfs[Name] = Keys; }

int main()
{
	// Stock Scion constructor and the VSR computer variant (VSR MPI Unit Variants).
	Odf("fvcons", { { "GameObjectClass.classLabel", "constructionrig" }, { "GameObjectClass.scrapCost", "60" },
		{ "ConstructionRigClass.buildItem1", "fbkiln" }, { "ConstructionRigClass.buildItem2", "fbspir" } });
	Odf("fvconscpu_vsr", { { "GameObjectClass.classLabel", "fvcons" },
		{ "ConstructionRigClass.buildItem1", "fbkiln_vsr" }, { "ConstructionRigClass.buildItem2", "fbspir_vsr" } });
	Odf("fbspir", { { "GameObjectClass.classLabel", "turret" }, { "GameObjectClass.scrapCost", "75" } });
	Odf("fbspir_vsr", { { "GameObjectClass.classLabel", "fbspir" } });
	Odf("fbkiln", { { "GameObjectClass.classLabel", "factory" }, { "GameObjectClass.scrapCost", "50" } });
	Odf("fbkiln_vsr", { { "GameObjectClass.classLabel", "fbkiln" } });
	// A recycler keeps its [FactoryClass] list.
	Odf("ivrecy", { { "GameObjectClass.classLabel", "recycler" }, { "FactoryClass.buildItem1", "ivscav" } });
	Odf("ivscav", { { "GameObjectClass.classLabel", "scavenger" }, { "GameObjectClass.scrapCost", "20" } });

	const CachedODFInfo *rig = GetCachedODFInfo("fvconscpu_vsr");
	Check(rig && rig->exists, "the VSR computer constructor is found");
	Check(!strcmp(rig->buildItems[1], "fbkiln_vsr") && !strcmp(rig->buildItems[2], "fbspir_vsr"),
		"a constructor's [ConstructionRigClass] build list is read, the VSR variant's own items first");
	const CachedODFInfo *stock = GetCachedODFInfo("fvcons");
	Check(!strcmp(stock->buildItems[2], "fbspir"), "the stock constructor lists its gun spire");
	const CachedODFInfo *spire = GetCachedODFInfo(rig->buildItems[2]);
	Check(spire && spire->isBuilding && !strcmp(spire->baseClassLabel, "turret") && (spire->scrapCost == 75),
		"the VSR spire is a turret building with the stock spire's cost");
	const CachedODFInfo *recycler = GetCachedODFInfo("ivrecy");
	Check(!strcmp(recycler->buildItems[1], "ivscav") && !recycler->buildItems[2][0], "a recycler keeps its [FactoryClass] list");
	// A mission restart may mount a modified Factory/Recycler list. A cached
	// entry must not keep the previous mission's items.
	Odf("ivtank", { { "GameObjectClass.classLabel", "assaulttank" }, { "GameObjectClass.scrapCost", "80" } });
	Odf("ivrecy", { { "GameObjectClass.classLabel", "recycler" }, { "FactoryClass.buildItem1", "ivscav" },
		{ "FactoryClass.buildItem2", "ivtank" } });
	Check(!GetCachedODFInfo("ivrecy")->buildItems[2][0], "an ODF read once keeps its items until the cache is cleared");
	ClearCachedODFInfo();
	Check(!strcmp(GetCachedODFInfo("ivrecy")->buildItems[2], "ivtank"),
		"clearing the cache reads the modified Factory/Recycler build list again");
	// A big game asks for more ODFs than a fixed table holds: an entry a
	// caller holds stays that ODF's while others are looked up.
	char name[32];
	for(int i = 0; i < 600; ++i)
	{
		sprintf_s(name, "vrvunit%d", i);
		Odf(name, { { "GameObjectClass.classLabel", "wingman" }, { "GameObjectClass.scrapCost", "40" } });
	}
	const CachedODFInfo *held = NULL;
	for(int i = 0; i < 600; ++i)
	{
		sprintf_s(name, "vrvunit%d", i);
		const CachedODFInfo *info = GetCachedODFInfo(name);
		if(i == 500) held = info;
	}
	Check(held && !strcmp(held->name, "vrvunit500") && (held->scrapCost == 40), "an entry held while 99 more ODFs are looked up stays its own");
	Check(!strcmp(GetCachedODFInfo("fvconscpu_vsr")->buildItems[1], "fbkiln_vsr"), "an early entry is read again after the clear");
	Check(GetCachedODFInfo("FVCONSCPU_VSR") != NULL, "names are matched without case");
	// T-995: Hadean Mega Xenomator carries 10 build items (1..9, 0 = buildItem10).
	Odf("evwalk_vsr", { { "GameObjectClass.classLabel", "walker" }, { "GameObjectClass.scrapCost", "100" } });
	Odf("evartl2_vsr", { { "GameObjectClass.classLabel", "artillery" }, { "GameObjectClass.scrapCost", "80" } });
	Odf("ebfact2_vsr", { { "GameObjectClass.classLabel", "factory" },
		{ "FactoryClass.buildItem1", "ivscav" }, { "FactoryClass.buildItem9", "evartl2_vsr" },
		{ "FactoryClass.buildItem10", "evwalk_vsr" } });
	const CachedODFInfo *mega = GetCachedODFInfo("ebfact2_vsr");
	Check(mega && mega->exists && !strcmp(mega->buildItems[9], "evartl2_vsr") && !strcmp(mega->buildItems[10], "evwalk_vsr"),
		"factory ODF cache reads all 10 build items including buildItem10");
	printf("ODF cache: %d checks passed\n", checks);
	return 0;
}
