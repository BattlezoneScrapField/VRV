// T-1089 (SRC-955): the render store accelerator must save and restore exact
// bytes, refuse a page it does not own and keep the reviewed replacement bytes.
// T-1094 (BZEA audit III, wave II): an independent failure oracle. A real
// VirtualAlloc page with PAGE_EXECUTE_READ protection stands in for the engine
// page; the backend injects transient and persistent failures into the
// protection and cache-flush calls, and every write that would hit a
// protected page is caught as an access violation instead of crashing.
// Built with VRV_RENDERSTORES_PREIMAGE against the T-1089 header, the oracle
// must fail: that header rolls back into a re-protected page, forgets owed
// protection and reports a stale active state.
// T-1100 (BZEA audit V, wave II): foreign writers during unlock, flush, lock
// and rollback. Built with VRV_RENDERSTORES_T1094 against the T-1094 header,
// the oracle must fail: that header rolls back over another writer's bytes
// and reports a clean state after the conflict.
// T-1106 (BZEA audit VI, wave II): the exact stale-ledger reproduction (a
// restore that owes the protection, a refused record, then a second Remove).
// Built with VRV_RENDERSTORES_T1100 against the T-1100 header, the oracle
// must fail: that header adopts the older ACTIVE record over the local debt,
// reports a debt-free conflict and leaves the page writable.
#include "EngineRenderStores.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <thread>
#include <vector>
#pragma comment(lib, "user32.lib")
using namespace vrv::renderstores;

// API levels: T-1089 (preimage), T-1094 (transaction states), T-1100 (ledger).
#if !defined(VRV_RENDERSTORES_PREIMAGE)
#define RS_TRANSACTION_API 1
#endif
#if !defined(VRV_RENDERSTORES_PREIMAGE) && !defined(VRV_RENDERSTORES_T1094)
#define RS_LEDGER_API 1
#endif
#if !defined(VRV_RENDERSTORES_PREIMAGE) && !defined(VRV_RENDERSTORES_T1094) && !defined(VRV_RENDERSTORES_T1100)
#define RS_JOURNAL_API 1
#endif

static int checks = 0, failures = 0;
static void Check(bool ok, const char* what)
{
	++checks;
	if(!ok) {
		++failures;
		std::fprintf(stderr, "FAIL: %s\n", what);
	}
}

// Both page contracts: unlock/lock/flush (T-1094) and open/close/flush (T-1089).
struct NullPage {
	bool unlock(unsigned char*, unsigned long& previous) { previous = PAGE_EXECUTE_READ; return true; }
	bool lock(unsigned char*, unsigned long) { return true; }
	bool open(unsigned char*) { return true; }
	bool close(unsigned char*) { return true; }
	bool flush(unsigned char*) { return true; }
	bool query(unsigned char*, unsigned long& protection) { protection = PAGE_EXECUTE_READ; return true; }
};

// A failure budget: 0 succeeds, n > 0 fails the next n calls, -1 always fails.
static bool Fails(int& budget)
{
	if(budget < 0) return true;
	if(budget > 0) { --budget; return true; }
	return false;
}

struct FaultPage {
	int unlockFail = 0, lockFail = 0, flushFail = 0;
	int unlocks = 0, locks = 0, flushes = 0;
	// Foreign writers: each flips its byte once, inside the named call, while
	// the page is writable. raceFlushSkip lets that many flushes pass first.
	unsigned char* raceOnLock = nullptr;
	unsigned char* raceOnUnlock = nullptr;
	unsigned char* raceOnFlush = nullptr;
	int raceFlushSkip = 0;
	DWORD held = 0; // the T-1089 LivePage keeps the protection open() saw
	static void Race(unsigned char*& at)
	{
		if(!at) return;
		*at ^= 0x5a;
		at = nullptr;
	}
	bool unlock(unsigned char* page, unsigned long& previous)
	{
		++unlocks;
		if(Fails(unlockFail)) return false;
		DWORD found = 0;
		if(!VirtualProtect(page, kPageBytes, PAGE_EXECUTE_READWRITE, &found)) return false;
		previous = found;
		Race(raceOnUnlock);
		return true;
	}
	bool lock(unsigned char* page, unsigned long protection)
	{
		++locks;
		Race(raceOnLock);
		if(Fails(lockFail)) return false;
		DWORD ignored = 0;
		return VirtualProtect(page, kPageBytes, static_cast<DWORD>(protection), &ignored) != FALSE;
	}
	bool flush(unsigned char* page)
	{
		++flushes;
		if(raceFlushSkip > 0) --raceFlushSkip;
		else Race(raceOnFlush);
		if(Fails(flushFail)) return false;
		return FlushInstructionCache(GetCurrentProcess(), page, kPageBytes) != FALSE;
	}
	bool open(unsigned char* page)
	{
		unsigned long previous = 0;
		if(!unlock(page, previous)) return false;
		held = static_cast<DWORD>(previous);
		return true;
	}
	bool close(unsigned char* page) { return lock(page, held); }
	// T-1106: the protection a journal names. queryLie reports another one
	// (a writer that changes the protection between the journal and the unlock).
	int queryFail = 0;
	DWORD queryLie = 0;
	bool query(unsigned char* page, unsigned long& protection)
	{
		if(Fails(queryFail)) return false;
		MEMORY_BASIC_INFORMATION region = {};
		if(!VirtualQuery(page, &region, sizeof region)) return false;
		protection = queryLie ? queryLie : region.Protect;
		return true;
	}
	void Heal() { unlockFail = lockFail = flushFail = queryFail = 0; }
};

static DWORD Protection(const void* page)
{
	MEMORY_BASIC_INFORMATION region = {};
	return VirtualQuery(page, &region, sizeof region) ? region.Protect : 0;
}

