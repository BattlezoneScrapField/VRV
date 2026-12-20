#include "EngineCommandMarker.h"
#include "CombatBatch.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <set>
#include <thread>
#include <utility>
#include <windows.h>
#include <psapi.h>
#pragma comment(lib,"psapi.lib")

using namespace vrv::marker;
static int checks=0,stockCalls=0,submissions=0,unlocks=0;
static long long totalDrawVertices=0;
static int vertexCount=0,indexCount=0,stride=0,seenTexture=0;
static bool failVertices=false,failIndices=false,failAllocation=false,room=true;
static unsigned seenEax=0,seenEcx=0,seenEdx=0,seenFlags=0;
static float seenX87=0,seenXmm=0;
static void* finishedItem=nullptr;
static void* nativeSite=nullptr;
static unsigned allocationEsp=0,constructionEsp=0;
static Vertex outputVertices[2048];
static std::uint16_t outputIndices[3072];
static int nativeRoomLimit=2048;
static bool recordGeometry=false;
static std::vector<Vertex> submittedGeometry;
static unsigned char renderItem[0x140];
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static bool Near(float a,float b) {return std::fabs(a-b)<0.0005f;}
static float Height(float x,float z) {return x*0.25f-z*0.125f;}
static float BadHeight(float,float) {return std::numeric_limits<float>::quiet_NaN();}
static float TerrainFindFloor(float x,float z) {return Height(x,z);}
#include "TerrainQuadImpl.inc"

static void TestGroundPulse() {
    const GroundPulse pulse{{20,4,30},1000,true};
    const Point camera{20,24,8};
    Mesh early, late;
    Check(BuildGroundPulse(pulse,1000,camera,.5f,.5f,Height,early),"a ground order appears immediately");
    Check(BuildGroundPulse(pulse,1570,camera,.5f,.5f,Height,late),"a ground order remains visible while fading");
    Check(early.vertexCount==84 && early.indexCount==264,"the pulse contains four independent curved 3D arrows");
    for(int arrow=0;arrow<4;++arrow) {
        const int first=arrow*21;
        const auto distance=[&](const Vertex& v) {return std::hypot(v.x-pulse.center.x,v.z-pulse.center.z);};
        Check(distance(early.vertices[first+19])<distance(early.vertices[first+1]),"each arrow points inward");
        Check(distance(late.vertices[first+19])<distance(early.vertices[first+19]),"each arrow travels toward the ordered point");
        Check(late.vertices[first].a<early.vertices[first].a,"the pulse fades near the end");
        Check(early.vertices[first+1].y-Height(early.vertices[first+1].x,early.vertices[first+1].z)>
            early.vertices[first].y-Height(early.vertices[first].x,early.vertices[first].z),"the arrow ridge has true height above its edges");
    }
    for(int i=0;i<early.indexCount;++i)
        Check(early.indices[i]<early.vertexCount,"pulse faces use in-range native vertex indices");
    Check(!BuildGroundPulse(pulse,1640,camera,.5f,.5f,Height,late) && !late.indexCount,"the pulse expires and emits no stale geometry");
    Check(!BuildGroundPulse(pulse,1000,camera,.5f,.5f,BadHeight,late) && !late.vertexCount,"invalid terrain discards the mesh");
}

