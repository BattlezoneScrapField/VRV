#include "VrvLog.h"

#include <ScriptUtils.h>
#include "ProfilePath.h"
#include "LogHistory.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

#include <process.h>
#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

// SRC-842, T-1068 & Audit III P1-07:
// - VRV.log stays bounded (< 4 MB per file, latest 9 archives retained).
// - Persistent shared Win32 append handle eliminates per-line CreateFileW /
//   CloseHandle / AV-scan overhead.
// - Formatting (vsnprintf) and profile-path lookup execute outside the log
//   mutex so callers never serialize formatting or stall on disk I/O.
// - When async mode is enabled (active missions), callers enqueue into a
//   bounded ring (1,024 entries / 2 MiB cap) and a background writer thread
//   coalesces batches into WriteFile and performs 4 MB Archive + Prune off the
//   simulation/render threads, with explicit dropped-message accounting and
//   crash-safe synchronous VrvLogCritical / VrvLogFlush.
namespace {
constexpr unsigned long long kLogMaxBytes        = 4ull << 20;
constexpr size_t             kAsyncMaxEntries    = 1024;
constexpr size_t             kAsyncMaxBytes      = 2u << 20;
constexpr size_t             kWriteBatchTarget   = 65536;

inline std::uint64_t LogNowUs() {
	return static_cast<std::uint64_t>(
		std::chrono::duration_cast<std::chrono::microseconds>(
			std::chrono::steady_clock::now().time_since_epoch()).count());
}

struct AtomicLogStats {
	std::atomic<std::uint64_t> enqueued{0};
	std::atomic<std::uint64_t> written{0};
	std::atomic<std::uint64_t> dropped{0};
	std::atomic<std::uint64_t> criticalWrites{0};
	std::atomic<std::uint64_t> writeBatches{0};
	std::atomic<std::uint64_t> rotations{0};
	std::atomic<std::uint64_t> formatTotalUs{0};
	std::atomic<std::uint64_t> mutexWaitUs{0};
	std::atomic<std::uint64_t> writeFileUs{0};
	std::atomic<std::uint64_t> archivePruneUs{0};

	VrvLogStats Snapshot() const {
		VrvLogStats s{};
		s.enqueued       = enqueued.load(std::memory_order_relaxed);
		s.written        = written.load(std::memory_order_relaxed);
		s.dropped        = dropped.load(std::memory_order_relaxed);
		s.criticalWrites = criticalWrites.load(std::memory_order_relaxed);
		s.writeBatches   = writeBatches.load(std::memory_order_relaxed);
		s.rotations      = rotations.load(std::memory_order_relaxed);
		s.formatTotalUs  = formatTotalUs.load(std::memory_order_relaxed);
		s.mutexWaitUs    = mutexWaitUs.load(std::memory_order_relaxed);
		s.writeFileUs    = writeFileUs.load(std::memory_order_relaxed);
		s.archivePruneUs = archivePruneUs.load(std::memory_order_relaxed);
		return s;
	}

	void Reset() {
		enqueued.store(0, std::memory_order_relaxed);
		written.store(0, std::memory_order_relaxed);
		dropped.store(0, std::memory_order_relaxed);
		criticalWrites.store(0, std::memory_order_relaxed);
		writeBatches.store(0, std::memory_order_relaxed);
		rotations.store(0, std::memory_order_relaxed);
		formatTotalUs.store(0, std::memory_order_relaxed);
		mutexWaitUs.store(0, std::memory_order_relaxed);
		writeFileUs.store(0, std::memory_order_relaxed);
		archivePruneUs.store(0, std::memory_order_relaxed);
	}
};

static AtomicLogStats s_LogStats;

struct PersistentLogFile {
	HANDLE handle = INVALID_HANDLE_VALUE;
	std::wstring root;
	std::wstring path;
	unsigned long long writtenBytes = 0;
	bool started = false;

	void Close() {
		if(handle != INVALID_HANDLE_VALUE) {
			CloseHandle(handle);
			handle = INVALID_HANDLE_VALUE;
		}
	}

	~PersistentLogFile() { Close(); }

