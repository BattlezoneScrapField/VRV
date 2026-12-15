#pragma once
// T-1089 (SRC-955): render-preparation store accelerator, proven by the T-1088
// offline experiment on public 2.0.185. The two counted loops in FUN 0x226368
// clear 16 bytes of a render buffer through read-modify-write ANDs; the
// reviewed spans below clear the same bytes with direct zero stores. Same
// footprint, same branches, no calls and no reference to DLL memory.
// The patch lives in the process image only. It is applied after both loop
// digests match the reviewed bytes and is restored by Remove(). Any other
// build, signature or conflicting hook refuses and leaves the engine intact.
//
// T-1094 (BZEA audit III): the page write is a transaction. The original
// protection is captured once and only put back, never replaced by our own
// writable state; every byte is written while write access is held; the
// instruction cache is flushed before the protection returns; any failure
// after the first write rolls the original bytes back before access is given
// up; protection or flush still owed is retried, not forgotten.
//
// T-1100 (BZEA audit V): a rollback writes back only spans that still hold
// this patch's own replacement; a span another writer changed is left alone
// and the patch stays in conflict with its debts. The state and its debts
// live in a process ledger (the environment block), not only in the mission
// DLL that wrote them: mission DLLs unload between missions, and the next
// one takes over what the last one left. Remove runs only on the thread that
// installed or on the engine main thread. On by default (owner decision,
// 13 December 2026, after the T-1094 live A/B); VRV_BZEA=0 or off turns it off.
//
// Patching boundary (FACTS.md, engine 2.0.185 threads, T-1094): FUN 0x226368 is
// EngineFlame's virtual slot 10. Only the main thread and RenderHelperThread
// run render code, and the helper only inside the main thread's fork-join
// dispatcher 0x2ce1a0, which waits for it before returning. Install and
// Remove run on the main thread inside mission callbacks, so no engine thread
// can be executing the spans while they change. The spans sit in loop bodies
// without calls, so no return address points into them either.
//
// Ownership contract: every VRV writer of this page runs on the engine main
// thread inside a mission callback and goes through this ledger, so a VRV
// transaction is never interleaved with another VRV write. A writer outside
// that contract (another mod, a debugger) is detected after the fact: bytes
// are compared before every write and after every flush and protection call,
// and a difference is a conflict for the rest of the process. Comparisons do
// not exclude a foreign thread that writes between a comparison and our own
// write; nothing short of suspending every thread could, and the patch does
// not suspend threads.
//
// Containment: Pending means the engine's original bytes are back and were
// read back, while the original protection or the cache flush is still owed.
// It is not reported as verified native execution; every later Install and
// Remove retries the debt and the log names it.
//
// T-1106 (BZEA audit VI, wave II): the T-1100 ledger kept only the last
// committed state. When the record after a transaction was refused, the next
// Install or Remove adopted that older record over the newer local debts
// (a restore that still owed the protection became a debt-free conflict and
// left the page writable). BZEA 4 numbers every record and writes ahead: no
// byte is written before the ledger holds a journal record naming the
// protection to give back and owing both protection and flush, a superset of
// what the transaction can leave. A refused commit leaves that journal, and
// the next owner decides the state from the bytes and settles the debts. A
// patch keeps its own state over a record of its own generation, so a refused
// commit never hides a newer local debt. The transaction itself is shared
// with the mesh build guard (NativePatch.h).
#include "EngineApiProfile.h"
#include "NativePatch.h"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace vrv { namespace renderstores {