static void Camera(Point& p) {p={0,10,-20};__asm {fninit} __asm {xorps xmm0,xmm0}}
static bool __fastcall Room(int vertices,int) {return room && vertices<=nativeRoomLimit;}
__declspec(naked) static Vertex* FakeVertices() {
    __asm {
        mov vertexCount,ecx
        mov stride,edx
        mov eax,[esp+8]
        mov dword ptr [eax],7
        mov eax,[esp+12]
        mov dword ptr [eax],0x1234
        xor eax,eax
        cmp failVertices,0
        jne done
        lea eax,outputVertices
    done:
        ret
    }
}
__declspec(naked) static std::uint16_t* FakeIndices() {
    __asm {
        mov indexCount,ecx
        mov dword ptr [edx],11
        mov eax,[esp+4]
        mov dword ptr [eax],0x5678
        xor eax,eax
        cmp failIndices,0
        jne done
        lea eax,outputIndices
    done:
        ret
    }
}
static void __fastcall Unlock(int handle) {Check(handle==0x1234 || handle==0x5678,"correct native unlock handle");++unlocks;}
// Public185 RVA32df68 ends in RET 4. The native allocator owns its one
// stack argument; capture both adjacent call boundaries before C++ prologues.
static void* __stdcall AllocateImpl(unsigned bytes) {Check(bytes==sizeof(renderItem),"native render item size");return failAllocation?nullptr:renderItem;}
__declspec(naked) static void* __stdcall Allocate(unsigned) {
    __asm {mov allocationEsp,esp}
    __asm {jmp AllocateImpl}
}
static void* __fastcall ConstructImpl(void* item,void*) {
    Check(constructionEsp==allocationEsp+4,"native allocator RET 4 leaves the constructor stack intact");
    Check(item==renderItem,"constructor receives ECX item");return item;
}
__declspec(naked) static void* __fastcall Construct(void*,void*) {
    __asm {mov constructionEsp,esp}
    __asm {jmp ConstructImpl}
}
static void __fastcall Material(void* item,void*,int texture,int material,unsigned flags,int explicitFlags) {
    Check(item==renderItem && material==0 && (flags&0xc29c)==0xc29c && explicitFlags==1,"native material ABI and depth flags");seenTexture=texture;
}
static void __fastcall DrawItem(void* item,void*,int vertices,int indices,int firstVertex,int count,int total,int firstIndex,int triangles) {
    Check(item==renderItem && vertices==0x1234 && indices==0x5678 && firstVertex==7 && firstIndex==11 &&
        count==vertexCount && total==count && triangles==indexCount/3,"native indexed draw ABI and ranges");++submissions;
    totalDrawVertices+=vertexCount;
    if(recordGeometry)for(int i=0;i<indexCount;++i){Check(outputIndices[i]<vertexCount,"combat triangle index stays inside its submitted batch");submittedGeometry.push_back(outputVertices[outputIndices[i]]);}
}
static void __fastcall Finish(void* item,void*) {finishedItem=item;}
static int __fastcall FindSprite(const char* name) {Check(!std::strcmp(name,"square.1"),"white square sprite lookup");return 0;}
__declspec(naked) static void Stock() {
    __asm {
        inc stockCalls
        mov seenEax,eax
        mov seenEcx,ecx
        mov seenEdx,edx
        ret
    }
}
// Match the reviewed terrain caller: five stack words, native EDX sprite,
// then CALL at 19ea48 and ADD ESP,14h. Preserve the original entry registers
// even on the fallback path; graphics callbacks deliberately destroy FP state.
__declspec(naked) static void Invoke(const float*,const Point*,float) {
    __asm {
        push ebp
        mov ebp,esp
        push ebx
        push esi
        push edi
        fld1
        mov eax,0x40500000
        movd xmm0,eax
        push offset resumed
        push 0x22222222
        push 0x11111111
        push [ebp+16]
        push [ebp+12]
        push [ebp+8]
        mov eax,0x76543210
        mov ecx,0xabcdef12
        mov edx,0x23456789
        stc
        jmp dword ptr [nativeSite]
    resumed:
        mov seenEax,eax
        mov seenEcx,ecx
        mov seenEdx,edx
        pushfd
        pop seenFlags
        fstp seenX87
        movss seenXmm,xmm0
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
static void SetBackend() {
    backend={reinterpret_cast<void*>(Room),reinterpret_cast<void*>(FakeVertices),reinterpret_cast<void*>(Unlock),
        reinterpret_cast<void*>(FakeIndices),reinterpret_cast<void*>(Unlock),reinterpret_cast<void*>(Allocate),
        reinterpret_cast<void*>(Construct),reinterpret_cast<void*>(Material),reinterpret_cast<void*>(DrawItem),
        reinterpret_cast<void*>(Finish),reinterpret_cast<void*>(FindSprite)};
}

static void FillBudgetQuads(vrv::combatvisuals::Batch& batch,int count,const float* color,float x0=0.0f) {
    static const float uv[4][2]={{0,0},{1,0},{1,1},{0,1}};
    for(int q=0;q<count;++q) {
        const float x=x0+static_cast<float>(q);
        batch.QuadUV({x,0,0},{x+1,0,0},{x+1,1,0},{x,1,0},color,uv);
    }
}

static unsigned long long CurrentPrivateBytes() {
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    pmc.cb=sizeof(pmc);
    if(!GetProcessMemoryInfo(GetCurrentProcess(),reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),sizeof(pmc))) return 0;
    return static_cast<unsigned long long>(pmc.PrivateUsage);
}

static unsigned long long CurrentWorkingSetBytes() {
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    pmc.cb=sizeof(pmc);
    if(!GetProcessMemoryInfo(GetCurrentProcess(),reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),sizeof(pmc))) return 0;
    return static_cast<unsigned long long>(pmc.WorkingSetSize);
}

static std::size_t LargestFreeVirtualRangeBytes() {
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    unsigned char* cursor=static_cast<unsigned char*>(info.lpMinimumApplicationAddress);
    unsigned char* end=static_cast<unsigned char*>(info.lpMaximumApplicationAddress);
    std::size_t largest=0;
    MEMORY_BASIC_INFORMATION mbi{};
    while(cursor<end && VirtualQuery(cursor,&mbi,sizeof(mbi))==sizeof(mbi)) {
        if(mbi.State==MEM_FREE && mbi.RegionSize>largest) largest=mbi.RegionSize;
        unsigned char* next=static_cast<unsigned char*>(mbi.BaseAddress)+mbi.RegionSize;
        if(next<=cursor) break;
        cursor=next;
    }
    return largest;
}

