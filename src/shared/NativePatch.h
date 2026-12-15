#pragma once
// T-1106 (audit VI, wave III): one transaction for writing code bytes into the
// engine image, shared by the render store accelerator (BZEA) and the mesh
// build guard. It grew out of the T-1094/T-1100 render store patch; the same
// executable-page defects (bytes left written after a failed flush or
// protection call, ownership recorded only after a successful write, owed
// protection forgotten) were found again in an adapter that did not use it.
//
// One PageTransaction owns up to MaxSpans byte spans of one 4 KiB page. The
// spans and the page are recorded before the first write, so a failure at any
// later step leaves an owner that knows what it wrote and what it still owes.
//
// States, one invariant each; only Apply, Revert and Recover change them:
//  Inactive - each span holds its original bytes, or nothing was added; the
//             page carries the protection the transaction found; nothing owed.
//  Active   - each span holds its replacement, verified after the write; the
//             cache was flushed; the page carries the protection it had.
//             Only a state taken over from a write-ahead journal (Adopt) can
//             be Active with a debt, and Recover settles it or rolls it back.
//  Pending  - each span holds its original bytes, verified; the original
//             protection or the cache flush is still owed and retried.
//  Conflict - a span holds bytes this transaction did not write. It never
//             writes the page again; it only settles protection or flush owed.
//
// Write access: `unlocked` is the debt (the protection `saved` must come
// back); `held` says this object made the page writable itself. A debt taken
// over from a journal is pessimistic (the writer may not have reached the
// unlock), so a write first takes access again; the saved protection stays.
//
// Write-ahead: an owner that keeps a ledger (BZEA) calls Opened() after it has
// recorded a journal that covers every byte state and debt the next writes can
// leave; with a ledger in use (generation != 0) no byte is written unless such
// a journal is open. Recorded() marks a committed record. Dirty() says the
// ledger is behind this object. Without a ledger (generation 0) the
// transaction writes freely: the mesh build guard keeps its state in a pinned
// DLL instead.
//
// Page backend (LivePage in the game, fault-injecting pages in the tests):
//   unlock(page, previous) makes the page writable and reports the protection
//                          it had; false changes nothing.
//   lock(page, protection) gives the page that protection; false changes nothing.
//   flush(page)            makes the instruction stream see the new bytes.
//   query(page, protection) reports the page's current protection.
//
// Concurrency contract: every VRV writer of a page runs on the engine main
// thread inside a mission callback, so VRV transactions never interleave. A
// writer outside that contract is detected after the fact (bytes are compared
// before every write and after every flush and protection call) and becomes a
// Conflict; a foreign thread writing between a comparison and our own write is
// not excluded, because the transaction does not suspend threads.
#include <Windows.h>
#include <cstddef>
#include <cstring>

namespace vrv { namespace nativepatch {

inline constexpr std::size_t kPageBytes = 4096;

enum class State : unsigned char { Inactive, Active, Pending, Conflict };

inline const char* Name(State state)
{
	switch(state) {
	case State::Inactive: return "inactive";
	case State::Active: return "active";
	case State::Pending: return "original bytes back, unverified (protection or flush owed)";
	case State::Conflict: return "ownership conflict";
	}
	return "?";
}

// What a ledger keeps: the state and every debt.
struct Debt {
	State state = State::Inactive;
	unsigned long saved = 0;
	bool unlocked = false, flushOwed = false;
};

inline bool Same(const Debt& a, const Debt& b)
{
	return a.state == b.state && a.saved == b.saved && a.unlocked == b.unlocked && a.flushOwed == b.flushOwed;
}

template<std::size_t MaxSpans, std::size_t SpanWide>
class PageTransaction {
	struct Span {
		std::size_t offset = 0, wide = 0;
		unsigned char before[SpanWide]{}, after[SpanWide]{};
	};
	Span spans[MaxSpans]{};
	std::size_t count = 0;
	unsigned char* page = nullptr;
	State state = State::Inactive;
	// The protection found by the unlock that opened the current debt; retries
	// inside one debt never replace it.
	unsigned long saved = 0;
	bool unlocked = false;     // the protection `saved` is owed
	bool held = false;         // this object made the page writable itself
	bool flushOwed = false;    // the page changed since the last good flush
	bool wrote = false;        // the last Apply got write access and wrote
	// The protection a journal recorded before this transaction unlocked; an
	// unlock that finds another one stops before writing.
	unsigned long expected = 0;
	// Ledger mark: the generation of the record that describes this object,
	// whether it is a journal this object wrote (writes allowed), whether it
	// is a journal at all, and the debts it records.
	unsigned long generation = 0;
	bool journal = false, recordIsJournal = false;
	Debt recorded{};
public:
	using Debt = nativepatch::Debt;
	// A transient refusal is retried at once this many times; a persistent one
	// stays owed and is retried by the next Recover().
	static constexpr int kAttempts = 3;