	bool EnsureOpen(const std::wstring &wantRoot) {
		const bool rootChanged = (wantRoot != root);
		const bool needRoll = started && !rootChanged && (writtenBytes >= kLogMaxBytes);
		if(handle != INVALID_HANDLE_VALUE && !rootChanged && !needRoll)
			return true;

		Close();
		root = wantRoot;
		path = root + L"VRV.log";

		const bool starting = !started || rootChanged || needRoll;
		const std::uint64_t tArch0 = LogNowUs();
		const bool archived = starting ? vrv::logging::Archive(root) : true;
		const DWORD disp = (starting && archived) ? CREATE_ALWAYS : OPEN_ALWAYS;
		handle = CreateFileW(
			path.c_str(),
			FILE_APPEND_DATA,
			FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			nullptr,
			disp,
			FILE_ATTRIBUTE_NORMAL,
			nullptr);
		if(handle == INVALID_HANDLE_VALUE)
			return false;

		if(starting && archived) {
			writtenBytes = 0;
			vrv::logging::Prune(root);
			if(needRoll) s_LogStats.rotations.fetch_add(1, std::memory_order_relaxed);
		} else {
			LARGE_INTEGER size{};
			if(GetFileSizeEx(handle, &size) && size.QuadPart > 0)
				writtenBytes = static_cast<unsigned long long>(size.QuadPart);
		}
		const std::uint64_t tArch1 = LogNowUs();
		if(starting && tArch1 >= tArch0) {
			s_LogStats.archivePruneUs.fetch_add(tArch1 - tArch0, std::memory_order_relaxed);
		}
		started = true;
		return true;
	}

	void WriteBytes(const char *data, size_t len, bool flushBuffers) {
		if(handle == INVALID_HANDLE_VALUE || len == 0) return;
		const std::uint64_t t0 = LogNowUs();
		DWORD wrote = 0;
		if(WriteFile(handle, data, static_cast<DWORD>(len), &wrote, nullptr)) {
			writtenBytes += wrote;
			if(flushBuffers) FlushFileBuffers(handle);
			s_LogStats.writeBatches.fetch_add(1, std::memory_order_relaxed);
		} else {
			Close();
		}
		const std::uint64_t t1 = LogNowUs();
		if(t1 >= t0) s_LogStats.writeFileUs.fetch_add(t1 - t0, std::memory_order_relaxed);
	}
};

struct QueuedLogEntry {
	std::wstring root;
	std::string  line;
};

struct AsyncLogSystem {
	std::mutex              ioMutex;
	PersistentLogFile       file;

	std::mutex              queueMutex;
	std::condition_variable queueCv;
	std::condition_variable flushCv;
	std::deque<QueuedLogEntry> queue;
	size_t                  queuedBytes        = 0;
	std::uint64_t           droppedPendingNote = 0;
	bool                    asyncEnabled       = false;
	bool                    stopping           = false;
	bool                    workerBusy         = false;
	HANDLE                  workerHandle       = nullptr;

	static unsigned __stdcall WorkerProc(void *ctx) {
		static_cast<AsyncLogSystem *>(ctx)->RunWorker();
		return 0;
	}

	void EnsureWorkerStartedLocked() {
		if(workerHandle || stopping) return;
		const uintptr_t h = _beginthreadex(nullptr, 0, &WorkerProc, this, 0, nullptr);
		if(h != 0) workerHandle = reinterpret_cast<HANDLE>(h);
	}

	void WriteBatchLocked(const std::vector<QueuedLogEntry> &batch, std::uint64_t droppedNote, bool flushBuffers) {
		if(batch.empty() && droppedNote == 0) return;
		std::string coalesced;
		coalesced.reserve(kWriteBatchTarget);
		std::wstring currentRoot;
		bool haveRoot = false;
		auto flushCoalesced = [&]() {
			if(coalesced.empty() || !haveRoot) return;
			if(file.EnsureOpen(currentRoot)) {
				file.WriteBytes(coalesced.data(), coalesced.size(), flushBuffers);
			}
			coalesced.clear();
		};

		if(droppedNote > 0 && !batch.empty()) {
			char note[160];
			const int n = snprintf(note, sizeof(note),
				"[VRV log] dropped %llu message(s) due to bounded async queue backpressure\n",
				static_cast<unsigned long long>(droppedNote));
			if(n > 0) {
				currentRoot = batch.front().root;
				haveRoot = true;
				coalesced.append(note, static_cast<size_t>(n));
			}
		}

		for(const auto &e : batch) {
			if(!haveRoot) {
				currentRoot = e.root;
				haveRoot = true;
			} else if(e.root != currentRoot) {
				flushCoalesced();
				currentRoot = e.root;
			}
			// Keep rotation threshold accurate: flush before a rollover boundary.
			if(file.started && file.root == currentRoot &&
			   file.writtenBytes + coalesced.size() >= kLogMaxBytes) {
				flushCoalesced();
			}
			if(coalesced.size() + e.line.size() > kWriteBatchTarget && !coalesced.empty()) {
				flushCoalesced();
			}
			coalesced.append(e.line);
			s_LogStats.written.fetch_add(1, std::memory_order_relaxed);
		}
		flushCoalesced();
	}