static void TestBatchPoolBudget() {
    using namespace vrv::combatvisuals;
    auto& pool=Pool();
    const std::size_t savedBudget=pool.RetentionBudgetBytes();
    const float color[4]={.2f,.4f,.6f,.8f};

    // Multiple simultaneously acquired slots and the overflow buffer path.
    pool.TrimAllIdle(); pool.ResetStatistics(); totalDrawVertices=0;
    {
        std::unique_ptr<Batch> batches[17];
        for(int i=0;i<17;++i) {
            batches[i]=std::make_unique<Batch>(0x7000+i,0u,0.0f,0.0f);
            FillBudgetQuads(*batches[i],50,color,static_cast<float>(i*100));
        }
        Check(pool.BusySlots()==BatchPool::kSlots,"sixteen simultaneous batches acquire all sixteen slots");
        Check(pool.stats.acquireFailures>=1,"the seventeenth simultaneous batch uses the overflow buffer path");
        Check(pool.stats.peakBusySlots==static_cast<std::uint32_t>(BatchPool::kSlots),"peak concurrent busy slots are measured");
        for(int i=0;i<17;++i) Check(batches[i]->Flush(),"each simultaneous or overflow batch flushes");
        Check(FlushCombined(),"combined simultaneous/overflow flush succeeds");
        Check(totalDrawVertices==17LL*50*4,"simultaneous slots and overflow emit every vertex");
        Check(pool.BusySlots()==0,"all slots are released after the simultaneous batches flush");
    }
    // An empty pass that touched the overflow path must not keep overflowUsed
    // set after Flush: the next pass can acquire a freed pool slot again.
    pool.TrimAllIdle(); pool.ResetStatistics(); totalDrawVertices=0;
    {
        std::unique_ptr<Batch> hold[16];
        for(int i=0;i<16;++i) {
            hold[i]=std::make_unique<Batch>(0x7020+i,0u,0.0f,0.0f);
            FillBudgetQuads(*hold[i],4,color,static_cast<float>(i*10));
        }
        Batch spill{0x70a0,0u,0.0f,0.0f};
        (void)spill.Buffer();
        Check(spill.overflowUsed && spill.slot==nullptr,"a 17th empty batch falls back to overflow while all slots are busy");
        Check(spill.Flush() && !spill.overflowUsed,"flushing an empty overflow pass releases the overflow choice");
        Check(hold[0]->Flush(),"one held batch releases a pool slot");
        FillBudgetQuads(spill,10,color,5000.0f);
        Check(spill.slot!=nullptr && !spill.overflowUsed,"the next pass after an empty overflow Flush acquires a released pool slot");
        Check(spill.Flush(),"the reacquired pass flushes");
        for(int i=1;i<16;++i) Check(hold[i]->Flush(),"remaining held batches flush");
        Check(FlushCombined(),"combined empty-overflow regression flush succeeds");
        Check(totalDrawVertices==(16LL*4+10LL)*4,"empty-overflow regression emits every vertex exactly once");
    }

    // A batch that fell back to overflow must stay on overflow after another
    // slot becomes free, or its earlier vertices would be lost at Flush.
    pool.TrimAllIdle(); pool.ResetStatistics(); totalDrawVertices=0;
    {
        std::unique_ptr<Batch> hold[16];
        for(int i=0;i<16;++i) {
            hold[i]=std::make_unique<Batch>(0x7010+i,0u,0.0f,0.0f);
            FillBudgetQuads(*hold[i],4,color,static_cast<float>(i*10));
        }
        Batch overflowing{0x7099,0u,0.0f,0.0f};
        FillBudgetQuads(overflowing,50,color,900.0f);
        Check(pool.BusySlots()==BatchPool::kSlots,"all slots busy before the mid-pass release");
        Check(hold[0]->Flush(),"one busy batch releases its slot");
        FillBudgetQuads(overflowing,50,color,1000.0f);
        Check(overflowing.Flush() && FlushCombined(),"overflow batch flushes after the mid-pass slot release");
        Check(totalDrawVertices==(4LL+100LL)*4,"a batch that used overflow keeps both vertex halves on Flush");
        for(int i=1;i<16;++i) Check(hold[i]->Flush(),"remaining held batches flush");
        Check(FlushCombined(),"combined held-batch flush succeeds");
        Check(totalDrawVertices==(16LL*4+100LL)*4,"all held and overflow vertices are emitted exactly once");
    }

    // Lowering the budget never frees or relocates an active buffer.
    pool.TrimAllIdle(); pool.ResetStatistics(); totalDrawVertices=0;
    {
        Batch active{0x7101,0u,0.0f,0.0f};
        FillBudgetQuads(active,2000,color);
        int activeSlot=-1;
        for(int i=0;i<BatchPool::kSlots;++i) if(pool.slots[i].busy){activeSlot=i;break;}
        Check(activeSlot>=0,"an active batch owns one pool slot");
        const std::size_t activeCapacity=pool.slots[activeSlot].verts.capacity();
        Check(activeCapacity>=8000,"the active batch grew its buffer");
        pool.SetRetentionBudgetBytes(64u<<10);
        Check(pool.slots[activeSlot].busy && pool.slots[activeSlot].verts.capacity()==activeCapacity,
              "lowering the budget keeps the active buffer's storage and pointer");
        FillBudgetQuads(active,100,color,5000.0f);
        Check(active.Flush() && FlushCombined(),"the active batch still flushes after the budget change");
        Check(totalDrawVertices==2100LL*4,"the active buffer contents survive a budget reduction");
        Check(pool.RetainedBytes()<=(64u<<10),"retained aggregate respects the lowered budget after release");
        pool.SetRetentionBudgetBytes(savedBudget);
    }

    // Maximum retained aggregate capacity for 16/32/64/96/128 MiB budgets.
    for(std::size_t mib : {16u,32u,64u,96u,128u}) {
        pool.TrimAllIdle(); pool.SetRetentionBudgetBytes(mib<<20); pool.ResetStatistics();
        totalDrawVertices=0;
        {
            std::unique_ptr<Batch> passes[11];
            for(int p=0;p<11;++p) {
                passes[p]=std::make_unique<Batch>(0x7200+p,0u,0.0f,0.0f);
                FillBudgetQuads(*passes[p],17000,color,static_cast<float>(p*20000));
            }
            for(int p=0;p<11;++p) Check(passes[p]->Flush(),"large multi-slot pass flushes");
            Check(FlushCombined(),"large multi-slot combined flush succeeds");
            Check(totalDrawVertices==11LL*17000*4,"large multi-slot emission stays exact");
        }
        const std::size_t budget=mib<<20;
        Check(pool.RetainedBytes()<=budget,"maximum retained aggregate capacity stays within the budget");
        Check(pool.stats.peakRetainedBytes<=budget,"peak retained aggregate capacity stays within the budget");
        if(mib==16u) Check(pool.stats.budgetEvictions>0,"a tight budget evicts excessive idle capacity");
    }

    // Repeated high/low workload cycles: retain hot buffers, release capacity
    // after sustained workload reduction, and keep exact geometry bytes.
    pool.TrimAllIdle(); pool.SetRetentionBudgetBytes(savedBudget); pool.ResetStatistics();
    {
        Batch high{0x7301,0u,0.0f,0.0f};
        FillBudgetQuads(high,17000,color);
        Check(high.Flush() && FlushCombined(),"a high-workload pass flushes");
        const std::size_t highRetained=pool.RetainedBytes();
        Check(highRetained>=68000u*sizeof(Vertex),"a high-workload pass retains its buffer capacity");
        for(int cycle=0;cycle<12;++cycle) {
            Batch low{0x7301,0u,0.0f,0.0f};
            FillBudgetQuads(low,10,color);
            Check(low.Flush() && FlushCombined(),"a low-workload pass flushes");
        }
        Check(pool.RetainedBytes()<highRetained,"sustained workload reduction releases excessive idle capacity");
        Check(pool.stats.workloadShrinks>0,"the workload-reduction hysteresis is counted");
        for(int cycle=0;cycle<3;++cycle) {
            {
                Batch again{0x7301,0u,0.0f,0.0f};
                FillBudgetQuads(again,17000,color);
                Check(again.Flush() && FlushCombined(),"a repeated high-workload pass flushes");
            }
            Check(pool.RetainedBytes()<=pool.RetentionBudgetBytes(),"retained capacity stays bounded across high/low cycles");
            for(int j=0;j<10;++j) {
                Batch low{0x7301,0u,0.0f,0.0f};
                FillBudgetQuads(low,5,color);
                Check(low.Flush() && FlushCombined(),"a repeated low-workload pass flushes");
            }
        }
    }

    // Exact emitted vertex bytes through the sized/growth path.
    {
        submittedGeometry.clear(); recordGeometry=true; totalDrawVertices=0;
        Batch emitted{0x7401,0u,0.0f,0.0f};
        FillBudgetQuads(emitted,5000,color);
        Check(emitted.Flush() && FlushCombined(),"the 5000-quad emission flushes");
        recordGeometry=false;
        std::vector<Vertex> expected;
        expected.reserve(5000*6);
        const float uv[4][2]={{0,0},{1,0},{1,1},{0,1}};
        for(int q=0;q<5000;++q) {
            const float x=static_cast<float>(q);
            const Point p[4]={{x,0,0},{x+1,0,0},{x+1,1,0},{x,1,0}};
            for(int i:{0,1,2,0,2,3})
                expected.push_back({p[i].x,p[i].y,p[i].z,color[0],color[1],color[2],color[3],uv[i][0],uv[i][1]});
        }
        Check(submittedGeometry.size()==expected.size() &&
              !std::memcmp(submittedGeometry.data(),expected.data(),expected.size()*sizeof(Vertex)),
              "budgeted pool emission preserves every vertex byte and order");
    }

    // Repeated missions in one process and per-thread pool lifetimes.
    pool.TrimAllIdle(); pool.SetRetentionBudgetBytes(savedBudget); pool.ResetStatistics();
    {
        const int poolsBefore=BatchPool::LivePools();
        for(int mission=0;mission<25;++mission) {
            std::unique_ptr<Batch> passes[11];
            for(int p=0;p<11;++p) {
                passes[p]=std::make_unique<Batch>(0x7500+p,0u,0.0f,0.0f);
                FillBudgetQuads(*passes[p],p<2?5000:50,color,static_cast<float>(p*6000));
            }
            for(int p=0;p<11;++p) Check(passes[p]->Flush(),"a repeated-mission pass flushes");
            Check(FlushCombined(),"repeated-mission combined flush succeeds");
            Check(pool.RetainedBytes()<=pool.RetentionBudgetBytes(),"retained capacity stays bounded across repeated missions");
        }
        Check(pool.BusySlots()==0,"repeated missions leave no busy slot behind");
        Check(BatchPool::LivePools()==poolsBefore,"the mission thread owns a stable pool count");
        std::thread worker([]{ auto& workerPool=Pool(); workerPool.SetRetentionBudgetBytes(1u<<20); });
        worker.join();
        Check(BatchPool::LivePools()==poolsBefore,"a worker thread's pool is counted and destroyed with the thread");
    }

    // Allocation pressure: tiny budget, oversize releases and idle evictions.
    pool.TrimAllIdle(); pool.SetRetentionBudgetBytes(256u<<10); pool.ResetStatistics();
    {
        for(int frame=0;frame<20;++frame) {
            Batch pressured{0x7601,0u,0.0f,0.0f};
            FillBudgetQuads(pressured,(frame%2)?3000:100,color);
            Check(pressured.Flush() && FlushCombined(),"an allocation-pressure pass flushes");
            Check(pool.RetainedBytes()<=(256u<<10),"allocation pressure stays within its retained budget");
        }
        Check(pool.stats.allocations>0 && pool.stats.reallocations>0,"growth and copy instrumentation records allocations");
        Check(pool.stats.oversizeReleases>0,"a buffer larger than the whole budget is released on idle");
        pool.SetRetentionBudgetBytes(savedBudget);
        pool.TrimAllIdle();
    }

    // Retained capacity across the whole test must never exceed the default.
    Check(pool.RetainedBytes()<=pool.RetentionBudgetBytes(),"final retained capacity is bounded");
}

