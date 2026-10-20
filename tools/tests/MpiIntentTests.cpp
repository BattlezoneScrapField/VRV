#include "MpiIntent.h"
#include "MpiTacticalIntent.h"
#include <stdio.h>
#include <stdlib.h>

using namespace VrvMpi;
static int checks;
static void Check(bool pass, const char *message) {
	++checks;
	if(!pass) { fprintf(stderr, "FAIL: %s\n", message); exit(1); }
}
static Intent Order(uint8_t sender = 1, size_t count = 1, uint64_t sequence = 1) {
	Intent intent;
	intent.sender = sender; intent.team = sender; intent.action = Hunt; intent.sequence = sequence;
	intent.revision = 3; intent.values = { 2, INT32_MIN, INT32_MAX };
	for(size_t i = 0; i < count; ++i) intent.selection.push_back({ (uint32_t)i + 1, 1 });
	return intent;
}
static bool Validate(const Intent &intent) {
	return intent.sender == intent.team && intent.action == Hunt && intent.revision == 3 &&
		intent.values == std::vector<int32_t>({ 2, INT32_MIN, INT32_MAX }) && !intent.selection.empty();
}
static std::vector<Chunk> Chunks(const Intent &intent, uint64_t epoch = 17) {
	std::vector<Chunk> chunks;
	Check(MakeChunks(epoch, intent, chunks), "valid complete intent forms chunks");
	return chunks;
}
static void Identity() {
	ObjectRegistry left, right;
	ObjectKey a, b, r;
	Check(!left.Add(0, 1, a) && !left.Add(10, Teams, a), "invalid handle/team leaves registry empty");
	Check(left.Add(10, 1, a) && right.Add(900, 1, r) && a == r, "different local handles get the same stable key in creation order");
	Check(left.Add(20, 2, b) && b.id == 2, "new object has distinct key");
	ObjectKey duplicate;
	Check(left.Add(10, 1, duplicate) && duplicate == a, "duplicate creation callback is idempotent");
	Check(!left.Add(10, 2, duplicate), "duplicate callback cannot transfer ownership");
	int32_t handle = -7;
	Check(left.Resolve(a, 1, handle) && handle == 10, "key resolves to local handle");
	Check(!left.Resolve(a, 2, handle) && handle == 10, "wrong team cannot resolve or change output");
	Check(left.Remove(a) && !left.Remove(a), "removal rejects a stale repeat");
	Check(!left.Resolve(a, 1, handle), "deleted key is not resolvable");
	ObjectKey reused;
	Check(left.Add(30, 1, reused) && reused.id == a.id && reused.generation == a.generation + 1, "reused slot increments generation");
	Check(!left.Resolve(a, 1, handle), "old generation cannot select replacement object");
	Check(left.Transfer(reused, 2) && !left.Resolve(reused, 1, handle) && left.Resolve(reused, 2, handle), "ownership changes are explicit and checked again");
	auto saved = left.Snapshot();
	for(auto &slot : saved) if(slot.handle) slot.handle += 1000;
	ObjectRegistry loaded;
	Check(loaded.Restore(saved) && loaded.Resolve(reused, 2, handle) && handle == 1030, "remapped snapshot preserves keys and current ownership");
	auto bad = saved; bad[1].handle = bad[0].handle;
	Check(!loaded.Restore(bad) && loaded.Resolve(b, 2, handle) && handle == 1020, "duplicate-handle snapshot refuses atomically");
	bad = saved; bad[0].generation = 0;
	Check(!loaded.Restore(bad), "zero generation snapshot refused");
	bad = saved; bad[0].handle = 0;
	Check(!loaded.Restore(bad), "empty slot with live ownership refused");
	bad = saved; bad[0].handle = 0; bad[0].team = 0; bad[0].generation = UINT32_MAX;
	Check(loaded.Restore(bad), "exhausted free generation can be restored");
	ObjectKey fresh;
	Check(loaded.Add(5000, 1, fresh) && fresh.id == 3, "exhausted generation is retired, never wraps");
	Intent selected = Order(); selected.team = 2; selected.selection = { reused, b };
	std::vector<int32_t> selection = { -1 };
	Check(ResolveSelection(left, selected, selection) && selection == std::vector<int32_t>({ 30, 20 }), "complete stable selection resolves to local handles in canonical order");
	Check(left.Transfer(b, 1) && !ResolveSelection(left, selected, selection) && selection == std::vector<int32_t>({ 30, 20 }), "ownership change rejects whole selection without a partial output");
	selected.selection[0] = a;
	Check(!ResolveSelection(left, selected, selection), "reused object identity cannot resolve stale selection");
	ObjectRegistry neutral, restoredNeutral;
	ObjectKey nav, reverse;
	Check(neutral.Add(7000,0,nav)&&neutral.Resolve(nav,0,handle)&&handle==7000,
		"neutral navigation/pool targets receive stable keys without becoming player teams");
	Check(neutral.KeyForHandle(7000,reverse)&&reverse==nav&&!neutral.KeyForHandle(7001,reverse),
		"local handle can look up its existing stable key without allocating a new identity");
	Check(restoredNeutral.Restore(neutral.Snapshot())&&restoredNeutral.Resolve(nav,0,handle),
		"neutral ownership survives identity snapshot restoration");
	selected=Order(); selected.selection={nav};
	Check(!ResolveSelection(neutral,selected,selection),"neutral object cannot be smuggled into an owned unit selection");
}
static void Wire() {
	const auto chunks = Chunks(Order(1, 512));
	for(const Chunk &chunk : chunks) {
		std::vector<uint8_t> wire;
		Check(Encode(chunk, wire) && wire.size() <= MaxWireBytes, "bounded wire encode");
		Chunk decoded;
		Check(Decode(wire.data(), wire.size(), decoded) && SameHeader(decoded.intent, chunk.intent) &&
			decoded.intent.selection == chunk.intent.selection && decoded.digest == chunk.digest, "wire round trip keeps exact signed payload and object keys");
		for(size_t size = 0; size < wire.size(); ++size) Check(!Decode(wire.data(), size, decoded), "every wire truncation refused");
		auto extra = wire; extra.push_back(0);
		Check(!Decode(extra.data(), extra.size(), decoded), "trailing wire data refused");
		for(size_t field : { size_t(0), size_t(3), size_t(26), size_t(27), size_t(30), size_t(32) }) {
			auto corrupt = wire; corrupt[field] = 255;
			Check(!Decode(corrupt.data(), corrupt.size(), decoded), "bad magic/version/action/count/bounds refused");
		}
	}
	Chunk unchanged; unchanged.epoch = 99;
	Check(!Decode(NULL, 100, unchanged) && unchanged.epoch == 99, "invalid decode preserves destination");
	Intent invalid = Order(); invalid.selection.push_back(invalid.selection[0]);
	std::vector<Chunk> output = chunks;
	Check(!MakeChunks(17, invalid, output) && output.size() == chunks.size(), "duplicate selection refuses whole order without replacing output");
	invalid = Order(); invalid.values.resize(MaxValues + 1);
	Check(!MakeChunks(17, invalid, output), "oversized payload refuses whole order");
	invalid = Order(); invalid.selection[0].generation = 0;
	Check(!MakeChunks(17, invalid, output), "invalid stable key refused");
	Intent empty = Order(1, 0); empty.action = Settings;
	Check(MakeChunks(17, empty, output) && output.size() == 1 && output[0].intent.selection.empty(), "settings envelope can carry no selection for later action validation");
	Intent largestPayload = Order(1, ChunkUnits); largestPayload.values.assign(MaxValues, INT32_MIN);
	const auto maximum = Chunks(largestPayload);
	std::vector<uint8_t> wire;
	Check(Encode(maximum[0], wire) && wire.size() == MaxWireBytes, "largest frame exactly matches bounded byte budget");
	Chunk decoded;
	Check(Decode(wire.data(), wire.size(), decoded), "largest valid frame decodes");
	uint32_t random = 731;
	for(int trial = 0; trial < 2000; ++trial) {
		auto mutation = wire;
		random = random * 1664525U + 1013904223U;
		const size_t index = random % mutation.size();
		mutation[index] ^= (uint8_t)(1U << ((random >> 24) & 7));
		if(Decode(mutation.data(), mutation.size(), decoded)) {
			std::vector<uint8_t> encoded;
			Check(Encode(decoded, encoded) && encoded == mutation, "accepted mutated wire has no ignored or ambiguously decoded bytes");
		}
	}
	Intent oversized = Order(1, MaxObjects + 1);
	Check(!MakeChunks(17, oversized, output), "capacity exhaustion refuses complete selection rather than truncating it");
}
static void AtomicSelections(size_t count) {
	const Intent intent = Order(1, count);
	const auto chunks = Chunks(intent);
	Journal first(17), second(17);
	Intent candidate;
	for(size_t i = 0; i < chunks.size(); ++i) {
		const auto a = first.Receive(chunks[i], 1);
		const auto b = second.Receive(chunks[chunks.size() - i - 1], 1);
		Check(a == (i + 1 == chunks.size() ? Journal::Complete : Journal::Received), "forward delivery has one completion");
		Check(b == a, "reverse delivery has the same completeness boundary");
		Check(first.Queued() == 0 && second.Queued() == 0, "receipt alone schedules no world action");
		if(i + 1 != chunks.size()) {
			Check(!first.Candidate(1, 1, candidate), "partial selection never exposed as a candidate");
			Check(!first.Commit(1, 1, chunks[0].digest, 2, Validate), "partial selection cannot commit");
		}
	}
	Check(first.Receive(chunks.back(), 1) == Journal::Duplicate, "identical chunk retry has no second completion");
	Check(first.Candidate(1, 1, candidate) && candidate.selection == intent.selection, "complete candidate contains every selected object");
	Check(!first.Commit(1, 1, chunks[0].digest + 1, 2, Validate), "authoritative commit digest must match complete body");
	Check(!first.Commit(1, 1, chunks[0].digest, 2, Journal::Validator()), "absent ownership/action validator cannot commit");
	Check(!first.Commit(1, 1, chunks[0].digest, 2, [](const Intent &) { return false; }), "rejected authority/action validation has no effect");
	Check(first.Commit(1, 1, chunks[0].digest, 2, Validate) && second.Commit(1, 1, chunks[0].digest, 2, Validate), "externally agreed schedule queues each complete transaction once");
	Check(first.Receive(chunks[0], 1) == Journal::Replay && !first.Commit(1, 1, chunks[0].digest, 2, Validate), "committed retry cannot duplicate command");
	std::vector<Journal::Scheduled> a, b;
	Check(!first.Drain(2, a), "skipped tick cannot silently apply a late order");
	Check(first.Drain(1, a) && a.empty() && second.Drain(1, b) && b.empty(), "accepted order waits for agreed simulation turn");
	Check(first.Drain(2, a) && second.Drain(2, b) && a.size() == 1 && b.size() == 1 &&
		a[0].intent.selection.size() == count && a[0].intent.selection == b[0].intent.selection, "different chunk arrival orders yield identical complete scheduled selection");
	Check(!first.Drain(2, a), "a simulation turn cannot be replayed");
}
static void Refusals() {
	auto chunks = Chunks(Order(1, 256));
	Journal journal(17);
	Chunk bad = chunks[0]; bad.epoch = 18;
	Check(journal.Receive(bad, 1) == Journal::ForeignEpoch, "foreign epoch cannot enter pending state");
	Check(journal.Receive(chunks[0], 2) == Journal::Unauthorized, "payload cannot impersonate authoritative sender");
	bad = chunks[0]; bad.intent.sequence = 2;
	Check(journal.Receive(bad, 1) == Journal::Busy, "sequence gap cannot bypass pending transaction");
	Check(journal.Receive(chunks[0], 1) == Journal::Received, "valid first half received");
	bad = chunks[0]; bad.intent.selection[0].generation++;
	Check(journal.Receive(bad, 1) == Journal::Conflict, "conflicting duplicate poisons entire transaction");
	Check(journal.Receive(chunks[1], 1) == Journal::Conflict && !journal.Commit(1, 1, chunks[0].digest, 2, Validate), "poisoned transaction cannot execute a surviving subset");
	Check(journal.Cancel(1, 1) && journal.Sequence(1) == 1, "external common cancellation advances sequence");
	Check(journal.Receive(chunks[0], 1) == Journal::Replay, "cancelled batch cannot revive on retry");
	Check(!journal.Cancel(0, 1) && !journal.Cancel(1, 1) && !journal.Cancel(1, 3), "invalid cancellation cannot change sequence");
	chunks = Chunks(Order(1, 256, 2));
	bad = chunks[1]; bad.intent.selection[0].generation++;
	Check(journal.Receive(chunks[0], 1) == Journal::Received && journal.Receive(bad, 1) == Journal::Conflict, "final whole-selection digest detects corrupted later chunk");
	Journal invalidOwner(17);
	Intent intent = Order(); intent.team = 2;
	const auto other = Chunks(intent);
	Check(invalidOwner.Receive(other[0], 1) == Journal::Complete && !invalidOwner.Commit(1, 1, other[0].digest, 2, Validate), "team ownership is validated at commit, never trusted from packet");
	Journal noSession(0);
	Check(noSession.Receive(other[0], 1) == Journal::ForeignEpoch, "zero-epoch journal is inert");
	std::vector<Journal::Scheduled> none;
	Check(!noSession.Cancel(1, 1) && !noSession.Drain(1, none), "zero-epoch journal cannot advance any protocol state");
	// Conflicts poison both peers regardless of which copy arrives first.
	const auto original = Chunks(Order(1, 256));
	Chunk conflict = original[0]; conflict.intent.values[0] = 1;
	Journal left(17), right(17);
	Check(left.Receive(original[0], 1) == Journal::Received && right.Receive(conflict, 1) == Journal::Received, "opposite initial arrivals stay incomplete");
	Check(left.Receive(conflict, 1) == Journal::Conflict && right.Receive(original[0], 1) == Journal::Conflict, "opposite conflicting arrivals both refuse entire transaction");
	Check(left.Cancel(1, 1) && right.Cancel(1, 1), "common cancellation converges conflicting batches");
	Journal incomplete(17), complete(17);
	Check(incomplete.Receive(original[0], 1) == Journal::Received, "one peer can have a missing chunk");
	for(const auto &chunk : original) complete.Receive(chunk, 1);
	Check(incomplete.Cancel(1, 1) && complete.Cancel(1, 1), "external common cancellation rejects complete and incomplete batches alike");
	std::vector<Journal::Scheduled> a, b;
	Check(incomplete.Drain(1, a) && complete.Drain(1, b) && a.empty() && b.empty(), "incomplete shared transaction never produces a subset action");
}
static void Scheduling() {
	Journal journal(17);
	const auto second = Chunks(Order(2));
	const auto first = Chunks(Order(1));
	Check(journal.Receive(second[0], 2) == Journal::Complete && journal.Receive(first[0], 1) == Journal::Complete, "simultaneous players assemble independently");
	Check(journal.Commit(2, 1, second[0].digest, 1, Validate) && journal.Commit(1, 1, first[0].digest, 1, Validate), "commit callback order may differ from canonical application order");
	std::vector<Journal::Scheduled> output;
	Check(journal.Drain(1, output) && output.size() == 2 && output[0].intent.sender == 1 && output[1].intent.sender == 2, "same-turn application sorted by sender then sequence");
	Journal full(17);
	for(uint64_t seq = 1; seq <= MaxQueued; ++seq) {
		const auto chunk = Chunks(Order(1, 1, seq));
		Check(full.Receive(chunk[0], 1) == Journal::Complete && full.Commit(1, seq, chunk[0].digest, 5, Validate), "bounded queue accepts each complete transaction");
	}
	const auto waiting = Chunks(Order(1, 1, MaxQueued + 1));
	Check(full.Receive(waiting[0], 1) == Journal::Complete && !full.Commit(1, MaxQueued + 1, waiting[0].digest, 5, Validate) &&
		full.Sequence(1) == MaxQueued && full.Queued() == MaxQueued, "queue exhaustion refuses whole commit and preserves pending retry");
	for(uint64_t turn = 1; turn <= 5; ++turn) Check(full.Drain(turn, output), "queue drains consecutive ticks");
	Check(output.size() == MaxQueued && output.front().intent.sequence == 1 && output.back().intent.sequence == MaxQueued, "every accepted same-team command applies once in sequence");
	Check(!full.Commit(1, MaxQueued + 1, waiting[0].digest, 5, Validate) && full.Commit(1, MaxQueued + 1, waiting[0].digest, 6, Validate), "past schedule refused, pending retry can use later externally agreed turn");
}
static void TacticalAdapters() {
	ObjectRegistry left,right; ObjectKey a,b,c,d;
	Check(left.Add(100,1,a)&&left.Add(200,1,b)&&right.Add(900,1,c)&&right.Add(800,1,d),"two virtual peers register the same objects with different local handles");
	Intent intent;intent.sender=1;intent.team=1;intent.sequence=1;intent.revision=7;intent.selection={a,b};
	for(int mode=0;mode<=2;++mode) {
		intent.action=Hunt;intent.values={0,mode,10};VrvOrders::Command x,y;
		Check(ResolveTacticalIntent(intent,left,1,7,x)&&ResolveTacticalIntent(intent,right,1,7,y),"both peers decode the same complete Hunt intent");
		Check(x.action==VrvOrders::Hunt&&x.mode==mode&&y.mode==mode&&x.repair==10&&y.repair==10&&
			x.units==std::vector<int32_t>({100,200})&&y.units==std::vector<int32_t>({900,800}),"peer-local handles preserve identical cohort, mode and policy");
	}
	for(int role:{8,16,32}) {
		intent.values={role,0,0};VrvOrders::Command out;
		Check(ResolveTacticalIntent(intent,left,1,7,out)&&out.action==VrvOrders::Role&&out.role==role,"role orders use the same typed simulation entry point");
	}
	intent.action=Defend;intent.values.clear();VrvOrders::Command out;
	Check(ResolveTacticalIntent(intent,left,1,7,out)&&out.action==VrvOrders::Defend,"Defend resolves explicit owning team and full selection");
	intent.action=Secure;intent.values={2,100};
	Check(ResolveTacticalIntent(intent,left,1,7,out)&&out.action==VrvOrders::Secure&&out.mode==2&&out.share==100,"Secure preserves mode and turret share");
	const auto old=out;
	for(const auto& invalid:std::vector<std::vector<int32_t>>{{-1,50},{3,50},{0,9},{0,101},{0},{0,50,1}}) {
		intent.values=invalid;
		Check(!ResolveTacticalIntent(intent,left,1,7,out)&&out.units==old.units&&out.mode==old.mode,"malformed payload refuses atomically");
	}
	intent.values={0,50};
	Check(!ResolveTacticalIntent(intent,left,2,7,out)&&!ResolveTacticalIntent(intent,left,1,8,out),"team authority and settings revision cannot be supplied by local UI");
	Check(left.Transfer(b,2)&&!ResolveTacticalIntent(intent,left,1,7,out),"ownership change invalidates entire accepted selection");
	intent.action=AutoBuild;
	Check(!ResolveTacticalIntent(intent,right,1,7,out),"unsupported action is refused until its simulation adapter exists");
}
int main() {
	TacticalAdapters();
	Identity(); Wire(); AtomicSelections(512); AtomicSelections(2048); AtomicSelections(MaxObjects); Refusals(); Scheduling();
	printf("PASS: %d executed MPI identity, wire, atomic selection and scheduled journal checks.\n", checks);
	return 0;
}