// One engine-like page: 0xcc filler, reviewed spans unchanged, then the
// protection a test asks for.
struct TestPage {
	unsigned char* bytes = nullptr;
	unsigned char original[kPageBytes]{};
	explicit TestPage(DWORD protection = PAGE_EXECUTE_READ)
	{
		bytes = static_cast<unsigned char*>(VirtualAlloc(nullptr, kPageBytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
		if(!bytes) { std::fprintf(stderr, "FAIL: VirtualAlloc\n"); std::exit(2); }
		for(std::size_t i = 0; i < kPageBytes; ++i) bytes[i] = static_cast<unsigned char>(0xcc ^ (i * 7));
		std::memcpy(original, bytes, kPageBytes);
		DWORD ignored = 0;
		VirtualProtect(bytes, kPageBytes, protection, &ignored);
	}
	~TestPage() { VirtualFree(bytes, 0, MEM_RELEASE); }
	TestPage(const TestPage&) = delete;
	TestPage& operator=(const TestPage&) = delete;
	bool Native() const { return std::memcmp(bytes, original, kPageBytes) == 0; }
	bool Replaced() const
	{
		for(const auto& rewrite : kRewrites)
			if(std::memcmp(bytes + rewrite.offset, rewrite.bytes, rewrite.wide)) return false;
		return true;
	}
	// Every span but the one at skip holds its replacement.
	bool ReplacedExcept(std::size_t skip) const
	{
		for(const auto& rewrite : kRewrites)
			if(rewrite.offset != skip && std::memcmp(bytes + rewrite.offset, rewrite.bytes, rewrite.wide)) return false;
		return true;
	}
	// Another writer patches span B's first byte through its own protection.
	void Foreign(unsigned char value)
	{
		DWORD was = 0, ignored = 0;
		VirtualProtect(bytes, kPageBytes, PAGE_EXECUTE_READWRITE, &was);
		bytes[0x712] = value;
		VirtualProtect(bytes, kPageBytes, was, &ignored);
	}
};

static void Load(Patch& patch, TestPage& page)
{
	for(const auto& rewrite : kRewrites) patch.Add(page.bytes, rewrite.offset, rewrite.bytes, rewrite.wide);
}

// Calls that may write a protected page run under SEH: an access violation
// is a result (-1), not a crash of the oracle.
struct Call { Patch* patch; FaultPage* io; };
static int Guarded(bool (*body)(Call&), Call& call)
{
	__try { return body(call) ? 1 : 0; }
	__except(GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) { return -1; }
}
static int Apply(Patch& patch, FaultPage& io)
{
	Call call{&patch, &io};
	return Guarded([](Call& c) { return c.patch->Apply(*c.io); }, call);
}
static int Revert(Patch& patch, FaultPage& io)
{
	Call call{&patch, &io};
	return Guarded([](Call& c) { return c.patch->Revert(*c.io); }, call);
}

static void ReviewedBytes()
{
	Check(kSpanCount == 4, "four reviewed spans");
	Check(kRewrites[0].offset == 0x6eb && kRewrites[0].wide == 16, "span A at 0x6eb, 16 bytes");
	Check(kRewrites[1].offset == 0x712 && kRewrites[1].wide == 8, "span B at 0x712, 8 bytes");
	Check(kRewrites[2].offset == 0x977 && kRewrites[2].wide == 16, "span C at 0x977, 16 bytes");
	Check(kRewrites[3].offset == 0x9ea && kRewrites[3].wide == 16, "span D at 0x9ea, 16 bytes");
	// A later edit to any replacement byte fails this digest.
	{
		unsigned char all[64];
		std::size_t at = 0;
		for(const auto& rewrite : kRewrites) {
			std::memcpy(all + at, rewrite.bytes, rewrite.wide);
			at += rewrite.wide;
		}
		Check(at == 56, "the four spans total 56 bytes");
		Check(Hash(all, at) == 0xbb61d12bu, "reviewed replacement bytes are unchanged");
	}
	// The rewrite must not touch the five ASLR operands of loop B.
	constexpr std::size_t operands[] = {0x8fb, 0x917, 0x94f, 0x962, 0x9a1};
	for(const auto& rewrite : kRewrites)
		for(const std::size_t operand : operands)
			Check(!(rewrite.offset < operand && operand < rewrite.offset + rewrite.wide),
				"a span never covers a normalized ASLR operand");

	// The API-site guard lifts page offsets to image RVAs; a site inside the
	// reviewed span refuses, a site outside it does not.
	{
		struct Site { std::size_t rva; std::size_t size; };
		const Site inside[] = {{0x2266f0, 8}};
		const Site before[] = {{0x2266f0, 8}};
		const Site after[] = {{0x226700, 4}};
		Check(OverlapsApiSite(0x6eb, 16, inside), "an API site inside a reviewed span is refused");
		Check(!OverlapsApiSite(0x712, 8, before), "a site that ends before the span is allowed");
		Check(!OverlapsApiSite(0x712, 8, after), "a site that starts after the span is allowed");
		for(const auto& rewrite : kRewrites)
			Check(!OverlapsApiSite(rewrite.offset, rewrite.wide, vrv::engine185::ApiSites),
				"no reviewed span overlaps a real verified API site");
	}
}

// The T-1089 checks on plain memory with an always-successful backend.
static void PlainMemory()
{
	unsigned char page[kPageBytes];
	std::memset(page, 0xcc, sizeof page);
	unsigned char original[kPageBytes];
	std::memcpy(original, page, sizeof page);
	Patch patch;
	NullPage io;
	Check(!patch.Applied() && patch.Count() == 0, "a new patch is empty");
	Check(!patch.Apply(io), "an empty patch applies nothing");
	for(const auto& rewrite : kRewrites)
		Check(patch.Add(page, rewrite.offset, rewrite.bytes, rewrite.wide), "each reviewed span adds");
	Check(patch.Count() == 4, "all four spans are held");
	Check(patch.Matches(false), "the page still carries the bytes it was read with");
	Check(!patch.Add(page, 0x6eb, kAfterA, sizeof kAfterA), "an overlapping span is refused");
	Check(!patch.Add(page, kPageBytes - 4, kAfterA, sizeof kAfterA), "a span past the page is refused");
	Check(!patch.Add(page, 0x100, kAfterA, kSpanWide + 1), "a span wider than the slot is refused");
	{
		unsigned char other[kPageBytes] = {};
		Check(!patch.Add(other, 0x100, kAfterA, sizeof kAfterA), "a span on another page is refused");
	}
	Check(patch.Apply(io) && patch.Applied(), "the reviewed page applies");
	Check(patch.Matches(true), "every replacement byte is in place");
	Check(std::memcmp(page + 0x6eb, kAfterA, sizeof kAfterA) == 0, "span A wrote its reviewed bytes");
	Check(patch.Apply(io), "a second install is a no-op");
	Check(patch.Revert(io) && !patch.Applied(), "revert releases the patch");
	Check(std::memcmp(page, original, sizeof page) == 0, "revert restores every byte exactly");
	Check(patch.Revert(io), "revert on an inactive patch is a no-op");

	Patch drifted;
	for(const auto& rewrite : kRewrites)
		Check(drifted.Add(page, rewrite.offset, rewrite.bytes, rewrite.wide), "spans add to the second patch");
	page[0x712] ^= 0xff;
	Check(!drifted.Apply(io), "a page changed under the patch is refused");
	Check(!drifted.Applied(), "a refused page stays native");
	page[0x712] ^= 0xff;
#ifdef RS_LEDGER_API
	// T-1100: a span that changed before the write is someone else's for the
	// rest of the patch's life, even once it changes back.
	Check(!drifted.Apply(io) && drifted.Current() == State::Conflict && std::memcmp(page, original, sizeof page) == 0,
		"a page changed before the write stays a conflict after it changes back, and is not written");
	drifted = Patch{};
	for(const auto& rewrite : kRewrites) drifted.Add(page, rewrite.offset, rewrite.bytes, rewrite.wide);
#endif
	Check(drifted.Apply(io) && drifted.Applied(), "the restored page applies again");
	page[0x977] ^= 0x01;
#ifndef RS_TRANSACTION_API
	Check(!drifted.Revert(io) && drifted.Applied(), "a revert refuses a page it no longer owns");
#else
	Check(!drifted.Revert(io) && drifted.Current() == State::Conflict,
		"a revert refuses a page it no longer owns and records the conflict");
	Check(page[0x977] == (kAfterC[0] ^ 0x01), "the foreign byte is left alone");
#endif
}

// Wave II: the transaction against a real protected page.
static void Oracle()
{
	{ // Successful apply and revert, repeated, with the exact protection back.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Check(Apply(patch, io) == 1 && patch.Applied(), "apply on a protected page succeeds");
		Check(page.Replaced(), "every reviewed span is in the page");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "apply leaves the page PAGE_EXECUTE_READ");
		Check(io.flushes >= 1, "apply flushes the instruction cache");
		const int unlocks = io.unlocks;
		Check(Apply(patch, io) == 1 && io.unlocks == unlocks, "a repeated apply is a no-op");
		Check(Revert(patch, io) == 1 && !patch.Applied(), "revert succeeds");
		Check(page.Native(), "revert restores every byte exactly");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "revert leaves the page PAGE_EXECUTE_READ");
		const int again = io.unlocks;
		Check(Revert(patch, io) == 1 && io.unlocks == again, "a repeated revert is a no-op");
	}
	{ // The initial write access is refused: nothing changes.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.unlockFail = -1;
		Check(Apply(patch, io) == 0 && !patch.Applied(), "a refused unlock does not apply");
		Check(page.Native() && Protection(page.bytes) == PAGE_EXECUTE_READ, "a refused unlock leaves the page as found");
		Check(io.locks == 0, "a refused unlock restores no protection it never changed");
		io.Heal();
		Check(Apply(patch, io) == 1 && page.Replaced(), "the next apply after a refused unlock succeeds");
	}
	{ // The flush fails after the write: roll back while the page is writable.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.flushFail = -1;
		const int result = Apply(patch, io);
		Check(result != -1, "a failed flush never makes the rollback write a protected page");
		Check(result == 0 && !patch.Applied(), "a failed flush does not apply");
		Check(page.Native(), "a failed flush puts every original byte back");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "a failed flush still restores the original protection");
#ifdef RS_TRANSACTION_API
		Check(patch.Current() == State::Pending && patch.FlushOwed() && !patch.Unlocked(),
			"a persistent flush failure is owed, not forgotten");
		patch.Clear();
		Check(patch.Count() == 4, "clear keeps a patch that still owes a flush");
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Inactive && !patch.FlushOwed(), "the owed flush is settled once it works");
#endif
		io.Heal();
		Check(Apply(patch, io) == 1 && page.Replaced(), "apply succeeds after the flush recovers");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the recovered apply restores PAGE_EXECUTE_READ");
	}
	{ // A transient flush failure is retried at once.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.flushFail = 1;
		Check(Apply(patch, io) == 1 && page.Replaced(), "a transient flush failure is retried");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the retried apply restores PAGE_EXECUTE_READ");
	}
	{ // The protection cannot be restored after apply: roll back, owe the protection.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = -1;
		Check(Apply(patch, io) == 0 && !patch.Applied(), "an unrestorable protection does not apply");
		Check(page.Native(), "an unrestorable protection rolls the original bytes back");
#ifdef RS_TRANSACTION_API
		Check(patch.Current() == State::Pending && patch.Unlocked(), "the owed protection is tracked");
		Check(patch.SavedProtection() == PAGE_EXECUTE_READ, "the saved protection is the one the page had");
		Check(!patch.Add(page.bytes, 0x100, kAfterA, 4), "a patch that owes protection takes no new span");
		Check(Revert(patch, io) == 0, "revert reports the debt while the protection stays refused");
		Check(patch.SavedProtection() == PAGE_EXECUTE_READ, "a retry never saves the writable state as original");
#endif
		io.Heal();
		Check(Revert(patch, io) == 1, "revert settles once the protection call works");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the original protection comes back after the failure heals");
		Check(page.Native(), "the settled page is native");
		Check(Apply(patch, io) == 1 && page.Replaced() && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"the patch installs again after a failed restoration, with the original protection");
	}
	{ // The protection fails once: the patch applies on the retry.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = 1;
		Check(Apply(patch, io) == 1 && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"a transient protection failure is retried");
	}
	{ // An apply whose protection failed must not save the writable state as original.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = -1;
		Apply(patch, io);
		io.Heal();
		Check(Apply(patch, io) == 1, "the second apply succeeds");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the second apply restores the first-seen protection");
	}
	{ // Revert cannot restore the protection: original bytes, honest state.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.lockFail = -1;
		Check(Revert(patch, io) == 0, "a revert whose protection fails reports failure");
		Check(page.Native(), "the failed revert still put the original bytes back");
		Check(!patch.Applied() || patch.Matches(true), "the patch never claims active over original bytes");
#ifdef RS_TRANSACTION_API
		Check(patch.Current() == State::Pending, "the failed revert owes the protection");
#endif
		io.Heal();
		Revert(patch, io);
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the owed protection is restored when it heals");
	}
	{ // Revert's flush fails for good: protection still returns, flush is owed.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.flushFail = -1;
		Check(Revert(patch, io) == 0, "a revert whose flush fails reports failure");
		Check(page.Native() && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"the revert still leaves native bytes under the original protection");
#ifdef RS_TRANSACTION_API
		Check(patch.Current() == State::Pending && patch.FlushOwed(), "the flush is owed");
#endif
	}
	{ // Revert cannot get write access: the replacement stays, intact.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.unlockFail = -1;
		Check(Revert(patch, io) == 0 && patch.Applied(), "a refused revert unlock keeps the patch active");
		Check(page.Replaced() && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"a refused revert unlock leaves the verified replacement and protection");
		io.Heal();
		Check(Revert(patch, io) == 1 && page.Native(), "the next revert succeeds");
	}
	{ // Another writer changes a span while the patch is active.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		page.Foreign(0x90);
		Check(Apply(patch, io) != 1, "apply does not report active over changed bytes");
		Check(Revert(patch, io) != 1, "revert refuses bytes it did not write");
		Check(page.bytes[0x712] == 0x90, "the foreign byte is left alone");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the conflict leaves the protection intact");
#ifdef RS_TRANSACTION_API
		Check(patch.Current() == State::Conflict, "the conflict is recorded");
		patch.Clear();
		Check(patch.Count() == 4 && patch.Current() == State::Conflict, "clear keeps the conflict for this process");
#endif
	}