static int RunBudgetBenchmark() {
    using namespace vrv::combatvisuals;
    SetBackend();
    room=true; failVertices=false; failIndices=false; failAllocation=false; recordGeometry=false; nativeRoomLimit=2048;
    auto& pool=Pool();
    const float color[4]={.2f,.4f,.6f,.8f};
    const int sizes[11]={80000,80000,80000,80000,80000,100,100,100,100,100,100};
    const int frames=6;
    std::printf("budget_mib,frames,allocations,reallocations,copied_bytes,cpu_ms,retained_bytes,peak_retained_bytes,peak_total_capacity_bytes,peak_busy_slots,evictions,working_set_bytes,private_bytes,largest_free_va_bytes,acquire_failures\n");
    for(std::size_t mib : {16u,32u,64u,128u}) {
        pool.TrimAllIdle();
        pool.SetRetentionBudgetBytes(mib<<20);
        pool.ResetStatistics();
        totalDrawVertices=0;
        const auto began=std::chrono::steady_clock::now();
        for(int frame=0;frame<frames;++frame) {
            std::unique_ptr<Batch> passes[11];
            for(int p=0;p<11;++p) {
                passes[p]=std::make_unique<Batch>(0x7800+p,0u,0.0f,0.0f);
                FillBudgetQuads(*passes[p],sizes[p],color,static_cast<float>(p*90000));
            }
            for(int p=0;p<11;++p) passes[p]->Flush();
            FlushCombined();
        }
        const auto ended=std::chrono::steady_clock::now();
        const double cpuMs=std::chrono::duration<double,std::milli>(ended-began).count();
        const long long expected=static_cast<long long>(frames)*
            (80000LL*5+100LL*6)*4;
        Check(totalDrawVertices==expected,"benchmark emits every vertex at each budget");
        std::printf("%zu,%d,%llu,%llu,%llu,%.2f,%zu,%llu,%llu,%u,%llu,%llu,%llu,%zu,%llu\n",
            mib,frames,
            static_cast<unsigned long long>(pool.stats.allocations),
            static_cast<unsigned long long>(pool.stats.reallocations),
            static_cast<unsigned long long>(pool.stats.copiedBytes),
            cpuMs,pool.RetainedBytes(),
            static_cast<unsigned long long>(pool.stats.peakRetainedBytes),
            static_cast<unsigned long long>(pool.stats.peakTotalCapacityBytes),
            pool.stats.peakBusySlots,
            static_cast<unsigned long long>(pool.stats.evictions),
            CurrentWorkingSetBytes(),CurrentPrivateBytes(),LargestFreeVirtualRangeBytes(),
            static_cast<unsigned long long>(pool.stats.acquireFailures));
        std::fflush(stdout);
        pool.TrimAllIdle();
    }
    pool.SetRetentionBudgetBytes(BatchPool::kDefaultRetentionBudgetBytes);
    return 0;
}

