// Functions of shared/camera/CameraShake in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14082dae0
namespace ns_lambda_b4f61d57_operator_call_CameraShake {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 3).
class AllTestTester {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test(AllTestItem* item);  // 03 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitor {
    bool* result;           // 00
    AllTestTester* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_b4f61d57_operator_call_CameraShake(AllTestVisitor* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace ns_lambda_b4f61d57_operator_call_CameraShake

// @f4 0x14082db40
namespace ns_lambda_8070c6ed_operator_call_CameraShake {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_operator_call_CameraShake(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_CameraShake

// @f4 0x14082db80
namespace ns_InitCameraShake {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_106;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void InitCameraShake()
{
    if (!BSTSingletonSDMBase_pinstanceS_106) {
        BSTSingletonSDMBase_pinstanceS_106 = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_InitCameraShake

// @f4 0x14082dbb0
namespace ns_FreeCameraShake {
extern void* BSTSingletonSDMBase_pinstanceS_106;
void ShakeData_dtor(void*);

void FreeCameraShake()
{
    if (BSTSingletonSDMBase_pinstanceS_106 != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_106);
        BSTSingletonSDMBase_pinstanceS_106 = 0;
    }
}
}   // namespace ns_FreeCameraShake

// @f4 0x14082e030
namespace ns_GetCameraShakeMult {
extern float fCameraShakeMult_2;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return fCameraShakeMult_2;
}
}   // namespace ns_GetCameraShakeMult

// @f4 0x14082e040
namespace ns_GetCameraShakeCurrentTime {
extern float fCameraShakeCurrentTime_2;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return fCameraShakeCurrentTime_2;
}
}   // namespace ns_GetCameraShakeCurrentTime

// @f4 0x14082e050
namespace ns_SetCameraShakeData {
extern float fCameraShakeMult_2;
extern float fCameraShakeCurrentTime_2;

void SetCameraShakeData(float value, float value2)
{
    fCameraShakeMult_2 = value;
    fCameraShakeCurrentTime_2 = value2;
}
}   // namespace ns_SetCameraShakeData

// @f4 0x14082e070
namespace ns_lambda_505546e7_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_505546e7_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_505546e7_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_505546e7_ctor

// @f4 0x14082e080
namespace ns_lambda_505546e7_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_505546e7_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_505546e7_operator_call

// @f4 0x14082e100
namespace ns_lambda_28fef05b_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_28fef05b_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_28fef05b_operator_call

// @f4 0x14082e190
namespace ns_lambda_41697575_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_41697575_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_41697575_operator_call

// @f4 0x14082e1b0
namespace ns_lambda_41697575_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_41697575_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_41697575_helper_func_cdecl

// @f4 0x14082e220
namespace ns_lambda_6e1fb29e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e1fb29e_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_6e1fb29e_operator_call

// @f4 0x14082e270
namespace ns_lambda_6e1fb29e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e1fb29e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_6e1fb29e_helper_func_cdecl

// @f4 0x14082e4b0
namespace ns_ShakeData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ShakeData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ShakeData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ShakeData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ShakeData_scalar_deleting_dtor

// @f4 0x14082e530
namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_106;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_106) {
        BSTSingletonSDMBase_pinstanceS_106 = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14082e560
namespace ns_BSTSingletonSDMBase_InitSDM_CameraShake {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_106;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_CameraShake()
{
    if (!BSTSingletonSDMBase_pinstanceS_106) {
        BSTSingletonSDMBase_pinstanceS_106 = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CameraShake

// @f4 0x14082e590
namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_106;
void ShakeData_dtor(void*);

void BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_106 != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_106);
        BSTSingletonSDMBase_pinstanceS_106 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x14082e5c0
namespace ns_BSTSingletonSDMBase_KillSDM_CameraShake {
extern void* BSTSingletonSDMBase_pinstanceS_106;
void ShakeData_dtor(void*);

void BSTSingletonSDMBase_KillSDM_CameraShake()
{
    if (BSTSingletonSDMBase_pinstanceS_106 != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_106);
        BSTSingletonSDMBase_pinstanceS_106 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CameraShake

// @f4 0x142a6d060
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake

// @f4 0x142a6d090
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CameraShake {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CameraShake(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CameraShake

// @f4 0x142a6d0a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_CameraShake(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake

// @f4 0x142a6d0b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2

// @f4 0x142a6d0c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3

// @f4 0x142a6d0d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CameraShake {
extern unsigned char EmptyIdentifierSC_CameraShake[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CameraShake()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CameraShake, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CameraShake

// @f4 0x142bc2de0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake

// @f4 0x142bc2e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake

// @f4 0x142bc2e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_2

// @f4 0x142bc2e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CameraShake_3