#ifdef RS_TRANSACTION_API
	{ // A debt that meets a foreign writer: conflict, and the debt is still settled.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = -1;
		Apply(patch, io);
		Check(patch.Current() == State::Pending && patch.Unlocked(), "a refused protection is owed");
		page.bytes[0x712] ^= 0x33; // the page is still writable
		patch.Recover(io);
		Check(patch.Current() == State::Conflict && patch.Unlocked(), "a foreign write over owed protection is a conflict that keeps the debt");
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Conflict && !patch.Unlocked() && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"the conflict still gives the original protection back");
	}
	{ // A writer racing the protection call: the patch does not claim the bytes.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.raceOnLock = page.bytes + 0x977;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict, "bytes changed during apply's protection call are a conflict");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the raced apply leaves the original protection");
	}
	{ // A writer racing the revert's protection call.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.raceOnLock = page.bytes + 0x6eb;
		Check(Revert(patch, io) == 0 && patch.Current() == State::Conflict, "bytes changed during revert's protection call are a conflict");
	}
	{ // Retries run out in the write, then the rollback's own retry works.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = Patch::kAttempts;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Inactive, "the rollback settles when its retry works");
		Check(page.Native() && Protection(page.bytes) == PAGE_EXECUTE_READ, "the settled rollback is exact");
		io.Heal();
		io.flushFail = Patch::kAttempts;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Inactive && page.Native(), "a flush that recovers in the rollback leaves a clean native page");
		io.Heal();
		io.unlockFail = Patch::kAttempts - 1;
		Check(Apply(patch, io) == 1, "an unlock that works on the last attempt applies");
		Revert(patch, io);
	}
	// Failure paths keep the exact protection too.
	for(const DWORD protection : {DWORD(PAGE_READONLY), DWORD(PAGE_EXECUTE_READWRITE)}) {
		TestPage page(protection);
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = -1;
		Apply(patch, io);
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Inactive && Protection(page.bytes) == protection, "a settled failure restores the exact original protection");
		Apply(patch, io);
		io.lockFail = -1;
		Revert(patch, io);
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Inactive && Protection(page.bytes) == protection && page.Native(),
			"a settled failed revert restores the exact original protection");
	}
