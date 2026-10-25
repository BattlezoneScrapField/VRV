#ifndef VRV_MPI_INTENT_H__
#define VRV_MPI_INTENT_H__

#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <map>
#include <set>
#include <vector>

// Pure protocol core: no SDK, keyboard, UI, clock, network or world mutation.
// A future adapter must establish authoritative sender/commit events and a
// common application turn. A timestamp or a successful Receive proves none
// of those. The core is deliberately not wired to the live MPI callbacks.
namespace VrvMpi
{
enum { Teams = 16, MaxObjects = 65536, ChunkUnits = 128, MaxValues = 64,
	MaxQueued = 128, MaxWireBytes = 1324,
	MaxJournalBytes = (MaxQueued + Teams) * (MaxObjects * 8 + MaxValues * 4 + 64) + 512 };

struct ObjectKey {
	uint32_t id = 0, generation = 0;
	bool operator==(const ObjectKey &other) const { return id == other.id && generation == other.generation; }
	bool Valid() const { return id > 0 && id <= MaxObjects && generation > 0; }
};

class ObjectRegistry {
public:
	struct Slot { int32_t handle = 0; uint32_t generation = 1; uint8_t team = 0; };
	// Call only from deterministic simulation creation/deletion/ownership events.
	// Different local engine handles are intentionally absent from the key.
	bool Add(int32_t handle, uint8_t team, ObjectKey &key) {
		if(!handle || team >= Teams) return false; // Neutral nav/pool objects also need stable IDs.
		auto existing = m_Handles.find(handle);
		if(existing != m_Handles.end()) {
			const Slot &slot = m_Slots[existing->second - 1];
			if(slot.team != team) return false;
			key = { existing->second, slot.generation };
			return true;
		}
		uint32_t id;
		Slot slot;
		slot.handle = handle; slot.team = team;
		if(!m_Free.empty()) {
			id = *m_Free.begin();
			slot.generation = m_Slots[id - 1].generation + 1;
		} else {
			if(m_Slots.size() >= MaxObjects) return false;
			id = (uint32_t)m_Slots.size() + 1;
		}
		// Insert the potentially allocating index before changing a reusable slot.
		m_Handles.emplace(handle, id);
		try {
			if(id > m_Slots.size()) m_Slots.push_back(slot);
			else { m_Slots[id - 1] = slot; m_Free.erase(id); }
		} catch(...) { m_Handles.erase(handle); throw; }
		key = { id, slot.generation };
		return true;
	}
	bool Remove(ObjectKey key) {
		Slot *slot = Find(key);
		if(!slot) return false;
		if(slot->generation != UINT32_MAX) m_Free.insert(key.id);
		m_Handles.erase(slot->handle);
		slot->handle = 0; slot->team = 0;
		return true;
	}
	bool Transfer(ObjectKey key, uint8_t team) {
		Slot *slot = Find(key);
		if(!slot || team >= Teams) return false;
		slot->team = team;
		return true;
	}
	bool Resolve(ObjectKey key, uint8_t team, int32_t &handle) const {
		if(!key.Valid() || key.id > m_Slots.size()) return false;
		const Slot &slot = m_Slots[key.id - 1];
		if(!slot.handle || slot.generation != key.generation || slot.team != team) return false;
		handle = slot.handle;
		return true;
	}
	bool KeyForHandle(int32_t handle, ObjectKey &key) const {
		auto found = m_Handles.find(handle);
		if(found == m_Handles.end()) return false;
		const Slot &slot = m_Slots[found->second - 1];
		key = { found->second, slot.generation };
		return true;
	}
	const std::vector<Slot> &Snapshot() const { return m_Slots; }
	// The caller remaps handles before restoring. Invalid snapshots are atomic.
	bool Restore(const std::vector<Slot> &slots) {
		if(slots.size() > MaxObjects) return false;
		ObjectRegistry next;
		next.m_Slots = slots;
		for(size_t i = 0; i < slots.size(); ++i) {
			const Slot &slot = slots[i];
			if(!slot.generation) return false;
			if(slot.handle) {
				if(slot.team >= Teams || !next.m_Handles.emplace(slot.handle, (uint32_t)i + 1).second) return false;
			} else {
				if(slot.team) return false;
				if(slot.generation != UINT32_MAX) next.m_Free.insert((uint32_t)i + 1);
			}
		}
		m_Slots.swap(next.m_Slots); m_Handles.swap(next.m_Handles); m_Free.swap(next.m_Free);
		return true;
	}
	static bool ValidTeam(uint8_t team) { return team > 0 && team < Teams; }
private:
	Slot *Find(ObjectKey key) {
		if(!key.Valid() || key.id > m_Slots.size()) return NULL;
		Slot &slot = m_Slots[key.id - 1];
		return slot.handle && slot.generation == key.generation ? &slot : NULL;
	}
	std::vector<Slot> m_Slots;
	std::map<int32_t, uint32_t> m_Handles;
	std::set<uint32_t> m_Free;
};

enum Action : uint8_t { Hunt = 1, Defend, Secure, ForcedGoTo, Settings, AutoBuild, AutoPods, Pickup };
struct Intent {
	uint8_t sender = 0, team = 0, action = 0;
	uint64_t sequence = 0;
	uint32_t revision = 0;
	std::vector<int32_t> values;
	std::vector<ObjectKey> selection;
};
inline bool SameHeader(const Intent &a, const Intent &b) {
	return a.sender == b.sender && a.team == b.team && a.action == b.action &&
		a.sequence == b.sequence && a.revision == b.revision && a.values == b.values;
}
inline bool ValidHeader(const Intent &intent) {
	return ObjectRegistry::ValidTeam(intent.sender) && ObjectRegistry::ValidTeam(intent.team) &&
		intent.sequence > 0 && intent.action >= Hunt && intent.action <= Pickup && intent.values.size() <= MaxValues;
}
inline bool Canonical(const std::vector<ObjectKey> &keys) {
	if(keys.size() > MaxObjects) return false;
	for(size_t i = 0; i < keys.size(); ++i)
		if(!keys[i].Valid() || (i && keys[i - 1].id >= keys[i].id)) return false;
	return true;
}
inline bool ResolveSelection(const ObjectRegistry &registry, const Intent &intent, std::vector<int32_t> &output) {
	if(!ValidHeader(intent) || !Canonical(intent.selection)) return false;
	std::vector<int32_t> next;
	for(ObjectKey key : intent.selection) {
		int32_t handle;
		if(!registry.Resolve(key, intent.team, handle)) return false;
		next.push_back(handle);
	}
	output.swap(next);
	return true;
}

// Stable non-cryptographic integrity digest; authorization is external.
inline void Mix(uint64_t &digest, uint64_t value, size_t bytes) {
	for(size_t i = 0; i < bytes; ++i) { digest ^= (uint8_t)(value >> (i * 8)); digest *= UINT64_C(1099511628211); }
}
inline uint64_t Digest(uint64_t epoch, const Intent &intent) {
	uint64_t digest = UINT64_C(14695981039346656037);
	Mix(digest, epoch, 8); Mix(digest, intent.sender, 1); Mix(digest, intent.team, 1);
	Mix(digest, intent.action, 1); Mix(digest, intent.sequence, 8); Mix(digest, intent.revision, 4);
	Mix(digest, intent.values.size(), 4);
	for(int32_t value : intent.values) Mix(digest, (uint32_t)value, 4);
	Mix(digest, intent.selection.size(), 4);
	for(ObjectKey key : intent.selection) { Mix(digest, key.id, 4); Mix(digest, key.generation, 4); }
	return digest;
}

struct Chunk {
	uint64_t epoch = 0, digest = 0;
	uint32_t total = 0;
	uint16_t index = 0, count = 0;
	Intent intent;
};
inline bool ValidChunk(const Chunk &chunk) {
	if(!chunk.epoch || !ValidHeader(chunk.intent) || chunk.total > MaxObjects) return false;
	const uint32_t count = chunk.total ? (chunk.total + ChunkUnits - 1) / ChunkUnits : 1;
	if(chunk.count != count || chunk.index >= chunk.count) return false;
	const uint32_t offset = (uint32_t)chunk.index * ChunkUnits;
	const uint32_t remaining = chunk.total - offset;
	const uint32_t expected = remaining > ChunkUnits ? ChunkUnits : remaining;
	return chunk.intent.selection.size() == expected && Canonical(chunk.intent.selection);
}
inline bool MakeChunks(uint64_t epoch, const Intent &intent, std::vector<Chunk> &output) {
	if(!epoch || !ValidHeader(intent) || !Canonical(intent.selection)) return false;
	const uint64_t digest = Digest(epoch, intent);
	const size_t count = intent.selection.empty() ? 1 : (intent.selection.size() + ChunkUnits - 1) / ChunkUnits;
	std::vector<Chunk> next;
	for(size_t i = 0; i < count; ++i) {
		Chunk chunk;
		chunk.epoch = epoch; chunk.digest = digest; chunk.index = (uint16_t)i;
		chunk.count = (uint16_t)count; chunk.total = (uint32_t)intent.selection.size();
		chunk.intent.sender = intent.sender; chunk.intent.team = intent.team; chunk.intent.action = intent.action;
		chunk.intent.sequence = intent.sequence; chunk.intent.revision = intent.revision; chunk.intent.values = intent.values;
		const size_t begin = i * ChunkUnits;
		const size_t end = begin + ChunkUnits > intent.selection.size() ? intent.selection.size() : begin + ChunkUnits;
		chunk.intent.selection.assign(intent.selection.begin() + begin, intent.selection.begin() + end);
		next.push_back(std::move(chunk));
	}
	output.swap(next);
	return true;
}

// Fixed-width little-endian wire format. No native structs or raw handles.
inline void Put(std::vector<uint8_t> &bytes, uint64_t value, size_t size) {
	for(size_t i = 0; i < size; ++i) bytes.push_back((uint8_t)(value >> (i * 8)));
}
inline bool Encode(const Chunk &chunk, std::vector<uint8_t> &output) {
	if(!ValidChunk(chunk)) return false;
	std::vector<uint8_t> next = { 'V', 'M', 'I', 1 };
	Put(next, chunk.epoch, 8); Put(next, chunk.intent.sender, 1); Put(next, chunk.intent.team, 1);
	Put(next, chunk.intent.sequence, 8); Put(next, chunk.intent.revision, 4); Put(next, chunk.intent.action, 1);
	Put(next, chunk.intent.values.size(), 1); Put(next, chunk.index, 2); Put(next, chunk.count, 2);
	Put(next, chunk.total, 4); Put(next, chunk.digest, 8);
	for(int32_t value : chunk.intent.values) Put(next, (uint32_t)value, 4);
	for(ObjectKey key : chunk.intent.selection) { Put(next, key.id, 4); Put(next, key.generation, 4); }
	output.swap(next);
	return true;
}
inline bool Decode(const uint8_t *bytes, size_t size, Chunk &output) {
	if(!bytes || size < 44 || size > MaxWireBytes || bytes[0] != 'V' || bytes[1] != 'M' || bytes[2] != 'I' || bytes[3] != 1) return false;
	size_t offset = 4;
	auto get = [&](size_t count) {
		uint64_t value = 0;
		for(size_t i = 0; i < count; ++i) value |= (uint64_t)bytes[offset++] << (i * 8);
		return value;
	};
	Chunk next;
	next.epoch = get(8); next.intent.sender = (uint8_t)get(1); next.intent.team = (uint8_t)get(1);
	next.intent.sequence = get(8); next.intent.revision = (uint32_t)get(4); next.intent.action = (uint8_t)get(1);
	const size_t values = (size_t)get(1);
	next.index = (uint16_t)get(2); next.count = (uint16_t)get(2); next.total = (uint32_t)get(4); next.digest = get(8);
	if(values > MaxValues || next.total > MaxObjects || !next.epoch || !next.count) return false;
	const uint32_t count = next.total ? (next.total + ChunkUnits - 1) / ChunkUnits : 1;
	if(next.count != count || next.index >= next.count) return false;
	const size_t remaining = next.total - (uint32_t)next.index * ChunkUnits;
	const size_t keys = remaining > ChunkUnits ? ChunkUnits : remaining;
	if(size != 44 + values * 4 + keys * 8) return false;
	for(size_t i = 0; i < values; ++i) {
		const uint32_t bits = (uint32_t)get(4);
		int32_t value;
		memcpy(&value, &bits, sizeof(value));
		next.intent.values.push_back(value);
	}
	for(size_t i = 0; i < keys; ++i) { ObjectKey key; key.id = (uint32_t)get(4); key.generation = (uint32_t)get(4); next.intent.selection.push_back(key); }
	if(!ValidChunk(next)) return false;
	output = std::move(next);
	return true;
}

class Journal {
public:
	enum Result { Received, Duplicate, Complete, Invalid, ForeignEpoch, Unauthorized, Replay, Busy, Conflict };
	struct Scheduled { uint64_t turn = 0; Intent intent; };
	using Validator = std::function<bool(const Intent &)>;
	explicit Journal(uint64_t epoch, uint64_t initialTurn = 0) : m_Epoch(epoch), m_Turn(initialTurn) {}
	Result Receive(const Chunk &chunk, uint8_t trustedSender) {
		if(!ValidChunk(chunk)) return Invalid;
		if(chunk.epoch != m_Epoch || !m_Epoch) return ForeignEpoch;
		if(trustedSender != chunk.intent.sender || !ObjectRegistry::ValidTeam(trustedSender)) return Unauthorized;
		const uint8_t sender = chunk.intent.sender;
		if(m_Sequence[sender] == UINT64_MAX || chunk.intent.sequence <= m_Sequence[sender]) return Replay;
		if(chunk.intent.sequence != m_Sequence[sender] + 1) return Busy;
		Pending &pending = m_Pending[sender];
		if(!pending.used) {
			Pending next;
			next.header = chunk; next.header.intent.selection.clear();
			next.intent = chunk.intent; next.intent.selection.assign(chunk.total, ObjectKey());
			next.seen.assign(chunk.count, false); next.used = true;
			pending = std::move(next);
		} else if(!SameHeader(pending.header.intent, chunk.intent) || pending.header.total != chunk.total ||
			pending.header.count != chunk.count || pending.header.digest != chunk.digest) {
			pending.poisoned = true;
			return Conflict;
		}
		if(pending.poisoned) return Conflict;
		const size_t offset = (size_t)chunk.index * ChunkUnits;
		if(pending.seen[chunk.index]) {
			if(!std::equal(chunk.intent.selection.begin(), chunk.intent.selection.end(), pending.intent.selection.begin() + offset)) {
				pending.poisoned = true; return Conflict;
			}
			return Duplicate;
		}
		std::copy(chunk.intent.selection.begin(), chunk.intent.selection.end(), pending.intent.selection.begin() + offset);
		pending.seen[chunk.index] = true;
		if(std::find(pending.seen.begin(), pending.seen.end(), false) != pending.seen.end()) return Received;
		if(!Canonical(pending.intent.selection) || Digest(m_Epoch, pending.intent) != pending.header.digest) {
			pending.poisoned = true; return Conflict;
		}
		pending.complete = true;
		return Complete;
	}
	bool Candidate(uint8_t sender, uint64_t sequence, Intent &output) const {
		if(!ObjectRegistry::ValidTeam(sender)) return false;
		const Pending &pending = m_Pending[sender];
		if(!pending.used || !pending.complete || pending.poisoned || pending.intent.sequence != sequence) return false;
		output = pending.intent;
		return true;
	}
	// MUST be called only from an authoritative common-turn event. Neither
	// arrival order nor local completeness is a license to call Commit/Cancel.
	// Validator checks current ownership, keys, action/payload and revisions;
	// it must be deterministic and have no simulation side effects.
	bool Commit(uint8_t sender, uint64_t sequence, uint64_t digest, uint64_t turn, const Validator &validate) {
		if(!m_Epoch || !ObjectRegistry::ValidTeam(sender) || !validate || turn <= m_Turn || turn < m_LastCommit[sender] || m_Queue.size() >= MaxQueued) return false;
		Pending &pending = m_Pending[sender];
		if(!pending.used || pending.poisoned || !pending.complete || pending.intent.sequence != sequence ||
			pending.header.digest != digest || !validate(pending.intent)) return false;
		m_Queue.push_back({ turn, pending.intent });
		m_Sequence[sender] = sequence; m_LastCommit[sender] = turn;
		pending = Pending();
		return true;
	}
	bool Cancel(uint8_t sender, uint64_t sequence) {
		if(!m_Epoch || !ObjectRegistry::ValidTeam(sender) || m_Sequence[sender] == UINT64_MAX || sequence != m_Sequence[sender] + 1) return false;
		m_Pending[sender] = Pending(); m_Sequence[sender] = sequence;
		return true;
	}
	// One deterministic simulation tick at a time. The application must check
	// current object ownership again before applying each complete selection.
	bool Drain(uint64_t turn, std::vector<Scheduled> &output) {
		if(!m_Epoch || m_Turn == UINT64_MAX || turn != m_Turn + 1) return false;
		std::vector<Scheduled> due, future;
		for(const Scheduled &entry : m_Queue) (entry.turn == turn ? due : future).push_back(entry);
		std::sort(due.begin(), due.end(), [](const Scheduled &a, const Scheduled &b) {
			if(a.intent.sender != b.intent.sender) return a.intent.sender < b.intent.sender;
			return a.intent.sequence < b.intent.sequence;
		});
		output.swap(due); m_Queue.swap(future); m_Turn = turn;
		return true;
	}
	size_t Queued() const { return m_Queue.size(); }
	uint64_t Sequence(uint8_t sender) const { return ObjectRegistry::ValidTeam(sender) ? m_Sequence[sender] : 0; }
	// Trusted save/join boundary only. The checksum detects corruption, not
	// sender authority. The caller restores the corresponding object registry
	// and simulation snapshot before accepting any live event or applying orders.
	bool Snapshot(std::vector<uint8_t> &output) const {
		if(!m_Epoch) return false;
		std::vector<uint8_t> next = { 'V', 'M', 'J', 1 };
		Put(next, m_Epoch, 8); Put(next, m_Turn, 8);
		for(size_t i = 0; i < Teams; ++i) { Put(next, m_Sequence[i], 8); Put(next, m_LastCommit[i], 8); }
		std::vector<const Scheduled *> queue;
		for(const Scheduled &entry : m_Queue) queue.push_back(&entry);
		std::sort(queue.begin(), queue.end(), [](const Scheduled *a, const Scheduled *b) { return ScheduleLess(*a, *b); });
		Put(next, queue.size(), 2);
		for(const Scheduled *entry : queue) { Put(next, entry->turn, 8); WriteIntent(next, entry->intent); }
		for(size_t sender = 1; sender < Teams; ++sender) {
			const Pending &pending = m_Pending[sender];
			Put(next, pending.used ? 1U | (pending.complete ? 2U : 0U) | (pending.poisoned ? 4U : 0U) : 0U, 1);
			if(!pending.used) continue;
			Put(next, pending.header.digest, 8); WriteIntent(next, pending.intent);
			for(size_t i = 0; i < pending.seen.size(); i += 8) {
				uint8_t bits = 0;
				for(size_t b = 0; b < 8 && i + b < pending.seen.size(); ++b)
					if(pending.seen[i + b]) bits |= (uint8_t)(1U << b);
				Put(next, bits, 1);
			}
		}
		Put(next, ImageDigest(next.data(), next.size()), 8);
		if(next.size() > MaxJournalBytes) return false;
		output.swap(next);
		return true;
	}
	// Epoch is selected by the trusted caller, never adopted from saved bytes.
	// Validate the entire image in a temporary journal before replacing state.
	bool Restore(const uint8_t *bytes, size_t size) {
		if(!m_Epoch || !bytes || size < 301 || size > MaxJournalBytes ||
			bytes[0] != 'V' || bytes[1] != 'M' || bytes[2] != 'J' || bytes[3] != 1) return false;
		ImageReader checksum(bytes + size - 8, 8);
		if(checksum.Read(8) != ImageDigest(bytes, size - 8)) return false;
		ImageReader reader(bytes, size - 8); reader.Read(4);
		if(reader.Read(8) != m_Epoch) return false;
		Journal next(m_Epoch, reader.Read(8));
		for(size_t i = 0; i < Teams; ++i) { next.m_Sequence[i] = reader.Read(8); next.m_LastCommit[i] = reader.Read(8); }
		if(next.m_Sequence[0] || next.m_LastCommit[0]) return false;
		const size_t queued = (size_t)reader.Read(2);
		if(!reader.good || queued > MaxQueued) return false;
		std::array<uint64_t, Teams> lastSequence{}, lastTurn{};
		for(size_t i = 0; i < queued; ++i) {
			Scheduled entry; entry.turn = reader.Read(8);
			if(!ReadIntent(reader, entry.intent) || !Canonical(entry.intent.selection)) return false;
			const uint8_t sender = entry.intent.sender;
			if(entry.turn <= next.m_Turn || entry.turn > next.m_LastCommit[sender] ||
				entry.intent.sequence > next.m_Sequence[sender] || entry.intent.sequence <= lastSequence[sender] ||
				(!next.m_Queue.empty() && !ScheduleLess(next.m_Queue.back(), entry))) return false;
			lastSequence[sender] = entry.intent.sequence; lastTurn[sender] = entry.turn;
			next.m_Queue.push_back(std::move(entry));
		}
		for(size_t sender = 1; sender < Teams; ++sender) {
			if((!next.m_Sequence[sender] && next.m_LastCommit[sender]) ||
				(next.m_LastCommit[sender] > next.m_Turn && lastTurn[sender] != next.m_LastCommit[sender])) return false;
			const uint64_t flags = reader.Read(1);
			if(!reader.good || flags > 7 || (flags && !(flags & 1))) return false;
			if(!flags) continue;
			Pending &pending = next.m_Pending[sender];
			pending.used = true; pending.complete = (flags & 2) != 0; pending.poisoned = (flags & 4) != 0;
			pending.header.digest = reader.Read(8);
			if(!ReadIntent(reader, pending.intent) || pending.intent.sender != sender ||
				next.m_Sequence[sender] == UINT64_MAX || pending.intent.sequence != next.m_Sequence[sender] + 1) return false;
			pending.header.epoch = m_Epoch;
			pending.header.total = (uint32_t)pending.intent.selection.size();
			pending.header.count = (uint16_t)(pending.header.total ? (pending.header.total + ChunkUnits - 1) / ChunkUnits : 1);
			pending.header.intent = pending.intent; pending.header.intent.selection.clear();
			pending.seen.assign(pending.header.count, false);
			bool any = false, all = true;
			for(size_t i = 0; i < pending.seen.size(); i += 8) {
				const uint64_t bits = reader.Read(1);
				const size_t count = std::min(size_t(8), pending.seen.size() - i);
				if(!reader.good || (bits >> count)) return false;
				for(size_t b = 0; b < count; ++b) {
					const bool seen = (bits & (UINT64_C(1) << b)) != 0;
					pending.seen[i + b] = seen; any = any || seen; all = all && seen;
					const size_t begin = (i + b) * ChunkUnits;
					const size_t end = std::min(begin + ChunkUnits, pending.intent.selection.size());
					for(size_t key = begin; key < end; ++key) {
						const ObjectKey value = pending.intent.selection[key];
						if(seen ? (!value.Valid() || (key > begin && pending.intent.selection[key - 1].id >= value.id)) :
							(value.id != 0 || value.generation != 0)) return false;
					}
				}
			}
			const bool complete = all && Canonical(pending.intent.selection) && Digest(m_Epoch, pending.intent) == pending.header.digest;
			if(!any || pending.complete != complete || (all && !complete && !pending.poisoned)) return false;
		}
		if(!reader.good || reader.at != reader.size) return false;
		std::swap(m_Turn, next.m_Turn); m_Sequence.swap(next.m_Sequence); m_LastCommit.swap(next.m_LastCommit);
		m_Pending.swap(next.m_Pending); m_Queue.swap(next.m_Queue);
		return true;
	}
private:
	struct ImageReader {
		const uint8_t *bytes; size_t size, at = 0; bool good = true;
		ImageReader(const uint8_t *data, size_t count) : bytes(data), size(count) {}
		uint64_t Read(size_t count) {
			if(!good || count > size - at) { good = false; return 0; }
			uint64_t value = 0;
			for(size_t i = 0; i < count; ++i) value |= (uint64_t)bytes[at++] << (i * 8);
			return value;
		}
	};
	static uint64_t ImageDigest(const uint8_t *bytes, size_t size) {
		uint64_t digest = UINT64_C(14695981039346656037);
		for(size_t i = 0; i < size; ++i) Mix(digest, bytes[i], 1);
		return digest;
	}
	static bool ScheduleLess(const Scheduled &a, const Scheduled &b) {
		if(a.turn != b.turn) return a.turn < b.turn;
		if(a.intent.sender != b.intent.sender) return a.intent.sender < b.intent.sender;
		return a.intent.sequence < b.intent.sequence;
	}
	static void WriteIntent(std::vector<uint8_t> &bytes, const Intent &intent) {
		Put(bytes, intent.sender, 1); Put(bytes, intent.team, 1); Put(bytes, intent.action, 1);
		Put(bytes, intent.sequence, 8); Put(bytes, intent.revision, 4);
		Put(bytes, intent.values.size(), 1); Put(bytes, intent.selection.size(), 4);
		for(int32_t value : intent.values) Put(bytes, (uint32_t)value, 4);
		for(ObjectKey key : intent.selection) { Put(bytes, key.id, 4); Put(bytes, key.generation, 4); }
	}
	static bool ReadIntent(ImageReader &reader, Intent &intent) {
		intent.sender = (uint8_t)reader.Read(1); intent.team = (uint8_t)reader.Read(1); intent.action = (uint8_t)reader.Read(1);
		intent.sequence = reader.Read(8); intent.revision = (uint32_t)reader.Read(4);
		const size_t values = (size_t)reader.Read(1), keys = (size_t)reader.Read(4);
		if(!reader.good || values > MaxValues || keys > MaxObjects ||
			values * 4 + keys * 8 > reader.size - reader.at || !ValidHeader(intent)) return false;
		for(size_t i = 0; i < values; ++i) {
			const uint32_t bits = (uint32_t)reader.Read(4);
			int32_t value; memcpy(&value, &bits, sizeof(value)); intent.values.push_back(value);
		}
		for(size_t i = 0; i < keys; ++i) {
			ObjectKey key; key.id = (uint32_t)reader.Read(4); key.generation = (uint32_t)reader.Read(4); intent.selection.push_back(key);
		}
		return true;
	}
	struct Pending {
		bool used = false, complete = false, poisoned = false;
		Chunk header;
		Intent intent;
		std::vector<bool> seen;
	};
	uint64_t m_Epoch, m_Turn;
	std::array<uint64_t, Teams> m_Sequence{}, m_LastCommit{};
	std::array<Pending, Teams> m_Pending;
	std::vector<Scheduled> m_Queue;
};
}
#endif
