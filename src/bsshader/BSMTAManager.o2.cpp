// Functions of bsshader/BSMTAManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x142860570
namespace ns_BSMTAManager_SetEnabled {
// mov byte ptr [rip -> BSMTAManager_Enabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSMTAManager_Enabled; }

void BSMTAManager_SetEnabled(char v)
{
    BSMTAManager_Enabled = v;
}
}   // namespace ns_BSMTAManager_SetEnabled

// @f4 0x142860580
namespace ns_BSMTAManager_QEnabled {
extern uint8_t BSMTAManager_Enabled;

uint32_t BSMTAManager_QEnabled()
{
    return BSMTAManager_Enabled;
}
}   // namespace ns_BSMTAManager_QEnabled

// @f4 0x142860590
namespace ns_BSMTAManager_QIsCollecting {
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsCollecting()
{
    return BSMTAManager_Mode == 1;
}
}   // namespace ns_BSMTAManager_QIsCollecting

// @f4 0x1428605b0
namespace ns_BSMTAManager_QIsExecuting {
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsExecuting()
{
    return BSMTAManager_Mode == 2;
}
}   // namespace ns_BSMTAManager_QIsExecuting

// @f4 0x1428605d0
namespace ns_BSMTAManager_QIsIdle {
extern int32_t BSMTAManager_Mode;

// True when the global at 0x146723a44 is zero.
bool BSMTAManager_QIsIdle()
{
    return BSMTAManager_Mode == 0;
}
}   // namespace ns_BSMTAManager_QIsIdle

// @f4 0x1428605f0
namespace ns_BSMTAManager_GetHasAlphaGroup {
// src: PC_PDB_2019 0x1428605f0
// BSMTAManager::GetHasAlphaGroup (BSShader/BSMTAManager.cpp): without deferred registration a geometry group has
// alpha geometry when it holds anything; otherwise look for a queued object registration into that group.

class BSBatchRenderer
{
public:
    // src: PC_PDB_2019 (BSBatchRenderer::GeometryGroup, reduced)
    class GeometryGroup
    {
    public:
        BSBatchRenderer* pBatchRenderer;    // 00
        void* PassList[2];                  // 08
        float fDepth;                       // 18
        unsigned int uiCount;               // 1C
        unsigned char ucFlags;              // 20
        unsigned char ucGroup;              // 21
    };
};

class BSGeometry;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

namespace BSMTAManager
{
    // src: PC_PDB_2019 (BSMTAManager::RegisterObjectTask: BSTArray<...>::Add<BSGeometry*, int, GeometryGroup*, bool>)
    class RegisterObjectTask
    {
    public:
        BSGeometry* pGeometry;                              // 00
        int iGroup;                                         // 08
        BSBatchRenderer::GeometryGroup* pGeometryGroup;     // 10
        bool bAlpha;                                        // 18
        void* pResults[3];                                  // 20
    };

    bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup);
}

extern int BSMTAManager_Mode;
extern BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator> BSMTAManager_RegisterObjectTasksA;

bool BSMTAManager::GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup)
{
    bool bFound = false;
    if (!BSMTAManager_Mode)
    {
        bFound = apAlphaGroup->uiCount > 0;
    }
    else
    {
        for (uint32_t i = 0; i < BSMTAManager_RegisterObjectTasksA.GetSize() && !bFound; ++i)
            bFound = BSMTAManager_RegisterObjectTasksA[i].pGeometryGroup == apAlphaGroup;
    }
    return bFound;
}
}   // namespace ns_BSMTAManager_GetHasAlphaGroup

// @f4 0x1428608f0
namespace ns_BSMTAManager_BeginAccumulation {
extern uint64_t BSMTAManager_pAccumulator;
extern unsigned char BSMTAManager_Data[];
extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern uint32_t BSMTAManager_Mode;

void BSMTAManager_BeginAccumulation(uint64_t arg1)
{
    BSMTAManager_pAccumulator = arg1;
    BSMTAManager_pJobDataTLS = reinterpret_cast<uintptr_t>(BSMTAManager_Data);
    BSMTAManager_Mode = 1;
}
}   // namespace ns_BSMTAManager_BeginAccumulation