#endif
#ifdef RS_TRANSACTION_API
	// T-1100 wave II: a foreign writer at each transaction boundary. Bytes the
	// patch did not write are never overwritten, the conflict is kept, and
	// owed protection or flush survives it.
	{ // The audit's case: a writer changes a span during the flush, and the
	  // flush fails every attempt. The rollback must not write over it.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.flushFail = -1;
		io.raceOnFlush = page.bytes + 0x712;
		const int result = Apply(patch, io);
		Check(result == 0, "a foreign write during a failing flush does not apply");
		Check(page.bytes[0x712] == (kAfterB[0] ^ 0x5a), "the rollback leaves the foreign byte written during the flush");
		Check(patch.Current() == State::Conflict, "a foreign write during the flush is kept as a conflict");
		Check(patch.Current() != State::Inactive, "no clean inactive state after an unresolved conflict");
		Check(page.ReplacedExcept(0x712), "no other span is half restored: the rollback writes nothing");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ && !patch.Unlocked(), "the conflict still gives the protection back");
		Check(patch.FlushOwed(), "the failing flush stays owed through the conflict");
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Conflict && !patch.FlushOwed(), "the owed flush settles and the conflict stays");
		Check(Apply(patch, io) == 0 && page.bytes[0x712] == (kAfterB[0] ^ 0x5a), "a conflict is never written again");
	}
	{ // A writer changes a span while write access is being taken.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		const unsigned char found = page.bytes[0x977];
		io.raceOnUnlock = page.bytes + 0x977;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict, "a foreign write during the unlock is a conflict");
		Check(page.bytes[0x977] == (found ^ 0x5a), "the replacement is not written over the foreign byte");
		Check(!page.Replaced() && std::memcmp(page.bytes + 0x6eb, page.original + 0x6eb, 16) == 0,
			"nothing is written after a foreign write during the unlock");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ && !patch.Unlocked(), "the protection comes back after the refused write");
	}
	{ // A writer changes a span during a failing protection call: the rollback
	  // must not write, and the owed protection must stay owed.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = -1;
		io.raceOnLock = page.bytes + 0x6eb;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict, "a foreign write during a failing protection call is a conflict");
		Check(page.bytes[0x6eb] == (kAfterA[0] ^ 0x5a), "the rollback leaves the foreign byte written during the protection call");
		Check(patch.Unlocked(), "the protection stays owed through the conflict");
		io.Heal();
		patch.Recover(io);
		Check(patch.Current() == State::Conflict && !patch.Unlocked() && Protection(page.bytes) == PAGE_EXECUTE_READ,
			"the owed protection settles and the conflict stays");
	}
	{ // A writer changes a span while the revert takes write access.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.raceOnUnlock = page.bytes + 0x9ea;
		Check(Revert(patch, io) == 0 && patch.Current() == State::Conflict, "a foreign write during the revert's unlock is a conflict");
		Check(page.bytes[0x9ea] == (kAfterD[0] ^ 0x5a), "the revert leaves the foreign byte");
		Check(page.ReplacedExcept(0x9ea), "the revert restores no span next to a foreign one");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ && !patch.Unlocked(), "the refused revert gives the protection back");
	}
	{ // A writer changes a restored byte during the rollback's own flush.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.lockFail = Patch::kAttempts;
		io.raceFlushSkip = 1;
		io.raceOnFlush = page.bytes + 0x977;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict, "a foreign write during the rollback is a conflict");
		Check(page.bytes[0x977] == (page.original[0x977] ^ 0x5a), "the foreign byte written during the rollback stays");
		Check(Protection(page.bytes) == PAGE_EXECUTE_READ, "the rollback conflict leaves the original protection");
	}
	{ // A writer changes a span during the apply's successful flush.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		io.raceOnFlush = page.bytes + 0x712;
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict, "a foreign write during a working flush is a conflict");
		Check(page.bytes[0x712] == (kAfterB[0] ^ 0x5a), "the foreign byte written during a working flush stays");
	}
	{ // A writer changes a restored byte while the revert's flush keeps
	  // failing: the debt stays owed and the state is a conflict, not pending.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Apply(patch, io);
		io.flushFail = -1;
		io.raceOnFlush = page.bytes + 0x6eb;
		Check(Revert(patch, io) == 0 && patch.Current() == State::Conflict,
			"a foreign write during a failing revert flush is a conflict, not pending");
		Check(page.bytes[0x6eb] == (page.original[0x6eb] ^ 0x5a) && patch.FlushOwed() && !patch.Unlocked() &&
			Protection(page.bytes) == PAGE_EXECUTE_READ, "the foreign byte stays, the flush stays owed, the protection is back");
	}
	{ // A span changed after it was checked and before the write: a conflict
	  // before anything is unlocked.
		TestPage page;
		Patch patch;
		FaultPage io;
		Load(patch, page);
		page.Foreign(0x33);
		Check(Apply(patch, io) == 0 && patch.Current() == State::Conflict && io.unlocks == 0 && page.bytes[0x712] == 0x33,
			"a span changed before the write is a conflict and nothing is unlocked");
	}
#endif
	{ // Five mission lifecycles on one page.
		TestPage page;
		FaultPage io;
		bool exact = true;
		for(int mission = 0; mission < 5; ++mission) {
			Patch patch;
			Load(patch, page);
			exact &= Apply(patch, io) == 1 && page.Replaced() && Protection(page.bytes) == PAGE_EXECUTE_READ;
			exact &= Revert(patch, io) == 1 && page.Native() && Protection(page.bytes) == PAGE_EXECUTE_READ;
		}
		Check(exact, "five apply/revert lifecycles keep exact bytes and protection");
	}
	{ // Partial initialization: a span table that did not finish is cleared.
		TestPage page;
		Patch patch;
		FaultPage io;
		Check(patch.Add(page.bytes, kRewrites[0].offset, kRewrites[0].bytes, kRewrites[0].wide), "first span adds");
		Check(!patch.Add(page.bytes, kRewrites[0].offset, kRewrites[0].bytes, kRewrites[0].wide), "a repeated span is refused");
		patch.Clear();
		Check(patch.Count() == 0, "an inactive partial patch clears");
		Load(patch, page);
		Check(Apply(patch, io) == 1 && page.Replaced(), "the full table applies after a partial one");
		Revert(patch, io);
	}
	// The exact protection comes back for every protection the page may carry.
	for(const DWORD protection : {DWORD(PAGE_EXECUTE_READ), DWORD(PAGE_READONLY), DWORD(PAGE_EXECUTE_READWRITE)}) {
		TestPage page(protection);
		Patch patch;
		FaultPage io;
		Load(patch, page);
		Check(Apply(patch, io) == 1 && Protection(page.bytes) == protection, "apply restores the exact original protection");
		Check(Revert(patch, io) == 1 && Protection(page.bytes) == protection, "revert restores the exact original protection");
	}
}

#ifdef RS_TRANSACTION_API
// Install refuses off the thread that owns the game window.
static void MainThread()
{
	Check(!OnEngineMainThread(), "a thread without a visible top-level window is not the engine main thread");
	WNDCLASSW type = {};
	type.lpfnWndProc = DefWindowProcW;
	type.hInstance = GetModuleHandleW(nullptr);
	type.lpszClassName = L"VrvRenderStoreThreadProbe";
	RegisterClassW(&type);
	HWND window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, type.lpszClassName, L"", WS_POPUP,
		-32000, -32000, 1, 1, nullptr, nullptr, type.hInstance, nullptr);
	if(!window) {
		std::printf("No desktop window could be made: main-thread check skipped.\n");
		return;
	}
	ShowWindow(window, SW_SHOWNOACTIVATE);
	Check(OnEngineMainThread(), "the thread that owns the visible game window is the main thread");
	bool other = true;
	std::thread([&other] { other = OnEngineMainThread(); }).join();
	Check(!other, "another thread of the process is not the main thread");
	DestroyWindow(window);
}
#endif