inline constexpr int kBzeaVersion = 4;
inline constexpr std::size_t kPageRva = 0x226000;
inline constexpr std::size_t kPageBytes = nativepatch::kPageBytes;
inline constexpr std::size_t kLoopA = 0x6a8;
inline constexpr std::size_t kLoopAWide = 119;
inline constexpr std::size_t kLoopB = 0x8e9;
inline constexpr std::size_t kLoopBWide = 310;
inline constexpr unsigned kLoopAHash = 0xb6263893u;
inline constexpr unsigned kLoopBHash = 0xd16901f8u;
inline constexpr std::size_t kSpanWide = 16;
inline constexpr std::size_t kSpanCount = 4;
// The owner turned the accelerator on by default on 13 December 2026, after
// the T-1094 live A/B (8 of 8 pairs faster, simulation unchanged). It only
// changes how two render loops clear a render buffer; VRV_BZEA=0 or off
// leaves the engine untouched.
inline constexpr bool kDefaultRequested = true;

inline unsigned Hash(const unsigned char* bytes, std::size_t count)
{
	unsigned hash = 2166136261u;
	while(count--) hash = (hash ^ *bytes++) * 16777619u;
	return hash;
}

// A: store z at old EAX+44 before XMM0 is reused; clear the two UV pairs.
// B: XMM0 reloads at once, XMM3 reloads at the loop head; SUB sets the flags.
// C and D: the same zero stores where the loop already keeps the zero in a
// register, so the AND's memory read is redundant.
inline constexpr unsigned char kAfterA[] = {0xf3, 0x0f, 0x11, 0x40, 0x2c, 0x0f, 0x57, 0xc0,
	0x66, 0x0f, 0xd6, 0x40, 0x1c, 0x8d, 0x42, 0x24};