int main(int argc,char** argv) {
    if(argc>1 && !std::strcmp(argv[1],"--budget-bench")) return RunBudgetBenchmark();
    TestGroundPulse();
    const float color[4]={0.2f,0.4f,1,0.8f};const Point center{0,0,0},camera{0,10,-20};Mesh mesh;
    // Independent glyph oracle: expected filled cells, not the implementation's bit rows.
    const char* glyphs[]={
        "..#../.##../..#../..#../..#../..#../.###.",
        ".###./#...#/....#/...#./..#../.#.../#####",
        "####./....#/....#/.###./....#/....#/####.",
        "...#./..##./.#.#./#..#./#####/...#./...#.",
        "#####/#..../#..../####./....#/....#/####.",
        ".###./#..../#..../####./#...#/#...#/.###.",
        "#####/....#/...#./..#../.#.../.#.../.#...",
        ".###./#...#/#...#/.###./#...#/#...#/.###.",
        ".###./#...#/#...#/.####/....#/....#/.###.",
        "..#.. .###./.##.. #...#/..#.. #..##/..#.. #.#.#/..#.. ##..#/..#.. #...#/.###. .###."
    };
    for(int slot=1;slot<=10;++slot) {
        Check(Slot(1u<<(slot-1))==slot,"F-slot bit identity");
        Check(Build(slot,center,camera,3.5f,color,0.5f,0.5f,Height,mesh),"all ten slot meshes build");
        std::set<std::pair<int,int>> expected,actual;int x=0,y=0;
        for(const char* p=glyphs[slot-1];*p;++p) {if(*p=='/') {x=0;++y;} else {if(*p=='#') expected.emplace(x,y);++x;}}
        const float halfWidth=slot==10?5.5f:2.5f;
        for(int i=0;i<mesh.vertexCount;i+=4) {
            const auto& a=mesh.vertices[i];const auto& b=mesh.vertices[i+1];const auto& c=mesh.vertices[i+2];
            actual.emplace(static_cast<int>(std::lround(a.x+halfWidth)),static_cast<int>(std::lround(3.5f-a.z)));
            Check(Near(b.x-a.x,1) && Near(a.z-c.z,1),"each visible pixel is a separate square");
            Check((b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z)>0,"triangles face upward");
        }
        Check(actual==expected,"mesh matches independent 5x7 digit oracle");
        Check(mesh.indexCount==static_cast<int>(expected.size())*6,"exact glyph triangle count");
        for(int i=0;i<mesh.vertexCount;++i) {
            const auto& a=mesh.vertices[i];Check(Near(a.y,Height(a.x,a.z)+0.12f),"every corner follows sloped terrain");
            Check(a.u==0.5f && a.v==0.5f && a.b==1 && a.a==0.8f,"constant texel prevents digit texture filtering");
        }
        for(int i=0;i<mesh.indexCount;++i) Check(mesh.indices[i]<mesh.vertexCount,"indices stay inside bounded mesh");
    }
    Check(Slot(0)==0 && Slot(3)==0 && Slot(1024)==0,"empty/mixed/unsupported groups have no misleading digit");
    Check(Build(4,center,{20,10,0},3.5f,color,0.5f,0.5f,Height,mesh),"camera rotation builds");
    Check(Near(mesh.vertices[1].z-mesh.vertices[0].z,1),"camera-facing right rotates with view");
    Check(Build(4,center,center,3.5f,color,0.5f,0.5f,Height,mesh),"overhead camera has deterministic orientation");
    Check(!Build(0,center,camera,3,color,0.5f,0.5f,Height,mesh) && !mesh.vertexCount,"invalid slot resets mesh");
    Check(!Build(4,center,camera,0,color,0.5f,0.5f,Height,mesh),"zero size falls back");
    Check(!Build(4,center,camera,3,color,0.5f,0.5f,BadHeight,mesh) && !mesh.indexCount,"invalid terrain discards partial geometry");
    const float nan=std::numeric_limits<float>::quiet_NaN();
    Check(!Build(4,{nan,0,0},camera,3,color,0.5f,0.5f,Height,mesh),"invalid position falls back");
    Check(!Build(4,center,camera,3,color,nan,0.5f,Height,mesh),"invalid UV falls back");

    using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated native image");
    const DWORD sites[]={0x19ea48,0x2817b4,0x2c73d0,0x2c7680,0x2c76c0,0x2cdcc0,0x2cde60,0x32df68,0x2c93c0,0x2c9440,0x2c93e0,0x2c9500,0x281ec5};
    const unsigned char signatures[][8]={
        {0xe8,0x67,0x2d,0x0e,0,0x83,0xc4,0x14},{0x55,0x8b,0xec,0x8b,0xca,0x51,0xf3,0x0f},
        {0x85,0xc9,0x7e,0x0b},{0x55,0x8b,0xec,0x56,0x57,0x8b,0x7d,0x0c},{0x56,0x8b,0xf1,0x80,0x7e,0x1e,0,0x74},
        {0x53,0x8b,0xdc,0x83,0xec,8,0x83,0xe4},{0x56,0x8b,0xf1,0x80,0x7e,0x1c,0,0x74},{0x55,0x8b,0xec},
        {0x56,0x8b,0xf1,0xe8,0x68,0xf6,0xff,0xff},{0x55,0x8b,0xec,0xa1},{0x55,0x8b,0xec,0x8b,0x45,8,0x89,0x81},
        {0x55,0x8b,0xec,0x83,0xec,8,0xa1},{0x55,0x8b,0xec,0x83,0xec,0x14,0xa1}};
    for(DWORD rva:{0u,0xa8b2000u,0xa8b5000u}) Check(VirtualAlloc(image+rva,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit fixture data page");
    for(size_t i=0;i<std::size(sites);++i) {
        Check(VirtualAlloc(image+(sites[i]&~4095u),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit fixture code page");
        std::memcpy(image+sites[i],signatures[i],8);
    }
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    *reinterpret_cast<int*>(image+0xa8b2ecc)=1;
    auto* sprite=image+0xa8b5ed0;*reinterpret_cast<int*>(sprite)=0x1357;
    for(int offset:{4,12}) *reinterpret_cast<float*>(sprite+offset)=0.25f;
    for(int offset:{20,28}) *reinterpret_cast<float*>(sprite+offset)=0.75f;
    auto module=reinterpret_cast<HMODULE>(image);NativeMarker hook;
    Check(!hook.Install(module,nullptr,Camera) && !hook.Install(module,Height,nullptr),"missing callbacks refuse installation");
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module,Height,Camera),"unreviewed engine refuses installation");--nt->FileHeader.TimeDateStamp;
    for(DWORD site:sites) {image[site]^=1;Check(!hook.Install(module,Height,Camera),"each native signature is validated");image[site]^=1;}
    Check(hook.Install(module,Height,Camera) && hook.Install(module,Height,Camera),"install relocated hook idempotently");
    Jump(image+0x2817b4,Stock);image[0x19ea50]=0xc3;nativeSite=image+0x19ea48;SetBackend();
    selectedSlot=4;Invoke(color,&center,3);
    Check(submissions==1 && stockCalls==0 && finishedItem==renderItem && stride==36 && seenTexture==0x1357,"actual bridge submits digit through native ABI");
    Check(seenEax==0x76543210 && seenEcx==0xabcdef12 && seenEdx==0x23456789,"successful draw preserves caller registers");
    Check(seenX87==1 && seenXmm==3.25f,"actual bridge restores x87 and XMM state");
    // ADD ESP,14h follows the hook and owns the caller's final flags.
    Check((seenFlags&0x400)==0,"caller direction flag is preserved");
    selectedSlot=0;Invoke(color,&center,3);
    Check(stockCalls==1 && submissions==1 && seenEax==0x76543210 && seenEdx==0x23456789,"fallback tail-calls original with intact native arguments");
    selectedSlot=4;
    for(int failure=0;failure<5;++failure) {
        room=failure!=0;failVertices=failure==1;failIndices=failure==2;failAllocation=failure==3;
        groundHeight=failure==4?BadHeight:Height;const int before=stockCalls;
        Invoke(color,&center,3);Check(stockCalls==before+1 && submissions==1,"resource/terrain failures retain native marker");
    }
    room=true;failVertices=failIndices=failAllocation=false;groundHeight=Height;
    Invoke(nullptr,&center,3);Check(submissions==1,"bad color pointer is rejected before read");
    selectedSlot=0;
    DrawGroundOrders();
    Check(submissions==1,"hovering without an order submits no arrows");
    NoteGroundOrder(center);
    DrawGroundOrders();
    Check(submissions==2 && vertexCount==84 && seenTexture==0x1357,"an order submits four arrows even without an F-slot digit");
    ClearGroundOrders();
    DrawGroundOrders();
    Check(submissions==2,"clearing order feedback leaves no pulse to draw");
    Check(hook.Remove() && !std::memcmp(image+0x19ea48,signatures[0],5) && selectedSlot==0,"removal restores exact stock call and clears selection");
    std::memcpy(image+0x2817b4,signatures[1],8);
    Check(hook.Install(module,Height,Camera) && hook.Remove(),"next mission can reinstall marker");
    Check(hook.Install(module,Height,Camera),"install before the foreign-patch negative control");
    image[0x19ea48]^=1;Check(!hook.Remove(),"foreign patch is never overwritten");image[0x19ea48]^=1;
    Check(!hook.Remove() && hook.Current()==vrv::nativepatch::State::Conflict,"a conflict stays after the original bytes come back");
    Check(!hook.Install(module,Height,Camera),"a conflicting marker site is never written again");
    VirtualFree(image,0,MEM_RELEASE);
    SetBackend();
    // Multiple selected paths cross the same production batch-flush boundary
    // reached by the owner's repeated Q command. Keep all geometry enabled.
    struct GuardedMesh {unsigned before[4]={1,2,3,4};Mesh mesh;unsigned after[4]={5,6,7,8};} guarded;
    const int beforeBatches=submissions;
    for(int quad=0;quad<1001;++quad) {
        AppendTerrainQuad(guarded.mesh,0x1357,0,0,0,1,0,1,1,0,1,color,0.5f,0.5f);
        Check(guarded.before[0]==1 && guarded.before[3]==4 && guarded.after[0]==5 && guarded.after[3]==8,"terrain batching preserves adjacent stack memory");
        Check(guarded.mesh.vertexCount>0 && guarded.mesh.vertexCount<=280 && guarded.mesh.indexCount==guarded.mesh.vertexCount/4*6,"terrain batch counts remain bounded and complete");
        for(int index=0;index<guarded.mesh.indexCount;++index)
            Check(guarded.mesh.indices[index]<guarded.mesh.vertexCount,"flushed terrain indices address their current batch");
    }
    Check(submissions-beforeBatches==14,"1001 terrain quads retain fourteen complete native batches and their tail");
    Check(Submit(guarded.mesh,0x1357,0) && submissions-beforeBatches==15,"the remaining terrain batch still renders through the native allocator");
    {
        std::vector<Vertex> expected;
        recordGeometry=true;const int begin=submissions;
        const auto fill=[&](vrv::combatvisuals::Batch& batch,bool oracle){
            for(int n=0;n<4096;++n){
                const Point p[4]={{float(n),0,0},{float(n)+1,0,0},{float(n)+1,1,0},{float(n),1,0}};
                const float uv[4][2]={{.1f,.2f},{.3f,.2f},{.3f,.4f},{.1f,.4f}};
                batch.QuadUV(p[0],p[1],p[2],p[3],color,uv);
                if(oracle)for(int i:{0,1,2,0,2,3})expected.push_back({p[i].x,p[i].y,p[i].z,color[0],color[1],color[2],color[3],uv[i][0],uv[i][1]});
            }
            Check(batch.Flush() && vrv::combatvisuals::FlushCombined(),"combat batch flush completes");
        };
        vrv::combatvisuals::Batch batch{0x1357,0,0,0};fill(batch,true);
        Check(submissions-begin==8,"4096 unchanged combat quads use eight native submissions instead of59");
        Check(submittedGeometry.size()==expected.size() && !std::memcmp(submittedGeometry.data(),expected.data(),expected.size()*sizeof(Vertex)),"large batches preserve every triangle in order, with identical position, RGBA and UV bytes");
        const int fast=submissions-begin;
        submittedGeometry.clear();nativeRoomLimit=280;fill(batch,false);
        Check(submittedGeometry.size()==expected.size() && !std::memcmp(submittedGeometry.data(),expected.data(),expected.size()*sizeof(Vertex)),"a native allocator accepting only old-size batches retains the identical complete geometry");
        std::printf("Combat batching: 4096 quads, %d submissions (legacy59), identical geometry; small-buffer fallback PASS\n",fast);
        submittedGeometry.clear();const int beforeOrder=submissions;
        vrv::combatvisuals::Batch multiply{0x1357,1,0,0},plain{0x1357,2,0,0};
        const float uv[4][2]={{0,0},{1,0},{1,1},{0,1}};
        for(auto *pass:{&multiply,&plain,&multiply}) {
            pass->QuadUV({0,0,0},{1,0,0},{1,1,0},{0,1,0},color,uv);pass->Flush();
        }
        vrv::combatvisuals::FlushCombined();
        Check(submissions-beforeOrder==3,"alternating multiply/plain/multiply materials keep all three native submissions in order");
        // Audit IX P1-04: Batch must NEVER flush early during emission (even past 65,532 vertices),
        // preserving zero native submissions under stateMutex and strict material pass order!
        submittedGeometry.clear();
        const int beforeLarge=submissions;
        vrv::combatvisuals::Batch decalPass{0x1111,0,0,0},holePass{0x2222,1,0,0};
        decalPass.QuadUV({0,0,0},{1,0,0},{1,1,0},{0,1,0},color,uv);
        for(int q=0;q<17000;++q) {
            const float x=static_cast<float>(q);
            holePass.QuadUV({x,0,0},{x+1,0,0},{x+1,1,0},{x,1,0},color,uv);
        }
        Check(submissions==beforeLarge,"emitting >65532 vertices into Batch performs zero premature native submissions");
        Check(decalPass.Flush() && holePass.Flush() && vrv::combatvisuals::FlushCombined(),"oversized deferred Batch flushes cleanly");
        Check(submissions>beforeLarge+1,"deferred flush submits decalPass then all holePass slices");
        Check(!submittedGeometry.empty() && submittedGeometry[0].x==0.f,"decalPass geometry still submits before >65532-vertex holePass");
        // T-1114 (VRV-819): a pass buffer that grew past 65,536 vertices must
        // keep its capacity when the Batch releases its pool slot. Before the
        // fix the slot was swapped empty at Release and vector::_Resize_reallocate
        // ran again on the next frame (1.7 % of the quarry main thread in the
        // T-1114 profile). The emitted geometry is unchanged.
        {
            submittedGeometry.clear();
            vrv::combatvisuals::Batch grown{0x6666,0,0,0};
            for(int q=0;q<17000;++q)
                grown.QuadUV({static_cast<float>(q),0,0},{static_cast<float>(q)+1,0,0},{static_cast<float>(q)+1,1,0},{static_cast<float>(q),1,0},color,uv);
            Check(grown.Flush() && vrv::combatvisuals::FlushCombined(),"a >65,536-vertex pass flushes");
            auto& pool=vrv::combatvisuals::Pool();
            int kept=-1;size_t keptCap=0;
            for(int i=0;i<vrv::combatvisuals::BatchPool::kSlots;++i)
                if(pool.slots[i].verts.capacity()>65536){kept=i;keptCap=pool.slots[i].verts.capacity();break;}
            Check(kept>=0 && keptCap>=68000,"a released pass buffer larger than 65,536 vertices keeps its capacity");
            if(kept>=0) {
                submittedGeometry.clear();
                vrv::combatvisuals::Batch again{0x6666,0,0,0};
                for(int q=0;q<17000;++q)
                    again.QuadUV({static_cast<float>(q),0,0},{static_cast<float>(q)+1,0,0},{static_cast<float>(q)+1,1,0},{static_cast<float>(q),1,0},color,uv);
                int busy=-1;
                for(int i=0;i<vrv::combatvisuals::BatchPool::kSlots;++i)
                    if(pool.slots[i].busy){busy=i;break;}
                Check(busy==kept && pool.slots[kept].verts.capacity()==keptCap,
                      "the next pass reuses the kept capacity without reallocating");
                Check(again.Flush() && vrv::combatvisuals::FlushCombined(),"the reused pass flushes");
            }
        }
        // T-1100: pass buffers grow without zeroing, so a cached decal that
        // claims extra quads it does not carry adds only the quad it has.
        submittedGeometry.clear();
        struct CachedQuad {Point corners[4];float uv[4][2];};
        const CachedQuad single{{{5,0,0},{6,0,0},{6,1,0},{5,1,0}},{{0,0},{1,0},{1,1},{0,1}}};
        vrv::combatvisuals::Batch cached{0x3333,0,0,0};
        cached.AppendCachedQuads(single,static_cast<const CachedQuad*>(nullptr),3,true,color);
        Check(cached.Flush() && vrv::combatvisuals::FlushCombined(),"a cached decal without its extra quads flushes");
        Check(submittedGeometry.size()==6 && submittedGeometry[0].x==5.f && submittedGeometry[2].x==6.f,
              "a cached decal without its extra quads draws only its first quad");
        // T-1112: the cached writer (plain loops) and the per-quad Quad/QuadUV
        // path write the same vertex bytes, textured and untextured, with extras.
        for(const bool textured:{true,false}) {
            CachedQuad quads[4]{};
            for(int i=0;i<4;++i)for(int k=0;k<4;++k) {
                quads[i].corners[k]={static_cast<float>(i*7+k),static_cast<float>(k)*.5f-1.f,static_cast<float>(i)+.25f*k};
                quads[i].uv[k][0]=.125f*static_cast<float>(i+k);quads[i].uv[k][1]=1.f-.0625f*static_cast<float>(k+2*i);
            }
            const float tint[4]={.2f,.4f,.6f,.8f};
            submittedGeometry.clear();
            vrv::combatvisuals::Batch direct{0x4444,0,.375f,.625f};
            for(const auto& q:quads) {
                if(textured)direct.QuadUV(q.corners[0],q.corners[1],q.corners[2],q.corners[3],tint,q.uv);
                else direct.Quad(q.corners[0],q.corners[1],q.corners[2],q.corners[3],tint);
            }
            Check(direct.Flush() && vrv::combatvisuals::FlushCombined(),"per-quad reference flushes");
            const auto reference=submittedGeometry;
            submittedGeometry.clear();
            vrv::combatvisuals::Batch replay{0x4444,0,.375f,.625f};
            replay.AppendCachedQuads(quads[0],quads+1,4,textured,tint);
            Check(replay.Flush() && vrv::combatvisuals::FlushCombined(),"cached replay flushes");
            Check(!reference.empty() && submittedGeometry.size()==reference.size() &&
                  !std::memcmp(submittedGeometry.data(),reference.data(),reference.size()*sizeof(Vertex)),
                  textured?"cached textured quads write the same vertex bytes as QuadUV":"cached plain quads write the same vertex bytes as Quad");
        }
        recordGeometry=false;nativeRoomLimit=2048;
    }
    TestBatchPoolBudget();
    std::printf("PASS: %d command marker checks.\n",checks);
}