#ifdef RS_LEDGER_API
// Install and Remove steps on an image whose render page is a real page.
struct FakeImage {
	unsigned char* image = nullptr;
	explicit FakeImage(const unsigned char* sourcePage)
	{
		image = static_cast<unsigned char*>(VirtualAlloc(nullptr, kPageRva + kPageBytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
		if(!image) { std::fprintf(stderr, "FAIL: VirtualAlloc image\n"); std::exit(2); }
		unsigned char* page = image + kPageRva;
		std::memcpy(page, sourcePage, kPageBytes);
		// The capture was dumped at 0xde0000; move loop B's absolute operands.
		constexpr std::size_t operands[] = {0x8fb, 0x917, 0x94f, 0x962, 0x9a1};
		for(std::size_t operand : operands) {
			unsigned address = 0;
			std::memcpy(&address, page + operand, sizeof address);
			address += static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(image)) - 0xde0000u;
			std::memcpy(page + operand, &address, sizeof address);
		}
		DWORD ignored = 0;
		VirtualProtect(page, kPageBytes, PAGE_EXECUTE_READ, &ignored);
	}
	~FakeImage() { VirtualFree(image, 0, MEM_RELEASE); }
	FakeImage(const FakeImage&) = delete;
	FakeImage& operator=(const FakeImage&) = delete;
	unsigned char* Page() const { return image + kPageRva; }
	bool Replaced() const
	{
		for(const auto& rewrite : kRewrites)
			if(std::memcmp(Page() + rewrite.offset, rewrite.bytes, rewrite.wide)) return false;
		return true;
	}
	void Foreign(std::size_t offset)
	{
		DWORD was = 0, ignored = 0;
		VirtualProtect(Page(), kPageBytes, PAGE_EXECUTE_READWRITE, &was);
		Page()[offset] ^= 0x01;
		VirtualProtect(Page(), kPageBytes, was, &ignored);
	}
};

// The process ledger in memory: what one mission DLL leaves, the next reads.
struct MemoryBook {
	int found = 0;
	Entry entry;
	int read(Entry& out) const
	{
		if(found > 0) out = entry;
		return found;
	}
	bool write(const Entry& in)
	{
		entry = in;
		found = 1;
		return true;
	}
};

// A ledger that takes the first `pass` writes and refuses every later one.
struct RefusingBook : MemoryBook {
	int pass = 0;
	bool write(const Entry& in)
	{
		if(pass <= 0) return false;
		--pass;
		return MemoryBook::write(in);
	}
};

struct NoSite { std::size_t rva; std::size_t size; };
static const NoSite kNoSites[] = {{0, 0}};

// A ledger that refuses to record a restore that still owes the protection
// (the refused record of BZEA audit VI, wave II) and takes every other one.
// A BZEA 4 journal names the state before the restore, so it is taken.
struct DebtRefusingBook : MemoryBook {
	bool refuse = true;
	bool write(const Entry& in)
	{
		if(refuse && in.debt.state == State::Pending && in.debt.unlocked) return false;
		return MemoryBook::write(in);
	}
};

#ifdef RS_JOURNAL_API
// A ledger that takes every journal and refuses every commit.
struct CommitRefusingBook : MemoryBook {
	bool refuse = true;
	bool write(const Entry& in)
	{
		if(refuse && !in.journal) return false;
		return MemoryBook::write(in);
	}
};

// T-1106: the write-ahead journal and record generations.
static void JournalCases(const unsigned char* capturedPage)
{
	const auto& sites = vrv::engine185::ApiSites;
	{ // Generations grow with every record; a call that changes nothing writes none.
		FakeImage image(capturedPage);
		FaultPage io;
		MemoryBook book;
		Patch patch;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active && book.entry.generation == 2 &&
			!book.entry.journal && patch.Generation() == 2, "an install writes a journal (1) and a commit (2)");
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active && book.entry.generation == 2,
			"an install that changes nothing writes no record");
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Restored && book.entry.generation == 4 && !book.entry.journal,
			"a remove writes a journal (3) and a commit (4)");
	}
	{ // Two owners alive at once: the one that lags takes the newer record over.
		FakeImage image(capturedPage);
		FaultPage io;
		MemoryBook book;
		Patch a, b;
		Check(InstallOn(a, image.image, io, sites, book, true, 1) == Result::Active, "owner A applies");
		Check(RemoveOn(b, image.Page(), io, book, 1, true) == Result::Restored, "owner B takes A's record over and restores");
		Check(InstallOn(a, image.image, io, sites, book, true, 1) == Result::Active && image.Replaced() && book.entry.generation == 6,
			"owner A takes B's newer record over instead of trusting its own older state");
		Check(RemoveOn(a, image.Page(), io, book, 1, true) == Result::Restored, "and restores again");
	}
	{ // A rollback owing the flush, then a refused commit: the next DLL takes the
	  // journal over, the native bytes make it pending, the debts are settled.
		FakeImage image(capturedPage);
		FaultPage io;
		CommitRefusingBook book;
		{
			Patch first;
			io.flushFail = -1;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::LedgerFailed &&
				first.Current() == State::Pending && first.FlushOwed(), "a rollback owing the flush whose commit is refused is reported");
			Check(book.entry.journal && book.entry.debt.unlocked && book.entry.debt.flushOwed && LoopDigestsMatch(image.Page(), image.image),
				"the journal stands over the native bytes with both debts");
		}
		io.Heal();
		book.refuse = false;
		Patch second;
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Active && image.Replaced() &&
			Protection(image.Page()) == PAGE_EXECUTE_READ && !book.entry.journal, "the next DLL settles the journal's debts and applies");
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Restored, "and restores");
	}
	{ // A journal over bytes another writer changed: a conflict that still gives
	  // the protection back and never writes.
		FakeImage image(capturedPage);
		FaultPage io;
		CommitRefusingBook book;
		{
			Patch first;
			io.lockFail = -1;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::LedgerFailed && first.Unlocked(),
				"a rollback owing the protection whose commit is refused is reported");
		}
		image.Page()[0x712] ^= 0x01; // the page is still writable
		const unsigned char foreign = image.Page()[0x712];
		io.Heal();
		book.refuse = false;
		Patch second;
		const int unlocks = io.unlocks;
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Conflict && io.unlocks == unlocks &&
			image.Page()[0x712] == foreign, "a journal over a foreign byte becomes a conflict and nothing is written");
		Check(Protection(image.Page()) == PAGE_EXECUTE_READ && !second.Unlocked() && !second.FlushOwed() &&
			book.entry.debt.state == State::Conflict && !book.entry.debt.unlocked, "the conflict still settles the journal's debts");
	}
	{ // A replacement taken over whose protection cannot be given back is rolled
	  // back under the new owner's own journal; the protection stays owed.
		FakeImage image(capturedPage);
		FaultPage io;
		CommitRefusingBook book;
		{
			Patch first;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::LedgerFailed && image.Replaced(),
				"the first DLL applies and its commit is refused");
		}
		book.refuse = false;
		io.lockFail = -1;
		Patch second;
		const Result result = InstallOn(second, image.image, io, sites, book, true, 1);
		Check(result == Result::Pending && LoopDigestsMatch(image.Page(), image.image) && second.Unlocked(),
			"a replacement that keeps its debt is rolled back, never reported active");
		Check(!book.entry.journal && book.entry.debt.state == State::Pending && book.entry.debt.unlocked &&
			book.entry.debt.saved == PAGE_EXECUTE_READ, "the commit names the owed original protection");
		io.Heal();
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Active && Protection(image.Page()) == PAGE_EXECUTE_READ,
			"once the protection call works the debt is settled and the patch applies");
		RemoveOn(second, image.Page(), io, book, 1, true);
	}
	{ // Neither the protection nor write access: the replacement stays and is
	  // reported unsettled, never active and never restored.
		FakeImage image(capturedPage);
		FaultPage io;
		CommitRefusingBook book;
		{
			Patch first;
			InstallOn(first, image.image, io, sites, book, true, 1);
		}
		book.refuse = false;
		io.lockFail = -1;
		io.unlockFail = -1;
		Patch second;
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Unsettled && image.Replaced(),
			"an install that can neither settle nor roll back a replacement reports it unsettled");
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Unsettled && image.Replaced(),
			"so does the remove");
		io.Heal();
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Restored && Protection(image.Page()) == PAGE_EXECUTE_READ &&
			LoopDigestsMatch(image.Page(), image.image), "it restores once the calls work");
	}
	{ // The protection changes between the journal and the unlock: nothing is written.
		FakeImage image(capturedPage);
		FaultPage io;
		MemoryBook book;
		Patch patch;
		io.queryLie = PAGE_EXECUTE_READWRITE;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::AccessRefused && patch.Idle() &&
			LoopDigestsMatch(image.Page(), image.image) && Protection(image.Page()) == PAGE_EXECUTE_READ,
			"a protection that differs from the journal's stops the write and is given back");
		Check(book.entry.debt.state == State::Inactive && !book.entry.journal, "the refusal is committed");
	}
	{ // A page whose protection cannot be read is not journaled and not written.
		FakeImage image(capturedPage);
		FaultPage io;
		MemoryBook book;
		Patch patch;
		io.queryFail = -1;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::LedgerFailed && io.unlocks == 0 && book.found == 0,
			"an unreadable protection refuses the journal and the write");
	}
	{ // Mission DLL changes in a row: each takes the last one's record over.
		FakeImage image(capturedPage);
		FaultPage io;
		MemoryBook book;
		bool exact = true;
		unsigned long generation = 0;
		for(int mission = 0; mission < 6; ++mission) {
			Patch dll;
			const bool install = mission % 2 == 0;
			exact &= install ? InstallOn(dll, image.image, io, sites, book, true, 1) == Result::Active && image.Replaced()
				: RemoveOn(dll, image.Page(), io, book, 1, true) == Result::Restored && LoopDigestsMatch(image.Page(), image.image);
			exact &= book.entry.generation > generation && !book.entry.journal && Protection(image.Page()) == PAGE_EXECUTE_READ;
			generation = book.entry.generation;
		}
		Check(exact, "six mission DLLs in a row hand the page over exactly");
	}
}
#endif