// @f4 0x142860930
namespace ns_BSMTAManager_EndAccumulation {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct HandleSlot {
    void* handle;
    uint8_t pad08[0x30];
};

struct Worker {
    uint8_t pad00[0x30];
    void* handle;
};

extern uint32_t BSMTAManager_Mode;
extern void* BSMTAManager_pJobList;
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t BSMTAManager_CalculateBoneMatricesTasksA_iSize;
extern Worker BSMTAManager_JobDataA[3];
extern HandleSlot BSMTAManager_JobDataA_0_FinishedEvent_hEvent[3];
extern uint8_t BSMTAManager_Data[];
extern uint8_t BSGraphics_gRenderer[];

void BSGraphics_Utility_CalculateBoneMatrices(void* item);
void BSJobs_JobList_AddJob(void* pool, void (*job)(), Worker* worker, int flag);
void BSJobs_JobList_Submit(void* pool, int a, int b);
void BSJobs_JobList_Wait(void* pool);
void BSMTAManager_JobFunc();
void BSMTAManager_RegisterObjects(void* data);
bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* data);
void BSGraphics_Renderer_LockForDebugGeometry(void* data);
void BSMTAManager_ExecuteDeferredTasks();
void BSMTAManager_Reset();

void BSMTAManager_EndAccumulation()
{
    BSMTAManager_Mode = 2;
    for (uint32_t i = 0; i < BSMTAManager_CalculateBoneMatricesTasksA_iSize; ++i)
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    Worker* worker = BSMTAManager_JobDataA;
    for (size_t n = 3; n; --n) {
        BSJobs_JobList_AddJob(BSMTAManager_pJobList, BSMTAManager_JobFunc, worker, 0);
        ++worker;
    }
    BSJobs_JobList_Submit(BSMTAManager_pJobList, 0, 0);
    BSMTAManager_RegisterObjects(BSMTAManager_Data);
    bool locked = BSGraphics_Renderer_TryUnlockForDebugGeometry(BSGraphics_gRenderer);
    HandleSlot* slot = BSMTAManager_JobDataA_0_FinishedEvent_hEvent;
    for (size_t n = 3; n; --n) {
        WaitForSingleObjectEx(slot->handle, 0xffffffff, 0);
        ++slot;
    }
    BSJobs_JobList_Wait(BSMTAManager_pJobList);
    if (locked)
        BSGraphics_Renderer_LockForDebugGeometry(BSGraphics_gRenderer);
    BSMTAManager_Mode = 3;
    BSMTAManager_ExecuteDeferredTasks();
    BSMTAManager_Reset();
    BSMTAManager_Mode = 0;
}
}   // namespace ns_BSMTAManager_EndAccumulation

// @f4 0x142860a60
namespace ns_BSMTAManager_RegisterObject {
class BSGeometry {
public:
    struct RendererData {
        unsigned char rendererState[8];
        unsigned int refCount;
    };

    unsigned char geometryState[0x140];
    RendererData* rendererData;
    unsigned char registrationState[0x11];
    bool registered;
};

class BSBatchRenderer {
public:
    class GeometryGroup;
};

namespace BSMTAManager {
class RegisterObjectTask;
void RegisterObject(BSGeometry* geometry);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }

    void Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* element = static_cast<T*>(data) + index;
            if (element)
                new (element) T(value);
        }
    }

    template <class A, class B, class C, class D>
    unsigned int Add(A first, B second, C third, D fourth);
};

extern BSTArray<BSGeometry*> BSMTAManager_CalculateBoneMatricesTasksA;
extern BSTArray<BSMTAManager::RegisterObjectTask> BSMTAManager_RegisterObjectTasksA;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) BSBatchRenderer::GeometryGroup* BSBatchRenderer_pCurrentAlphaGroup;