	void RunWorker() {
		std::vector<QueuedLogEntry> batch;
		batch.reserve(64);
		for(;;) {
			batch.clear();
			std::uint64_t droppedNote = 0;
			{
				std::unique_lock<std::mutex> lock(queueMutex);
				queueCv.wait(lock, [&]() { return stopping || !queue.empty(); });
				if(queue.empty() && stopping) {
					workerBusy = false;
					flushCv.notify_all();
					return;
				}
				workerBusy = true;
				while(!queue.empty() && batch.size() < 128) {
					queuedBytes -= queue.front().line.size();
					batch.push_back(std::move(queue.front()));
					queue.pop_front();
				}
				droppedNote = droppedPendingNote;
				droppedPendingNote = 0;
			}
			{
				std::lock_guard<std::mutex> ioLock(ioMutex);
				WriteBatchLocked(batch, droppedNote, false);
			}
			{
				std::lock_guard<std::mutex> lock(queueMutex);
				workerBusy = false;
				if(queue.empty()) flushCv.notify_all();
			}
		}
	}

	void Flush() {
		std::vector<QueuedLogEntry> leftover;
		std::uint64_t droppedNote = 0;
		{
			std::unique_lock<std::mutex> lock(queueMutex);
			if(workerHandle && WaitForSingleObject(workerHandle, 0) == WAIT_TIMEOUT) {
				queueCv.notify_one();
				flushCv.wait_for(lock, std::chrono::milliseconds(500),
					[&]() { return queue.empty() && !workerBusy; });
			}
			while(!queue.empty()) {
				queuedBytes -= queue.front().line.size();
				leftover.push_back(std::move(queue.front()));
				queue.pop_front();
			}
			droppedNote = droppedPendingNote;
			droppedPendingNote = 0;
		}
		if(!leftover.empty() || droppedNote > 0) {
			std::lock_guard<std::mutex> ioLock(ioMutex);
			WriteBatchLocked(leftover, droppedNote, true);
		}
	}

	void SetAsync(bool enabled) {
		if(!enabled) {
			Flush();
			HANDLE toClose = nullptr;
			{
				std::lock_guard<std::mutex> lock(queueMutex);
				asyncEnabled = false;
				if(workerHandle) {
					stopping = true;
					queueCv.notify_all();
					toClose = workerHandle;
					workerHandle = nullptr;
				}
			}
			if(toClose) {
				WaitForSingleObject(toClose, 250);
				CloseHandle(toClose);
			}
			{
				std::lock_guard<std::mutex> lock(queueMutex);
				stopping = false;
			}
		} else {
			std::lock_guard<std::mutex> lock(queueMutex);
			stopping = false;
			asyncEnabled = true;
			EnsureWorkerStartedLocked();
		}
	}

	void Submit(const std::wstring &root, const char *data, size_t len, bool critical) {
		if(critical) {
			s_LogStats.criticalWrites.fetch_add(1, std::memory_order_relaxed);
			Flush();
			const std::uint64_t tw0 = LogNowUs();
			std::lock_guard<std::mutex> ioLock(ioMutex);
			const std::uint64_t tw1 = LogNowUs();
			if(tw1 >= tw0) s_LogStats.mutexWaitUs.fetch_add(tw1 - tw0, std::memory_order_relaxed);
			if(file.EnsureOpen(root)) {
				file.WriteBytes(data, len, /*flushBuffers=*/true);
				s_LogStats.written.fetch_add(1, std::memory_order_relaxed);
			}
			return;
		}

		bool queuedOk = false;
		bool useAsync = false;
		{
			const std::uint64_t tw0 = LogNowUs();
			std::lock_guard<std::mutex> lock(queueMutex);
			const std::uint64_t tw1 = LogNowUs();
			if(tw1 >= tw0) s_LogStats.mutexWaitUs.fetch_add(tw1 - tw0, std::memory_order_relaxed);
			useAsync = asyncEnabled;
			if(useAsync) {
				EnsureWorkerStartedLocked();
				if(workerHandle) {
					if(queue.size() < kAsyncMaxEntries && queuedBytes + len <= kAsyncMaxBytes) {
						queue.push_back({ root, std::string(data, len) });
						queuedBytes += len;
						s_LogStats.enqueued.fetch_add(1, std::memory_order_relaxed);
						queuedOk = true;
						queueCv.notify_one();
					} else {
						++droppedPendingNote;
						s_LogStats.dropped.fetch_add(1, std::memory_order_relaxed);
						queueCv.notify_one();
						return;
					}
				}
			}
		}
		if(queuedOk) return;

		// Synchronous path (standalone test harnesses or if thread creation unavailable).
		const std::uint64_t tw0 = LogNowUs();
		std::lock_guard<std::mutex> ioLock(ioMutex);
		const std::uint64_t tw1 = LogNowUs();
		if(tw1 >= tw0) s_LogStats.mutexWaitUs.fetch_add(tw1 - tw0, std::memory_order_relaxed);
		if(file.EnsureOpen(root)) {
			file.WriteBytes(data, len, false);
			s_LogStats.written.fetch_add(1, std::memory_order_relaxed);
		}
	}