// T-1106: BZEA audit VI, wave II, the exact reproduction. The restore puts
// the original bytes back, the protection call keeps failing, and the ledger
// refuses the record of the owed protection. Once both heal, the next Remove
// must settle the debt: the T-1100 header adopted the older ACTIVE record,
// became a debt-free conflict and left the page writable.
static void AuditSix(const unsigned char* capturedPage)
{
	const auto& sites = vrv::engine185::ApiSites;
	{
		FakeImage image(capturedPage);
		FaultPage io;
		DebtRefusingBook book;
		Patch patch;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active && book.entry.debt.state == State::Active,
			"audit VI: the patch applies and the ledger records it active");
		io.lockFail = -1;
		const Result first = RemoveOn(patch, image.Page(), io, book, 1, true);
		const State firstState = patch.Current();
		const bool firstOwed = patch.Unlocked();
		const DWORD firstProtection = Protection(image.Page());
		io.Heal();
		book.refuse = false;
		const Result second = RemoveOn(patch, image.Page(), io, book, 1, true);
		std::printf("audit VI repro: first %s, state=%s, owed=%d, protection=%lx; second %s, state=%s, owed=%d, protection=%lx\n",
			Describe(first), Name(firstState), firstOwed ? 1 : 0, firstProtection,
			Describe(second), Name(patch.Current()), patch.Unlocked() ? 1 : 0, Protection(image.Page()));
		Check(first == Result::LedgerFailed, "audit VI: the refused record is reported");
		Check(firstState == State::Pending && firstOwed && LoopDigestsMatch(image.Page(), image.image),
			"audit VI: the original bytes are back and the protection is owed");
		Check(second == Result::Restored, "audit VI: the next remove settles the owed protection instead of adopting the older record");
		Check(patch.Current() == State::Inactive && !patch.Unlocked() && !patch.FlushOwed(), "audit VI: nothing is owed after the settle");
		Check(Protection(image.Page()) == PAGE_EXECUTE_READ, "audit VI: the original protection is back");
		Check(book.entry.debt.state == State::Inactive && !book.entry.debt.unlocked && !book.entry.debt.flushOwed,
			"audit VI: the ledger is reconciled with the page");
	}
	{ // The same across a mission DLL change: the DLL that owed it unloads.
		FakeImage image(capturedPage);
		FaultPage io;
		DebtRefusingBook book;
		{
			Patch first;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Active, "audit VI: the first DLL applies");
			io.lockFail = -1;
			Check(RemoveOn(first, image.Page(), io, book, 1, true) == Result::LedgerFailed, "audit VI: the first DLL's record is refused");
		}
		io.Heal();
		book.refuse = false;
		Patch second;
		const Result result = RemoveOn(second, image.Page(), io, book, 1, true);
		Check(result == Result::Restored && second.Current() == State::Inactive && !second.Unlocked(),
			"audit VI: the next mission DLL settles the debt the unloaded one owed");
		Check(Protection(image.Page()) == PAGE_EXECUTE_READ && LoopDigestsMatch(image.Page(), image.image),
			"audit VI: native bytes under the original protection after the DLL change");
	}
#ifdef RS_JOURNAL_API
	JournalCases(capturedPage);
#endif
}

static void Requests()
{
	Check(ParseRequest(nullptr) == Request::Default && ParseRequest("") == Request::Default, "unset keeps the build default");
	Check(ParseRequest("1") == Request::On && ParseRequest("on") == Request::On && ParseRequest("ON") == Request::On,
		"1 and on ask for the accelerator");
	Check(ParseRequest("0") == Request::Off && ParseRequest("off") == Request::Off && ParseRequest("Off") == Request::Off,
		"0 and off refuse it");
	for(const char* value : {"10", "01", "1x", "0 ", " 1", "onx", "offf", "yes", "true", "-1"})
		Check(ParseRequest(value) == Request::Invalid, "a value that only starts like 1, 0, on or off is ignored");
	Check(kDefaultRequested, "the accelerator is on by default (owner, 13 December 2026)");
	Check(Requested(Request::Default) && Requested(Request::Invalid) && Requested(Request::On) && !Requested(Request::Off),
		"only an explicit off turns it off");
	Check(std::strstr(Source(Request::Invalid), "ignored") != nullptr, "an ignored value is named in the log");
}