// src: PC_PDB_2019 0x142860a60
void BSMTAManager::RegisterObject(BSGeometry* geometry) {
    if (!geometry->registered) {
        BSGeometry::RendererData* rendererData = geometry->rendererData;
        if (rendererData && rendererData->refCount > 1) {
            const unsigned int count = BSMTAManager_CalculateBoneMatricesTasksA.GetSize();
            unsigned int index = static_cast<unsigned int>(-1);
            for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
                if (BSMTAManager_CalculateBoneMatricesTasksA.GetData()[i]->rendererData == rendererData)
                    index = i;
            }
            if (index == static_cast<unsigned int>(-1))
                BSMTAManager_CalculateBoneMatricesTasksA.Add(geometry);
        }
        BSMTAManager_RegisterObjectTasksA.Add(geometry, BSBatchRenderer_iGroupingAlphas, BSBatchRenderer_pCurrentAlphaGroup, BSBatchRenderer_bAlphaGroupZPrePass);
        geometry->registered = true;
    }
}
}   // namespace ns_BSMTAManager_RegisterObject

// @f4 0x142860b80
namespace ns_BSMTAManager_DeferRegisterBatchRendererPass {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BSMTAManager_DeferRegisterBatchRendererPass(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value461 = BSMTAManager_pJobDataTLS;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(value461 + 0x8);
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    localState1.value2 = value461;
    const uint64_t callResult861 = BSTArrayBase_AddUninitialized(value461 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value621, 16);
    if (static_cast<uint32_t>(callResult861) == 0xffffffffu) {
        return callResult861;
    } else {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(value461);
        if (!(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) == 0)) {
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021)) = arg1;
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) + 0x8) = arg2;
        }
        return ((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021);
    }
}
}   // namespace ns_BSMTAManager_DeferRegisterBatchRendererPass

// @f4 0x142860c10
namespace ns_BSMTAManager_DeferRegisterGeometryGroupPass {
// Forward declarations of game types (private types not in shared headers; Q5 flagged but accepted)
struct BSBatchRenderer;
struct BSRenderPass;
struct BSBatchRenderer_GeometryGroup;
enum BSBatchRenderer_GEOMETRY_GROUP_ENUM : unsigned int;

// TLS index for BSMTAManager thread-local block
extern unsigned tls_index;

// Thread-local BSMTAManager data at .tls offset 0x1550
// (pointer to the BSTArray; the original adds 0x18 to get the array base)
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

// BSTArray::Add template specialization (callee)
extern "C" void __fastcall BSTArray_Add_BSMTAManager(
    void* arrThis,
    BSBatchRenderer* apBatchRenderer,
    BSRenderPass* apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup* apGeometryGroup,
    bool aAddToFront);

// BSMTAManager_DeferRegisterGeometryGroupPass: 73 bytes
// BSMTAManager::DeferRegisterGeometryGroupPass  // src: PDB 1.10.155
void __fastcall BSMTAManager_DeferRegisterGeometryGroupPass(
    BSBatchRenderer *apBatchRenderer,
    BSRenderPass *apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup *apGeometryGroup,
    bool aAddToFront)
{
    // Access TLS variable; compiler emits: load _tls_index, load gs:[0x58], index TlsSlots, load variable
    void* p = BSMTAManager_pJobDataTLS;
    void* arr = (char*)p + 0x18;

    BSTArray_Add_BSMTAManager(arr, apBatchRenderer, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
}
}   // namespace ns_BSMTAManager_DeferRegisterGeometryGroupPass

// @f4 0x142860d70
namespace ns_BSMTAManager_CalculateBoneMatrices {
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t BSMTAManager_CalculateBoneMatricesTasksA_iSize;
void BSGraphics_Utility_CalculateBoneMatrices(void* entry);

// Runs BSGraphics_Utility_CalculateBoneMatrices on every entry of the array at 0x146723a80.
void BSMTAManager_CalculateBoneMatrices()
{
    for (uint32_t i = 0; i < BSMTAManager_CalculateBoneMatricesTasksA_iSize; ++i) {
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    }
}
}   // namespace ns_BSMTAManager_CalculateBoneMatrices

// @f4 0x142860db0
namespace ns_BSMTAManager_ExecuteDeferredTasks {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS_2;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }

    int32_t saved;
};


