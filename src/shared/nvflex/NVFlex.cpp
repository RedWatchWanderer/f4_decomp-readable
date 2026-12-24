// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <time.h>

// @f4 0x140267cd0
namespace ns_lambda_3917b636_operator_call_NVFlex {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_NVFlex(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_NVFlex

// @f4 0x140267d20
namespace ns_lambda_4b841932_operator_call_NVFlex {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_NVFlex(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_NVFlex

// @f4 0x1402680a0
namespace ns_NVFlex_IsEnabled {
extern uint8_t bNVFlexEnable_uValue_str;
extern uint8_t NVFlex_disabled;

bool NVFlex_IsEnabled()
{
    if (bNVFlexEnable_uValue_str != 0) {
        if (NVFlex_disabled == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NVFlex_IsEnabled

// @f4 0x1402681b0
namespace ns_NVFlex_EndFrame {
struct CriticalSection_NVFlex_EndFrame;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_NVFlex_EndFrame* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_NVFlex_EndFrame* cs);

struct Scope_NVFlex_EndFrame {
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Worker_NVFlex_EndFrame {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint8_t unk50;
    uint8_t busy;
    uint16_t unk52;
    uint32_t unk54;
    void* unk58;
    void* handle;
};

extern uint8_t bNVFlexEnable_uValue_str;
extern uint8_t NVFlex_disabled;
extern Worker_NVFlex_EndFrame* NVFlex_flexThread;
extern float NVFlex_frameDt;
extern void** NVFlex_sims;
extern CriticalSection_NVFlex_EndFrame NVFlex_critSec;
extern CriticalSection_NVFlex_EndFrame NVFlex_spawnCritSec;

void NVFlex_Timer_NVFlex_timer_CPU_ctor(Scope_NVFlex_EndFrame* scope, const char* name);
void NVFlex_Timer_NVFlex_timer_CPU_dtor(Scope_NVFlex_EndFrame* scope);
void NVFlex_Simulation_finalize(void* target, float value);
void NVFlex_ProcessDebrisEvents();
void NVFlex_ProcessExplosionEvents();
void NVFlex_ProcessCreatureEvents();

void NVFlex_EndFrame() {
    if (bNVFlexEnable_uValue_str && !NVFlex_disabled) {
        Scope_NVFlex_EndFrame scope;
        NVFlex_Timer_NVFlex_timer_CPU_ctor(&scope, "NVFlex::EndFrame");
        if (NVFlex_flexThread->busy) {
            WaitForSingleObject(NVFlex_flexThread->handle, 0xffffffff);
            NVFlex_flexThread->busy = 0;
            EnterCriticalSection(&NVFlex_critSec);
            NVFlex_Simulation_finalize(*NVFlex_sims, NVFlex_frameDt);
            EnterCriticalSection(&NVFlex_spawnCritSec);
            NVFlex_ProcessDebrisEvents();
            NVFlex_ProcessExplosionEvents();
            NVFlex_ProcessCreatureEvents();
            LeaveCriticalSection(&NVFlex_spawnCritSec);
            LeaveCriticalSection(&NVFlex_critSec);
        }
        NVFlex_Timer_NVFlex_timer_CPU_dtor(&scope);
    }
}
}   // namespace ns_NVFlex_EndFrame

// @f4 0x140268280
namespace ns_NVFlex_Reset {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

class MemoryManager {
public:
    void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

static __forceinline MemoryManager *GetMemoryManager() throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

class FlexSimulation {
public:
    static void *operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) throw() { GetMemoryManager()->Deallocate(apMem, false); }
    ~FlexSimulation() throw();
};

class BSThread;

namespace NVFlex {
class DebrisInstanceManager {
public:
    void Reset() throw();
};

class Simulation : public FlexSimulation {
public:
    Simulation() throw();
    char data[0x748];
};

class FlexThread;

void InitDebris() throw();
void ShutdownDebris() throw();
void Initialize() throw();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline void Add(FlexSimulation *const &p) throw() {
        uint32_t uiCapacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, uiCapacity, sizeof(FlexSimulation *));
        new (static_cast<FlexSimulation **>(allocator.data) + index) FlexSimulation *(p);
    }
};

extern bool bNVFlexEnable_uValue_str;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *BSTSingletonSDMBase_pinstanceS_56;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140268280
void Reset() {
    if (bNVFlexEnable_uValue_str == true) {
        if (!NVFlex_flexThread) {
            Initialize();
            return;
        }
        EnterCriticalSection(NVFlex_critSec);
        FlexSimulation **it = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data);
        FlexSimulation **end = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data) + NVFlex_sims.base.size;
        for (; it != end; ++it)
            delete *it;
        if (NVFlex_sims.allocator.data) {
            NVFlex_sims.allocator.Deallocate();
            NVFlex_sims.base.size = 0;
        }
        Simulation *pSimulation = new Simulation();
        NVFlex_sims.Add(pSimulation);
        ShutdownDebris();
        BSTSingletonSDMBase_pinstanceS_56->Reset();
        InitDebris();
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace ns_NVFlex_Reset

// @f4 0x140268b40
namespace ns_NVFlex_ToggleRecording {
struct FlexSolver;

extern "C" {
    void flexSnapshot(FlexSolver* solver, const char* path);
    void flexStartRecord(FlexSolver* solver, const char* path);
    void flexStopRecord(FlexSolver* solver);
}

extern int NVFlex_sims_iSize;                   // NVFlex initialized
extern FlexSolver*** NVFlex_sims;         // solver holder
extern bool NVFlex_recording;                  // recording

namespace NVFlex
{
    void ToggleRecording(bool snapshotOnly)
    {
        if (NVFlex_sims_iSize)
        {
            FlexSolver** holder = *NVFlex_sims;
            if (snapshotOnly)
                flexSnapshot(*holder, "snapshot.flx");
            else if (!NVFlex_recording)
                flexStartRecord(*holder, "capture.flx");
            else
                flexStopRecord(*holder);
        }
    }
}
}   // namespace ns_NVFlex_ToggleRecording

// @f4 0x140268b90
namespace ns_NVFlex_TestScreenShot {
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    const char* data;
};

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace ScreenShot
{
    // src: PC_PDB_2019 0x140d56710
    void TakeScreenShot(const char* fileName, unsigned int format, unsigned int flags);
}

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}

namespace NVFlex
{
    enum DebrisType
    {
        DEBRIS_TYPE_UNKNOWN = 25  // src: reasoned name
    };

    // src: PC_PDB_2019 0x14025e6c0
    DebrisType CalculateBaseDebrisType(const char* modelPath, const BSFixedString& materialName, const char* extraName);

    // src: PC_PDB_2019 0x140268b90
    void TestScreenShot(const char* modelPath, const BSFixedString& materialName, const char* extraName, bool takeScreenShot)
    {
        if (_strnicmp("Effects\\ImpactBallistic", modelPath, 23) != 0)
            return;

        size_t pathLength = strlen(modelPath);
        unsigned long stamp = (unsigned long)_time64(0) % 1000000;
        char fileName[260];
        FormatTextBuffer(fileName, 260, "FlexScreenShot\\%.*s_%s_%s_%6lu.png", pathLength - 27, modelPath + 23,
                         materialName.QString(), extraName, stamp);

        if (takeScreenShot)
            ScreenShot::TakeScreenShot(fileName, 3, 1);
        else if (CalculateBaseDebrisType(modelPath, materialName, extraName) != DEBRIS_TYPE_UNKNOWN)
            return;

        printf("%.*s: %s: %s\n", pathLength - 27, modelPath + 23, materialName.QString(), extraName);

        char message[260];
        if (takeScreenShot)
        {
            FormatTextBuffer(message, 260, "ScreenShot: File '%s' created.", fileName);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        }
        else
        {
            FormatTextBuffer(message, 260, "unknown FLEX nif %s : %s : %s\n", modelPath, materialName.QString(), extraName);
        }
    }
}
}   // namespace ns_NVFlex_TestScreenShot

// @f4 0x1429bd820
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex

// @f4 0x1429bd850
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NVFlex {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NVFlex(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NVFlex

// @f4 0x1429bd860
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NVFlex(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex

// @f4 0x1429bd870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2

// @f4 0x1429bd880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3

// @f4 0x1429bd890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4

// @f4 0x1429bd8a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5

// @f4 0x1429bd8b0
namespace ns_init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance {
extern uint8_t atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
void* atexit_atonexit(void*);

void* init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance(void) {
    return atexit_atonexit(&atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance);
}
}   // namespace ns_init_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance

// @f4 0x1429bd8c0
namespace ns_init_DEG_15_NVFlex {
extern float DEG_1_NVFlex;
extern float real_41700000;
extern float DEG_15_NVFlex;

void init_DEG_15_NVFlex()
{
	DEG_15_NVFlex = real_41700000 * DEG_1_NVFlex;
}
}   // namespace ns_init_DEG_15_NVFlex

// @f4 0x1429bd8e0
namespace ns_init_DEG_1_NVFlex {
extern float DEG_TO_RAD_NVFlex;
extern float DEG_1_NVFlex;

void init_DEG_1_NVFlex()
{
    DEG_1_NVFlex = DEG_TO_RAD_NVFlex;
}
}   // namespace ns_init_DEG_1_NVFlex

// @f4 0x1429bd900
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NVFlex {
extern unsigned char EmptyIdentifierSC_NVFlex[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NVFlex()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_NVFlex, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NVFlex

// @f4 0x1429bd970
namespace ns_init_NVFlex_collisionDistance {
extern float default_collisionDistance_NVFlex;
extern float NVFlex_collisionDistance;

void init_NVFlex_collisionDistance()
{
    NVFlex_collisionDistance = default_collisionDistance_NVFlex;
}
}   // namespace ns_init_NVFlex_collisionDistance

// @f4 0x1429bd990
namespace ns_init_NVFlex_creatureEvents {
extern unsigned char NVFlex_creatureEvents[];
extern unsigned char NVFlex_creatureEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_creatureEvents();

void init_NVFlex_creatureEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_creatureEvents);
    BSTArrayBase_ctor(NVFlex_creatureEvents_iSize);
    atexit_atonexit(atexit_NVFlex_creatureEvents);
}
}   // namespace ns_init_NVFlex_creatureEvents

// @f4 0x1429bd9c0
namespace ns_init_NVFlex_critSec {
extern unsigned char NVFlex_critSec[];
extern unsigned char atexit_NVFlex_critSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NVFlex_critSec()
{
    InitializeCriticalSection(&NVFlex_critSec);
    atexit_atonexit((void (*)())&atexit_NVFlex_critSec);
}
}   // namespace ns_init_NVFlex_critSec

// @f4 0x1429bd9f0
namespace ns_init_NVFlex_debrisEvents {
extern unsigned char NVFlex_debrisEvents[];
extern unsigned char NVFlex_debrisEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_debrisEvents();

void init_NVFlex_debrisEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_debrisEvents);
    BSTArrayBase_ctor(NVFlex_debrisEvents_iSize);
    atexit_atonexit(atexit_NVFlex_debrisEvents);
}
}   // namespace ns_init_NVFlex_debrisEvents

// @f4 0x1429bda20
namespace ns_init_NVFlex_default_collisionDistance_NVFlex {
extern float default_radius_NVFlex;
extern float real_3f000000;
extern float default_collisionDistance_NVFlex;

void init_NVFlex_default_collisionDistance_NVFlex()
{
	default_collisionDistance_NVFlex = real_3f000000 * default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_default_collisionDistance_NVFlex

// @f4 0x1429bda40
namespace ns_init_NVFlex_default_gravity_NVFlex {
extern float fHk2BSScaleSC_NVFlex;
extern float real_c11cf5c3;
extern float default_gravity_NVFlex;

void init_NVFlex_default_gravity_NVFlex()
{
	default_gravity_NVFlex = real_c11cf5c3 * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_gravity_NVFlex

// @f4 0x1429bda60
namespace ns_init_NVFlex_default_maxSpeed_NVFlex {
extern float fHk2BSScaleSC_NVFlex;
extern float real_42480000;
extern float default_maxSpeed_NVFlex;

void init_NVFlex_default_maxSpeed_NVFlex()
{
	default_maxSpeed_NVFlex = real_42480000 * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_NVFlex

// @f4 0x1429bda80
namespace ns_init_NVFlex_default_radius_NVFlex {
extern float fHk2BSScaleSC_NVFlex;
extern float real_3d4ccccd;
extern float default_radius_NVFlex;

void init_NVFlex_default_radius_NVFlex()
{
	default_radius_NVFlex = real_3d4ccccd * fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_NVFlex_default_radius_NVFlex

// @f4 0x1429bdaa0
namespace ns_init_NVFlex_default_sleepThreshold_NVFlex {
extern float default_radius_NVFlex;
extern float real_3e99999a;
extern float default_sleepThreshold_NVFlex;

void init_NVFlex_default_sleepThreshold_NVFlex()
{
	default_sleepThreshold_NVFlex = real_3e99999a * default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_default_sleepThreshold_NVFlex

// @f4 0x1429bdac0
namespace ns_init_NVFlex_default_solidRestDistance_NVFlex {
extern float default_radius_NVFlex;
extern float default_solidRestDistance_NVFlex;

void init_NVFlex_default_solidRestDistance_NVFlex()
{
    default_solidRestDistance_NVFlex = default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_NVFlex

// @f4 0x1429bdae0
namespace ns_init_NVFlex_explosionEvents {
extern unsigned char NVFlex_explosionEvents[];
extern unsigned char NVFlex_explosionEvents_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_explosionEvents();

void init_NVFlex_explosionEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_explosionEvents);
    BSTArrayBase_ctor(NVFlex_explosionEvents_iSize);
    atexit_atonexit(atexit_NVFlex_explosionEvents);
}
}   // namespace ns_init_NVFlex_explosionEvents

// @f4 0x1429bdb10
namespace ns_init_bhkConvert_fBS2HkScaleSC_NVFlex {
extern const float real_3f800000;
extern float fHk2BSScaleSC_NVFlex;
extern float fBS2HkScaleSC_NVFlex;

// Static initializer: derives the scaled value from its base and divisor.
void init_bhkConvert_fBS2HkScaleSC_NVFlex()
{
    fBS2HkScaleSC_NVFlex = real_3f800000 / fHk2BSScaleSC_NVFlex;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NVFlex

// @f4 0x1429bdb30
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex {
extern float DEG_15_NVFlex;
extern float fMaxAngleToConsiderForwardC_NVFlex;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex()
{
    fMaxAngleToConsiderForwardC_NVFlex = DEG_15_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NVFlex

// @f4 0x1429bdb50
namespace ns_init_Movement_Constants_fSmallAngleS_NVFlex {
extern float DEG_1_NVFlex;
extern float fSmallAngleS_NVFlex;

void init_Movement_Constants_fSmallAngleS_NVFlex()
{
    fSmallAngleS_NVFlex = DEG_1_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NVFlex

// @f4 0x1429bdb70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NVFlex {
extern float DEG_1_NVFlex;
extern float fSmallAngleSpeedS_NVFlex;

void init_Movement_Constants_fSmallAngleSpeedS_NVFlex()
{
    fSmallAngleSpeedS_NVFlex = DEG_1_NVFlex;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NVFlex

// @f4 0x1429bdb90
namespace ns_init_NVFlex_maxSpeed {
extern float default_maxSpeed_NVFlex;
extern float NVFlex_maxSpeed;

void init_NVFlex_maxSpeed()
{
    NVFlex_maxSpeed = default_maxSpeed_NVFlex;
}
}   // namespace ns_init_NVFlex_maxSpeed

// @f4 0x1429bdbb0
namespace ns_init_NVFlex_radius {
extern float default_radius_NVFlex;
extern float NVFlex_radius;

void init_NVFlex_radius()
{
    NVFlex_radius = default_radius_NVFlex;
}
}   // namespace ns_init_NVFlex_radius

// @f4 0x1429bdbd0
namespace ns_init_NVFlex_sims {
extern unsigned char NVFlex_sims[];
extern unsigned char NVFlex_sims_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_sims();

void init_NVFlex_sims()
{
    BSTArrayHeapAllocator_ctor(NVFlex_sims);
    BSTArrayBase_ctor(NVFlex_sims_iSize);
    atexit_atonexit(atexit_NVFlex_sims);
}
}   // namespace ns_init_NVFlex_sims

// @f4 0x1429bdc00
namespace ns_init_NVFlex_sleepThreshold {
extern float default_sleepThreshold_NVFlex;
extern float NVFlex_sleepThreshold;

void init_NVFlex_sleepThreshold()
{
    NVFlex_sleepThreshold = default_sleepThreshold_NVFlex;
}
}   // namespace ns_init_NVFlex_sleepThreshold

// @f4 0x1429bdc20
namespace ns_init_NVFlex_solidRestDistance {
extern float default_solidRestDistance_NVFlex;
extern float NVFlex_solidRestDistance;

void init_NVFlex_solidRestDistance()
{
    NVFlex_solidRestDistance = default_solidRestDistance_NVFlex;
}
}   // namespace ns_init_NVFlex_solidRestDistance

// @f4 0x1429bdc40
namespace ns_init_NVFlex_spawnCritSec {
extern unsigned char NVFlex_spawnCritSec[];
extern unsigned char atexit_NVFlex_spawnCritSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NVFlex_spawnCritSec()
{
    InitializeCriticalSection(&NVFlex_spawnCritSec);
    atexit_atonexit((void (*)())&atexit_NVFlex_spawnCritSec);
}
}   // namespace ns_init_NVFlex_spawnCritSec

// @f4 0x1429bdc70
namespace ns_init_bhkConvert_vBS2HkScaleSC_NVFlex {
extern "C" float fBS2HkScaleSC_NVFlex;
extern "C" float vBS2HkScaleSC_NVFlex;
extern "C" float vBS2HkScaleSC_m128_f32_1_NVFlex;
extern "C" float vBS2HkScaleSC_m128_f32_2_NVFlex;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_NVFlex()
{
    float v = fBS2HkScaleSC_NVFlex;
    vBS2HkScaleSC_NVFlex = v;
    vBS2HkScaleSC_m128_f32_1_NVFlex = v;
    vBS2HkScaleSC_m128_f32_2_NVFlex = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NVFlex

// @f4 0x1429bdca0
namespace ns_init_bhkConvert_vHk2BSScaleSC_NVFlex {
extern "C" float fHk2BSScaleSC_NVFlex;
extern "C" float vHk2BSScaleSC_NVFlex;
extern "C" float vHk2BSScaleSC_m128_f32_1_NVFlex;
extern "C" float vHk2BSScaleSC_m128_f32_2_NVFlex;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_NVFlex()
{
    float v = fHk2BSScaleSC_NVFlex;
    vHk2BSScaleSC_NVFlex = v;
    vHk2BSScaleSC_m128_f32_1_NVFlex = v;
    vHk2BSScaleSC_m128_f32_2_NVFlex = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NVFlex

// @f4 0x142b60db0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NVFlex

// @f4 0x142b60e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex

// @f4 0x142b60e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_2

// @f4 0x142b60e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_3

// @f4 0x142b60e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_4

// @f4 0x142b60e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NVFlex_5

// @f4 0x142b60e60
namespace ns_atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

void atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance()
{
    RefObject* object = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance

// @f4 0x142b60ec0
namespace ns_atexit_NVFlex_creatureEvents {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_creatureEvents;
void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_creatureEvents()
{
    if (NVFlex_creatureEvents.heap.data) {
        BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems(&NVFlex_creatureEvents, 0, NVFlex_creatureEvents.base.size);
        NVFlex_creatureEvents.heap.Deallocate();
        NVFlex_creatureEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_creatureEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_creatureEvents.heap);
}
}   // namespace ns_atexit_NVFlex_creatureEvents

// @f4 0x142b60f20
namespace ns_atexit_NVFlex_critSec {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_critSec;

void atexit_NVFlex_critSec()
{
    DeleteCriticalSection(&NVFlex_critSec);
}
}   // namespace ns_atexit_NVFlex_critSec

// @f4 0x142b60f30
namespace ns_atexit_NVFlex_debrisEvents {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object* NVFlex_debrisEvents;
extern int NVFlex_debrisEvents_iSize;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);

void atexit_NVFlex_debrisEvents()
{
    void* value5 = NVFlex_debrisEvents;
    if (NVFlex_debrisEvents != 0)
    {
        void* value4 = NVFlex_debrisEvents;
        if (NVFlex_debrisEvents_iSize != 0)
        {
            int value = NVFlex_debrisEvents_iSize;
            void* cur = &NVFlex_debrisEvents->m18;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value4 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&NVFlex_debrisEvents);
        NVFlex_debrisEvents_iSize = 0;
        value5 = value4;
    }
    BSTArrayBase_dtor(&NVFlex_debrisEvents_iSize);
    BSTArrayHeapAllocator_dtor(&NVFlex_debrisEvents);
}
}   // namespace ns_atexit_NVFlex_debrisEvents

// @f4 0x142b60fa0
namespace ns_atexit_NVFlex_explosionEvents {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_explosionEvents;
void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_explosionEvents()
{
    if (NVFlex_explosionEvents.heap.data) {
        BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems(&NVFlex_explosionEvents, 0, NVFlex_explosionEvents.base.size);
        NVFlex_explosionEvents.heap.Deallocate();
        NVFlex_explosionEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_explosionEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_explosionEvents.heap);
}
}   // namespace ns_atexit_NVFlex_explosionEvents

// @f4 0x142b61000
namespace ns_atexit_NVFlex_sims {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_sims;
void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_sims()
{
    if (NVFlex_sims.heap.data) {
        BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems(&NVFlex_sims, 0, NVFlex_sims.base.size);
        NVFlex_sims.heap.Deallocate();
        NVFlex_sims.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_sims.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_sims.heap);
}
}   // namespace ns_atexit_NVFlex_sims

// @f4 0x142b61060
namespace ns_atexit_NVFlex_spawnCritSec {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_spawnCritSec;

void atexit_NVFlex_spawnCritSec()
{
    DeleteCriticalSection(&NVFlex_spawnCritSec);
}
}   // namespace ns_atexit_NVFlex_spawnCritSec