	~AsyncLogSystem() {
		// Safe against Windows Loader Lock: bounded wait + direct sync drain.
		SetAsync(false);
		file.Close();
	}
};

static AsyncLogSystem s_LogSys;

void FormatAndDispatch(bool critical, const char *format, va_list args) {
	if(!format) return;
	// Resolve profile path and format line OUTSIDE the log mutex!
	const std::wstring root = vrv::profile::Folder();
	if(root.empty() || (root.size() > 1024))
		return;

	const std::uint64_t tf0 = LogNowUs();
	char stackBuf[4096];
	std::string heapBuf;
	const char *lineData = nullptr;
	size_t lineLen = 0;

	va_list argsCopy;
	va_copy(argsCopy, args);
	const int needed = vsnprintf(stackBuf, sizeof(stackBuf) - 1, format, args);
	if(needed >= 0 && static_cast<size_t>(needed) < sizeof(stackBuf) - 1) {
		stackBuf[needed] = '\n';
		lineData = stackBuf;
		lineLen = static_cast<size_t>(needed) + 1;
	} else if(needed > 0) {
		heapBuf.resize(static_cast<size_t>(needed) + 1);
		vsnprintf(&heapBuf[0], heapBuf.size(), format, argsCopy);
		heapBuf[static_cast<size_t>(needed)] = '\n';
		lineData = heapBuf.data();
		lineLen = heapBuf.size();
	}
	va_end(argsCopy);
	const std::uint64_t tf1 = LogNowUs();
	if(tf1 >= tf0) s_LogStats.formatTotalUs.fetch_add(tf1 - tf0, std::memory_order_relaxed);
	if(!lineData || lineLen == 0) return;

	s_LogSys.Submit(root, lineData, lineLen, critical);

#ifdef _DEBUG
	wchar_t mirrorPath[MAX_PATH]{};
	size_t mirrorLen = 0;
	if(_wgetenv_s(&mirrorLen, mirrorPath, MAX_PATH, L"VRV_LOG_MIRROR") == 0 && mirrorLen > 1) {
		static std::mutex s_MirrorMutex;
		static bool s_MirrorStarted = false;
		std::lock_guard<std::mutex> mlock(s_MirrorMutex);
		FILE *mirror = _wfsopen(mirrorPath, s_MirrorStarted ? L"a" : L"w", _SH_DENYNO);
		if(mirror != NULL) {
			s_MirrorStarted = true;
			fwrite(lineData, 1, lineLen, mirror);
			fclose(mirror);
		}
	}
#endif
}
} // namespace

void VrvLog(const char *format, ...)
{
	if(!format) return;
	va_list args;
	va_start(args, format);
	FormatAndDispatch(false, format, args);
	va_end(args);
}

void VrvLogCritical(const char *format, ...)
{
	if(!format) return;
	va_list args;
	va_start(args, format);
	FormatAndDispatch(true, format, args);
	va_end(args);
}

void VrvLogSetAsync(bool enabled)
{
	s_LogSys.SetAsync(enabled);
}

void VrvLogFlush()
{
	s_LogSys.Flush();
}

VrvLogStats VrvLogGetStats()
{
	return s_LogStats.Snapshot();
}

void VrvLogResetStats()
{
	s_LogStats.Reset();
}