	std::size_t Count() const { return count; }
	unsigned char* Page() const { return page; }
	Debt Owed() const { return {state, saved, unlocked, flushOwed}; }
	bool Owes() const { return unlocked || flushOwed; }
	// Nothing applied, nothing owed, no other writer seen.
	bool Idle() const { return state == State::Inactive && !Owes(); }
	State Current() const { return state; }
	bool Applied() const { return state == State::Active; }
	bool Unlocked() const { return unlocked; }
	bool FlushOwed() const { return flushOwed; }
	bool Wrote() const { return wrote; }
	unsigned long SavedProtection() const { return saved; }

	unsigned long Generation() const { return generation; }
	bool JournalOpen() const { return journal; }
	// The ledger is behind: a journal stands for this object's state, or the
	// state changed since the last record.
	bool Dirty() const { return journal || recordIsJournal || !Same(Owed(), recorded); }
	// Bytes may be written: no ledger in use, or this object's journal covers it.
	bool MayWrite() const { return !generation || journal; }
	void Opened(unsigned long gen, const Debt& written, unsigned long protection)
	{
		generation = gen;
		journal = recordIsJournal = true;
		recorded = written;
		expected = unlocked ? 0 : protection;
	}
	void Recorded(unsigned long gen, const Debt& written)
	{
		generation = gen;
		journal = recordIsJournal = false;
		recorded = written;
		expected = 0;
	}
	// A record taken over from the ledger: not this object's journal, so it
	// writes nothing until it records its own.
	void TookOver(unsigned long gen, bool isJournal, const Debt& written)
	{
		generation = gen;
		journal = false;
		recordIsJournal = isJournal;
		recorded = written;
	}