inline constexpr unsigned char kAfterB[] = {0x0f, 0x57, 0xd2, 0x66, 0x0f, 0xd6, 0x50, 0x1c};
inline constexpr unsigned char kAfterC[] = {0x0f, 0x57, 0xc0, 0x0f, 0x11, 0x41, 0x30,
	0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
inline constexpr unsigned char kAfterD[] = {0x0f, 0x57, 0xdb, 0x0f, 0x11, 0x58, 0x0c,
	0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

// The reviewed original bytes of the four spans (public 2.0.185, relocation
// free). The loop digests prove them before any write; a module that takes
// over another module's ledger uses them instead of reading a page that may
// already carry the replacement.
inline constexpr unsigned char kBeforeA[] = {0x83, 0x60, 0x1c, 0x00, 0x83, 0x60, 0x20, 0x00,
	0x8d, 0x42, 0x24, 0xf3, 0x0f, 0x11, 0x40, 0x08};
inline constexpr unsigned char kBeforeB[] = {0x83, 0x60, 0x1c, 0x00, 0x83, 0x60, 0x20, 0x00};
inline constexpr unsigned char kBeforeC[] = {0x83, 0x61, 0x30, 0x00, 0x83, 0x61, 0x34, 0x00,
	0x83, 0x61, 0x38, 0x00, 0x83, 0x61, 0x3c, 0x00};
inline constexpr unsigned char kBeforeD[] = {0x83, 0x60, 0x0c, 0x00, 0x83, 0x60, 0x10, 0x00,
	0x83, 0x60, 0x14, 0x00, 0x83, 0x60, 0x18, 0x00};
static_assert(sizeof kBeforeA == sizeof kAfterA && sizeof kBeforeB == sizeof kAfterB &&
	sizeof kBeforeC == sizeof kAfterC && sizeof kBeforeD == sizeof kAfterD, "span widths");

struct Rewrite {
	std::size_t offset;
	const unsigned char* bytes;
	std::size_t wide;
	const unsigned char* original;
};
inline constexpr Rewrite kRewrites[kSpanCount] = {
	{0x6eb, kAfterA, sizeof kAfterA, kBeforeA},
	{0x712, kAfterB, sizeof kAfterB, kBeforeB},
	{0x977, kAfterC, sizeof kAfterC, kBeforeC},
	{0x9ea, kAfterD, sizeof kAfterD, kBeforeD}};

// Who owns the spans and the page protection: the shared page transaction
// (NativePatch.h states and invariants), four spans of at most 16 bytes.
using State = nativepatch::State;
using nativepatch::Name;
using Patch = nativepatch::PageTransaction<kSpanCount, kSpanWide>;
using LivePage = nativepatch::LivePage;

inline Patch& Instance()
{
	static Patch patch;
	return patch;
}

// A reviewed span may never share page bytes with a verified API site: that
// site would be overwritten or its own signature check would fail later.
// Offsets are page-relative, so they are lifted to image RVAs first.
template<class Sites>
inline bool OverlapsApiSite(std::size_t pageOffset, std::size_t wide, const Sites& sites)
{
	const std::size_t rva = kPageRva + pageOffset;
	for(const auto& site : sites)
		if(rva < site.rva + site.size && site.rva < rva + wide) return true;
	return false;
}

// Absolute operands inside loop B move with the image base, so the digest
// covers the reviewed bytes with those five addresses normalized.
inline bool LoopDigestsMatch(const unsigned char* page, const unsigned char* image)
{
	if(!page || !image) return false;
	if(Hash(page + kLoopA, kLoopAWide) != kLoopAHash) return false;
	unsigned char second[kLoopBWide];
	std::memcpy(second, page + kLoopB, sizeof second);
	constexpr std::size_t operands[] = {0x8fb, 0x917, 0x94f, 0x962, 0x9a1};
	for(std::size_t operand : operands) {
		unsigned address = 0;
		std::memcpy(&address, second + operand - kLoopB, sizeof address);
		address += 0xde0000u - static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(image));
		std::memcpy(second + operand - kLoopB, &address, sizeof address);
	}
	return Hash(second, kLoopBWide) == kLoopBHash;
}

// Outcome of Install and Remove, one per log line. Every value but Active and
// Restored leaves the engine's own bytes in place; Pending and Conflict also
// say that something is still owed or owned by someone else.
enum class Result : unsigned char {
	Active,         // replacement verified in place, protection restored
	Restored,       // original bytes and protection back, nothing owed
	Off,            // not requested: the engine was not touched
	WrongThread,    // not on the engine's main thread: not touched
	UnknownEngine,  // not public 2.0.185 or an API site differs
	Unreadable,     // the page at 0x226000 cannot be read
	DigestMismatch, // a loop differs from the reviewed bytes
	ApiOverlap,     // a span would cover a verified API site
	SpanRefused,    // the span table did not load
	AccessRefused,  // write access refused; nothing was written
	RolledBack,     // written, then flush or protection failed; rolled back clean
	Pending,        // original bytes back, protection or flush still owed
	Conflict,       // another writer owns these bytes
	StillActive,    // Remove: write access refused, the replacement stays
	ForeignLedger,  // a ledger this build cannot read: someone else's, not touched
	LedgerFailed,   // a journal or record was not written (ledger refused, protection unreadable)
	Unsettled,      // a taken-over replacement still owes protection or flush; rollback refused
	Idle,           // Remove: nothing was applied and nothing is owed
};
inline constexpr int kResultCount = static_cast<int>(Result::Idle) + 1;

inline const char* Describe(Result result)
{
	switch(result) {
	case Result::Active: return "active (direct zero stores in the two render loops)";
	case Result::Restored: return "restored (original bytes and page protection)";
	case Result::Off: return "off (not requested; engine untouched)";
	case Result::WrongThread: return "unavailable (not on the engine main thread; engine untouched)";
	case Result::UnknownEngine: return "unavailable (engine version or API signature; engine untouched)";
	case Result::Unreadable: return "unavailable (render page unreadable; engine untouched)";
	case Result::DigestMismatch: return "unavailable (render loop digest differs; engine untouched)";
	case Result::ApiOverlap: return "unavailable (span overlaps a verified API site; engine untouched)";
	case Result::SpanRefused: return "unavailable (span table refused; engine untouched)";
	case Result::AccessRefused: return "unavailable (write access refused; engine untouched)";
	case Result::RolledBack: return "unavailable (flush or protection failed; original bytes restored)";
	case Result::Pending: return "RECOVERY PENDING (original bytes back, unverified; page protection or cache flush still owed)";
	case Result::Conflict: return "OWNERSHIP CONFLICT (another writer changed the render spans; left alone)";
	case Result::StillActive: return "RESTORE REFUSED (write access refused; replacement stays, protection intact)";
	case Result::ForeignLedger: return "unavailable (render store ledger written by another build; engine untouched)";
	case Result::LedgerFailed: return "LEDGER WRITE REFUSED (journal or record not written; no byte is written without a journal, the last one stands for the next mission)";
	case Result::Unsettled: return "RECOVERY PENDING (replacement in place; page protection or cache flush still owed, rollback refused)";
	case Result::Idle: return "idle (nothing applied, nothing owed)";
	}
	return "?";
}

// VRV_BZEA takes exactly 1, 0, on or off (on/off in any case). Anything else
// is ignored, logged, and the build default stands.
enum class Request : unsigned char { Default, On, Off, Invalid };

inline Request ParseRequest(const char* value)
{
	if(!value || !*value) return Request::Default;
	if(!std::strcmp(value, "1") || !_stricmp(value, "on")) return Request::On;
	if(!std::strcmp(value, "0") || !_stricmp(value, "off")) return Request::Off;
	return Request::Invalid;
}

inline Request ReadRequest()
{
	char value[8] = {};
	std::size_t size = 0;
	const errno_t error = getenv_s(&size, value, sizeof value, "VRV_BZEA");
	if(!size) return Request::Default;
	if(error) return Request::Invalid; // longer than any accepted value
	const Request request = ParseRequest(value);
	return request == Request::Default ? Request::Invalid : request;
}

inline bool Requested(Request request)
{
	return request == Request::On || (request != Request::Off && kDefaultRequested);
}

inline const char* Source(Request request)
{
	switch(request) {
	case Request::On:
	case Request::Off: return "VRV_BZEA";
	case Request::Invalid: return "build default (VRV_BZEA value ignored: use 1, 0, on or off)";
	case Request::Default: break;
	}
	return "build default";
}

// The engine's main thread owns the game window; mission callbacks run there.
// True when this thread owns a visible top-level window of this process.
inline bool OnEngineMainThread()
{
	struct Find { DWORD process, thread; bool owns; } find{GetCurrentProcessId(), GetCurrentThreadId(), false};
	EnumWindows([](HWND window, LPARAM data) -> BOOL {
		auto& f = *reinterpret_cast<Find*>(data);
		DWORD process = 0;
		const DWORD thread = GetWindowThreadProcessId(window, &process);
		if(process == f.process && thread == f.thread && IsWindowVisible(window) && !GetWindow(window, GW_OWNER)) {
			f.owns = true;
			return FALSE;
		}
		return TRUE;
	}, reinterpret_cast<LPARAM>(&find));
	return find.owns;
}

// The process ledger: page, record generation, journal or commit, state,
// debts, the thread that last changed them and the process they belong to.
// Mission DLLs unload between missions and each carries its own Patch, so the
// ledger, not the DLL, is what the next mission's DLL trusts. It is one line
// in the process environment block. A child process inherits that block, so
// the line names its process: another process's page and debts are not ours.
//
// Two kinds of record (BZEA 4):
//  journal - written before a transaction that may write bytes: the state
//            before it (Inactive or Active), the protection to give back, and
//            both debts owed. It covers every byte state and debt the
//            transaction can leave; the next owner decides the state from the
//            bytes and settles the debts (giving back a protection the page
//            already has, or flushing twice, is harmless).
//  commit  - written after it: the exact state and debts.
// The generation grows with every record. A patch never takes a record of its
// own generation over its own state: that record is what it wrote last, and a
// commit refused after it leaves the patch newer than the ledger.
struct Entry {
	std::uintptr_t page = 0;
	unsigned long generation = 0;
	bool journal = false;
	Patch::Debt debt;
	unsigned long thread = 0;
	unsigned long process = 0;
};

inline constexpr char kLedgerName[] = "VRV_BZEA_LEDGER";
inline constexpr std::size_t kLedgerText = 192;

inline bool Format(const Entry& entry, char* out, std::size_t size)
{
	const int wide = std::snprintf(out, size,
		"BZEA%d page=%llx gen=%lu journal=%u state=%u saved=%lx unlocked=%u flush=%u thread=%lu process=%lu",
		kBzeaVersion, static_cast<unsigned long long>(entry.page), entry.generation, entry.journal ? 1u : 0u,
		static_cast<unsigned>(entry.debt.state), entry.debt.saved, entry.debt.unlocked ? 1u : 0u,
		entry.debt.flushOwed ? 1u : 0u, entry.thread, entry.process);
	return wide > 0 && static_cast<std::size_t>(wide) < size;
}

// Only the exact text Format() writes for this version parses.
inline bool Parse(const char* text, Entry& entry)
{
	int version = 0;
	unsigned long long page = 0;
	unsigned journal = 0, state = 0, unlocked = 0, flush = 0;
	unsigned long generation = 0, saved = 0, thread = 0, process = 0;
	if(!text || sscanf_s(text,
		"BZEA%d page=%llx gen=%lu journal=%u state=%u saved=%lx unlocked=%u flush=%u thread=%lu process=%lu",
		&version, &page, &generation, &journal, &state, &saved, &unlocked, &flush, &thread, &process) != 10) return false;
	if(version != kBzeaVersion || !page || !generation || !process || journal > 1 ||
		state > static_cast<unsigned>(State::Conflict) || unlocked > 1 || flush > 1) return false;
	Entry read;
	read.page = static_cast<std::uintptr_t>(page);
	read.generation = generation;
	read.journal = journal != 0;
	read.debt.state = static_cast<State>(state);
	read.debt.saved = saved;
	read.debt.unlocked = unlocked != 0;
	read.debt.flushOwed = flush != 0;
	read.thread = thread;
	read.process = process;
	char again[kLedgerText];
	if(!Format(read, again, sizeof again) || std::strcmp(again, text)) return false;
	entry = read;
	return true;
}

// Ledger backends: read() returns 1 with an entry, 0 when there is none, -1
// for text this build cannot read. Tests use an in-memory one. A ledger
// inherited from a parent process describes the parent's image: it reads as
// none, and the first write of this process replaces it.
struct ProcessLedger {
	int read(Entry& entry) const
	{
		char text[kLedgerText] = {};
		const DWORD size = GetEnvironmentVariableA(kLedgerName, text, sizeof text);
		if(!size) return 0;
		Entry found;
		if(size >= sizeof text || !Parse(text, found)) return -1;
		if(found.process != GetCurrentProcessId()) return 0;
		entry = found;
		return 1;
	}
	bool write(const Entry& entry) const
	{
		Entry stamped = entry;
		stamped.process = GetCurrentProcessId();
		char text[kLedgerText];
		return Format(stamped, text, sizeof text) && SetEnvironmentVariableA(kLedgerName, text) != FALSE;
	}
};

// Brings the patch up to the ledger. A record of the patch's own generation
// is the last one it wrote or took over; its own state is as new or newer and
// stays. Any other record was written since by another owner (a mission DLL
// that ran after this one) and is taken over into a fresh patch built from the
// reviewed constants. 1 synced, 0 no ledger, -1 a ledger that is not ours.
template<class Book>
inline int Sync(Patch& patch, unsigned char* page, const Book& book)
{
	Entry entry;
	const int found = book.read(entry);
	if(found <= 0) return found;
	if(entry.page != reinterpret_cast<std::uintptr_t>(page) || !entry.generation) return -1;
	if(patch.Generation() == entry.generation) return 1;
	Patch fresh;
	for(const auto& rewrite : kRewrites)
		if(!fresh.AddKnown(page, rewrite.offset, rewrite.original, rewrite.bytes, rewrite.wide)) return -1;
	if(!fresh.Adopt(entry.debt, entry.journal)) return -1;
	fresh.TookOver(entry.generation, entry.journal, entry.debt);
	patch = fresh;
	return 1;
}

// The commit: the patch's exact state and debts, one generation on. A
// replacement that still owes a debt (taken over, neither settled nor rolled
// back) is no state a commit may name: it stays under a journal of its own.
template<class Book>
inline bool Record(Patch& patch, unsigned char* page, Book& book, unsigned long thread)
{
	Entry entry;
	entry.page = reinterpret_cast<std::uintptr_t>(page);
	entry.generation = patch.Generation() + 1;
	entry.debt = patch.Owed();
	entry.thread = thread;
	if(patch.Current() == State::Active && patch.Owes()) {
		entry.journal = true;
		entry.debt.unlocked = entry.debt.flushOwed = true;
		if(!entry.debt.saved || !book.write(entry)) return false;
		patch.Opened(entry.generation, entry.debt, entry.debt.saved);
		return true;
	}
	if(!book.write(entry)) return false;
	patch.Recorded(entry.generation, entry.debt);
	return true;
}

// The write-ahead journal, before a transaction that may write bytes. The
// protection to give back is the one the patch already owes, or the one the
// page carries now; a page whose protection cannot be read is not written.
// A journal this patch wrote and has not committed still covers it.
template<class Page, class Book>
inline bool Journal(Patch& patch, unsigned char* page, Page& io, Book& book, unsigned long thread)
{
	if(patch.JournalOpen()) return true;
	const State before = patch.Current();
	if(before != State::Inactive && before != State::Active) return false;
	unsigned long protection = patch.Unlocked() ? patch.SavedProtection() : 0;
	if(!protection && (!io.query(page, protection) || !protection)) return false;
	Entry entry;
	entry.page = reinterpret_cast<std::uintptr_t>(page);
	entry.generation = patch.Generation() + 1;
	entry.journal = true;
	entry.debt.state = before;
	entry.debt.saved = protection;
	entry.debt.unlocked = true;
	entry.debt.flushOwed = true;
	entry.thread = thread;
	if(!book.write(entry)) return false;
	patch.Opened(entry.generation, entry.debt, protection);
	return true;
}

inline Result FromState(const Patch& patch, bool installing)
{
	switch(patch.Current()) {
	case State::Active:
		if(patch.Owes()) return Result::Unsettled;
		return installing ? Result::Active : Result::StillActive;
	case State::Pending: return Result::Pending;
	case State::Conflict: return Result::Conflict;
	case State::Inactive: break;
	}
	return installing ? Result::AccessRefused : Result::Restored;
}

// Commits what the call changed. A refused commit leaves the journal, which
// still covers the bytes and debts, and the patch keeps its newer state.
template<class Book>
inline Result Finish(Patch& patch, unsigned char* page, Book& book, unsigned long thread, Result result)
{
	if(!patch.Dirty()) return result;
	return Record(patch, page, book, thread) ? result : Result::LedgerFailed;
}

// The install steps after the image is verified: the ledger, page digests,
// the API-site guard, the span table and the transaction. Not requested, it
// only undoes and settles what an earlier mission left and writes nothing
// new. Tests drive it with a fault-injecting page and an in-memory ledger.
template<class Page, class Sites, class Book>
inline Result InstallOn(Patch& patch, unsigned char* image, Page& io, const Sites& sites, Book& book,
	bool requested, unsigned long thread)
{
	unsigned char* page = image + kPageRva;
	const int ledger = Sync(patch, page, book);
	if(ledger < 0) return Result::ForeignLedger;
	const bool idle = patch.Idle();
	auto finish = [&](Result result) { return Finish(patch, page, book, thread, result); };
	// A replacement taken over with a debt may have to be rolled back, and a
	// rollback writes bytes: journal first. Without it only debts are settled.
	if(patch.Current() == State::Active && patch.Owes() && !Journal(patch, page, io, book, thread)) {
		patch.Recover(io);
		return finish(Result::LedgerFailed);
	}
	patch.Recover(io);
	if(!requested) {
		if(patch.Current() == State::Active) {
			if(!Journal(patch, page, io, book, thread)) return finish(Result::LedgerFailed);
			patch.Revert(io);
		}
		return finish(idle ? Result::Off : FromState(patch, false));
	}
	if(patch.Current() != State::Inactive) return finish(FromState(patch, true));
	if(!LoopDigestsMatch(page, image)) return finish(Result::DigestMismatch);
	for(const auto& rewrite : kRewrites)
		if(OverlapsApiSite(rewrite.offset, rewrite.wide, sites)) return finish(Result::ApiOverlap);
	// Inactive owes nothing, so the spans of an earlier mission are dropped
	// and loaded again with the reviewed original bytes (the digests above
	// cover every span): a span changed after the digest is a conflict.
	patch.Clear();
	for(const auto& rewrite : kRewrites)
		if(!patch.AddKnown(page, rewrite.offset, rewrite.original, rewrite.bytes, rewrite.wide)) {
			patch.Clear();
			return finish(Result::SpanRefused);
		}
	// The ledger takes the journal before the page takes a byte.
	if(!Journal(patch, page, io, book, thread)) return finish(Result::LedgerFailed);
	if(patch.Apply(io)) return finish(Result::Active);
	if(patch.Current() != State::Inactive) return finish(FromState(patch, true));
	return finish(patch.Wrote() ? Result::RolledBack : Result::AccessRefused);
}

inline Result Install(HMODULE module, Request request)
{
	ProcessLedger book;
	Entry entry;
	const bool requested = Requested(request);
	if(!requested && !book.read(entry) && Instance().Idle() && !Instance().Dirty()) return Result::Off; // nothing to undo
	if(!OnEngineMainThread()) return Result::WrongThread;
	unsigned char* image = engine185::VerifiedApiImage(module);
	if(!image) return Result::UnknownEngine;
	if(!vrv::messages::Readable(image + kPageRva, kPageBytes)) return Result::Unreadable;
	LivePage io;
	return InstallOn(Instance(), image, io, engine185::ApiSites, book, requested, GetCurrentThreadId());
}

// Remove touches only this process image's render page, and writes only on
// the thread recorded by the last transaction or on the engine main thread;
// anywhere else it changes nothing. A remove that cannot journal leaves the
// replacement and the committed record that says so.
template<class Page, class Book>
inline Result RemoveOn(Patch& patch, unsigned char* page, Page& io, Book& book, unsigned long thread, bool mainThread)
{
	Entry entry;
	const int found = book.read(entry);
	if(found < 0) return Result::ForeignLedger;
	if(found && entry.page != reinterpret_cast<std::uintptr_t>(page)) return Result::ForeignLedger;
	if(!found && patch.Page() && patch.Page() != page) return Result::ForeignLedger;
	if(found && Sync(patch, page, book) < 0) return Result::ForeignLedger;
	if(patch.Idle()) return Finish(patch, page, book, thread, Result::Idle);
	if(!mainThread && !(found && entry.thread == thread)) return Result::WrongThread;
	if(patch.Current() == State::Active && !Journal(patch, page, io, book, thread)) {
		patch.Recover(io);
		return Finish(patch, page, book, thread, Result::LedgerFailed);
	}
	patch.Revert(io);
	return Finish(patch, page, book, thread, FromState(patch, false));
}

inline Result Remove()
{
	LivePage io;
	ProcessLedger book;
	unsigned char* image = reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
	return RemoveOn(Instance(), image + kPageRva, io, book, GetCurrentThreadId(), OnEngineMainThread());
}

} }