class BSRenderPass;
class BSBatchRenderer {
public:
    class GeometryGroup;
    enum GEOMETRY_GROUP_ENUM { GG_DUMMY };
    void RegisterPass(BSRenderPass* pass);
    void RegisterGeometryGroupPass(BSRenderPass* pass, GEOMETRY_GROUP_ENUM group, GeometryGroup* geom, bool flag);
    char pad[0x159];
    bool deferredFlag;
};
struct PassEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; };
struct GroupEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; BSBatchRenderer::GeometryGroup* geom; BSBatchRenderer::GEOMETRY_GROUP_ENUM group; bool flag; };
struct PassArray_x { PassEntry_x* data; };
struct GroupArray_x { char pad[0x18]; GroupEntry_x* data; };
struct Lists_x { PassEntry_x* passes; char pad[0x10]; GroupEntry_x* groups; };
struct Slot_x {
    BSBatchRenderer* batch;
    char pad[0x20 - 8];
    Lists_x* lists;
    unsigned int passStart;
    unsigned int passCount;
    unsigned int groupStart;
    unsigned int groupCount;
};

extern Slot_x* BSMTAManager_RegisterObjectTasksA;
extern unsigned int BSMTAManager_RegisterObjectTasksA_iSize;

void BSMTAManager_ExecuteDeferredTasks()
{
    MemoryContextScope scope(0x1e);
    for (unsigned int i = 0; i < BSMTAManager_RegisterObjectTasksA_iSize; ++i) {
        Slot_x* s = &BSMTAManager_RegisterObjectTasksA[i];
        for (unsigned int j = 0; j < s->passCount; ++j) {
            PassEntry_x* e = &s->lists->passes[s->passStart + j];
            e->renderer->RegisterPass(e->pass);
        }
        for (unsigned int j = 0; j < s->groupCount; ++j) {
            GroupEntry_x* e = &s->lists->groups[s->groupStart + j];
            e->renderer->RegisterGeometryGroupPass(e->pass, e->group, e->geom, e->flag);
        }
        s->batch->deferredFlag = false;
    }
    scope.Restore();
}
}   // namespace ns_BSMTAManager_ExecuteDeferredTasks

// @f4 0x142860ec0
namespace ns_BSMTAManager_Reset {
struct ResetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        if (data) {
            size = 0;
        }
    }
};

struct PassArrays {
    ResetArray first;
    ResetArray second;
    uint64_t unk30;
};

extern ResetArray BSMTAManager_pAccumulator;
extern ResetArray BSMTAManager_RegisterObjectTasksA;
extern ResetArray BSMTAManager_CalculateBoneMatricesTasksA;
extern PassArrays BSMTAManager_JobDataA[3];
extern ResetArray BSMTAManager_Data;
extern ResetArray BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer;
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

namespace BSMTAManager {
// src: PC_PDB_2019 0x142860ec0
void Reset() {
    for (uint32_t i = 0; i < 3; ++i) {
        PassArrays& pass = BSMTAManager_JobDataA[i];
        pass.first.Clear();
        pass.second.Clear();
    }
    BSMTAManager_Data.Clear();
    BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer.Clear();
    BSMTAManager_pAccumulator.size = 0;
    BSMTAManager_pAccumulator.data = 0;
    BSMTAManager_RegisterObjectTasksA.Clear();
    BSMTAManager_CalculateBoneMatricesTasksA.Clear();
    BSMTAManager_pJobDataTLS = 0;
}
}
}   // namespace ns_BSMTAManager_Reset

// @f4 0x142860f80
namespace ns_BSMTAManager_HasSharedSkinInstance {
struct Inner {
    char pad00[8];
    uint32_t count;  // 08
};
struct Object {
    char pad00[0x140];
    Inner* inner;  // 140
};

// True when the inner object (+0x140) has more than one entry.
bool BSMTAManager_HasSharedSkinInstance(Object* object)
{
    Inner* inner = object->inner;
    if (inner && inner->count > 1) {
        return true;
    }
    return false;
}
}   // namespace ns_BSMTAManager_HasSharedSkinInstance

// @f4 0x142860fa0
namespace ns_BSMTAManager_JobFunc {
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;
struct Object {
    char pad00[0x30];
    HANDLE done;  // 30
};
void BSMTAManager_RegisterObjects(Object* object);

// Runs BSMTAManager_RegisterObjects with the object published as this thread's current one, then signals its event.
void BSMTAManager_JobFunc(Object* object)
{
    BSMTAManager_pJobDataTLS = object;
    BSMTAManager_RegisterObjects(object);
    BSMTAManager_pJobDataTLS = 0;
    SetEvent(object->done);
}
}   // namespace ns_BSMTAManager_JobFunc