	// Forgets the spans only when nothing is owed and no other writer was seen.
	void Clear()
	{
		if(state != State::Inactive || Owes()) return;
		count = 0;
		page = nullptr;
	}
	bool Add(unsigned char* base, std::size_t offset, const unsigned char* bytes, std::size_t wide)
	{
		if(state != State::Inactive || Owes()) return false;
		if(!base || !bytes || wide == 0 || wide > SpanWide || offset > kPageBytes - wide || count == MaxSpans) return false;
		if(page && base != page) return false;
		for(std::size_t i = 0; i < count; ++i)
			if(spans[i].offset < offset + wide && offset < spans[i].offset + spans[i].wide) return false;
		Span& span = spans[count++];
		span.offset = offset;
		span.wide = wide;
		std::memcpy(span.before, base + offset, wide);
		std::memcpy(span.after, bytes, wide);
		page = base;
		return true;
	}
	// A span whose original bytes are already known (reviewed constants): an
	// owner that takes over another module's state cannot read them from a
	// page that may carry the replacement.
	bool AddKnown(unsigned char* base, std::size_t offset, const unsigned char* original,
		const unsigned char* bytes, std::size_t wide)
	{
		if(!original || !Add(base, offset, bytes, wide)) return false;
		std::memcpy(spans[count - 1].before, original, wide);
		return true;
	}
	// Takes over a state and its debts from a ledger. Only an idle object with
	// its spans may take it. A committed record must be one a transaction can
	// leave; a journal names the state before its transaction (Inactive or
	// Active) and pessimistic debts, and the bytes decide the state.
	bool Adopt(const Debt& debt, bool fromJournal = false)
	{
		if(!Idle() || !count || !page) return false;
		if(fromJournal) {
			if((debt.state != State::Inactive && debt.state != State::Active) || !debt.unlocked || !debt.flushOwed ||
				!debt.saved) return false;
			state = Matches(true) ? State::Active : Matches(false) ? State::Pending : State::Conflict;
		} else {
			if((debt.state == State::Inactive || debt.state == State::Active) && (debt.unlocked || debt.flushOwed))
				return false;
			if(debt.unlocked && !debt.saved) return false;
			state = debt.state;
		}
		saved = debt.saved;
		unlocked = debt.unlocked;
		flushOwed = debt.flushOwed;
		held = false;
		return true;
	}
	bool Matches(bool active) const
	{
		if(!page || !count) return false;
		for(std::size_t i = 0; i < count; ++i) {
			const Span& span = spans[i];
			if(std::memcmp(page + span.offset, active ? span.after : span.before, span.wide)) return false;
		}
		return true;
	}
	// Re-reads the page against the state and settles any protection or flush
	// still owed. Active or pending bytes that changed under the transaction
	// are a conflict. A replacement that keeps a debt after the settle (only a
	// takeover can make one) is rolled back when writes are covered.
	template<class Page>
	void Recover(Page& io)
	{
		if(state == State::Active && !Matches(true)) state = State::Conflict;
		if(state == State::Pending && !Matches(false)) state = State::Conflict;
		Close(io);
		if(state == State::Active && Owes() && MayWrite() && Unlock(io)) Restore(io);
	}
	template<class Page>
	bool Apply(Page& io)
	{
		wrote = false;
		Recover(io);
		if(state == State::Active) return !Owes();
		if(state != State::Inactive || !count || !page || !MayWrite()) return false;
		if(!Matches(false)) {
			// Another writer changed a span since it was checked: not ours.
			state = State::Conflict;
			return false;
		}
		if(!Unlock(io)) return false; // nothing written
		if(!Matches(false)) {
			// Changed while write access was being taken: not ours to write.
			state = State::Conflict;
			Settle(io);
			return false;
		}
		wrote = true;
		Write(true);
		flushOwed = true;
		if(Matches(true) && Flush(io) && Lock(io)) {
			// Read again once the protection is back: bytes changed by a
			// writer racing the flush or the protection call are not ours.
			state = Matches(true) ? State::Active : State::Conflict;
			return state == State::Active;
		}
		Restore(io);
		return false;
	}
	template<class Page>
	bool Revert(Page& io)
	{
		Recover(io);
		if(state == State::Inactive) return true;
		// Active keeps its verified replacement and original protection when
		// write access is refused; the next Revert tries again.
		if(state != State::Active || !MayWrite() || !Unlock(io)) return false;
		Restore(io);
		return state == State::Inactive;
	}
private:
	template<class Page>
	bool Unlock(Page& io)
	{
		if(unlocked && held) return true;
		for(int attempt = 0; attempt < kAttempts; ++attempt) {
			unsigned long previous = 0;
			if(!io.unlock(page, previous)) continue;
			held = true;
			if(unlocked) return true; // a debt taken over: its saved protection stands
			saved = previous;
			unlocked = true;
			if(expected && previous != expected) {
				// The protection changed between the journal and the unlock:
				// someone else is changing this page. Give it back, write nothing.
				if(state == State::Inactive) state = State::Pending;
				Close(io);
				return false;
			}
			return true;
		}
		return false;
	}
	template<class Page>
	bool Lock(Page& io)
	{
		for(int attempt = 0; attempt < kAttempts && unlocked; ++attempt)
			if(io.lock(page, saved)) unlocked = held = false;
		return !unlocked;
	}
	template<class Page>
	bool Flush(Page& io)
	{
		for(int attempt = 0; attempt < kAttempts && flushOwed; ++attempt)
			if(io.flush(page)) flushOwed = false;
		return !flushOwed;
	}
	// The flush is tried before the protection returns; the protection returns
	// even when the flush stays owed, so the page is not left writable for it.
	template<class Page>
	bool Settle(Page& io)
	{
		const bool flushed = Flush(io);
		const bool locked = Lock(io);
		return flushed && locked;
	}
	// Runs with write access held: the original bytes go back first, but only
	// over spans that still hold this transaction's replacement. One changed
	// span means another writer is in the page: nothing is written, the
	// conflict keeps the debts, and no span is left half restored.
	template<class Page>
	void Restore(Page& io)
	{
		if(!Matches(true)) {
			state = State::Conflict;
			Settle(io);
			return;
		}
		Write(false);
		flushOwed = true;
		state = Matches(false) ? State::Pending : State::Conflict;
		Close(io);
	}
	// Settles what is owed, then reads Pending spans again whether or not the
	// flush and protection calls succeeded: bytes changed under them are not
	// ours. Pending becomes Inactive only once nothing is owed.
	template<class Page>
	void Close(Page& io)
	{
		const bool settled = Settle(io);
		if(state != State::Pending) return;
		if(!Matches(false)) state = State::Conflict;
		else if(settled) state = State::Inactive;
	}
	void Write(bool active) const
	{
		for(std::size_t i = 0; i < count; ++i) {
			const Span& span = spans[i];
			std::memcpy(page + span.offset, active ? span.after : span.before, span.wide);
		}
	}
};

// Process image page protection.
struct LivePage {
	bool unlock(unsigned char* page, unsigned long& previous)
	{
		DWORD found = 0;
		if(!VirtualProtect(page, kPageBytes, PAGE_EXECUTE_READWRITE, &found)) return false;
		previous = found;
		return true;
	}
	bool lock(unsigned char* page, unsigned long protection)
	{
		DWORD ignored = 0;
		return VirtualProtect(page, kPageBytes, static_cast<DWORD>(protection), &ignored) != FALSE;
	}
	bool flush(unsigned char* page)
	{
		return FlushInstructionCache(GetCurrentProcess(), page, kPageBytes) != FALSE;
	}
	bool query(unsigned char* page, unsigned long& protection)
	{
		MEMORY_BASIC_INFORMATION region = {};
		if(!VirtualQuery(page, &region, sizeof region) || region.State != MEM_COMMIT) return false;
		protection = region.Protect;
		return protection != 0;
	}
};

} }