static void Ledger()
{
	Entry entry;
	entry.page = 0x1226000;
#ifdef RS_JOURNAL_API
	entry.generation = 3;
#endif
	entry.debt.state = State::Pending;
	entry.debt.saved = PAGE_EXECUTE_READ;
	entry.debt.unlocked = true;
	entry.debt.flushOwed = false;
	entry.thread = 4242;
	entry.process = GetCurrentProcessId();
	char text[kLedgerText];
	Check(Format(entry, text, sizeof text), "a ledger entry formats");
	Entry back;
	Check(Parse(text, back) && back.page == entry.page && back.debt.state == State::Pending && back.debt.saved == PAGE_EXECUTE_READ &&
		back.debt.unlocked && !back.debt.flushOwed && back.thread == 4242 && back.process == entry.process,
		"a ledger entry reads back exactly");
	char other[kLedgerText];
	std::snprintf(other, sizeof other, "%s ", text);
	Check(!Parse(other, back), "trailing text is not a ledger");
#ifdef RS_JOURNAL_API
	Check(Parse("BZEA4 page=1226000 gen=7 journal=1 state=1 saved=20 unlocked=1 flush=1 thread=1 process=9", back) &&
		back.generation == 7 && back.journal && back.debt.state == State::Active, "the reference BZEA4 journal line reads");
	Check(Parse("BZEA4 page=1226000 gen=8 journal=0 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back) &&
		back.generation == 8 && !back.journal, "the reference BZEA4 commit line reads");
	Check(!Parse("BZEA3 page=1226000 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back),
		"a BZEA3 ledger (no generation, no journal) is not read");
	Check(!Parse("BZEA4 page=1226000 gen=0 journal=0 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back),
		"a ledger without a generation is not read");
	Check(!Parse("BZEA4 page=1226000 gen=2 journal=2 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back),
		"a journal flag other than 0 or 1 is not read");
	Check(!Parse("BZEA4 page=1226000 gen=2 journal=0 state=7 saved=20 unlocked=0 flush=0 thread=1 process=9", back), "an unknown state is not read");
	Check(!Parse("BZEA4 page=0 gen=2 journal=0 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back), "a ledger without a page is not read");
	Check(!Parse("BZEA4 page=1226000 gen=2 journal=0 state=1 saved=20 unlocked=0 flush=0 thread=1 process=0", back),
		"a ledger without a process is not read");
	Check(!Parse("BZEA4 page=1226000 gen=2 journal=0 state=1 saved=20 unlocked=0 flush=0 thread=1", back), "a ledger missing a field is not read");
#else
	Check(Parse("BZEA3 page=1226000 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back),
		"the reference ledger line reads");
	Check(!Parse("BZEA2 page=1226000 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back),
		"another BZEA version's ledger is not read");
	Check(!Parse("BZEA3 page=1226000 state=7 saved=20 unlocked=0 flush=0 thread=1 process=9", back), "an unknown state is not read");
	Check(!Parse("BZEA3 page=0 state=1 saved=20 unlocked=0 flush=0 thread=1 process=9", back), "a ledger without a page is not read");
	Check(!Parse("BZEA3 page=1226000 state=1 saved=20 unlocked=0 flush=0 thread=1 process=0", back),
		"a ledger without a process is not read");
	Check(!Parse("BZEA3 page=1226000 state=1 saved=20 unlocked=0 flush=0 thread=1", back), "a ledger missing a field is not read");
#endif
	Check(!Parse("", back) && !Parse(nullptr, back), "empty text is not a ledger");
	ProcessLedger process;
	SetEnvironmentVariableA(kLedgerName, nullptr);
	Check(process.read(back) == 0, "no process ledger reads as none");
	Entry unstamped = entry;
	unstamped.process = 0;
	Check(process.write(unstamped) && process.read(back) == 1 && back.thread == 4242 && back.process == GetCurrentProcessId(),
		"the process ledger survives in the environment block, stamped with this process");
	Entry parent = entry;
	parent.process = GetCurrentProcessId() + 4;
	char inherited[kLedgerText];
	Check(Format(parent, inherited, sizeof inherited) && SetEnvironmentVariableA(kLedgerName, inherited) != FALSE,
		"a parent process's ledger is set up");
	back = Entry{};
	Check(process.read(back) == 0 && back.thread == 0, "a ledger inherited from another process reads as none");
	Check(process.write(entry) && process.read(back) == 1, "this process's first write replaces an inherited ledger");
	SetEnvironmentVariableA(kLedgerName, "someone else's");
	Check(process.read(back) == -1, "a process ledger this build cannot read is reported");
	SetEnvironmentVariableA(kLedgerName, nullptr);
}

static void Lifecycle(const unsigned char* capturedPage)
{
	{ // A page that does not match the reviewed loops is left alone.
		TestPage page;
		FakeImage image(page.bytes);
		unsigned char before[kPageBytes];
		std::memcpy(before, image.Page(), kPageBytes);
		Patch patch;
		FaultPage io;
		MemoryBook book;
		Check(InstallOn(patch, image.image, io, kNoSites, book, true, 1) == Result::DigestMismatch, "an unknown render page refuses");
		Check(std::memcmp(before, image.Page(), kPageBytes) == 0 && io.unlocks == 0, "a refused install changes nothing");
		Check(book.found == 0, "a refused install leaves no ledger");
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Idle, "remove after a refused install is idle");
	}
	if(!capturedPage) {
		std::printf("Captured public185 page not given: install lifecycle on reviewed loops skipped.\n");
		return;
	}
	for(const auto& rewrite : kRewrites)
		Check(std::memcmp(capturedPage + rewrite.offset, rewrite.original, rewrite.wide) == 0,
			"each reviewed original span equals the captured public185 bytes");
	FakeImage image(capturedPage);
	Check(LoopDigestsMatch(image.Page(), image.image), "the captured page matches both loop digests at any base");
	const auto& sites = vrv::engine185::ApiSites;
	{
		FaultPage io;
		MemoryBook book;
		Patch patch;
		for(int mission = 0; mission < 3; ++mission) {
			Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active, "install applies on the captured page");
			Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active, "a second install (Load after InitialSetup) stays active");
			Check(Protection(image.Page()) == PAGE_EXECUTE_READ, "install leaves PAGE_EXECUTE_READ");
			Check(book.found == 1 && book.entry.debt.state == State::Active, "the ledger records the active patch");
			Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Restored, "remove restores");
			Check(LoopDigestsMatch(image.Page(), image.image), "the restored page matches the reviewed loops again");
			Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Idle, "a second remove is idle");
		}
		io.lockFail = -1;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Pending, "a failed protection reports pending, not unavailable");
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Pending, "the next mission still reports the debt");
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Pending, "remove reports the debt");
		io.Heal();
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active, "install recovers and applies after the failure heals");
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Restored, "remove restores after recovery");
		io.flushFail = -1;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Pending, "a persistent flush failure reports pending");
		io.Heal();
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Restored, "remove settles the owed flush");
		io.unlockFail = -1;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::AccessRefused, "a refused unlock reports access refused");
		io.Heal();
		io.lockFail = Patch::kAttempts;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::RolledBack, "a write rolled back clean reports rolled back");
		io.Heal();
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::Active, "install after a clean rollback applies");
		io.unlockFail = -1;
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::StillActive, "remove without write access reports the replacement stays");
		io.Heal();
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::Restored, "the next remove restores");
	}
	{ // Mission DLLs unload between missions; the next one takes over the ledger.
		FaultPage io;
		MemoryBook book;
		{
			Patch first;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Active, "the first mission DLL installs");
		} // unloaded without PostRun
		Patch second;
		const int unlocks = io.unlocks;
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Active && io.unlocks == unlocks,
			"the next DLL takes over the active patch without writing");
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Restored && LoopDigestsMatch(image.Page(), image.image),
			"the next DLL restores what the first one wrote");
		Patch third;
		Check(RemoveOn(third, image.Page(), io, book, 1, true) == Result::Idle, "a third DLL finds nothing owed");
	}
	{ // A debt outlives the DLL that owes it.
		FaultPage io;
		MemoryBook book;
		{
			Patch first;
			io.lockFail = -1;
			Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Pending, "the first DLL is left owing the protection");
		}
		Check(book.entry.debt.unlocked && Protection(image.Page()) == PAGE_EXECUTE_READWRITE, "the ledger keeps the owed protection");
		io.Heal();
		Patch second;
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Restored, "the next DLL settles the debt");
		Check(Protection(image.Page()) == PAGE_EXECUTE_READ && LoopDigestsMatch(image.Page(), image.image),
			"the settled page is native under its original protection");
	}
	{ // Turned off: undo what an earlier mission left, write nothing new.
		FaultPage io;
		MemoryBook book;
		Patch first;
		Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Active, "on installs");
		Patch second;
		Check(InstallOn(second, image.image, io, sites, book, false, 1) == Result::Restored && LoopDigestsMatch(image.Page(), image.image),
			"off restores what an earlier mission applied");
		const int unlocks = io.unlocks;
		Patch third;
		Check(InstallOn(third, image.image, io, sites, book, false, 1) == Result::Off && io.unlocks == unlocks,
			"off with nothing owed touches nothing");
		FaultPage clean;
		MemoryBook none;
		Patch fourth;
		Check(InstallOn(fourth, image.image, clean, sites, none, false, 1) == Result::Off && clean.unlocks == 0 && none.found == 0,
			"off without a ledger touches nothing and writes no ledger");
	}
	{ // Remove off the installing and main threads changes nothing.
		FaultPage io;
		MemoryBook book;
		Patch patch;
		Check(InstallOn(patch, image.image, io, sites, book, true, 7) == Result::Active, "installs on thread 7");
		Patch other;
		Check(RemoveOn(other, image.Page(), io, book, 8, false) == Result::WrongThread && image.Replaced(), "remove from another thread is refused");
		Check(RemoveOn(other, image.Page(), io, book, 7, false) == Result::Restored, "remove on the installing thread restores");
	}
	{ // A ledger whose state no transaction leaves is not taken over.
		FakeImage fresh(capturedPage);
		FaultPage io;
		auto refused = [&](State state, bool unlocked, bool flush, unsigned long saved, bool journal = false) {
			MemoryBook book;
			book.found = 1;
			book.entry.page = reinterpret_cast<std::uintptr_t>(fresh.Page());
#ifdef RS_JOURNAL_API
			book.entry.generation = 1;
			book.entry.journal = journal;
#else
			(void)journal;
#endif
			book.entry.debt.state = state;
			book.entry.debt.unlocked = unlocked;
			book.entry.debt.flushOwed = flush;
			book.entry.debt.saved = saved;
			Patch a, b;
			return InstallOn(a, fresh.image, io, sites, book, true, 1) == Result::ForeignLedger &&
				RemoveOn(b, fresh.Page(), io, book, 1, true) == Result::ForeignLedger;
		};
		Check(refused(State::Inactive, true, false, PAGE_EXECUTE_READ), "an inactive ledger owing a protection is refused");
		Check(refused(State::Inactive, false, true, PAGE_EXECUTE_READ), "an inactive ledger owing a flush is refused");
		Check(refused(State::Active, false, true, PAGE_EXECUTE_READ), "an active ledger with a debt is refused");
		Check(refused(State::Pending, true, false, 0), "an owed protection without the one it replaced is refused");
#ifdef RS_JOURNAL_API
		Check(refused(State::Pending, true, true, PAGE_EXECUTE_READ, true), "a journal from a state no transaction starts in is refused");
		Check(refused(State::Conflict, true, true, PAGE_EXECUTE_READ, true), "a journal from a conflict is refused");
		Check(refused(State::Active, false, true, PAGE_EXECUTE_READ, true), "a journal that does not owe the protection is refused");
		Check(refused(State::Inactive, true, false, PAGE_EXECUTE_READ, true), "a journal that does not owe the flush is refused");
		Check(refused(State::Active, true, true, 0, true), "a journal without the protection to give back is refused");
		{
			MemoryBook book;
			book.found = 1;
			book.entry.page = reinterpret_cast<std::uintptr_t>(fresh.Page());
			book.entry.debt.state = State::Active;
			Patch a;
			Check(InstallOn(a, fresh.image, io, sites, book, true, 1) == Result::ForeignLedger, "a record without a generation is refused");
		}
#endif
		Check(io.unlocks == 0 && !fresh.Replaced(), "a refused ledger touches nothing");
	}
	{ // Remove works only on this process image's render page.
		FakeImage fresh(capturedPage);
		FaultPage io;
		MemoryBook book;
		Patch patch;
		Check(InstallOn(patch, fresh.image, io, sites, book, true, 1) == Result::Active, "installs before a remove elsewhere");
		Patch other;
		Check(RemoveOn(other, fresh.Page() + kPageBytes, io, book, 1, true) == Result::ForeignLedger && fresh.Replaced(),
			"a remove for another page leaves the ledger's page alone");
		MemoryBook none;
		Check(RemoveOn(patch, fresh.Page() + kPageBytes, io, none, 1, true) == Result::ForeignLedger && fresh.Replaced(),
			"a remove for another page leaves this DLL's patch alone");
		Check(RemoveOn(patch, fresh.Page(), io, book, 1, true) == Result::Restored, "the remove for its own page restores");
	}
	{ // A ledger that refuses writes: nothing is applied, or it is undone.
		FakeImage fresh(capturedPage);
		FaultPage io;
		RefusingBook book;
		Patch patch;
		Check(InstallOn(patch, fresh.image, io, sites, book, true, 1) == Result::LedgerFailed && io.unlocks == 0 && !fresh.Replaced(),
			"a ledger refusing the first write leaves the page untouched");
		RefusingBook late;
		late.pass = 1;
		Patch second;
		Check(InstallOn(second, fresh.image, io, sites, late, true, 1) == Result::LedgerFailed,
			"a ledger refusing the record after the write is reported");
#ifdef RS_JOURNAL_API
		// T-1106: the journal taken before the write still covers it, so the
		// write stays and nothing more is written while the ledger refuses.
		Check(fresh.Replaced() && Protection(fresh.Page()) == PAGE_EXECUTE_READ && second.Current() == State::Active &&
			late.entry.journal && late.entry.debt.unlocked && late.entry.debt.flushOwed &&
			late.entry.debt.saved == PAGE_EXECUTE_READ, "a refused commit leaves the active write under its journal");
		{
			MemoryBook taken = late;
			Patch next;
			const int unlocks = io.unlocks;
			Check(InstallOn(next, fresh.image, io, sites, taken, true, 1) == Result::Active && io.unlocks == unlocks &&
				!taken.entry.journal && taken.entry.debt.state == State::Active,
				"the next DLL takes the journal over, settles its debts and commits active without writing");
			Check(RemoveOn(next, fresh.Page(), io, taken, 1, true) == Result::Restored && LoopDigestsMatch(fresh.Page(), fresh.image),
				"and restores it");
		}
#else
		Check(!fresh.Replaced() && LoopDigestsMatch(fresh.Page(), fresh.image) && Protection(fresh.Page()) == PAGE_EXECUTE_READ &&
			second.Current() == State::Inactive, "the write is undone when the ledger cannot record it");
#endif
		RefusingBook third;
		third.pass = 2;
		Patch patch3;
		Check(InstallOn(patch3, fresh.image, io, sites, third, true, 1) == Result::Active, "installs while the ledger takes writes");
#ifdef RS_JOURNAL_API
		Check(RemoveOn(patch3, fresh.Page(), io, third, 1, true) == Result::LedgerFailed && fresh.Replaced() &&
			patch3.Current() == State::Active && !third.entry.journal && third.entry.debt.state == State::Active,
			"a remove that cannot journal writes nothing and leaves the committed active record");
		{
			MemoryBook taken = third;
			Patch next;
			Check(RemoveOn(next, fresh.Page(), io, taken, 1, true) == Result::Restored && LoopDigestsMatch(fresh.Page(), fresh.image),
				"the next DLL restores it once the ledger takes writes");
		}
#else
		Check(RemoveOn(patch3, fresh.Page(), io, third, 1, true) == Result::LedgerFailed && LoopDigestsMatch(fresh.Page(), fresh.image),
			"a remove whose record is refused still restores and says so");
#endif
	}
	AuditSix(capturedPage);
	{ // A conflict is sticky for every DLL of the process.
		FaultPage io;
		MemoryBook book;
		Patch first;
		Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Active, "installs before the conflict");
		image.Foreign(0x977);
		const unsigned char foreign = image.Page()[0x977];
		Check(InstallOn(first, image.image, io, sites, book, true, 1) == Result::Conflict, "a foreign write while active is a conflict");
		const int unlocks = io.unlocks;
		Patch second;
		Check(InstallOn(second, image.image, io, sites, book, true, 1) == Result::Conflict, "the next DLL keeps the conflict");
		Check(RemoveOn(second, image.Page(), io, book, 1, true) == Result::Conflict, "remove leaves a conflict alone");
		Check(InstallOn(second, image.image, io, sites, book, false, 1) == Result::Conflict, "off leaves a conflict alone");
		Check(io.unlocks == unlocks && image.Page()[0x977] == foreign, "no DLL writes the page again after the conflict");
	}
	{ // A ledger this build cannot read, or for another page, is someone else's.
		FaultPage io;
		MemoryBook book;
		book.found = -1;
		Patch patch;
		Check(InstallOn(patch, image.image, io, sites, book, true, 1) == Result::ForeignLedger && io.unlocks == 0, "an unreadable ledger refuses");
		Check(RemoveOn(patch, image.Page(), io, book, 1, true) == Result::ForeignLedger, "remove refuses an unreadable ledger");
		MemoryBook elsewhere;
		elsewhere.found = 1;
		elsewhere.entry.page = reinterpret_cast<std::uintptr_t>(image.Page()) + kPageBytes;
		elsewhere.entry.debt.state = State::Active;
		Check(InstallOn(patch, image.image, io, sites, elsewhere, true, 1) == Result::ForeignLedger && io.unlocks == 0,
			"a ledger for another page refuses");
	}
	for(int i = 0; i < kResultCount; ++i) Check(Describe(static_cast<Result>(i))[0] != '?', "every result has a log text");
}