// @f4 0x142b4cb10
namespace ns_init_BSMTAManager_CalculateBoneMatricesTasksA {
extern unsigned char BSMTAManager_CalculateBoneMatricesTasksA[];
extern unsigned char BSMTAManager_CalculateBoneMatricesTasksA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_CalculateBoneMatricesTasksA();

void init_BSMTAManager_CalculateBoneMatricesTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_CalculateBoneMatricesTasksA);
    BSTArrayBase_ctor(BSMTAManager_CalculateBoneMatricesTasksA_iSize);
    atexit_atonexit(atexit_BSMTAManager_CalculateBoneMatricesTasksA);
}
}   // namespace ns_init_BSMTAManager_CalculateBoneMatricesTasksA

// @f4 0x142b4cb40
namespace ns_init_BSMTAManager_Data {
extern unsigned char BSMTAManager_Data[];
extern unsigned char BSMTAManager_Data_RegisterBatchRendererPassA_iSize[];
extern unsigned char BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer[];
extern unsigned char BSMTAManager_Data_RegisterGeometryGroupPassA_iSize[];
extern void* BSMTAManager_Data_FinishedEvent_hEvent;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_Data();

void init_BSMTAManager_Data()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_Data);
    BSTArrayBase_ctor(BSMTAManager_Data_RegisterBatchRendererPassA_iSize);
    BSTArrayHeapAllocator_ctor(BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer);
    BSTArrayBase_ctor(BSMTAManager_Data_RegisterGeometryGroupPassA_iSize);
    BSMTAManager_Data_FinishedEvent_hEvent = CreateEventA(0, 0, 0, 0);
    atexit_atonexit(atexit_BSMTAManager_Data);
}
}   // namespace ns_init_BSMTAManager_Data

// @f4 0x142b4cba0
namespace ns_init_BSMTAManager_JobDataA {
extern char BSMTAManager_JobDataA_0_RegisterBatchRendererPassA_iSize[];
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void atexit_BSMTAManager_JobDataA(void);

// src: PC_PDB_2019 0x142b4cba0
namespace BSMTAManager {

// One JobData record's tail: the event handle that follows the two arrays.
typedef struct {
    char prefix[0x58];
    HANDLE event;       // +0x58 within the record
} JobEventSlot;

void dynamic_initializer_for_JobDataA() {
    int i = 2;
    char* job = BSMTAManager_JobDataA_0_RegisterBatchRendererPassA_iSize - 0x38;
    do {
        BSTArrayHeapAllocator_ctor(job + 0x28);
        BSTArrayBase_ctor(job + 0x38);
        BSTArrayHeapAllocator_ctor(job + 0x40);
        BSTArrayBase_ctor(job + 0x50);
        ((JobEventSlot*)job)->event = CreateEventA(NULL, 0, 0, NULL);
        job += 0x38;
    } while (--i >= 0);
    atexit(atexit_BSMTAManager_JobDataA);
}
}
}   // namespace ns_init_BSMTAManager_JobDataA

// @f4 0x142b4cc10
namespace ns_init_BSMTAManager_JobListNameC {
class BSFixedString;

extern BSFixedString JobListNameC_BSMTAManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSMTAManager_JobListNameC();

// src: The initializer's string literal supplies the name.
void InitializeMTAFixedString()
{
    BSFixedString_ctor_char(&JobListNameC_BSMTAManager, "MTA");
    atexit_atonexit(atexit_BSMTAManager_JobListNameC);
}
}   // namespace ns_init_BSMTAManager_JobListNameC

// @f4 0x142b4cc40
namespace ns_init_BSMTAManager_RegisterObjectTasksA {
extern unsigned char BSMTAManager_RegisterObjectTasksA[];
extern unsigned char BSMTAManager_RegisterObjectTasksA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_RegisterObjectTasksA();

void init_BSMTAManager_RegisterObjectTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_RegisterObjectTasksA);
    BSTArrayBase_ctor(BSMTAManager_RegisterObjectTasksA_iSize);
    atexit_atonexit(atexit_BSMTAManager_RegisterObjectTasksA);
}
}   // namespace ns_init_BSMTAManager_RegisterObjectTasksA
