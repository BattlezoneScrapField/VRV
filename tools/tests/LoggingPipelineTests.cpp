#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

static std::wstring gOutputDir;
bool GetOutputPath(size_t &size, wchar_t *text) {
    size = gOutputDir.size() + 1;
    if (text) wcscpy_s(text, size, gOutputDir.c_str());
    return true;
}

#include "logger_impl.inc"

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL LoggingPipeline: %s\n", why);
        std::exit(1);
    }
}

int main() {
    namespace fs = std::filesystem;
    const auto tempRoot = fs::temp_directory_path() / "vrv_async_log_test";
    std::error_code ec;
    fs::remove_all(tempRoot, ec);
    fs::create_directories(tempRoot, ec);
    gOutputDir = tempRoot.wstring();

    // 1. Async mode ordering & batching across 500 lines
    VrvLogResetStats();
    VrvLogSetAsync(true);
    for (int i = 0; i < 500; ++i) {
        VrvLog("async_seq %d payload_%04d", i, i * 3);
    }
    VrvLogFlush();

    {
        const auto logPath = tempRoot / L"VRV.log";
        std::ifstream in(logPath);
        Check(static_cast<bool>(in), "VRV.log created by async background writer");
        std::string line;
        int seen = 0;
        while (std::getline(in, line)) {
            int idx = -1, val = -1;
            if (sscanf_s(line.c_str(), "async_seq %d payload_%d", &idx, &val) == 2) {
                Check(idx == seen && val == seen * 3, "async messages written in exact FIFO order");
                ++seen;
            }
        }
        Check(seen == 500, "all 500 async messages flushed cleanly");
        const auto st = VrvLogGetStats();
        Check(st.enqueued == 500 && st.written >= 500 && st.dropped == 0,
              "async stats count enqueued/written with zero drops under normal burst");
        Check(st.writeBatches < 500,
              "background writer coalesces queued messages into fewer WriteFile syscalls");
    }

    // 2. Crash-safe critical-event handling: VrvLogCritical drains async queue & flushes immediately!
    VrvLog("pre_critical_1");
    VrvLog("pre_critical_2");
    VrvLogCritical("CRITICAL_EVENT fatal=42");
    {
        std::ifstream in(tempRoot / L"VRV.log");
        std::string line;
        bool sawPre2 = false, sawCrit = false;
        while (std::getline(in, line)) {
            if (line == "pre_critical_2") sawPre2 = true;
            if (line == "CRITICAL_EVENT fatal=42") {
                Check(sawPre2, "critical write preserves ordering after prior async lines");
                sawCrit = true;
            }
        }
        Check(sawCrit, "critical event immediately persisted to disk without needing manual flush");
        Check(VrvLogGetStats().criticalWrites == 1, "criticalWrites stat incremented");
    }

    // 3. Explicit backpressure drop accounting under extreme burst (> 1024 entries / 2 MiB)
    {
        const std::string big(3500, 'Z');
        for (int i = 0; i < 2000; ++i) {
            VrvLog("storm %d %s", i, big.c_str());
        }
        VrvLogFlush();
        const auto st = VrvLogGetStats();
        // Either the fast SSD drained fast enough OR drops occurred and were explicitly accounted in the log!
        if (st.dropped > 0) {
            bool sawDropNote = false;
            for (const auto &entry : fs::directory_iterator(tempRoot)) {
                std::ifstream in(entry.path());
                std::string line;
                while (std::getline(in, line)) {
                    if (line.find("[VRV log] dropped") != std::string::npos) {
                        sawDropNote = true;
                        break;
                    }
                }
                if (sawDropNote) break;
            }
            Check(sawDropNote, "backpressure drops emit explicit dropped-message accounting into VRV.log");
        }
        // Also verify 4 MB rollover happened cleanly off-thread!
        const auto curSize = fs::file_size(tempRoot / L"VRV.log");
        Check(curSize < (5ull << 20), "async rollover keeps active VRV.log under 5 MB");
        Check(st.rotations >= 1 || st.dropped > 0, "large async storm triggers rotation or bounded backpressure");
    }

    // 4. Multi-threaded producers do not deadlock or lose critical messages
    {
        VrvLogResetStats();
        std::vector<std::thread> threads;
        for (int t = 0; t < 4; ++t) {
            threads.emplace_back([t]() {
                for (int i = 0; i < 100; ++i) {
                    VrvLog("mt_worker %d msg %d", t, i);
                }
            });
        }
        for (auto &th : threads) th.join();
        VrvLogFlush();
        const auto st = VrvLogGetStats();
        Check(st.enqueued + st.dropped == 400, "all 400 multi-threaded log calls accounted cleanly");
    }

    VrvLogSetAsync(false);
    fs::remove_all(tempRoot, ec);
    std::printf("PASS: %d P1-07 async logging pipeline, batching, critical flush & rotation checks\n", gChecks);
    return 0;
}