static const unsigned char* CapturedPage(const char* path, std::vector<char>& bytes)
{
	std::ifstream file(path, std::ios::binary);
	bytes.assign(std::istreambuf_iterator<char>(file), {});
	if(bytes.size() < 4096) return nullptr;
	const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
	const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data() + dos->e_lfanew);
	const auto* section = IMAGE_FIRST_SECTION(nt);
	for(unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section)
		if(kPageRva >= section->VirtualAddress && kPageRva + kPageBytes <= section->VirtualAddress + section->SizeOfRawData) {
			const std::size_t at = section->PointerToRawData + (kPageRva - section->VirtualAddress);
			if(at + kPageBytes <= bytes.size()) return reinterpret_cast<const unsigned char*>(bytes.data() + at);
		}
	return nullptr;
}
#endif

int main(int argc, char** argv)
{
	ReviewedBytes();
	PlainMemory();
	Oracle();
#ifdef RS_TRANSACTION_API
	MainThread();
#endif
#ifdef RS_LEDGER_API
	Requests();
	Ledger();
	std::vector<char> capture;
	const unsigned char* page = argc == 2 ? CapturedPage(argv[1], capture) : nullptr;
	if(argc == 2) Check(page != nullptr, "the captured public185 image has the render page");
	Lifecycle(page);
#else
	(void)argc;
	(void)argv;
#endif
	if(failures) {
		std::fprintf(stderr, "%d of %d checks failed\n", failures, checks);
		return 1;
	}
	std::printf("%d checks passed\n", checks);
	return 0;
}
