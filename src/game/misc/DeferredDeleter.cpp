// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d24120
namespace ns_lambda_3917b636_operator_call_DeferredDeleter {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_DeferredDeleter(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_DeferredDeleter

// @f4 0x140d24170
namespace ns_lambda_4b841932_operator_call_DeferredDeleter {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_operator_call_DeferredDeleter(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_DeferredDeleter

// @f4 0x140d241c0
namespace ns_DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void* vf65(int, unsigned char);
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x1];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd5];
    void* mf0; // +0xf0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object4* BSTSingletonSDMBase_pinstanceS_272;
extern void* BSTSingletonSDMBase_pinstanceS_275;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_CleanUpLinkedRefs(void*, void*, unsigned char);
void* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(void*);
void* TESForm_RemoveFromDataStructures(void*);
Object3* TESObjectREFR_GetHandle(void*, void*);
void* TESObjectREFR_Events_SendFormDeleteEvent(int);
void* TESObjectREFR_CleanUpNewSpecialRef(void*);
void* TESNPC_ClearUniqueActor(void*);
void* IDDQueueCollection_AddToQueue_DeferredDeleter_4(void*, Object3*, void*);
unsigned char Actor_IsUnique(void*);
void* BSPreCulledObjects_UpdateIDto3DMap(int, int);

void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* apArg1)
{
    Object* tmp;
    int tmp2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(apArg1, &tmp);
    void* value22 = 0;
    void* value23 = tmp;
    if (tmp != 0)
    {
        void* value17 = 0;
        Object5* value18 = (Object5*)tmp;
        if (tmp->m14 != 0)
        {
            Object2* value2 = (Object2*)tmp;
            ExtraDataList_CleanUpLinkedRefs(tmp->m100, tmp, 1);
            TESObjectREFR_CleanUpNewSpecialRef(value2);
            if (value2->mf0 != 0)
            {
                if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0)
                {
                    BSPreCulledObjects_UpdateIDto3DMap(value2->m14, 0);
                }
            }
            void* value9 = (value2->m1a == 0x41 ? value2 : 0);
            if ((value2->m1a == 0x41 ? value2 : 0) != 0)
            {
                void* value6 = (value2->m1a == 0x41 ? value2 : 0);
                unsigned char result5 = Actor_IsUnique((value2->m1a == 0x41 ? value2 : 0));
                if (result5 != 0)
                {
                    TESNPC_ClearUniqueActor(value6);
                }
                value9 = value6;
            }
            if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0 && (value2->m18 & 1) != 0)
            {
                TESObjectREFR_Events_SendFormDeleteEvent(value2->m14);
            }
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(apArg1);
            TESForm_RemoveFromDataStructures(value2);
            value2->vf65(0, 1);
            Object4* value14 = BSTSingletonSDMBase_pinstanceS_272;
            Object3* result11 = (Object3*)(TESObjectREFR_GetHandle(value2, &tmp2));
            if (result11->m0 != 0)
            {
                IDDQueueCollection_AddToQueue_DeferredDeleter_4(&value14->m8, result11, BSTSingletonSDMBase_pinstanceS_275);
            }
            value17 = value14;
            value18 = (Object5*)value2;
        }
        Object6* sub = (Object6*)&value18->m20;
        long result13 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result13 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value22 = value17;
        value23 = value18;
    }
}
}   // namespace ns_DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140d242f0
namespace ns_DeferredDeleter_Add_TESBoundObject {
extern void* BSTSingletonSDMBase_pinstanceS_272;
void DDQueueCollection_Add_TESBoundObject(void*, void*);

void DeferredDeleter_Add_TESBoundObject(void* apArg1)
{
    DDQueueCollection_Add_TESBoundObject(BSTSingletonSDMBase_pinstanceS_272, apArg1);
}
}   // namespace ns_DeferredDeleter_Add_TESBoundObject

// @f4 0x140d24310
namespace ns_DeferredDeleter_Add_DeferredDeleter {
struct Object
{
    uint64_t unknown000;
};

struct GlobalObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern GlobalObject* BSTSingletonSDMBase_pinstanceS_272;
extern uint64_t BSTSingletonSDMBase_pinstanceS_273;

void IDDQueueCollection_AddToQueue_DeferredDeleter_5(uint8_t* field, Object* object, uint64_t value);

void DeferredDeleter_Add_DeferredDeleter(Object* object)
{
    if (object->unknown000 == 0)
        return;
    IDDQueueCollection_AddToQueue_DeferredDeleter_5(&BSTSingletonSDMBase_pinstanceS_272->unknown008, object, BSTSingletonSDMBase_pinstanceS_273);
}
}   // namespace ns_DeferredDeleter_Add_DeferredDeleter

// @f4 0x140d24340
namespace ns_DeferredDeleter_Add_NiPointer_NiAVObject {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_272;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_276;
    extern void IDDQueueCollection_AddToQueue_DeferredDeleter_9(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_NiPointer_NiAVObject(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_272;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_276;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_DeferredDeleter_9(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_NiPointer_NiAVObject

// @f4 0x140d24370
namespace ns_DeferredDeleter_Add_NiPointer_BSTempEffect {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_272;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_278;
    extern void IDDQueueCollection_AddToQueue_DeferredDeleter_8(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_NiPointer_BSTempEffect(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_272;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_278;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_DeferredDeleter_8(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_NiPointer_BSTempEffect

// @f4 0x140d243a0
namespace ns_DeferredDeleter_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_272;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_277;
    extern void IDDQueueCollection_AddToQueue_DeferredDeleter_6(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_272;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_277;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_DeferredDeleter_6(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d243d0
namespace ns_DeferredDeleter_Add_NiPointer_QueuedFile {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_272;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_279;
    extern void IDDQueueCollection_AddToQueue_DeferredDeleter_10(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_NiPointer_QueuedFile(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_272;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_279;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_DeferredDeleter_10(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_NiPointer_QueuedFile

// @f4 0x140d24400
namespace ns_DeferredDeleter_Add_NiPointer_BSCloneReserver {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_272;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_280;
    extern void IDDQueueCollection_AddToQueue_DeferredDeleter_7(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_NiPointer_BSCloneReserver(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_272;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_280;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_DeferredDeleter_7(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_NiPointer_BSCloneReserver

// @f4 0x140d24430
namespace ns_DeferredDeleter_Add_MuzzleFlash {
struct DeferredDeleter_Add_MuzzleFlash_Target;
struct DeferredDeleter_Add_MuzzleFlash_Manager;

void DDQueueCollection_Add_MuzzleFlash(DeferredDeleter_Add_MuzzleFlash_Manager* manager, DeferredDeleter_Add_MuzzleFlash_Target* target);

extern DeferredDeleter_Add_MuzzleFlash_Manager* BSTSingletonSDMBase_pinstanceS_272;

// Forwards the target to the global manager.
void DeferredDeleter_Add_MuzzleFlash(DeferredDeleter_Add_MuzzleFlash_Target* target)
{
    DDQueueCollection_Add_MuzzleFlash(BSTSingletonSDMBase_pinstanceS_272, target);
}
}   // namespace ns_DeferredDeleter_Add_MuzzleFlash

// @f4 0x140d24450
namespace ns_DeferredDeleter_Add_MovieResource {
struct HandleList;

// Owner of a handle list stored after its first pointer-sized member.
struct HandleOwner
{
    void* header;
    HandleList* list;
};

extern HandleOwner* BSTSingletonSDMBase_pinstanceS_272;
extern void* BSTSingletonSDMBase_pinstanceS_282;

void IDDQueueCollection_AddToQueue_DeferredDeleter_3(HandleList** list, void** entry, void* context);

// Hands a non-empty entry over to the global owner's list.
void DeferredDeleter_Add_MovieResource(void** entry)
{
    if (*entry)
        IDDQueueCollection_AddToQueue_DeferredDeleter_3(&BSTSingletonSDMBase_pinstanceS_272->list, entry, BSTSingletonSDMBase_pinstanceS_282);
}
}   // namespace ns_DeferredDeleter_Add_MovieResource

// @f4 0x140d24480
namespace ns_DeferredDeleter_Update {
// src: PC_PDB_2019 0x140d24480
extern float fDDUpdateBudgetMS_uValue_str;       // per-frame deferred delete budget (ms)
extern const float real_40000000; // 2.0f
extern float BSPrecisionTimer_fFrequencyMS;       // timer ticks per ms

class MemoryLevelManager
{
public:
    char pad00[0x11];
    bool bLowMemory; // +0x11
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BSPrecisionTimer { public: static __int64 GetTimer(); };

class IDDQueue
{
public:
    virtual ~IDDQueue();
    virtual bool Process();   // slot 1
    virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void Flush();     // slot 6
};

template <class T> class BSTArray_140d24480
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct DDQueueCollection_140d24480
{
    void DDQueueCollection_SendQueueUpdates(); // `anonymous namespace'::DDQueueCollection::SendQueueUpdates
    char pad00[0x10];
    BSTArray_140d24480<IDDQueue*> QueuesA; // +0x10
};
extern DDQueueCollection_140d24480* BSTSingletonSDMBase_pinstanceS_272; // DDQueueCollection::pinstanceS

namespace DeferredDeleter {

void Update()
{
    float fBudget = fDDUpdateBudgetMS_uValue_str;
    if (BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory)
        fBudget *= real_40000000;
    DDQueueCollection_140d24480* pCollection = BSTSingletonSDMBase_pinstanceS_272;
    pCollection->DDQueueCollection_SendQueueUpdates();
    __int64 iStart = BSPrecisionTimer::GetTimer();
    __int64 iBudget = (__int64)(BSPrecisionTimer_fFrequencyMS * fBudget);
    do
    {
        bool bMore = false;
        for (IDDQueue* pQueue : pCollection->QueuesA)
            bMore = pQueue->Process() || bMore;
        if (!bMore)
            break;
    } while (BSPrecisionTimer::GetTimer() - iStart <= iBudget);
    for (IDDQueue* pQueue : pCollection->QueuesA)
        pQueue->Flush();
}

}
}   // namespace ns_DeferredDeleter_Update

// @f4 0x140d245a0
namespace ns_DeferredDeleter_DeleteTempEffects {
extern char* BSTSingletonSDMBase_pinstanceS_278;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_DeleteTempEffects()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_278;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_DeferredDeleter_DeleteTempEffects

// @f4 0x140d245d0
namespace ns_DeferredDeleter_DeleteAll {
extern void* BSTSingletonSDMBase_pinstanceS_272;
void DDQueueCollection_DeleteAll(void*);

void DeferredDeleter_DeleteAll()
{
    DDQueueCollection_DeleteAll(BSTSingletonSDMBase_pinstanceS_272);
}
}   // namespace ns_DeferredDeleter_DeleteAll

// @f4 0x140d245f0
namespace ns_DeferredDeleter_EnableDeferredDeleter {
extern char* BSTSingletonSDMBase_pinstanceS_272;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_EnableDeferredDeleter(uint8_t arg0)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_272;
    *reinterpret_cast<uint8_t*>((value1 + 0x88)) = arg0;
}
}   // namespace ns_DeferredDeleter_EnableDeferredDeleter

// @f4 0x140d24610
namespace ns_DeferredDeleter_HasItemsToDelete {
// True when any object registered with the global manager (BSTSingletonSDMBase_pinstanceS_272, array at +0x10) answers true from its
// virtual slot 3. Real name unknown.

class Registered
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool IsActive();
};

struct Manager
{
    Registered** begin() { Registered** p = 0; if (size) p = items; return p; }
    Registered** end() { Registered** p = 0; if (size) p = items + size; return p; }

    char unk00[0x10];
    Registered** items;   // 10
    uint32_t capacity;             // 18
    uint32_t pad1c;                // 1c
    uint32_t size;                 // 20
};

extern Manager* BSTSingletonSDMBase_pinstanceS_272;

bool DeferredDeleter_HasItemsToDelete()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_272;
    bool active = false;
    for (Registered** it = manager->begin(), **last = manager->end(); it != last; ++it) {
        active = (*it)->IsActive();
        if (active)
            break;
    }
    return active;
}
}   // namespace ns_DeferredDeleter_HasItemsToDelete

// @f4 0x140d246c0
namespace ns_DeferredDeleter_Initialize {
char* DDQueueCollection_ctor(char*);
char* CleanupQueue_ctor_DeferredDeleter_2(char*);
char* CleanupQueue_ctor_DeferredDeleter_3(char*);
char* CleanupQueue_ctor_DeferredDeleter_9(char*);
char* CleanupQueue_ctor_DeferredDeleter(char*);
char* CleanupQueue_ctor_DeferredDeleter_4(char*);
char* CleanupQueue_ctor_DeferredDeleter_10(char*);
char* CleanupQueue_ctor_DeferredDeleter_8(char*);
char* CleanupQueue_ctor_DeferredDeleter_5(char*);
char* CleanupQueue_ctor_DeferredDeleter_7(char*);
char* CleanupQueue_ctor_DeferredDeleter_6(char*);
extern char BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_158[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_159[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_160[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_161[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_162[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_163[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_164[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_165[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_166[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_167[];
extern char* BSTSingletonSDMBase_pinstanceS_272;
extern char* BSTSingletonSDMBase_pinstanceS_273;
extern char* BSTSingletonSDMBase_pinstanceS_274;
extern char* BSTSingletonSDMBase_pinstanceS_275;
extern char* BSTSingletonSDMBase_pinstanceS_276;
extern char* BSTSingletonSDMBase_pinstanceS_277;
extern char* BSTSingletonSDMBase_pinstanceS_278;
extern char* BSTSingletonSDMBase_pinstanceS_279;
extern char* BSTSingletonSDMBase_pinstanceS_280;
extern char* BSTSingletonSDMBase_pinstanceS_281;
extern char* BSTSingletonSDMBase_pinstanceS_282;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Initialize()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_272;
    if (value1 == 0) {
        char* result2 = DDQueueCollection_ctor(BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_272 = result2;
    }
    char* value3 = BSTSingletonSDMBase_pinstanceS_273;
    if (value3 == 0) {
        char* result4 = CleanupQueue_ctor_DeferredDeleter_2(BSTSingletonSDMOpStaticBuffer_cBuffer_158);
        BSTSingletonSDMBase_pinstanceS_273 = result4;
    }
    char* value5 = BSTSingletonSDMBase_pinstanceS_274;
    if (value5 == 0) {
        char* result6 = CleanupQueue_ctor_DeferredDeleter_3(BSTSingletonSDMOpStaticBuffer_cBuffer_159);
        BSTSingletonSDMBase_pinstanceS_274 = result6;
    }
    char* value7 = BSTSingletonSDMBase_pinstanceS_275;
    if (value7 == 0) {
        char* result8 = CleanupQueue_ctor_DeferredDeleter_9(BSTSingletonSDMOpStaticBuffer_cBuffer_160);
        BSTSingletonSDMBase_pinstanceS_275 = result8;
    }
    char* value9 = BSTSingletonSDMBase_pinstanceS_276;
    if (value9 == 0) {
        char* result10 = CleanupQueue_ctor_DeferredDeleter(BSTSingletonSDMOpStaticBuffer_cBuffer_161);
        BSTSingletonSDMBase_pinstanceS_276 = result10;
    }
    char* value11 = BSTSingletonSDMBase_pinstanceS_277;
    if (value11 == 0) {
        char* result12 = CleanupQueue_ctor_DeferredDeleter_4(BSTSingletonSDMOpStaticBuffer_cBuffer_162);
        BSTSingletonSDMBase_pinstanceS_277 = result12;
    }
    char* value13 = BSTSingletonSDMBase_pinstanceS_278;
    if (value13 == 0) {
        char* result14 = CleanupQueue_ctor_DeferredDeleter_10(BSTSingletonSDMOpStaticBuffer_cBuffer_163);
        BSTSingletonSDMBase_pinstanceS_278 = result14;
    }
    char* value15 = BSTSingletonSDMBase_pinstanceS_279;
    if (value15 == 0) {
        char* result16 = CleanupQueue_ctor_DeferredDeleter_8(BSTSingletonSDMOpStaticBuffer_cBuffer_164);
        BSTSingletonSDMBase_pinstanceS_279 = result16;
    }
    char* value17 = BSTSingletonSDMBase_pinstanceS_280;
    if (value17 == 0) {
        char* result18 = CleanupQueue_ctor_DeferredDeleter_5(BSTSingletonSDMOpStaticBuffer_cBuffer_165);
        BSTSingletonSDMBase_pinstanceS_280 = result18;
    }
    char* value19 = BSTSingletonSDMBase_pinstanceS_281;
    if (value19 == 0) {
        char* result20 = CleanupQueue_ctor_DeferredDeleter_7(BSTSingletonSDMOpStaticBuffer_cBuffer_166);
        BSTSingletonSDMBase_pinstanceS_281 = result20;
    }
    char* value21 = BSTSingletonSDMBase_pinstanceS_282;
    if (value21 == 0) {
        char* result22 = CleanupQueue_ctor_DeferredDeleter_6(BSTSingletonSDMOpStaticBuffer_cBuffer_167);
        BSTSingletonSDMBase_pinstanceS_282 = result22;
    }
}
}   // namespace ns_DeferredDeleter_Initialize

// @f4 0x140d24810
namespace ns_DeferredDeleter_Shutdown {
extern char* BSTSingletonSDMBase_pinstanceS_272;
extern char* BSTSingletonSDMBase_pinstanceS_273;
extern char* BSTSingletonSDMBase_pinstanceS_274;
extern char* BSTSingletonSDMBase_pinstanceS_275;
extern char* BSTSingletonSDMBase_pinstanceS_276;
extern char* BSTSingletonSDMBase_pinstanceS_277;
extern char* BSTSingletonSDMBase_pinstanceS_278;
extern char* BSTSingletonSDMBase_pinstanceS_279;
extern char* BSTSingletonSDMBase_pinstanceS_280;
extern char* BSTSingletonSDMBase_pinstanceS_281;
extern char* BSTSingletonSDMBase_pinstanceS_282;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Shutdown()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_273;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 0);
        BSTSingletonSDMBase_pinstanceS_273 = 0;
    }
    char* value4 = BSTSingletonSDMBase_pinstanceS_274;
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 0);
        BSTSingletonSDMBase_pinstanceS_274 = 0;
    }
    char* value7 = BSTSingletonSDMBase_pinstanceS_275;
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value7))[0](value7, 0);
        BSTSingletonSDMBase_pinstanceS_275 = 0;
    }
    char* value10 = BSTSingletonSDMBase_pinstanceS_276;
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 0);
        BSTSingletonSDMBase_pinstanceS_276 = 0;
    }
    char* value13 = BSTSingletonSDMBase_pinstanceS_277;
    if (value13 != 0) {
        char* value14 = *reinterpret_cast<char**>(value13);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value13))[0](value13, 0);
        BSTSingletonSDMBase_pinstanceS_277 = 0;
    }
    char* value16 = BSTSingletonSDMBase_pinstanceS_278;
    if (value16 != 0) {
        char* value17 = *reinterpret_cast<char**>(value16);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value16))[0](value16, 0);
        BSTSingletonSDMBase_pinstanceS_278 = 0;
    }
    char* value19 = BSTSingletonSDMBase_pinstanceS_279;
    if (value19 != 0) {
        char* value20 = *reinterpret_cast<char**>(value19);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value19))[0](value19, 0);
        BSTSingletonSDMBase_pinstanceS_279 = 0;
    }
    char* value22 = BSTSingletonSDMBase_pinstanceS_280;
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 0);
        BSTSingletonSDMBase_pinstanceS_280 = 0;
    }
    char* value25 = BSTSingletonSDMBase_pinstanceS_281;
    if (value25 != 0) {
        char* value26 = *reinterpret_cast<char**>(value25);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value25))[0](value25, 0);
        BSTSingletonSDMBase_pinstanceS_281 = 0;
    }
    char* value28 = BSTSingletonSDMBase_pinstanceS_282;
    if (value28 != 0) {
        char* value29 = *reinterpret_cast<char**>(value28);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value28))[0](value28, 0);
        BSTSingletonSDMBase_pinstanceS_282 = 0;
    }
    char* value31 = BSTSingletonSDMBase_pinstanceS_272;
    if (value31 != 0) {
        char* value32 = *reinterpret_cast<char**>(value31);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value31))[0](value31, 0);
        BSTSingletonSDMBase_pinstanceS_272 = 0;
    }
}
}   // namespace ns_DeferredDeleter_Shutdown

// @f4 0x140d24950
namespace ns_DeferredDeleter_RegisterForPositionPlayer {
extern void* BSTSingletonSDMBase_pinstanceS_272;
void BSTEventSource_PositionPlayerEvent_RegisterSink(void*, void*);

void DeferredDeleter_RegisterForPositionPlayer(void* apArg1)
{
    BSTEventSource_PositionPlayerEvent_RegisterSink(apArg1, BSTSingletonSDMBase_pinstanceS_272);
}
}   // namespace ns_DeferredDeleter_RegisterForPositionPlayer

// @f4 0x140d24970
namespace ns_ReferenceIsPersistent {
struct Type;

struct Type
{
	char pad00[0x100d];
	unsigned char u100d;
};

extern Type* BSTSingletonSDMBase_pinstanceS_17;
unsigned char TESObjectREFR_GetRefPersists();

unsigned char ReferenceIsPersistent()
{
	unsigned char r0 = TESObjectREFR_GetRefPersists();
	if ((unsigned char)r0)
	{
	Type* v0 = BSTSingletonSDMBase_pinstanceS_17;
	if (v0)
	{
	if (!v0->u100d)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_ReferenceIsPersistent

// @f4 0x140d249d0
namespace ns_DDQueueCollection_Add_TESBoundObject {
extern __declspec(thread) int32_t etMemContextS_2;

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

struct MemoryContextGuard
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }

    void Leave()
    {
        etMemContextS_2 = iPrevious;
    }
};

namespace BSTLocklessQueue
{
    template <class T, uint32_t SIZE, uint32_t UNKNOWN>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Pop();
        uint64_t aStorage[SIZE * 2];
    };
}

template <class T>
class OverflowList
{
public:
    T* PushFront();
};

template <class T, int SIZE>
class QueueWithOverflow
{
public:
    void Push(const T& arItem)
    {
        T* pSlot = FreeQueue.Pop();
        if (pSlot)
        {
            *pSlot = arItem;
            ActiveQueue.Add(pSlot);
            return;
        }
        BSAutoLock<BSSpinLock> lock(OverflowLock);
        T* pOverflow = Overflow.PushFront();
        if (pOverflow)
        {
            *pOverflow = arItem;
        }
    }

    T aItems[SIZE];
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> ActiveQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> FreeQueue;
    BSSpinLock OverflowLock;
    OverflowList<T> Overflow;
};

class CleanupQueueBaseObject
{
public:
    void* pVftable;
    void* pSingletonBase;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    QueueWithOverflow<TESBoundObject*, 64> ItemQueue;
};

extern CleanupQueueBaseObject* BSTSingletonSDMBase_pinstanceS_274;

class IDDQueueCollection
{
public:
    virtual bool QueueingEnabled() const = 0;
};

class PositionPlayerEventSink
{
public:
    virtual ~PositionPlayerEventSink();
};

namespace
{
    class DDQueueCollection : public PositionPlayerEventSink, public IDDQueueCollection
    {
    public:
        void Add(TESBoundObject* apObject);
    };
}

// src: PC_PDB_2019 0x140d249d0
void DDQueueCollection::Add(TESBoundObject* apObject)
{
    if (apObject)
    {
        CleanupQueueBaseObject* pQueue = BSTSingletonSDMBase_pinstanceS_274;
        if (QueueingEnabled())
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            pQueue->ItemQueue.Push(apObject);
            guard.Leave();
        }
        else
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            BSTSingletonSDMBase_pinstanceS_17->ReleaseForm(apObject);
            delete apObject;
            guard.Leave();
        }
    }
}
}   // namespace ns_DDQueueCollection_Add_TESBoundObject

// @f4 0x140d24c50
namespace ns_DDQueueCollection_PumpAllQueues {
class Element
{
public:
    virtual bool unknown000();
    virtual bool unknown008();
};

class Container
{
public:
    bool DDQueueCollection_PumpAllQueues();

    uint8_t unknown000[0x10];
    Element** items;
    uint8_t unknown018[0x8];
    uint32_t count;
    uint8_t unknown024[0x4];
};

bool Container::DDQueueCollection_PumpAllQueues()
{
    bool result = false;
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item->unknown008() || result)
            result = true;
    }
    return result;
}
}   // namespace ns_DDQueueCollection_PumpAllQueues

// @f4 0x140d24cc0
namespace ns_DDQueueCollection_DeleteAll {
class DeferredQueue
{
public:
    virtual void Slot0();
    virtual bool Process();     // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Delete();      // 0x30
};

namespace {

class DDQueueCollection
{
public:
    void DeleteAll();

    char pad00[0x10];
    DeferredQueue** data;       // 0x10
    uint32_t capacity;          // 0x18
    uint32_t pad1c;
    uint32_t size;              // 0x20
};

// src: PC_PDB_2019 0x140d24cc0
void DDQueueCollection::DeleteAll()
{
    bool pending;
    do
    {
        pending = false;
        DeferredQueue** it = size == 0 ? 0 : data;
        DeferredQueue** last = size == 0 ? 0 : data + size;
        for (; it != last; ++it)
        {
            pending = (*it)->Process() || pending;
        }
    } while (pending);

    DeferredQueue** it = size == 0 ? 0 : data;
    DeferredQueue** last = size == 0 ? 0 : data + size;
    for (; it != last; ++it)
        (*it)->Delete();
}

}
}   // namespace ns_DDQueueCollection_DeleteAll

// @f4 0x140d24d80
namespace ns_DDQueueCollection_DeleteAllTempEffects {
extern char* BSTSingletonSDMBase_pinstanceS_278;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DDQueueCollection_DeleteAllTempEffects()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_278;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_DDQueueCollection_DeleteAllTempEffects

// @f4 0x140d24db0
namespace ns_DDQueueCollection_HasItemsToDelete {
// src: PDB 1.10.155
class IGCQueue
{
public:
	virtual ~IGCQueue();
	virtual bool PumpQueue();
	virtual const char* GetName();
	virtual bool HasItems();
};

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase
{
	T* data() const { return static_cast<T*>(Allocator::data); }
	uint32_t size() const { return BSTArrayBase::size; }
	bool empty() const { return size() == 0; }
	T* begin() const { return empty() ? nullptr : data(); }
	T* end() const { return empty() ? nullptr : data() + size(); }
};

// src: PDB 1.10.155
struct IDDQueueCollection
{
	void* vftable;
	BSTArray<IGCQueue*> QueuesToPumpA;
};

// src: PDB 1.10.155
struct DDQueueCollection
{
	void* pStatusEventSource;           // 0x00  BSTEventSource<DeferredDeleter::QueueStatusEvent>
	IDDQueueCollection queueCollection; // 0x08
	bool bDefferedDeleteEnabled;        // 0x28

	bool HasItemsToDelete() const;      // src: PC_PDB_2019 0x140d24db0
};

// True when any queue the collection pumps still holds work.
bool DDQueueCollection::HasItemsToDelete() const
{
	const BSTArray<IGCQueue*>& queues = queueCollection.QueuesToPumpA;
	IGCQueue** pBuffer = queues.begin();
	IGCQueue** pEnd = queues.end();

	bool bHasItems = false;
	while (pBuffer != pEnd)
	{
		bHasItems = (*pBuffer)->HasItems();
		if (bHasItems)
			break;
		++pBuffer;
	}

	return bHasItems;
}
}   // namespace ns_DDQueueCollection_HasItemsToDelete

// @f4 0x140d24e20
namespace ns_DDQueueCollection_PostCleanupAllQueues {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class Object
{
public:
    uint8_t unknown000[0x10];
    Element** elements;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void DDQueueCollection_PostCleanupAllQueues(Object* object)
{
    Element** current = object->count == 0 ? 0 : object->elements;
    Element** end = object->count == 0 ? 0 : object->elements + object->count;
    for (; current != end; ++current)
        (*current)->unknown030();
}
}   // namespace ns_DDQueueCollection_PostCleanupAllQueues

// @f4 0x140d24f80
namespace ns_DDQueueCollection_ProcessEvent {
void DDQueueCollection_DeleteAll();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DDQueueCollection_ProcessEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 == 3) {
        DDQueueCollection_DeleteAll();
    }
    return 0;
}
}   // namespace ns_DDQueueCollection_ProcessEvent

// @f4 0x140d24fb0
namespace ns_lambda_aa039f3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aa039f3f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_aa039f3f_operator_call

// @f4 0x140d25030
namespace ns_lambda_e8cc98c1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8cc98c1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e8cc98c1_operator_call

// @f4 0x140d250c0
namespace ns_lambda_97444ade_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_97444ade_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_97444ade_operator_call

// @f4 0x140d25110
namespace ns_lambda_97444ade_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_97444ade_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_97444ade_helper_func_cdecl

// @f4 0x140d25190
namespace ns_lambda_a92efc63_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a92efc63_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a92efc63_operator_call

// @f4 0x140d251b0
namespace ns_lambda_a92efc63_helper_func_cdecl {
struct Registry;
struct EntryHandle;

extern Registry* BSTSingletonSDMBase_pinstanceS_2;

bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(Registry* registry, EntryHandle* entry);

// Passes the entry to the global registry and always reports success.
bool lambda_a92efc63_helper_func_cdecl(EntryHandle* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_a92efc63_helper_func_cdecl

// @f4 0x140d25240
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter {
void CleanupQueue_CleanupNow_TESBoundObject(char*, char*);
void QueueWithOverflow_TESBoundObject_64_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_DeferredDeleter(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS_2;
        etMemContextS_2 = 0x56;
        QueueWithOverflow_TESBoundObject_64_Push((arg2 + 0x80), arg1);
        etMemContextS_2 = value3;
        return;
    }
    CleanupQueue_CleanupNow_TESBoundObject(arg2, arg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter

// @f4 0x140d252d0
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_2 {
void CleanupQueue_CleanupNow_MuzzleFlash(char*, char*);
void QueueWithOverflow_MuzzleFlash_32_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_DeferredDeleter_2(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS_2;
        etMemContextS_2 = 0x56;
        QueueWithOverflow_MuzzleFlash_32_Push((arg2 + 0x80), arg1);
        etMemContextS_2 = value3;
        return;
    }
    CleanupQueue_CleanupNow_MuzzleFlash(arg2, arg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_2

// @f4 0x140d25360
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_3 {
void CleanupQueue_CleanupNow_MovieResource(char*, char*);
void QueueWithOverflow_MovieResource_4_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_DeferredDeleter_3(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS_2;
        etMemContextS_2 = 0x46;
        QueueWithOverflow_MovieResource_4_Push((arg2 + 0x80), arg1);
        etMemContextS_2 = value3;
        return;
    }
    CleanupQueue_CleanupNow_MovieResource(arg2, arg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_3

// @f4 0x140d253f0
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_4 {
void CleanupQueue_CleanupNow_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(char*, char*);
void QueueWithOverflow_Push_DeferredDeleter_2(char*, char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_DeferredDeleter_4(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS_2;
        etMemContextS_2 = 0x56;
        QueueWithOverflow_Push_DeferredDeleter_2((arg2 + 0xF00), arg1);
        etMemContextS_2 = value3;
        return;
    }
    CleanupQueue_CleanupNow_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(arg2, arg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_4

// @f4 0x140d25520
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_6 {
void CleanupQueue_CleanupNow_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(char*, char*);
void QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(char*, char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_DeferredDeleter_6(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS_2;
        etMemContextS_2 = 0x56;
        QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount((arg2 + 0x80), arg1);
        etMemContextS_2 = value3;
        return;
    }
    CleanupQueue_CleanupNow_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(arg2, arg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_6

// @f4 0x140d25650
namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_8 {
// The per-thread flag this routine briefly raises (TLS offset 0x9C0).  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS_2_global;

extern "C" void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(void* pSlot, void* pValue);
extern "C" void CleanupQueue_CleanupNow_NiPointer_BSTempEffect(void* pTarget, void* pValue);

// The object whose virtual check gates the dispatch.  src: reasoned name
class CheckedObject
{
public:
    virtual bool Check();  // 0x00
};

// The dispatch target: the payload slot sits at +0x880.  src: reasoned name
struct DispatchTarget
{
    uint8_t m_uiUnk000[0x880];
    uint8_t m_uiSlot880[0x10];
};

// Checks the object; when it passes, hands the value to the target's slot with the
// per-thread flag raised, otherwise hands it over through the fallback routine.
// src: reasoned name
void DispatchValue(CheckedObject* pChecked, void* pValue, DispatchTarget* pTarget)
{
    if (pChecked->Check())
    {
        uint32_t uiSaved = etMemContextS_2_global;
        etMemContextS_2_global = 0x56;
        QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(&pTarget->m_uiSlot880, pValue);
        etMemContextS_2_global = uiSaved;
        return;
    }

    CleanupQueue_CleanupNow_NiPointer_BSTempEffect(pTarget, pValue);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_DeferredDeleter_8

// @f4 0x140d25850
namespace ns_IDDQueueCollection_DeleteAllFromQueue {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_DeleteAllFromQueue(char* arg0, char* arg1)
{
    for (;;) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
        if (result2 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_IDDQueueCollection_DeleteAllFromQueue

// @f4 0x140d25880
namespace ns_Find_DeferredDeleter {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find_DeferredDeleter(void* const& item, uint32_t start) const;
};

// Returns the index of the first slot at or after start that holds item, or -1.
uint32_t PointerArray::Find_DeferredDeleter(void* const& item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void* const*>(data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_DeferredDeleter

// @f4 0x140d258d0
namespace ns_Find_DeferredDeleter_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_DeferredDeleter_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DeferredDeleter_2

// @f4 0x140d25920
namespace ns_IsInArray_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTEventSink<DeferredDeleter::QueueStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkDeferredDeleter_QueueStatusEvent* a, const BSTEventSinkDeferredDeleter_QueueStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key, BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DeferredDeleter

// @f4 0x140d25980
namespace ns_IsInArray_DeferredDeleter_2 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DeferredDeleter_2

// @f4 0x140d259e0
namespace ns_BSTArray_ctor_DeferredDeleter {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_DeferredDeleter(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_DeferredDeleter

// @f4 0x140d25a00
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor

// @f4 0x140d25a60
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D25A60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D25A60();
};

// Starts unlocked with empty lists.
LockedLists140D25A60::LockedLists140D25A60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_ctor

// @f4 0x140d26110
namespace ns_CleanupQueue_ctor_DeferredDeleter {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_4;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_276;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_276 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_4;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter

// @f4 0x140d261c0
namespace ns_CleanupQueue_ctor_DeferredDeleter_2 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_273;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter_2();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter_2()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_273 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_2

// @f4 0x140d26270
namespace ns_CleanupQueue_ctor_DeferredDeleter_3 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_2;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_274;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter_3();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter_3()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_274 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_2;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_3

// @f4 0x140d26320
namespace ns_CleanupQueue_ctor_DeferredDeleter_4 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_5;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_277;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter_4();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter_4()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_277 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_5;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_4

// @f4 0x140d263d0
namespace ns_CleanupQueue_ctor_DeferredDeleter_5 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_7;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_280;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter_5();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter_5()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_280 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_7;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_5

// @f4 0x140d26480
namespace ns_CleanupQueue_ctor_DeferredDeleter_6 {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

struct MovieResource;
class IDDQueueCollection;

extern void* BSTSingletonSDMBase_pinstanceS_282;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x580];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_282 = static_cast<T*>(this); }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    };

    // Items whose cleanup must wait are parked in a second queue.
    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        QueueWithOverflow<typename POLICY::ItemType, 4> PendingQueue;
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26480
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::CleanupQueue()
{
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_6

// @f4 0x140d26570
namespace ns_CleanupQueue_ctor_DeferredDeleter_7 {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class MuzzleFlash;
class IDDQueueCollection;

extern void* BSTSingletonSDMBase_pinstanceS_281;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x900];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_281 = static_cast<T*>(this); }
};

namespace
{
    struct MuzzleFlashQueuePolicy
    {
        typedef const MuzzleFlash* ItemType;
    };

    template <class POLICY>
    class PointerCleanupPolicy
    {
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26570
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::CleanupQueue()
{
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_7

// @f4 0x140d26620
namespace ns_CleanupQueue_ctor_DeferredDeleter_8 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_6;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_279;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_DeferredDeleter_8();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_DeferredDeleter_8()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_279 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_6;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_8

// @f4 0x140d266d0
namespace ns_CleanupQueue_ctor_DeferredDeleter_9 {
// src: PC_PDB_2019 0x140d266d0
extern char IGCQueue_vftable;
extern char CleanupQueue_vftable_3;
extern char ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_275;
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

extern "C" void* BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(void* self);
extern "C" void ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(void* self);
extern "C" void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

// The two-word header of a queue policy. The count is published to other
// threads, so the pair is also read as a single word.
typedef volatile uint64_t QueueHeaderBits;

struct QueueHeader {
    uint32_t owner;
    volatile uint32_t count;
};

// The head node kept by each policy: the item link points at itself while the
// queue is empty, and the slots behind it start cleared.
struct QueueNode {
    void* item;
    void* next;
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    uint32_t count;
};

// Fields of the cleanup queue that this constructor initialises. src: PC_PDB_2019
struct CleanupQueue {
    void* vptr;
    void* singletonBase;
    char pad[0x70];
    char itemQueue[0xd00];
    QueueHeader cleanupHeader;
    QueueNode cleanupNode;
    char gap[0xe80 - 0xd88 - sizeof(QueueNode)];
    void* processVptr;
    char gap2[0x13380 - 0xe88];
    char postQueue[0xd00];
    QueueHeader postHeader;
    QueueNode postNode;
};

void* CleanupQueue_ctor_DeferredDeleter_9(void* self)
{
    int zero = 0;
    *(void**)self = &IGCQueue_vftable;

    void* p = (char*)self + 8;
    if (p) {
        BSTSingletonSDMBase_pinstanceS_275 = (char*)p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_275 = (void*)zero;
    }

    void* rcx = (char*)self - (-0x80);
    *(void**)((char*)rcx - 0x80) = &CleanupQueue_vftable_3;

    BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(rcx);

    QueueHeader* header = (QueueHeader*)((char*)self + 0xd80);
    header->owner = zero;
    header->count = zero;
    uint64_t bits = *(QueueHeaderBits*)header;
    (void)bits;

    void* node = (char*)self + 0xd88;
    *(void**)node = (void*)zero;
    *(void**)((char*)node + 8) = node;
    *(void**)((char*)node + 0x10) = (void*)zero;
    *(void**)((char*)node + 0x18) = (void*)zero;
    *(void**)((char*)node + 0x20) = (void*)zero;
    *(void**)((char*)node + 0x28) = (void*)zero;
    *(int*)((char*)node + 0x30) = zero;

    ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor((char*)self + 0xe80);
    *(void**)((char*)self + 0xe80) = &ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;

    BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5((char*)self + 0x13380);

    QueueHeader* postHeader = (QueueHeader*)((char*)self + 0x14080);
    postHeader->owner = zero;
    postHeader->count = zero;
    bits = *(QueueHeaderBits*)postHeader;
    (void)bits;

    void* node2 = (char*)self + 0x14088;
    *(void**)node2 = (void*)zero;
    *(void**)((char*)node2 + 8) = node2;
    *(void**)((char*)node2 + 0x10) = (void*)zero;
    *(void**)((char*)node2 + 0x18) = (void*)zero;
    *(void**)((char*)node2 + 0x20) = (void*)zero;
    *(void**)((char*)node2 + 0x28) = (void*)zero;
    *(int*)((char*)node2 + 0x30) = zero;

    void* collection = BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (collection) {
        IDDQueueCollection_RegisterQueue(collection, self);
    }
    return self;
}
}   // namespace ns_CleanupQueue_ctor_DeferredDeleter_9

// @f4 0x140d26900
namespace ns_BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor

// @f4 0x140d26920
namespace ns_BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor

// @f4 0x140d26940
namespace ns_BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor

// @f4 0x140d26960
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter

// @f4 0x140d26980
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_2 {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_2

// @f4 0x140d269a0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_3 {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_3(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_3

// @f4 0x140d269c0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_4 {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_4(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_DeferredDeleter_4

// @f4 0x140d269e0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor

// @f4 0x140d26a00
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor

// @f4 0x140d26a20
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor

// @f4 0x140d26a40
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor

// @f4 0x140d26a60
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12();

void *BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor(void *object) {
  BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12();
  return object;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor

// @f4 0x140d26a80
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter {
class TESBoundObject;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26a80
template <>
ObjQueueBase<
    PtrMultiProdCons<TESBoundObject*, 128, 0>,
    TESBoundObject*,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter

// @f4 0x140d26c60
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2 {
class MuzzleFlash;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26c60
template <>
ObjQueueBase<
    PtrMultiProdCons<const MuzzleFlash*, 64, 0>,
    const MuzzleFlash*,
    32,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2

// @f4 0x140d26e40
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3 {
struct CleanupEntry {
    void* resource;
    unsigned state;
    CleanupEntry() : resource(0), state(0) {}
};
// The four queue positions occupy separate 128-byte regions.
struct CleanupPointerRing {
    __declspec(align(128)) CleanupEntry* items[8];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    CleanupPointerRing() {
        memset(items, 0, sizeof(items));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};
struct CleanupEntryQueue {
    CleanupEntry entries[4];
    CleanupPointerRing queued, free;
    CleanupEntryQueue();
};
extern void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(CleanupPointerRing*, CleanupEntry*);
CleanupEntryQueue::CleanupEntryQueue() {
    for (unsigned i = 0; i < 4; ++i)
        BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(&free, &entries[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3

// @f4 0x140d27050
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4 {
class TESObjectREFR;
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiBits(0) {}
    uint32_t m_uiBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27050
template <>
ObjQueueBase<
    PtrMultiProdCons<BSPointerHandle<TESObjectREFR>, 4096, 0>,
    BSPointerHandle<TESObjectREFR>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4

// @f4 0x140d27220
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5 {
struct ReferenceQueueItem {
    unsigned int handle;

    ReferenceQueueItem() : handle(0) {}
};

struct ReferencePointerQueue {
    ReferenceQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    ReferencePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(ReferencePointerQueue* queue, ReferenceQueueItem* item);

// src: Reasoned from the ReferenceQueuePolicy caller and the BSTLocklessQueue object layout.
struct ReferenceObjectQueue {
    ReferenceQueueItem data[64];
    ReferencePointerQueue queued;
    ReferencePointerQueue free;

    ReferenceObjectQueue();
};

ReferenceObjectQueue::ReferenceObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5

// @f4 0x140d27430
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6 {
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27430
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager>, 128, 0>,
    BSTSmartPointer<BSAnimationGraphManager>,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6

// @f4 0x140d27640
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7 {
struct BipedAnimQueueItem {
    void* object;

    BipedAnimQueueItem() : object(0) {}
};

struct BipedAnimPointerQueue {
    BipedAnimQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BipedAnimPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(BipedAnimPointerQueue* queue, BipedAnimQueueItem* item);

// src: Reasoned from the BipedAnimQueuePolicy caller and the BSTLocklessQueue object layout.
struct BipedAnimObjectQueue {
    BipedAnimQueueItem data[64];
    BipedAnimPointerQueue queued;
    BipedAnimPointerQueue free;

    BipedAnimObjectQueue();
};

BipedAnimObjectQueue::BipedAnimObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7

// @f4 0x140d27850
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8 {
struct CloneReserverQueueItem {
    void* object;

    CloneReserverQueueItem() : object(0) {}
};

struct CloneReserverPointerQueue {
    CloneReserverQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    CloneReserverPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(CloneReserverPointerQueue* queue, CloneReserverQueueItem* item);

// src: Reasoned from the CloneReserverQueuePolicy caller and the BSTLocklessQueue object layout.
struct CloneReserverObjectQueue {
    CloneReserverQueueItem data[64];
    CloneReserverPointerQueue queued;
    CloneReserverPointerQueue free;

    CloneReserverObjectQueue();
};

CloneReserverObjectQueue::CloneReserverObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8

// @f4 0x140d27a60
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27a60
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 4096, 0>,
    NiPointer<BSTempEffect>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9

// @f4 0x140d27c30
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27c30
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 32, 0>,
    NiPointer<BSTempEffect>,
    16,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 16; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10

// @f4 0x140d27e20
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11 {
struct Actor3DQueueItem {
    void* object;

    Actor3DQueueItem() : object(0) {}
};

struct Actor3DPointerQueue {
    Actor3DQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    Actor3DPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(Actor3DPointerQueue* queue, Actor3DQueueItem* item);

// src: Reasoned from the Actor3DQueuePolicy caller and the BSTLocklessQueue object layout.
struct Actor3DObjectQueue {
    Actor3DQueueItem data[64];
    Actor3DPointerQueue queued;
    Actor3DPointerQueue free;

    Actor3DObjectQueue();
};

Actor3DObjectQueue::Actor3DObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11

// @f4 0x140d28030
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12 {
struct QueuedFileQueueItem {
    void* object;

    QueuedFileQueueItem() : object(0) {}
};

struct QueuedFilePointerQueue {
    QueuedFileQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    QueuedFilePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(QueuedFilePointerQueue* queue, QueuedFileQueueItem* item);

// src: Reasoned from the QueuedFileQueuePolicy caller and the BSTLocklessQueue object layout.
struct QueuedFileObjectQueue {
    QueuedFileQueueItem data[64];
    QueuedFilePointerQueue queued;
    QueuedFilePointerQueue free;

    QueuedFileObjectQueue();
};

QueuedFileObjectQueue::QueuedFileObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12

// @f4 0x140d28240
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor {
// src: PC_PDB_2019 0x140d28240

extern "C" const void* const ProcessQueuePolicyBase_ReferenceQueuePolicy_vftable;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x12400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct ReferenceQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&ProcessQueuePolicyBase_ReferenceQueuePolicy_vftable) {}

template ProcessQueuePolicyBase<ReferenceQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor

// @f4 0x140d282b0
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor {
// src: PC_PDB_2019 0x140d282b0

extern "C" const void* const ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x14400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct TempEffectQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable) {}

template ProcessQueuePolicyBase<TempEffectQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor

// @f4 0x140d28320
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor

// @f4 0x140d28360
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor

// @f4 0x140d283e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter

// @f4 0x140d28420
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_2 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_2(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_2

// @f4 0x140d28460
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_3 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_3(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_3

// @f4 0x140d284a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_4 {
struct CounterBlock
{
    uint32_t count;
    uint32_t slots[31];
};

struct CounterTable
{
    uint32_t values[256];
    CounterBlock pending;
    CounterBlock available;
    CounterBlock completed;
    CounterBlock recycled;

    CounterTable* BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_4();
};

CounterTable* CounterTable::BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_4()
{
    memset(values, 0, sizeof(values));
    pending.count = 0;
    completed.count = 0;
    available.count = 0;
    recycled.count = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_DeferredDeleter_4

// @f4 0x140d284e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor

// @f4 0x140d28520
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor

// @f4 0x140d28560
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor

// @f4 0x140d285a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor

// @f4 0x140d285e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor

// @f4 0x140d28620
namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(void* self);

struct _140d28620_Base {
    _140d28620_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(this); }
    uint8_t pad[0x580];
};

struct _140d28620_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28620_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28620_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28620_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28620_Cls : public _140d28620_Base {
public:
    // src: reasoned name
    _140d28620_Cls();
private:
    _140d28620_Lock lock_;
    _140d28620_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28620_Cls::_140d28620_Cls() : _140d28620_Base(), lock_(), sub_() {}
}   // namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_ctor

// @f4 0x140d28670
namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(void* self);

struct _140d28670_Base {
    _140d28670_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(this); }
    uint8_t pad[0xd00];
};

struct _140d28670_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28670_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28670_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28670_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28670_Cls : public _140d28670_Base {
public:
    // src: reasoned name
    _140d28670_Cls();
private:
    _140d28670_Lock lock_;
    _140d28670_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28670_Cls::_140d28670_Cls() : _140d28670_Base(), lock_(), sub_() {}
}   // namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_ctor

// @f4 0x140d286c0
namespace ns_QueueWithOverflow_TESBoundObject_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(void* self);

struct _140d286c0_Base {
    _140d286c0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter(this); }
    uint8_t pad[0xe00];
};

struct _140d286c0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d286c0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d286c0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d286c0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d286c0_Cls : public _140d286c0_Base {
public:
    // src: reasoned name
    _140d286c0_Cls();
private:
    _140d286c0_Lock lock_;
    _140d286c0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d286c0_Cls::_140d286c0_Cls() : _140d286c0_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_ctor

// @f4 0x140d28710
namespace ns_QueueWithOverflow_MuzzleFlash_32_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2(void* self);

struct _140d28710_Base {
    _140d28710_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_2(this); }
    uint8_t pad[0x900];
};

struct _140d28710_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28710_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28710_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28710_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28710_Cls : public _140d28710_Base {
public:
    // src: reasoned name
    _140d28710_Cls();
private:
    _140d28710_Lock lock_;
    _140d28710_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28710_Cls::_140d28710_Cls() : _140d28710_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_ctor

// @f4 0x140d28760
namespace ns_QueueWithOverflow_MovieResource_4_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(void* self);

struct _140d28760_Base {
    _140d28760_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_3(this); }
    uint8_t pad[0x580];
};

struct _140d28760_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28760_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28760_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28760_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28760_Cls : public _140d28760_Base {
public:
    // src: reasoned name
    _140d28760_Cls();
private:
    _140d28760_Lock lock_;
    _140d28760_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28760_Cls::_140d28760_Cls() : _140d28760_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_MovieResource_4_ctor

// @f4 0x140d287b0
namespace ns_QueueWithOverflow_ctor_DeferredDeleter {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(void* self);

struct _140d287b0_Base {
    _140d287b0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_5(this); }
    uint8_t pad[0xd00];
};

struct _140d287b0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d287b0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d287b0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d287b0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d287b0_Cls : public _140d287b0_Base {
public:
    // src: reasoned name
    _140d287b0_Cls();
private:
    _140d287b0_Lock lock_;
    _140d287b0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d287b0_Cls::_140d287b0_Cls() : _140d287b0_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_DeferredDeleter

// @f4 0x140d28800
namespace ns_QueueWithOverflow_ctor_DeferredDeleter_2 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(void* self);

struct _140d28800_Base {
    _140d28800_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_4(this); }
    uint8_t pad[0x12400];
};

struct _140d28800_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28800_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28800_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28800_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28800_Cls : public _140d28800_Base {
public:
    // src: reasoned name
    _140d28800_Cls();
private:
    _140d28800_Lock lock_;
    _140d28800_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28800_Cls::_140d28800_Cls() : _140d28800_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_DeferredDeleter_2

// @f4 0x140d28850
namespace ns_QueueWithOverflow_ctor_DeferredDeleter_3 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(void* self);

struct _140d28850_Base {
    _140d28850_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_6(this); }
    uint8_t pad[0xe00];
};

struct _140d28850_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28850_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28850_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28850_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28850_Cls : public _140d28850_Base {
public:
    // src: reasoned name
    _140d28850_Cls();
private:
    _140d28850_Lock lock_;
    _140d28850_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28850_Cls::_140d28850_Cls() : _140d28850_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_DeferredDeleter_3

// @f4 0x140d288a0
namespace ns_QueueWithOverflow_ctor_DeferredDeleter_4 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(void* self);

struct _140d288a0_Base {
    _140d288a0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_7(this); }
    uint8_t pad[0xe00];
};

struct _140d288a0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288a0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288a0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288a0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288a0_Cls : public _140d288a0_Base {
public:
    // src: reasoned name
    _140d288a0_Cls();
private:
    _140d288a0_Lock lock_;
    _140d288a0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288a0_Cls::_140d288a0_Cls() : _140d288a0_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_DeferredDeleter_4

// @f4 0x140d288f0
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(void* self);

struct _140d288f0_Base {
    _140d288f0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_8(this); }
    uint8_t pad[0xe00];
};

struct _140d288f0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288f0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288f0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288f0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288f0_Cls : public _140d288f0_Base {
public:
    // src: reasoned name
    _140d288f0_Cls();
private:
    _140d288f0_Lock lock_;
    _140d288f0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288f0_Cls::_140d288f0_Cls() : _140d288f0_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ctor

// @f4 0x140d28940
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10(void* self);

struct _140d28940_Base {
    _140d28940_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_10(this); }
    uint8_t pad[0x680];
};

struct _140d28940_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28940_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28940_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28940_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28940_Cls : public _140d28940_Base {
public:
    // src: reasoned name
    _140d28940_Cls();
private:
    _140d28940_Lock lock_;
    _140d28940_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28940_Cls::_140d28940_Cls() : _140d28940_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ctor

// @f4 0x140d28990
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(void* self);

struct _140d28990_Base {
    _140d28990_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_9(this); }
    uint8_t pad[0x14400];
};

struct _140d28990_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28990_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28990_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28990_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28990_Cls : public _140d28990_Base {
public:
    // src: reasoned name
    _140d28990_Cls();
private:
    _140d28990_Lock lock_;
    _140d28990_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28990_Cls::_140d28990_Cls() : _140d28990_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ctor

// @f4 0x140d289e0
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(void* self);

struct _140d289e0_Base {
    _140d289e0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_11(this); }
    uint8_t pad[0xe00];
};

struct _140d289e0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d289e0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d289e0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d289e0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d289e0_Cls : public _140d289e0_Base {
public:
    // src: reasoned name
    _140d289e0_Cls();
private:
    _140d289e0_Lock lock_;
    _140d289e0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d289e0_Cls::_140d289e0_Cls() : _140d289e0_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ctor

// @f4 0x140d28a30
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12(void* self);

struct _140d28a30_Base {
    _140d28a30_Base() { BSTLocklessQueue_ObjQueueBase_ctor_DeferredDeleter_12(this); }
    uint8_t pad[0xe00];
};

struct _140d28a30_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28a30_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28a30_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28a30_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28a30_Cls : public _140d28a30_Base {
public:
    // src: reasoned name
    _140d28a30_Cls();
private:
    _140d28a30_Lock lock_;
    _140d28a30_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28a30_Cls::_140d28a30_Cls() : _140d28a30_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ctor

// @f4 0x140d28a80
namespace ns_ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(ConstructedObject* object);

extern const char ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor(ConstructedObject* object)
{
    ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(object);
    object->vtable = &ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;
    return object;
}
}   // namespace ns_ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor

// @f4 0x140d28ab0
namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const TempEffectProcessPolicy_TempEffectQueuePolicy_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* TempEffectProcessPolicy_TempEffectQueuePolicy_ctor();
};
// Base class constructor.
void ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::TempEffectProcessPolicy_TempEffectQueuePolicy_ctor()
{
    ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor(this);
    vftable = TempEffectProcessPolicy_TempEffectQueuePolicy_vftable;
    return this;
}
}   // namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_ctor

// @f4 0x140d28ae0
namespace ns_DDQueueCollection_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

extern const void* const BSTEventSink_PositionPlayerEvent_vftable[];
extern const void* const IDDQueueCollection_vftable[];
extern const void* const DDQueueCollection_vftable[];
extern const void* const DDQueueCollection_vftable_2[];

template <class Item, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: RTTI
    Allocator allocator;
    BSTArrayBase elements;

    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct PositionPlayerEvent;  // src: RTTI

template <class Event>
struct BSTEventSink {  // src: RTTI
    const void* const* eventSinkVtable;
};

template <class Event>
struct BSTEventSource {  // src: RTTI
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    void InitializeLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        static_cast<void>(lock);
    }
};

class IDDQueueCollection;  // src: RTTI
class IGCQueue;  // src: PC_PDB_2019
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

template <class T>
struct BSTSingletonExplicit {  // src: RTTI
    void Publish() { BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = static_cast<T*>(this); }
};

struct DDQueueInterface {  // src: reasoned name for the interface dispatch pointer
    const void* const* queueCollectionVtable;
};

class IDDQueueCollection : public DDQueueInterface, public BSTSingletonExplicit<IDDQueueCollection> {
public:
    BSTArray<IGCQueue*> queues;

    void Initialize() {
        Publish();
        queueCollectionVtable = IDDQueueCollection_vftable;
        queues.Initialize();
    }
};

namespace {
class DDQueueCollection;
}
extern DDQueueCollection* BSTSingletonSDMBase_pinstanceS_272;

template <class T>
struct BSTSingletonSDM {  // src: RTTI
    void Publish() { BSTSingletonSDMBase_pinstanceS_272 = static_cast<T*>(this); }

    bool ownsStorage;  // src: reasoned name for singleton storage state
};

namespace DeferredDeleter {
class QueueStatusEvent;  // src: RTTI
}

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>,
                          public IDDQueueCollection,
                          public BSTSingletonSDM<DDQueueCollection> {
public:
    DDQueueCollection();

private:
    BSTEventSource<DeferredDeleter::QueueStatusEvent> statusEvents;
    bool enabled;  // src: reasoned name for the initial enabled state
};

// src: PC_PDB_2019 0x140d28ae0
DDQueueCollection::DDQueueCollection()
{
    BSTSingletonSDM<DDQueueCollection>::Publish();
    eventSinkVtable = BSTEventSink_PositionPlayerEvent_vftable;

    statusEvents.InitializeLock();
    statusEvents.sinks.Initialize();
    statusEvents.pendingRegisters.Initialize();
    statusEvents.pendingUnregisters.Initialize();
    statusEvents.notifying = false;

    IDDQueueCollection::Initialize();

    eventSinkVtable = DDQueueCollection_vftable;
    queueCollectionVtable = DDQueueCollection_vftable_2;
    enabled = true;
}
}  // namespace
}   // namespace ns_DDQueueCollection_ctor

// @f4 0x140d28bd0
namespace ns_IDDQueueCollection_ctor {
extern "C" void* IDDQueueCollection_vftable;
extern "C" void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

struct IDDQueueCollection {
    void* vtable;
    uint8_t unk08[0x10];
};

extern "C" IDDQueueCollection* IDDQueueCollection_ctor(IDDQueueCollection* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    if (rbx != nullptr) {
        BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = rbx - 8;
    } else {
        BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = nullptr;
    }
    self->vtable = &IDDQueueCollection_vftable;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    return self;
}
}   // namespace ns_IDDQueueCollection_ctor

// @f4 0x140d28d90
namespace ns_DeferredDeleter_QueueStatusEvent_ctor {
void BSFixedString_ctor_BSFixedString(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* DeferredDeleter_QueueStatusEvent_ctor(char* arg0, void* arg1, uint32_t arg2, uint32_t arg3)
{
    BSFixedString_ctor_BSFixedString(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = arg3;
    return arg0;
}
}   // namespace ns_DeferredDeleter_QueueStatusEvent_ctor

// @f4 0x140d28dd0
namespace ns_BSTArray_dtor_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_DeferredDeleter();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::BSTArray_dtor_DeferredDeleter()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_DeferredDeleter

// @f4 0x140d28e10
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor {
struct IGCQueue;  // IGCQueue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IGCQueuePtrArray::BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor

// @f4 0x140d28e90
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor

// @f4 0x140d28f30
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct BlockQueue_140d28f30 {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d28f30::BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29030
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct BlockQueue_140d29030 {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29030::BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29130
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0, f1;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct BlockQueue_140d29130 {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29130::BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29230
namespace ns_BSTObjectArena_dtor_DeferredDeleter {
struct QueuePage {
    uint32_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy POD paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_DeferredDeleter

// @f4 0x140d29330
namespace ns_BSTObjectArena_dtor_DeferredDeleter_2 {
struct RefObj {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_DeferredDeleter_2

// @f4 0x140d29450
namespace ns_BSTObjectArena_dtor_DeferredDeleter_3 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140d29450
template <>
BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_DeferredDeleter_3

// @f4 0x140d295a0
namespace ns_BSTObjectArena_dtor_DeferredDeleter_4 {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_DeferredDeleter_4

// @f4 0x140d296b0
namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d297c0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d298d0
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor {
struct RefObj {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29c10
namespace ns_CleanupQueue_dtor_DeferredDeleter {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_4[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_276[];

__int64 BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor(__int64);
unsigned char QueueWithOverflow_NiPointer_NiAVObject_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_DeferredDeleter(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)CleanupQueue_vftable_4;

    do {
        item = (Ref*)zero;
        popped = QueueWithOverflow_NiPointer_NiAVObject_64_Pop(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_276 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_DeferredDeleter

// @f4 0x140d29e70
namespace ns_CleanupQueue_dtor_DeferredDeleter_4 {
extern const unsigned char IGCQueue_vftable[];
extern const unsigned char CleanupQueue_vftable_5[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_277;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(void* cbuffer, void* block, int flags);
void BSTObjectArena_dtor_DeferredDeleter_2(void* arena);
void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2(void* queue);
bool QueueWithOverflow_Pop_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* queue, void* out);
void IDDQueueCollection_UnregisterQueue(void* collection, void* queue);
void BipedAnim_dtor(void* biped);

// BipedAnim instance drained from the queue; first field is the intrusive ref count.
struct RefCountedBiped
{
    volatile long m_refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>: the item the queue hands out.
struct BipedAnimPtr
{
    RefCountedBiped* m_pPointer;
};

// Item queue of the cleanup queue: lockless item queue plus its overflow arena.
struct QueueWithOverflow
{
    char m_ItemQueue[0xE08];   // 0x080 BSTLocklessQueue::ObjQueueBase
    char m_OverflowA[0xF8];    // 0xE88 BSTObjectArena

    ~QueueWithOverflow()
    {
        BSTObjectArena_dtor_DeferredDeleter_2(m_OverflowA);
        BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2(m_ItemQueue);
    }
};

struct BipedAnimQueueBlock
{
    const void* m_vfptr;       // 0x000 IGCQueue vtable slot
    char m_pad08[0x78];        // 0x008
    QueueWithOverflow m_ItemQueue; // 0x080 (3968 bytes total)
};

// src: PC_PDB_2019 0x140d29e70 CleanupQueue<BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue
void CleanupQueue_dtor_DeferredDeleter_4(BipedAnimQueueBlock* a_queue)
{
    a_queue->m_vfptr = CleanupQueue_vftable_5;

    BipedAnimPtr item;
    bool popped;
    do
    {
        item.m_pPointer = nullptr;
        popped = QueueWithOverflow_Pop_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&a_queue->m_ItemQueue, &item);
        if (item.m_pPointer != nullptr && _InterlockedDecrement(&item.m_pPointer->m_refCount) == 0)
        {
            RefCountedBiped* biped = item.m_pPointer;
            BipedAnim_dtor(biped);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, biped, 0);
        }
    } while (popped);

    void* collection = (void*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (collection != nullptr)
        IDDQueueCollection_UnregisterQueue(collection, a_queue);

    a_queue->m_ItemQueue.~QueueWithOverflow();

    BSTSingletonSDMBase_pinstanceS_277 = 0;
    a_queue->m_vfptr = IGCQueue_vftable;
}
}   // namespace ns_CleanupQueue_dtor_DeferredDeleter_4

// @f4 0x140d29f50
namespace ns_CleanupQueue_dtor_DeferredDeleter_5 {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_7[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_280[];

__int64 BSTObjectArena_dtor_DeferredDeleter_3(__int64);
unsigned char QueueWithOverflow_NiPointer_BSCloneReserver_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_DeferredDeleter_5(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)CleanupQueue_vftable_7;

    do {
        item = (Ref*)zero;
        popped = QueueWithOverflow_NiPointer_BSCloneReserver_64_Pop(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_dtor_DeferredDeleter_3(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_280 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_DeferredDeleter_5

// @f4 0x140d2a230
namespace ns_CleanupQueue_dtor_DeferredDeleter_8 {
struct RefCounted {
    virtual void DeleteThis(int);
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_6[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_279[];

__int64 BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(__int64) throw();
unsigned char QueueWithOverflow_NiPointer_QueuedFile_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_DeferredDeleter_8(__int64 a0)
{
    __int64 zero;
    union {
    RefCounted* item;
    unsigned char pad_1[4]; };
    long refs;

    RefCounted** p;
    int i;


    zero = 0;
    *(__int64*)(((char*)a0)) = (__int64)CleanupQueue_vftable_6;

    unsigned char popped;

    do {
        item = (RefCounted*)zero;
        popped = QueueWithOverflow_NiPointer_QueuedFile_64_Pop(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(a0 + 0xe88);

    p = (RefCounted**)((char*)a0 + 0x280);
    i = 63;
    do {
        RefCounted* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_279 = zero;
    *(__int64*)((char*)a0) = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_DeferredDeleter_8

// @f4 0x140d2a620
namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_DeferredDeleter {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjMultiProdCons_dtor_DeferredDeleter(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_DeferredDeleter

// @f4 0x140d2a680
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor releases them last to first.
struct PointerArray64
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor();
};

void PointerArray64::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor

// @f4 0x140d2a6d0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor releases them last to first.
struct PointerArray16
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor();
};

void PointerArray16::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor

// @f4 0x140d2a720
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor releases them last to first.
struct PointerArray2048
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor();
};

void PointerArray2048::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor

// @f4 0x140d2a770
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor releases them last to first.
struct PointerArray64B
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor();
};

void PointerArray64B::BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor

// @f4 0x140d2a7c0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor releases them last to first.
struct CountAt30PointerArray64
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor();
};

void CountAt30PointerArray64::BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor

// @f4 0x140d2a810
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter

// @f4 0x140d2a860
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2 {
extern "C" {
void BipedAnim_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2(void** arr)
{
    void** cur = arr + 0x40;
    for (int32_t i = 0x3f; i >= 0; --i) {
        --cur;
        long* p = static_cast<long*>(*cur);
        if (p && _InterlockedDecrement(p) == 0) {
            BipedAnim_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
        }
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2

// @f4 0x140d2a8e0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_3 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_3 releases them last to first.
struct PointerArray64C
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_3();
};

void PointerArray64C::BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_3()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_3

// @f4 0x140d2a930
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_4 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_4 releases them last to first.
struct PointerArray2048B
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_4();
};

void PointerArray2048B::BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_4()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_4

// @f4 0x140d2a980
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_5 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_5 releases them last to first.
struct PointerArray16B
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_5();
};

void PointerArray16B::BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_5()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_5

// @f4 0x140d2a9d0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_6 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_6 releases them last to first.
struct PointerArray64D
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_6();
};

void PointerArray64D::BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_6()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_6

// @f4 0x140d2aa20
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_7 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_7 releases them last to first.
struct CountAt30PointerArray64B
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_7();
};

void CountAt30PointerArray64B::BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_7()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_7

// @f4 0x140d2aa90
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor {
struct RefCounted
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct SubObject
{
    uint64_t unk00;
};

struct EffectQueue
{
    void* vtable;
    uint8_t unk08Data[0x78];
    RefCounted* entries[2048];
    uint8_t unk4080[0x10408];
    SubObject subObject;
};

extern uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;

extern "C" void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* object);

void ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor(EffectQueue* queue)
{
    queue->vtable = &ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(&queue->subObject);

    RefCounted** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor

// @f4 0x140d2ab60
namespace ns_QueueWithOverflow_dtor_DeferredDeleter {
// src: PDB 1.10.155
void BSTObjectArena_dtor_DeferredDeleter(void* object);

// src: PDB 1.10.155
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow
void QueueWithOverflow_dtor_DeferredDeleter(void* self) {
    char* base = (char*)self;
    BSTObjectArena_dtor_DeferredDeleter(base + 0xe08);

    void** item = (void**)(base + 0x200);
    for (int i = 63; i >= 0; --i) {
        --item;
        void* ptr = *item;
        if (ptr != 0) {
            long* refCount = (long*)ptr + 2;
            if (_InterlockedDecrement(refCount) == 0) {
                (*(void (__fastcall***)(void*, __int64))ptr)[0](ptr, 1);
            }
        }
    }
}
}   // namespace ns_QueueWithOverflow_dtor_DeferredDeleter

// @f4 0x140d2abc0
namespace ns_QueueWithOverflow_dtor_DeferredDeleter_2 {
// QueueWithOverflow_dtor_DeferredDeleter_2: runs BSTObjectArena_dtor_DeferredDeleter_2 on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2 on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_DeferredDeleter_2();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2();
    void QueueWithOverflow_dtor_DeferredDeleter_2();
};

void Object::QueueWithOverflow_dtor_DeferredDeleter_2()
{
    part.BSTObjectArena_dtor_DeferredDeleter_2();
    BSTLocklessQueue_ObjQueueBase_dtor_DeferredDeleter_2();
}
}   // namespace ns_QueueWithOverflow_dtor_DeferredDeleter_2

// @f4 0x140d2ac50
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_dtor {
// A reference-counted object: virtual table at +0x00, atomic count at +0x08,
// second virtual slot releases the object.  src: reasoned name (layout shared
// with the engine's other counted objects and the virtual-call ABI).
struct RefCounted {
    virtual void Retain();
    virtual void Release();
    volatile long refCount;
};

void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* subObject);

// Owner of sixteen reference-counted slots at +0x00; its nested container at
// +0x688 is cleared before the slots are released.  src: reasoned name.
struct Owner {
    RefCounted* slots[16];

    void releaseAll();
};

void Owner::releaseAll()
{
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(reinterpret_cast<uint8_t*>(this) + 0x688);
    RefCounted** end = slots + 16;
    for (int i = 15; i >= 0; --i)
    {
        RefCounted* obj = *--end;
        if (obj)
        {
            long remaining = _InterlockedDecrement(&obj->refCount);
            if (remaining == 0)
                obj->Release();
        }
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_dtor

// @f4 0x140d2ad60
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject {
public:
    virtual ~RefObject();
    char pad[0x30 - 8];
    long refCount;      // 0x30
};

struct Holder {
    RefObject* items[64];     // 0x000
    char pad[0xe08 - 0x200];
    char tail[8];                       // 0xe08
};

void BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(void* tail) throw();

void QueueWithOverflow_NiPointer_QueuedFile_64_dtor(Holder* self)
{
    BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(self->tail);
    RefObject** p = self->items + 64;
    for (int i = 63; i >= 0; --i) {
        --p;
        RefObject* obj = *p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_dtor

// @f4 0x140d2ade0
namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_dtor {
struct RefCounted
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct SubObject
{
    uint64_t unk00;
};

struct EffectQueue
{
    void* vtable;
    uint8_t unk08Data[0x78];
    RefCounted* entries[2048];
    uint8_t unk4080[0x10408];
    SubObject subObject;
};

extern uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;

extern "C" void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* object);

void TempEffectProcessPolicy_TempEffectQueuePolicy_dtor(EffectQueue* queue)
{
    queue->vtable = &ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(&queue->subObject);

    RefCounted** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_dtor

// @f4 0x140d2aed0
namespace ns_IDDQueueCollection_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class IGCQueue;

class QueueArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void Clear() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    ~QueueArray() throw() { Clear(); }
};

class IDDQueueCollection;
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;   // IDDQueueCollection::pInstance

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit() throw() { BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = 0; }
};

// src: RTTI
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection() throw();

    QueueArray QueuesToPumpA;
};

// src: PC_PDB_2019 0x140d2aed0
IDDQueueCollection::~IDDQueueCollection() throw()
{
    QueuesToPumpA.Clear();
}
}   // namespace ns_IDDQueueCollection_dtor

// @f4 0x140d2af90
namespace ns_NiPointer_BSCloneReserver_operator_assign_NiPointer_BSCloneReserver {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSCloneReserver_operator_assign_NiPointer_BSCloneReserver(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSCloneReserver_operator_assign_NiPointer_BSCloneReserver

// @f4 0x140d2afd0
namespace ns_NiPointer_QueuedFile_operator_assign_NiPointer_QueuedFile {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_QueuedFile_operator_assign_NiPointer_QueuedFile(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedFile_operator_assign_NiPointer_QueuedFile

// @f4 0x140d2d0a0
namespace ns_FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem {
void TESDataHandler_ReleaseForm(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_17;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem(char* arg0, char* arg1)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_17;
    char* value2 = *reinterpret_cast<char**>(arg1);
    TESDataHandler_ReleaseForm(value1, value2);
    char* value4 = *reinterpret_cast<char**>(arg1);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    return true;
}
}   // namespace ns_FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem

// @f4 0x140d2d0e0
namespace ns_MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem {
// src: reasoned name (a rate-limited update check)

extern "C" unsigned int Main_iFrameCounter;

extern "C" void Movie_HandleDelete(void* object);

// What the check looks at: the object to update and the tick it was last touched.
struct TimedUpdate {
    void* object;
    unsigned int lastTick;
};

// Runs the update when at least two ticks have passed since the object was last touched.
bool MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem(void* self, TimedUpdate* update)
{
    if (Main_iFrameCounter - update->lastTick >= 2) {
        Movie_HandleDelete(update->object);
        return true;
    }
    return false;
}
}   // namespace ns_MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem

// @f4 0x140d2d110
namespace ns_PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void MuzzleFlash_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        MuzzleFlash_dtor(value1);
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
    }
    return true;
}
}   // namespace ns_PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem

// @f4 0x140d2d340
namespace ns_CleanupQueue_CleanupNow_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
extern __declspec(thread) uint32_t etMemContextS_2;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class Shared_BipedAnim_dtor
{
public:
	~Shared_BipedAnim_dtor() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

struct Scope {
	uint32_t saved;
	Scope() throw() : saved(etMemContextS_2) { etMemContextS_2 = 0x56; }
	~Scope() throw() { etMemContextS_2 = saved; }
};

struct Handle
{
	Handle(const Handle& o) throw() : p(o.p)
	{
		if (p)
			_InterlockedIncrement(&p->refCount);
	}
	~Handle() throw()
	{
		Shared_BipedAnim_dtor* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	Shared_BipedAnim_dtor* p;
};

void CleanupQueue_CleanupNow_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* unused, Handle* src)
{
	Scope scope;
	Shared_BipedAnim_dtor* p = src->p;
	if (p)
	{
		_InterlockedIncrement(&p->refCount);
		if (_InterlockedDecrement(&p->refCount) == 0)
			delete p;
	}
}
}   // namespace ns_CleanupQueue_CleanupNow_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d2d430
namespace ns_CleanupQueue_CleanupNow_MovieResource {
extern __declspec(thread) int32_t etMemContextS_2;
extern uint32_t Main_iFrameCounter;

struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET* pTextureSet;
    uint32_t uiQueueFrame;
    uint32_t pad0c;
};

class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* apTextureSet);
};

template <typename T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& arItem);
};

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = aContext;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

struct CleanupQueue
{
    uint64_t unk00[16];
    QueueWithOverflow<MovieResource, 4> ItemQueue;

    void CleanupQueue_CleanupNow_MovieResource(const MovieResource& aItem);
};

void CleanupQueue::CleanupQueue_CleanupNow_MovieResource(const MovieResource& aItem)
{
    AllocContext allocContext;
    allocContext.Enter(0x46);

    MovieResource aprocessedItem = aItem;
    if (Main_iFrameCounter - aprocessedItem.uiQueueFrame >= 2)
    {
        Movie::HandleDelete(aprocessedItem.pTextureSet);
    }
    else
    {
        ItemQueue.Push(aprocessedItem);
    }

    allocContext.Leave();
}
}   // namespace ns_CleanupQueue_CleanupNow_MovieResource

// @f4 0x140d2d4b0
namespace ns_CleanupQueue_CleanupNow_MuzzleFlash {
extern __declspec(thread) uint32_t etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class MuzzleFlash
{
public:
    ~MuzzleFlash();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    bool bEnabled;            // 0x00
    bool bMPSEnabled;         // 0x01
    bool bUpdateLight;        // 0x02
    float fEnableTimer;       // 0x04
    float fDurationTimer;     // 0x08
    void* spAVObject;         // 0x10
    void* spFireNode;         // 0x18
    void* spLight;            // 0x20
    void* pProjectile;        // 0x28
    void* pWeaponSource;      // 0x30
    uint32_t hParentReference;   // 0x38
};

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

class MuzzleFlashCleanupQueue
{
public:
    void CleanupQueue_CleanupNow_MuzzleFlash(const MuzzleFlash* const& aItem);
};

// Deletes a queued muzzle flash right away, under the muzzle-flash memory context.
// src: PC_PDB_2019 0x140d2d4b0 (CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, ...>::CleanupNow)
void MuzzleFlashCleanupQueue::CleanupQueue_CleanupNow_MuzzleFlash(const MuzzleFlash* const& aItem)
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x56;
    delete aItem;
    etMemContextS_2 = saved.value;
}
}   // namespace ns_CleanupQueue_CleanupNow_MuzzleFlash

// @f4 0x140d2d6a0
namespace ns_BSTArray_Clear_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DeferredDeleter

// @f4 0x140d2d6d0
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_Clear {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IGCQueuePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_Clear

// @f4 0x140d2d700
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Clear {
struct QueuePage {
    uint64_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2d830
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Clear {
struct QueuePage {
    uint64_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2d960
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Clear {
// src: reasoned - releases a raw block of memory to the shared memory pool.
void BSTObjectArenaHeapAlloc_Deallocate(void* apOwner, void* apBlock);

// A block holds 0x1000 bytes of fixed-size entries; the entry just past the
// payload links to the first entry of the next block.  // src: reasoned
struct EntryBlock16
{
    unsigned char data[0x1000];
    EntryBlock16* pNextEntry;   // +0x1000
};

// A chain of entry blocks handed out front to back.  // src: reasoned
struct EntryStore16
{
    EntryBlock16* pBlock;       // 0x00 block that holds the front entry
    void* pSelf;                // 0x08
    EntryBlock16* pLastBlock;   // 0x10 last block of the chain
    EntryBlock16* pFreeBlock;   // 0x18 blocks kept for reuse
    void* pReserved;            // 0x20
    unsigned char* pCursor;     // 0x28 next entry to release
    int numEntries;             // 0x30 entries still held in the front block

    void Release(bool a_releaseBlocks);
};

// Drops the front entries of the chain and then releases every block of the
// chain, recycling the blocks when a_releaseBlocks is false.
void EntryStore16::Release(bool a_releaseBlocks)
{
    while (this->numEntries != 0)
    {
        EntryBlock16* block = this->pBlock;
        this->pCursor += 0x10;
        unsigned char* end = block->data + 0x1000;
        if (this->pCursor >= end)
        {
            EntryBlock16* next = block->pNextEntry;
            if (block == this->pLastBlock)
            {
                this->pReserved = 0;
                this->pCursor = 0;
                this->pSelf = this;
                this->pLastBlock = 0;
            }
            else
            {
                this->pCursor = (unsigned char*)next;
            }
            if (a_releaseBlocks)
                BSTObjectArenaHeapAlloc_Deallocate(this, block);
            else
            {
                *(EntryBlock16**)end = this->pFreeBlock;
                this->pFreeBlock = this->pBlock;
            }
            this->pBlock = next;
        }
        --this->numEntries;
    }

    while (this->pBlock != 0)
    {
        EntryBlock16* next = this->pBlock->pNextEntry;
        if (this->pBlock == this->pLastBlock)
        {
            this->pReserved = 0;
            this->pCursor = 0;
            this->pSelf = this;
            this->pLastBlock = 0;
        }
        else
        {
            this->pCursor = (unsigned char*)next;
        }
        if (a_releaseBlocks)
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pBlock);
        else
        {
            this->pBlock->pNextEntry = this->pFreeBlock;
            this->pFreeBlock = this->pBlock;
        }
        this->pBlock = next;
    }

    this->pLastBlock = 0;
    this->pReserved = 0;
    this->pCursor = 0;
    this->pSelf = this;

    if (a_releaseBlocks && this->pFreeBlock != 0)
    {
        do
        {
            EntryBlock16* next = this->pFreeBlock->pNextEntry;
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pFreeBlock);
            this->pFreeBlock = next;
        } while (this->pFreeBlock != 0);
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2da90
namespace ns_BSTObjectArena_Clear_DeferredDeleter {
struct QueuePage {
    uint32_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_DeferredDeleter

// @f4 0x140d2dbc0
namespace ns_BSTObjectArena_Clear_DeferredDeleter_2 {
struct RefObj {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_DeferredDeleter_2

// @f4 0x140d2dd10
namespace ns_BSTObjectArena_Clear_DeferredDeleter_3 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140d2dd10
template <>
void BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_DeferredDeleter_3

// @f4 0x140d2dea0
namespace ns_BSTObjectArena_Clear_DeferredDeleter_4 {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_DeferredDeleter_4

// @f4 0x140d2dff0
namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Clear {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e140
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Clear {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e290
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Clear {
struct RefObj {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e3e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear

// @f4 0x140d2e420
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear {
// Storage of a lock-free producer/consumer queue: 64 slots followed by the
// cursors, each cursor on its own 128-byte line. // src: PDB 1.10.155
struct PtrMultiProdConsMuzzleFlash
{
    const void* slots[64];          // 0x000
    unsigned int uiQueueStart;      // 0x200
    unsigned int padStart[31];
    unsigned int uiQueueFetched;    // 0x280
    unsigned int padFetched[31];
    unsigned int uiQueueEnd;        // 0x300
    unsigned int padEnd[31];
    unsigned int uiQueueAlloced;    // 0x380
};

void memset_2(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *, 64, 0>::Clear
// src: PDB 1.10.155
void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear(PtrMultiProdConsMuzzleFlash* apQueue)
{
    memset_2(reinterpret_cast<__int64>(apQueue), 0, sizeof(apQueue->slots));
    apQueue->uiQueueStart = 0;
    apQueue->uiQueueEnd = 0;
    apQueue->uiQueueFetched = 0;
    apQueue->uiQueueAlloced = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear

// @f4 0x140d2e4a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter {
// BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter

// @f4 0x140d2e4e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_2 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_2(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_2

// @f4 0x140d2e520
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_3 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_3(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_3

// @f4 0x140d2e560
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_4 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_4(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_DeferredDeleter_4

// @f4 0x140d2e5a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear

// @f4 0x140d2e5e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear

// @f4 0x140d2e620
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear();

    uint64_t       table[0x20];  // 0
    Bucket buckets[4];    // 100
};

void Object::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear

// @f4 0x140d2e660
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear

// @f4 0x140d2e6a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear

// @f4 0x140d2e6e0
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e770
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e800
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item {
    char data[16];
};

struct Page {
    Item items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page* cur = q->head;
    Item* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e890
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter {
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront  // src: PDB 1.10.155

extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* apArena, void* apPage);  // BSTObjectArenaHeapAlloc::Deallocate

// Arena of 256 BSPointerHandle objects (4 bytes each) per page; the page links its next page after the buffer.
struct BSTObjectArena
{
    struct Page
    {
        char cBuffer[0x400];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

void BSTObjectArena_ClearFront_DeferredDeleter(BSTObjectArena* apArena, bool abFreeMemory)
{
    apArena->pCurrHeadPos += 4;
    BSTObjectArena::Page* pHead = apArena->pHead;
    if (apArena->pCurrHeadPos < (char*)&pHead->pNext)
    {
        --apArena->Size;
        return;
    }
    BSTObjectArena::Page* pNext = pHead->pNext;
    if (pHead == apArena->pCurr)
    {
        apArena->ppTail = (BSTObjectArena::Page**)apArena;
        apArena->pCurrAddPos = nullptr;
        apArena->pCurrHeadPos = nullptr;
        apArena->pCurr = nullptr;
    }
    else
    {
        apArena->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(apArena, pHead);
        --apArena->Size;
        apArena->pHead = pNext;
        return;
    }
    pHead->pNext = apArena->pAvail;
    BSTObjectArena::Page* oldHead = apArena->pHead;
    apArena->pHead = pNext;
    apArena->pAvail = oldHead;
    --apArena->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter

// @f4 0x140d2e920
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_2 {
extern "C" void BSTObjectArena_RemoveHeadPage_DeferredDeleter_2(void* self, uint8_t flag);

struct RefCounted {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted** cur;
    uint32_t count;
};

extern "C" void BSTObjectArena_ClearFront_DeferredDeleter_2(Cls* self, uint8_t flag)
{
    RefCounted* p = *self->cur;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->cur = self->cur + 1;
    if (self->cur >= reinterpret_cast<RefCounted**>(self->vtable) + 0x100) {
        BSTObjectArena_RemoveHeadPage_DeferredDeleter_2(self, flag);
    }
    --self->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_2

// @f4 0x140d2e980
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_3 {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSTObjectArena_RemoveHeadPage_DeferredDeleter_3(void* self, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x28];
    void** unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_DeferredDeleter_3(Cls* self, bool flag)
{
    RefCounted* rdi = static_cast<RefCounted*>(*self->unk28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BipedAnim_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* base = *reinterpret_cast<void**>(self);
    self->unk28 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 8);
    if (reinterpret_cast<uint8_t*>(self->unk28) >= reinterpret_cast<uint8_t*>(base) + 0x800) {
        BSTObjectArena_RemoveHeadPage_DeferredDeleter_3(self, flag);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_3

// @f4 0x140d2ea10
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_4 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10;

void BSTObjectArena_RemoveHeadPage_DeferredDeleter_4(PointerQueueEA10* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_DeferredDeleter_4 drops the front entry.
struct PointerQueueEA10
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_DeferredDeleter_4(bool a_arg);
};

void PointerQueueEA10::BSTObjectArena_ClearFront_DeferredDeleter_4(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_DeferredDeleter_4(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_4

// @f4 0x140d2ea70
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_5 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA70
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA70*  m_next;        // 800
};

struct PointerQueueEA70;

void BSTObjectArena_RemoveHeadPage_DeferredDeleter_5(PointerQueueEA70* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_DeferredDeleter_5 drops the front entry.
struct PointerQueueEA70
{
	PointerQueuePageEA70*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_DeferredDeleter_5(bool a_arg);
};

void PointerQueueEA70::BSTObjectArena_ClearFront_DeferredDeleter_5(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_DeferredDeleter_5(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_5

// @f4 0x140d2ead0
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_6 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEAD0
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEAD0*  m_next;        // 800
};

struct PointerQueueEAD0;

void BSTObjectArena_RemoveHeadPage_DeferredDeleter_6(PointerQueueEAD0* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_DeferredDeleter_6 drops the front entry.
struct PointerQueueEAD0
{
	PointerQueuePageEAD0*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_DeferredDeleter_6(bool a_arg);
};

void PointerQueueEAD0::BSTObjectArena_ClearFront_DeferredDeleter_6(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_DeferredDeleter_6(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_6

// @f4 0x140d2eb30
namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_7 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void BSTObjectArena_RemoveHeadPage_DeferredDeleter_7(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_DeferredDeleter_7 drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_DeferredDeleter_7(bool a_arg);
};

void PointerQueueEB30::BSTObjectArena_ClearFront_DeferredDeleter_7(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_DeferredDeleter_7(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_DeferredDeleter_7

// @f4 0x140d2eea0
namespace ns_CleanupQueue_GetName_DeferredDeleter {
// src: reasoned name

extern unsigned char string_811[];

void* CleanupQueue_GetName_DeferredDeleter()
{
    return string_811;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter

// @f4 0x140d2eeb0
namespace ns_CleanupQueue_GetName_DeferredDeleter_2 {
// src: reasoned name

extern unsigned char string_808[];

void* CleanupQueue_GetName_DeferredDeleter_2()
{
    return string_808;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_2

// @f4 0x140d2eec0
namespace ns_CleanupQueue_GetName_DeferredDeleter_3 {
// src: reasoned name

extern unsigned char string_809[];

void* CleanupQueue_GetName_DeferredDeleter_3()
{
    return string_809;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_3

// @f4 0x140d2eed0
namespace ns_CleanupQueue_GetName_DeferredDeleter_4 {
// src: reasoned name

extern unsigned char string_812[];

void* CleanupQueue_GetName_DeferredDeleter_4()
{
    return string_812;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_4

// @f4 0x140d2eee0
namespace ns_CleanupQueue_GetName_DeferredDeleter_5 {
// src: reasoned name

extern unsigned char string_815[];

void* CleanupQueue_GetName_DeferredDeleter_5()
{
    return string_815;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_5

// @f4 0x140d2eef0
namespace ns_CleanupQueue_GetName_DeferredDeleter_6 {
// src: reasoned name

extern unsigned char string_817[];

void* CleanupQueue_GetName_DeferredDeleter_6()
{
    return string_817;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_6

// @f4 0x140d2ef00
namespace ns_CleanupQueue_GetName_DeferredDeleter_7 {
// src: reasoned name

extern unsigned char string_816[];

void* CleanupQueue_GetName_DeferredDeleter_7()
{
    return string_816;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_7

// @f4 0x140d2ef10
namespace ns_CleanupQueue_GetName_DeferredDeleter_8 {
// src: reasoned name

extern unsigned char string_814[];

void* CleanupQueue_GetName_DeferredDeleter_8()
{
    return string_814;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_8

// @f4 0x140d2ef20
namespace ns_CleanupQueue_GetName_DeferredDeleter_9 {
// src: reasoned name

extern unsigned char string_810[];

void* CleanupQueue_GetName_DeferredDeleter_9()
{
    return string_810;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_9

// @f4 0x140d2ef30
namespace ns_CleanupQueue_GetName_DeferredDeleter_10 {
// src: reasoned name

extern unsigned char string_813[];

void* CleanupQueue_GetName_DeferredDeleter_10()
{
    return string_813;
}
}   // namespace ns_CleanupQueue_GetName_DeferredDeleter_10

// @f4 0x140d2ef40
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_GetNumElements {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_GetNumElements

// @f4 0x140d2ef60
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_GetNumElements {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At200And300(const int* fields) {
    const int to = fields[192];
    const int from = fields[128];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_GetNumElements

// @f4 0x140d2ef80
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_GetNumElements {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At80And180(const int* fields) {
    const int to = fields[96];
    const int from = fields[32];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_GetNumElements

// @f4 0x140d2efa0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter

// @f4 0x140d2efd0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_2 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_2

// @f4 0x140d2eff0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_3 {
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,
// BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements  // src: PDB 1.10.155
struct LocklessQueueState
{
    unsigned char pad0[0x400];
    unsigned int uiQueueStart; // 0x400 // src: PDB 1.10.155
    unsigned char pad1[0xFC];
    unsigned int uiQueueEnd;   // 0x500 // src: PDB 1.10.155
};

__int64 __fastcall BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter(LocklessQueueState* queue)
{
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { queue->uiQueueEnd, queue->uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    if (end >= start)
        return (unsigned int)(end - start);
    return (unsigned int)(end - start + 128);
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_3

// @f4 0x140d2f010
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_4 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_4

// @f4 0x140d2f030
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_5 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_5

// @f4 0x140d2f050
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_6 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_6

// @f4 0x140d2f080
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_7 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_7

// @f4 0x140d2f0a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_8 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_8

// @f4 0x140d2f0c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_9 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_DeferredDeleter_9

// @f4 0x140d2f0e0
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter

// @f4 0x140d2f100
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_2 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At300And400(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_2

// @f4 0x140d2f120
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_3 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_3

// @f4 0x140d2f140
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_4 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtA000AndA100(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_4

// @f4 0x140d2f170
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_5 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At500And600(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_5

// @f4 0x140d2f190
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_6 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_6

// @f4 0x140d2f1b0
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_7 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_7

// @f4 0x140d2f1d0
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_8 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_8

// @f4 0x140d2f1f0
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_9 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtC000AndC100(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_9

// @f4 0x140d2f220
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_10 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At180And280(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_10

// @f4 0x140d2f240
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_11 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_11

// @f4 0x140d2f260
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_12 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_DeferredDeleter_12

// @f4 0x140d2f280
namespace ns_CleanupQueue_HasItems_DeferredDeleter {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter

// @f4 0x140d2f2c0
namespace ns_CleanupQueue_HasItems_DeferredDeleter_2 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter_2() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter_2() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_2

// @f4 0x140d2f300
namespace ns_CleanupQueue_HasItems_DeferredDeleter_3 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter_3() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter_3() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_3

// @f4 0x140d2f340
namespace ns_CleanupQueue_HasItems_DeferredDeleter_4 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter_4() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter_4() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_4

// @f4 0x140d2f380
namespace ns_CleanupQueue_HasItems_DeferredDeleter_5 {
// Object compared here.  src: reasoned name
struct Obj {
    char pad000[0x680];
    int field680;       // +0x680
    char pad684[0xfc];
    int field780;       // +0x780
    char pad784[0x734];
    int fieldeb8;       // +0xeb8
};

// Reports whether the object's heading advanced or its flag is set.  src: reasoned name
bool CleanupQueue_HasItems_DeferredDeleter_5(Obj* self)
{
    int first = self->field780;
    int second = self->field680;

    int delta;
    if ((first & 0x7f) >= (second & 0x7f))
        delta = (first & 0x7f) - (second & 0x7f);
    else
        delta = (first & 0x7f) - (second & 0x7f) + 0x80;

    bool result = delta > 0;
    if (!result)
        result = self->fieldeb8 != 0;
    if (result)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_5

// @f4 0x140d2f3c0
namespace ns_CleanupQueue_HasItems_DeferredDeleter_6 {
// A 16-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x180];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x3b4];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter_6() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter_6() const
{
    int h = head;
    int t = tail;
    int n = ((h & 7) >= (t & 7) ? (h & 7) - (t & 7)
                                : (h & 7) - (t & 7) + 8);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_6

// @f4 0x140d2f400
namespace ns_CleanupQueue_HasItems_DeferredDeleter_7 {
// src: RTTI -- ?$CleanupQueue@UMuzzleFlashQueuePolicy@?A0x488c7b61@@VPointerCleanupPolicy@2@
// VDoNothingProcessPolicy@@VDoNothingPostCleanupPolicy, virtual function slot 3.
struct MuzzleFlashCleanupQueue {
    char prefix[0x380];
    uint32_t readIndex;      // 0x380
    char gapBetweenIndices[0x480 - 0x384];
    uint32_t writeIndex;     // 0x480
    char gapBeforePending[0x9b8 - 0x484];
    uint32_t pendingCount;   // 0x9b8

    bool HasPendingWork() const;
};

bool MuzzleFlashCleanupQueue::HasPendingWork() const
{
    int tail = static_cast<int>(writeIndex);
    int head = static_cast<int>(readIndex);
    int used = ((tail & 0x3f) >= (head & 0x3f))
        ? ((tail & 0x3f) - (head & 0x3f))
        : ((tail & 0x3f) - (head & 0x3f) + 0x40);
    bool any = used > 0;
    if (!any)
        any = pendingCount != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_7

// @f4 0x140d2f440
namespace ns_CleanupQueue_HasItems_DeferredDeleter_8 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_DeferredDeleter_7() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_DeferredDeleter_7() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_8

// @f4 0x140d2f480
namespace ns_CleanupQueue_HasItems_DeferredDeleter_9 {
namespace {

struct ReferenceQueuePolicy {};

template <class T, uint32_t Capacity>
class LocklessRingQueue {
public:
    int32_t GetCount() const {
        int32_t tail = static_cast<int32_t>(uiTail) & (Capacity - 1);
        int32_t head = static_cast<int32_t>(uiHead) & (Capacity - 1);
        if (tail >= head) {
            return tail - head;
        }
        return tail - head + static_cast<int32_t>(Capacity);
    }

    bool HasItems() const {
        return GetCount() > 0;
    }

    uint8_t storage[0x500];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
};

template <class T, uint32_t Capacity>
class QueueWithOverflow {
public:
    bool HasItems() const {
        bool result = Queue.HasItems();
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    LocklessRingQueue<T, Capacity * 2> Queue;
    uint8_t overflowStorage[0x734];
    uint32_t uiOverflowCount;
};

template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    uint8_t policyStorage[0x80];
};

template <class Policy>
class ReferenceHandleProcessPolicy {
public:
    bool HasItems() const {
        int32_t tail = static_cast<int32_t>(uiTail) & 0xFFF;
        int32_t head = static_cast<int32_t>(uiHead) & 0xFFF;
        int32_t count = (tail >= head) ? (tail - head) : (tail - head + 0x1000);
        bool result = (count > 0);
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    uint8_t ringStorage[0xA080];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
    uint8_t overflowStorage[0x8334];
    uint32_t uiOverflowCount;
};

template <class Policy>
class QueuePostCleanupPolicy {};

} // namespace

class IGCQueue {
public:
    virtual ~IGCQueue();
    virtual void ProcessCleanup();
    virtual void PostCleanup();
    virtual bool HasItems() const = 0;
};

template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    // src: PC_PDB_2019 0x140d2f480
    virtual bool HasItems() const;

    uint8_t singletonBuffer[0x78];
    QueueWithOverflow<uint32_t, 64> ItemQueue;
    uint8_t queueAlignmentGap[0x44];
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2f480
template <>
bool CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy, ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::HasItems() const
{
    return ItemQueue.HasItems() || ItemProcessPolicy.HasItems();
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_9

// @f4 0x140d2f500
namespace ns_CleanupQueue_HasItems_DeferredDeleter_10 {
struct Queue1 {
    uint8_t pad00[0x200];
    volatile int32_t read;
    uint8_t pad204[0xfc];
    volatile int32_t write;
    uint8_t pad304[0x434];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0x1f;
        int32_t wi = w & 0x1f;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x20);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct Queue2 {
    volatile int32_t read;
    uint8_t pad04[0xfc];
    volatile int32_t write;
    uint8_t pad104[0x8334];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0xfff;
        int32_t wi = w & 0xfff;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct RingQueues2 {
    Queue1 q1;
    uint8_t pad73C[0xc144];
    Queue2 q2;
};

extern "C" bool CleanupQueue_HasItems_DeferredDeleter_8(const RingQueues2* self) {
    if (self->q1.HasItems() || self->q2.HasItems()) {
        return true;
    }
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_DeferredDeleter_10

// @f4 0x140d2f580
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems

// @f4 0x140d2f590
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_AnimationQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_HasItems

// @f4 0x140d2f5a0
namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems

// @f4 0x140d2f5b0
namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_BipedAnimQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_HasItems

// @f4 0x140d2f5c0
namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems

// @f4 0x140d2f5d0
namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems

// @f4 0x140d2f5e0
namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_MuzzleFlashQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_HasItems

// @f4 0x140d2f5f0
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems

// @f4 0x140d2f600
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt124B8(const int* fields) {
    const int to = fields[10336];
    const int from = fields[10272];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18734] != 0;
    }
    return present;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_HasItems

// @f4 0x140d2f640
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt144B8(const int* fields) {
    const int to = fields[12384];
    const int from = fields[12320];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20782] != 0;
    }
    return present;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_HasItems

// @f4 0x140d2f680
namespace ns_QueueWithOverflow_TESBoundObject_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_HasItems

// @f4 0x140d2f6c0
namespace ns_QueueWithOverflow_MuzzleFlash_32_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries64WithPendingAt938(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    const int count = (to & 63) >= (from & 63) ? ((to & 63) - (from & 63)) : ((to & 63) - (from & 63) + 64);
    bool present = count > 0;
    if (!present) {
        present = fields[590] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_HasItems

// @f4 0x140d2f700
namespace ns_QueueWithOverflow_MovieResource_4_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries8WithPendingAt5B8(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    const int count = (to & 7) >= (from & 7) ? ((to & 7) - (from & 7)) : ((to & 7) - (from & 7) + 8);
    bool present = count > 0;
    if (!present) {
        present = fields[366] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_MovieResource_4_HasItems

// @f4 0x140d2f740
namespace ns_QueueWithOverflow_HasItems_DeferredDeleter {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtD38(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[846] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_DeferredDeleter

// @f4 0x140d2f780
namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_2 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt12438(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18702] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_2

// @f4 0x140d2f7c0
namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_3 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_3

// @f4 0x140d2f800
namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_4 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_DeferredDeleter_4

// @f4 0x140d2f840
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_HasItems

// @f4 0x140d2f880
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries32WithPendingAt6B8(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    const int count = (to & 31) >= (from & 31) ? ((to & 31) - (from & 31)) : ((to & 31) - (from & 31) + 32);
    bool present = count > 0;
    if (!present) {
        present = fields[430] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_HasItems

// @f4 0x140d2f8c0
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt14438(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20750] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_HasItems

// @f4 0x140d2f900
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_HasItems

// @f4 0x140d2f940
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_HasItems

// @f4 0x140d2f980
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_276;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_161;
Singleton* CleanupQueue_ctor_DeferredDeleter(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter()
{
    if (!BSTSingletonSDMBase_pinstanceS_276)
        BSTSingletonSDMBase_pinstanceS_276 = CleanupQueue_ctor_DeferredDeleter(&BSTSingletonSDMOpStaticBuffer_cBuffer_161);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter

// @f4 0x140d2f9b0
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_2 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_273;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_158;
Singleton* CleanupQueue_ctor_DeferredDeleter_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_2()
{
    if (!BSTSingletonSDMBase_pinstanceS_273)
        BSTSingletonSDMBase_pinstanceS_273 = CleanupQueue_ctor_DeferredDeleter_2(&BSTSingletonSDMOpStaticBuffer_cBuffer_158);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_2

// @f4 0x140d2f9e0
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_274;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_159;
Singleton* CleanupQueue_ctor_DeferredDeleter_3(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_274)
        BSTSingletonSDMBase_pinstanceS_274 = CleanupQueue_ctor_DeferredDeleter_3(&BSTSingletonSDMOpStaticBuffer_cBuffer_159);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_3

// @f4 0x140d2fa10
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_277;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_162;
Singleton* CleanupQueue_ctor_DeferredDeleter_4(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_277)
        BSTSingletonSDMBase_pinstanceS_277 = CleanupQueue_ctor_DeferredDeleter_4(&BSTSingletonSDMOpStaticBuffer_cBuffer_162);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_4

// @f4 0x140d2fa40
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_280;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_165;
Singleton* CleanupQueue_ctor_DeferredDeleter_5(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_280)
        BSTSingletonSDMBase_pinstanceS_280 = CleanupQueue_ctor_DeferredDeleter_5(&BSTSingletonSDMOpStaticBuffer_cBuffer_165);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_5

// @f4 0x140d2fa70
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_282;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_167;
Singleton* CleanupQueue_ctor_DeferredDeleter_6(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_282)
        BSTSingletonSDMBase_pinstanceS_282 = CleanupQueue_ctor_DeferredDeleter_6(&BSTSingletonSDMOpStaticBuffer_cBuffer_167);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_6

// @f4 0x140d2faa0
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_7 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_281;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_166;
Singleton* CleanupQueue_ctor_DeferredDeleter_7(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_7()
{
    if (!BSTSingletonSDMBase_pinstanceS_281)
        BSTSingletonSDMBase_pinstanceS_281 = CleanupQueue_ctor_DeferredDeleter_7(&BSTSingletonSDMOpStaticBuffer_cBuffer_166);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_7

// @f4 0x140d2fad0
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_8 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_279;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_164;
Singleton* CleanupQueue_ctor_DeferredDeleter_8(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_8()
{
    if (!BSTSingletonSDMBase_pinstanceS_279)
        BSTSingletonSDMBase_pinstanceS_279 = CleanupQueue_ctor_DeferredDeleter_8(&BSTSingletonSDMOpStaticBuffer_cBuffer_164);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_8

// @f4 0x140d2fb00
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_9 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_275;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_160;
Singleton* CleanupQueue_ctor_DeferredDeleter_9(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_9()
{
    if (!BSTSingletonSDMBase_pinstanceS_275)
        BSTSingletonSDMBase_pinstanceS_275 = CleanupQueue_ctor_DeferredDeleter_9(&BSTSingletonSDMOpStaticBuffer_cBuffer_160);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_9

// @f4 0x140d2fb30
namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_10 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_278;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_163;
Singleton* CleanupQueue_ctor_DeferredDeleter_10(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DeferredDeleter_10()
{
    if (!BSTSingletonSDMBase_pinstanceS_278)
        BSTSingletonSDMBase_pinstanceS_278 = CleanupQueue_ctor_DeferredDeleter_10(&BSTSingletonSDMOpStaticBuffer_cBuffer_163);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DeferredDeleter_10

// @f4 0x140d2fb60
namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_272;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_272)
        BSTSingletonSDMBase_pinstanceS_272 = DDQueueCollection_ctor(&BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d2fb90
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_276;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_161;
Singleton* CleanupQueue_ctor_DeferredDeleter(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter()
{
    if (!BSTSingletonSDMBase_pinstanceS_276)
        BSTSingletonSDMBase_pinstanceS_276 = CleanupQueue_ctor_DeferredDeleter(&BSTSingletonSDMOpStaticBuffer_cBuffer_161);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter

// @f4 0x140d2fbc0
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_2 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_273;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_158;
Singleton* CleanupQueue_ctor_DeferredDeleter_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_2()
{
    if (!BSTSingletonSDMBase_pinstanceS_273)
        BSTSingletonSDMBase_pinstanceS_273 = CleanupQueue_ctor_DeferredDeleter_2(&BSTSingletonSDMOpStaticBuffer_cBuffer_158);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_2

// @f4 0x140d2fbf0
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_274;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_159;
Singleton* CleanupQueue_ctor_DeferredDeleter_3(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_274)
        BSTSingletonSDMBase_pinstanceS_274 = CleanupQueue_ctor_DeferredDeleter_3(&BSTSingletonSDMOpStaticBuffer_cBuffer_159);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_3

// @f4 0x140d2fc20
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_277;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_162;
Singleton* CleanupQueue_ctor_DeferredDeleter_4(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_277)
        BSTSingletonSDMBase_pinstanceS_277 = CleanupQueue_ctor_DeferredDeleter_4(&BSTSingletonSDMOpStaticBuffer_cBuffer_162);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_4

// @f4 0x140d2fc50
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_280;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_165;
Singleton* CleanupQueue_ctor_DeferredDeleter_5(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_280)
        BSTSingletonSDMBase_pinstanceS_280 = CleanupQueue_ctor_DeferredDeleter_5(&BSTSingletonSDMOpStaticBuffer_cBuffer_165);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_5

// @f4 0x140d2fc80
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_282;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_167;
Singleton* CleanupQueue_ctor_DeferredDeleter_6(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_282)
        BSTSingletonSDMBase_pinstanceS_282 = CleanupQueue_ctor_DeferredDeleter_6(&BSTSingletonSDMOpStaticBuffer_cBuffer_167);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_6

// @f4 0x140d2fcb0
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_7 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_281;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_166;
Singleton* CleanupQueue_ctor_DeferredDeleter_7(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_7()
{
    if (!BSTSingletonSDMBase_pinstanceS_281)
        BSTSingletonSDMBase_pinstanceS_281 = CleanupQueue_ctor_DeferredDeleter_7(&BSTSingletonSDMOpStaticBuffer_cBuffer_166);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_7

// @f4 0x140d2fce0
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_8 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_279;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_164;
Singleton* CleanupQueue_ctor_DeferredDeleter_8(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_8()
{
    if (!BSTSingletonSDMBase_pinstanceS_279)
        BSTSingletonSDMBase_pinstanceS_279 = CleanupQueue_ctor_DeferredDeleter_8(&BSTSingletonSDMOpStaticBuffer_cBuffer_164);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_8

// @f4 0x140d2fd10
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_9 {
struct ReferenceCleanupQueue
{
    ReferenceCleanupQueue* CleanupQueue_ctor_DeferredDeleter_9();
};

extern ReferenceCleanupQueue* BSTSingletonSDMBase_pinstanceS_275;
extern ReferenceCleanupQueue BSTSingletonSDMOpStaticBuffer_cBuffer_160;

void BSTSingletonSDMBase_InitSDM_DeferredDeleter_9()
{
    if (!BSTSingletonSDMBase_pinstanceS_275)
        BSTSingletonSDMBase_pinstanceS_275 = BSTSingletonSDMOpStaticBuffer_cBuffer_160.CleanupQueue_ctor_DeferredDeleter_9();
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_9

// @f4 0x140d2fd40
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_10 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_278;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_163;
Singleton* CleanupQueue_ctor_DeferredDeleter_10(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_10()
{
    if (!BSTSingletonSDMBase_pinstanceS_278)
        BSTSingletonSDMBase_pinstanceS_278 = CleanupQueue_ctor_DeferredDeleter_10(&BSTSingletonSDMOpStaticBuffer_cBuffer_163);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_10

// @f4 0x140d2fd70
namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_11 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_272;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DeferredDeleter_11()
{
    if (!BSTSingletonSDMBase_pinstanceS_272)
        BSTSingletonSDMBase_pinstanceS_272 = DDQueueCollection_ctor(&BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DeferredDeleter_11

// @f4 0x140d2fda0
namespace ns_DDQueueCollection_IsDeletingDefferred {
struct Object;
struct Type;

struct Object
{
	char pad00[0x80];
	unsigned char u80;
};

struct Type
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* pSaveLoadGame_2;

unsigned char DDQueueCollection_IsDeletingDefferred(Object* apThis)
{
	if (apThis->u80)
	{
	Type* v0 = pSaveLoadGame_2;
	unsigned int v1 = v0->u360 >> 1;
	if (!v0 || !((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_DDQueueCollection_IsDeletingDefferred

// @f4 0x140d2fdd0
namespace ns_CleanupQueue_ItemCount_DeferredDeleter {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_DeferredDeleter() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_DeferredDeleter() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter

// @f4 0x140d2fe00
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_2 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_DeferredDeleter_2() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_DeferredDeleter_2() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_2

// @f4 0x140d2fe30
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_3 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_DeferredDeleter_3() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_DeferredDeleter_3() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_3

// @f4 0x140d2fe60
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_4 {
struct Queue
{
    char pad000[0x680];
    volatile uint32_t readIndex;         // 0x680
    char pad684[0xfc];
    volatile uint32_t writeIndex;        // 0x780
    char pad784[0xeb8 - 0x784];
    int32_t extraCount;         // 0xeb8

    int Count() const
    {
        int write = writeIndex & 0x7f;
        int read = readIndex & 0x7f;
        if (write >= read)
            return write - read;
        return write - read + 0x80;
    }

    int CleanupQueue_ItemCount_DeferredDeleter_4();
};

int Queue::CleanupQueue_ItemCount_DeferredDeleter_4()
{
    return extraCount + Count();
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_4

// @f4 0x140d2fe90
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_5 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_DeferredDeleter_5() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_DeferredDeleter_5() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_5

// @f4 0x140d2fec0
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_6 {
// A position in an 8-slot ring.  src: reasoned name
struct RingIndex {
    int value;
    int Slot() const { return value & 7; }
};

// A queue with an 8-slot ring: read slot at +0x180, write slot at +0x280, overflow count at +0x638.  src: reasoned name
struct RingQueue {
    char unknown000[0x180];
    RingIndex readIndex;
    char unknown184[0xfc];
    RingIndex writeIndex;
    char unknown284[0x3b4];
    int overflowCount;

    int CleanupQueue_ItemCount_DeferredDeleter_6() const;
};

// The number of queued items: the ring's fill plus the overflow.
int RingQueue::CleanupQueue_ItemCount_DeferredDeleter_6() const
{
    int wv = writeIndex.value;
    int rv = readIndex.value & 7;
    int fill = (wv & 7) >= rv ? (wv & 7) - rv : (wv & 7) - rv + 8;
    return fill + overflowCount;
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_6

// @f4 0x140d2fef0
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_7 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x380];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t CleanupQueue_ItemCount_DeferredDeleter_7(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_7

// @f4 0x140d2ff20
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_8 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_DeferredDeleter_8() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_DeferredDeleter_8() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_8

// @f4 0x140d2ff50
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_9 {
// src: PC_PDB_2019 0x140d2ff50
// CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy,
//   ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::ItemCount() const
// (Game/Misc/DeferredDeleter.cpp, vtable slot 4). The class template is
// instantiated on anonymous-namespace policies, so the function goes by its
// address. Only the fields ItemCount reads have names; the rest of each member
// is padding of the size the PDB gives.

struct UnknownBlock80
{
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
};

// One ring cursor on its own 0x100-byte line. The cursor runs freely and is
// wrapped with the ring's power-of-two mask when read.
struct RingCursorLine
{
    volatile unsigned int uiIndex;           // +0x00
    unsigned int uiUnknown04;                // +0x04
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// Read and write cursors of a ring of N entries; the read cursor line sits
// directly in front of the write cursor line.
template <int N>
struct RingCursors
{
    RingCursorLine ReadCursor;               // +0x000
    RingCursorLine WriteCursor;              // +0x100

    int Count() const
    {
        int iWrite = (int)(WriteCursor.uiIndex & (N - 1));
        int iRead = (int)(ReadCursor.uiIndex & (N - 1));
        if (iWrite >= iRead)
            return iWrite - iRead;
        return iWrite - iRead + N;
    }
};

// QueueWithOverflow<ObjectRefHandle,64>, size 0xD80: a 128-entry ring plus
// what is presumably the count of items held in the overflow storage.
struct ReferenceItemQueue
{
    UnknownBlock80 Unknown000[10];           // +0x000
    RingCursors<128> Ring;                   // +0x500
    UnknownBlock80 Unknown700[12];           // +0x700
    void* pUnknownD00;
    void* pUnknownD08;
    void* pUnknownD10;
    void* pUnknownD18;
    void* pUnknownD20;
    void* pUnknownD28;
    void* pUnknownD30;
    unsigned int uiOverflowCount;            // +0xD38
    unsigned int uiUnknownD3C;               // +0xD3C
    void* pUnknownD40;
    void* pUnknownD48;
    void* pUnknownD50;
    void* pUnknownD58;
    void* pUnknownD60;
    void* pUnknownD68;
    void* pUnknownD70;
    void* pUnknownD78;
};

// ReferenceHandleProcessPolicy<ReferenceQueuePolicy>, size 0x12500: a
// 4096-entry ring plus a count of items being processed.
struct ReferenceProcessPolicy
{
    UnknownBlock80 Unknown00000[0x141];      // +0x00000
    RingCursors<4096> Ring;                  // +0x0A080
    UnknownBlock80 Unknown0A280[0x104];      // +0x0A280
    void* pUnknown12480;
    void* pUnknown12488;
    void* pUnknown12490;
    void* pUnknown12498;
    void* pUnknown124A0;
    void* pUnknown124A8;
    void* pUnknown124B0;
    unsigned int uiPendingCount;             // +0x124B8
    unsigned int uiUnknown124BC;             // +0x124BC
    void* pUnknown124C0;
    void* pUnknown124C8;
    void* pUnknown124D0;
    void* pUnknown124D8;
    void* pUnknown124E0;
    void* pUnknown124E8;
    void* pUnknown124F0;
    void* pUnknown124F8;
};

struct ReferenceCleanupQueue
{
    void* vtable;                            // +0x00 IGCQueue
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    ReferenceItemQueue ItemQueue;            // +0x80
    UnknownBlock80 ItemCleanupPolicy;        // +0xE00
    ReferenceProcessPolicy ItemProcessPolicy;// +0xE80
};

unsigned int CleanupQueue_ItemCount_DeferredDeleter_9(const ReferenceCleanupQueue* self)
{
    unsigned int uiQueued = self->ItemQueue.Ring.Count();
    unsigned int uiOverflow = self->ItemQueue.uiOverflowCount;
    return uiQueued + self->ItemProcessPolicy.Ring.Count()
         + self->ItemProcessPolicy.uiPendingCount + uiOverflow;
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_9

// @f4 0x140d2ffc0
namespace ns_CleanupQueue_ItemCount_DeferredDeleter_10 {
// A fixed-size ring of pointers shared between threads; the two cursors run freely and are masked on use.
template <class T, int Size>
struct BSTRingQueue {
    int Count() const
    {
        const int iWrite = iWriteIndex & (Size - 1);
        const int iRead = iReadIndex & (Size - 1);
        if (iWrite >= iRead) {
            return iWrite - iRead;
        }
        return iWrite - iRead + Size;
    }

    T* apItems[Size];
    volatile int iReadIndex;
    char unk004[0xFC];
    volatile int iWriteIndex;
    char unk104[0xFC];
};

// A ring of pointers with a second store for what does not fit in it.
template <class T, int Size>
struct BSTOverflowQueue {
    unsigned int Count() const
    {
        const unsigned int uiRing = Ring.Count();
        const unsigned int uiOverflow = uiOverflowCount;
        return uiRing + uiOverflow;
    }

    BSTRingQueue<T, Size> Ring;
    T* apOverflow[Size];
    char unkOverflow[0x238];
    volatile unsigned int uiOverflowCount;
};

class TempEffect;

// The interface of the deferred cleanup queues.
class ICleanupQueue {
public:
    virtual ~ICleanupQueue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual unsigned int ItemCount() const = 0;
};

// The temporary effects waiting to be cleaned up, in a small queue and a large one.
class TempEffectCleanupQueue : public ICleanupQueue {
public:
    virtual unsigned int ItemCount() const;

    char unk008[0xF8];
    BSTOverflowQueue<TempEffect, 32> SmallQueue;
    char unk740[0x4140];
    BSTOverflowQueue<TempEffect, 4096> LargeQueue;
};

// src: PC_PDB_2019 0x140d2ffc0
unsigned int TempEffectCleanupQueue::ItemCount() const
{
    return SmallQueue.Count() + LargeQueue.Count();
}
}   // namespace ns_CleanupQueue_ItemCount_DeferredDeleter_10

// @f4 0x140d30030
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount

// @f4 0x140d30040
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount

// @f4 0x140d30050
namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount

// @f4 0x140d30060
namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_BipedAnimQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ItemCount

// @f4 0x140d30070
namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_CloneReserverQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_ItemCount

// @f4 0x140d30080
namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount

// @f4 0x140d30090
namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount

// @f4 0x140d300a0
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount

// @f4 0x140d300b0
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount {
struct BufferState
{
    uint8_t unk00000[0xa080];
    uint32_t readPos;
    uint8_t unk0a084[0xa180 - 0xa084];
    uint32_t writePos;
    uint8_t unk0a184[0x124b8 - 0xa184];
    uint32_t totalWritten;
};

struct Positions
{
    int write;
    int read;
};

uint32_t ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount(BufferState* state)
{
    Positions positions = { state->writePos, state->readPos };
    int read = positions.read & 0xfff;
    int write = positions.write & 0xfff;
    int delta;
    if (write >= read)
        delta = write - read;
    else
        delta = write - read + 0x1000;
    return state->totalWritten + delta;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount

// @f4 0x140d300f0
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount {
struct Queue {
    uint8_t pad00[0xc080];
    volatile int32_t read;
    uint8_t padC084[0xfc];
    volatile int32_t write;
    uint8_t padC184[0x8334];
    int32_t count;
};

extern "C" int32_t ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount(const Queue* self) {
    int32_t w = self->write;
    int32_t r = self->read;
    int32_t ri = r & 0xfff;
    int32_t wi = w & 0xfff;
    int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
    return self->count + d;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount

// @f4 0x140d30130
namespace ns_QueueWithOverflow_TESBoundObject_64_ItemCount {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_TESBoundObject_64_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_TESBoundObject_64_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_ItemCount

// @f4 0x140d30160
namespace ns_QueueWithOverflow_MuzzleFlash_32_ItemCount {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x300];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_MuzzleFlash_32_ItemCount(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_ItemCount

// @f4 0x140d30190
namespace ns_QueueWithOverflow_MovieResource_4_ItemCount {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x100];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x3b4];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_MovieResource_4_ItemCount(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 7;
    int32_t h = hv & 7;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t + 8;
    return q->base + d;
}
}   // namespace ns_QueueWithOverflow_MovieResource_4_ItemCount

// @f4 0x140d301c0
namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x500];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_DeferredDeleter() const;
};

int Owner::QueueWithOverflow_ItemCount_DeferredDeleter() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter

// @f4 0x140d301f0
namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_2 {
// Fixed ring of 4096 pending entries; the three cursors sit on their own cache lines.
struct PendingRing
{
    void* slots[0x1000];
    volatile uint32_t readIndex;
    uint8_t pad8004[0x7c];
    volatile uint32_t reserveIndex;
    uint8_t pad8084[0x7c];
    volatile uint32_t writeIndex;
    uint8_t pad8104[0x7c];
};

// Block-linked overflow queue used once the ring is full.
struct OverflowQueue
{
    void* allocator;
    void* head;
    void* tailLink;
    void* tail;
    void* freeBlocks;
    void* writePos;
    uint32_t count;
};

struct PendingQueue
{
    uint8_t unk0000[0x2000];
    PendingRing ring;
    uint8_t unka180[0x8280];
    BSSpinLock overflowLock;
    OverflowQueue overflow;

    int GetRingCount() const
    {
        int write = static_cast<int>(ring.writeIndex & 0xfff);
        int read = static_cast<int>(ring.readIndex & 0xfff);
        if (write >= read)
            return write - read;
        return write - read + 0x1000;
    }

    int QueueWithOverflow_ItemCount_DeferredDeleter_2() const;
};

// Number of queued entries: those in the ring plus those in the overflow queue.
int PendingQueue::QueueWithOverflow_ItemCount_DeferredDeleter_2() const
{
    return overflow.count + GetRingCount();
}
}   // namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_2

// @f4 0x140d30230
namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_3 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_DeferredDeleter_3() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_DeferredDeleter_3() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_3

// @f4 0x140d30260
namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_4 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_ItemCount_DeferredDeleter_4(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_ItemCount_DeferredDeleter_4

// @f4 0x140d30290
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount

// @f4 0x140d302c0
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount {
// QueueWithOverflow<NiPointer<BSTempEffect>,16> layout from the 1.10.155 PDB.
// src: PDB 1.10.155
struct TempEffectQueue
{
	char pad0[0x180];
	volatile int uiQueueStart;
	char pad1[0xfc];
	volatile int uiQueueEnd;
	char pad2[0x434];
	int overflowSize;
};

// src: PDB 1.10.155  QueueWithOverflow<NiPointer<BSTempEffect>,16>::ItemCount
int QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount(TempEffectQueue* pQueue)
{
	int endRaw = pQueue->uiQueueEnd;
	int start = pQueue->uiQueueStart & 0x1f;
	int end = endRaw & 0x1f;
	int count;
	if (end >= start)
	{
		count = end - start;
	}
	else
	{
		count = end - start + 32;
	}
	int overflowSize = pQueue->overflowSize;
	return count + overflowSize;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount

// @f4 0x140d302f0
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ItemCount {
// src: reasoned name — 12-bit ring window start
int QueueWithOverflow_NiPointer_BSTempEffect_2048_ItemCount(void* self)
{
    struct Counters
    {
        int tail;
        int head;
    };
    Counters c = { *(int*)((char*)self + 0xc100), *(int*)((char*)self + 0xc000) };
    c.head &= 0xfff;
    c.tail &= 0xfff;
    int count = (c.tail >= c.head) ? c.tail - c.head : c.tail - c.head + 0x1000;
    return *(int*)((char*)self + 0x14438) + count;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ItemCount

// @f4 0x140d30330
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount

// @f4 0x140d30360
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name (sibling of 0x140d30330, same code)
int QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount

// @f4 0x140d30390
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_276;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_DeferredDeleter() {
    if (BSTSingletonSDMBase_pinstanceS_276) {
        BSTSingletonSDMBase_pinstanceS_276->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_276 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter

// @f4 0x140d303c0
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_2 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_273;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_273) {
        BSTSingletonSDMBase_pinstanceS_273->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_273 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_2

// @f4 0x140d303f0
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_3 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_274;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_274) {
        BSTSingletonSDMBase_pinstanceS_274->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_274 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_3

// @f4 0x140d30420
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_4 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_277;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_277) {
        BSTSingletonSDMBase_pinstanceS_277->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_277 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_4

// @f4 0x140d30450
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_5 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_280;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_280) {
        BSTSingletonSDMBase_pinstanceS_280->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_280 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_5

// @f4 0x140d30480
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_6 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_282;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_282) {
        BSTSingletonSDMBase_pinstanceS_282->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_282 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_6

// @f4 0x140d304b0
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_7 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_281;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_281) {
        BSTSingletonSDMBase_pinstanceS_281->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_281 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_7

// @f4 0x140d304e0
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_8 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_279;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_279) {
        BSTSingletonSDMBase_pinstanceS_279->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_279 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_8

// @f4 0x140d30510
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_9 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_275;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_275) {
        BSTSingletonSDMBase_pinstanceS_275->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_275 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_9

// @f4 0x140d30540
namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_10 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_278;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_278) {
        BSTSingletonSDMBase_pinstanceS_278->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_278 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DeferredDeleter_10

// @f4 0x140d30570
namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_KillSDM {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* BSTSingletonSDMBase_pinstanceS_272;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_DDQueueCollectionSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_272) {
        BSTSingletonSDMBase_pinstanceS_272->~Anonymous_namespace_DDQueueCollection();
        BSTSingletonSDMBase_pinstanceS_272 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d305a0
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter {
// CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_276_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_276_global) {
        BSTSingletonSDMBase_pinstanceS_276_global->~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_276_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter

// @f4 0x140d305d0
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_2 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_273;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_273) {
        BSTSingletonSDMBase_pinstanceS_273->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_273 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_2

// @f4 0x140d30600
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_3 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_274;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_274) {
        BSTSingletonSDMBase_pinstanceS_274->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_274 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_3

// @f4 0x140d30630
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_4 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_277;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_277) {
        BSTSingletonSDMBase_pinstanceS_277->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_277 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_4

// @f4 0x140d30660
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_5 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_280;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_280) {
        BSTSingletonSDMBase_pinstanceS_280->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_280 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_5

// @f4 0x140d30690
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_6 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_282;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_282) {
        BSTSingletonSDMBase_pinstanceS_282->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_282 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_6

// @f4 0x140d306c0
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_7 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_281;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_281) {
        BSTSingletonSDMBase_pinstanceS_281->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_281 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_7

// @f4 0x140d306f0
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_8 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_279;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_279) {
        BSTSingletonSDMBase_pinstanceS_279->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_279 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_8

// @f4 0x140d30720
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_9 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_275;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_275) {
        BSTSingletonSDMBase_pinstanceS_275->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_275 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_9

// @f4 0x140d30750
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_10 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_278;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_278) {
        BSTSingletonSDMBase_pinstanceS_278->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_278 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_10

// @f4 0x140d30780
namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_11 {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* BSTSingletonSDMBase_pinstanceS_272;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::DDQueueCollection>>>
struct Anonymous_namespace_DDQueueCollectionSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_272) {
        BSTSingletonSDMBase_pinstanceS_272->~Anonymous_namespace_DDQueueCollection();
        BSTSingletonSDMBase_pinstanceS_272 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DeferredDeleter_11

// @f4 0x140d307b0
namespace ns_BSTArray_MoveItems_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDeferredDeleter_QueueStatusEvent*));
}
}   // namespace ns_BSTArray_MoveItems_DeferredDeleter

// @f4 0x140d307e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next

// @f4 0x140d30890
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[64];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next

// @f4 0x140d30940
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next {
// A lock-free ring of 8 pointers; each cursor sits on its own cache line.
struct PointerRing8 {
    void* slots[8];
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    volatile long readCursor;
    uint32_t pad84;
    uint64_t pad88;
    uint64_t pad90;
    uint64_t pad98;
    uint64_t padA0;
    uint64_t padA8;
    uint64_t padB0;
    uint64_t padB8;
    uint64_t padC0;
    uint64_t padC8;
    uint64_t padD0;
    uint64_t padD8;
    uint64_t padE0;
    uint64_t padE8;
    uint64_t padF0;
    uint64_t padF8;
    volatile long releaseCursor;
    uint32_t pad104;
    uint64_t pad108;
    uint64_t pad110;
    uint64_t pad118;
    uint64_t pad120;
    uint64_t pad128;
    uint64_t pad130;
    uint64_t pad138;
    uint64_t pad140;
    uint64_t pad148;
    uint64_t pad150;
    uint64_t pad158;
    uint64_t pad160;
    uint64_t pad168;
    uint64_t pad170;
    uint64_t pad178;
    volatile long writeCursor;
};

// Takes the next pointer, or null when the ring is empty; then moves the release cursor past emptied slots.
void* BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(PointerRing8* ring) {
    long read = ring->readCursor;
    while (read != ring->writeCursor) {
        if (_InterlockedCompareExchange(&ring->readCursor, read + 1, read) == read) {
            void* item = ring->slots[read & 7];
            ring->slots[read & 7] = 0;
            long release = ring->releaseCursor;
            while (ring->slots[ring->releaseCursor & 7] == 0) {
                if (ring->releaseCursor == ring->readCursor) {
                    break;
                }
                if (_InterlockedCompareExchange(&ring->releaseCursor, release + 1, release) != release) {
                    break;
                }
                release = ring->releaseCursor;
            }
            return item;
        }
        read = ring->readCursor;
    }
    return 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next

// @f4 0x140d309f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter

// @f4 0x140d30ab0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2

// @f4 0x140d30b60
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3

// @f4 0x140d30c10
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_4 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_4

// @f4 0x140d30cc0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next

// @f4 0x140d30d70
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next

// @f4 0x140d30e30
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[32];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next

// @f4 0x140d30ee0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next

// @f4 0x140d30f90
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next {
struct LFQueue {
    void* slots[128];       // 0x000
    volatile uint32_t head;          // 0x400
    char pad404[0x7c];
    volatile uint32_t cleanup;       // 0x480
    char pad484[0x7c];
    volatile uint32_t limit;         // 0x500

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next();
};

void* LFQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next() {
    uint32_t index = head;
    while (index != limit) {
        if ((uint32_t)_InterlockedCompareExchange((long*)&head, index + 1, index) == index) {
            void* item = slots[index & 0x7f];
            slots[index & 0x7f] = 0;
            uint32_t c = cleanup;
            while (slots[cleanup & 0x7f] == 0) {
                if (cleanup == head)
                    break;
                if ((uint32_t)_InterlockedCompareExchange((long*)&cleanup, c + 1, c) != c)
                    break;
                c = cleanup;
            }
            return item;
        }
        index = head;
    }
    return 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next

// @f4 0x140d31040
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify

// @f4 0x140d325a0
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem {
struct KeyHandler
{
    virtual bool Handle(uint32_t& key, void* argument);

    uint8_t unknown008[0x78];
    uint8_t table;
};

bool QueueWithOverflow_Pop_DeferredDeleter_2(void* table, uint32_t& key);

// 2 when the table yields no key, otherwise 0 when the handler accepts it and 1 when it does not.
int ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem(KeyHandler* handler, void* argument)
{
    uint32_t key = 0;
    int result = 2;
    if (QueueWithOverflow_Pop_DeferredDeleter_2(&handler->table, key))
        result = handler->Handle(key, argument) ? 0 : 1;
    return result;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem

// @f4 0x140d32690
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter

// @f4 0x140d326b0
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_2 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_2()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_2

// @f4 0x140d326d0
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_3 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_3()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_3

// @f4 0x140d326f0
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_4 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_4()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_4

// @f4 0x140d32710
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_5 {
// Per-thread 32-bit slot of the animation cleanup queue. It is volatile, so
// the read and the write-back below both stay in the generated code.
extern __declspec(thread) volatile int32_t etMemContextS_2;

void CleanupQueue_PostCleanup_DeferredDeleter_5()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_5

// @f4 0x140d32940
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_7 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_7()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_7

// @f4 0x140d32960
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_8 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_8()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_8

// @f4 0x140d32b70
namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_10 {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_DeferredDeleter_9()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_DeferredDeleter_10

// @f4 0x140d32d60
namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_ProcessItemImpl {
extern "C" void BSTempEffect_HandleDeferredDelete(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" bool TempEffectProcessPolicy_TempEffectQueuePolicy_ProcessItemImpl(void* self, RefCounted** src, RefCounted** dst)
{
    BSTempEffect_HandleDeferredDelete(*src);
    RefCounted* oldPtr = *dst;
    RefCounted* newPtr = *src;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        *dst = newPtr;
        if (oldPtr != nullptr) {
            long prev = _InterlockedExchangeAdd(&oldPtr->refCount, -1);
            if (prev - 1 == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(oldPtr);
            }
        }
    }
    return true;
}
}   // namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_ProcessItemImpl

// @f4 0x140d32e40
namespace ns_CleanupQueue_ProcessNextItem_DeferredDeleter {
struct BSPointerHandle
{
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
};

struct OverflowQueue64
{
    uint8_t pad[0xE00];
};

struct OverflowQueue2048
{
    uint8_t pad[0x100];
};

extern "C" bool QueueWithOverflow_Pop_DeferredDeleter_2(OverflowQueue2048* apQueue, BSPointerHandle& arOut);
extern "C" void QueueWithOverflow_Push_DeferredDeleter(OverflowQueue64* apQueue, const BSPointerHandle& arIn);

class ReferenceHandleProcessPolicy
{
public:
    virtual bool Process(const BSPointerHandle& arIn, BSPointerHandle& arOut);
    uint8_t pad08[0x78];
};

class CleanupQueue
{
public:
    enum ProcessResult
    {
        kSuccess = 0,
        kFailure = 1,
        kEmpty = 2
    };

    uint8_t pad00[0x80];
    OverflowQueue64 kPostQueue;
    ReferenceHandleProcessPolicy kProcessPolicy;
    OverflowQueue2048 kInputQueue;

    bool ProcessNextItem();
};

// src: PC_PDB_2019 0x140d32e40
bool CleanupQueue::ProcessNextItem()
{
    BSPointerHandle kOutHandle;
    BSPointerHandle kInHandle;
    ProcessResult eResult = kEmpty;
    ReferenceHandleProcessPolicy& rProcess = kProcessPolicy;
    OverflowQueue64& rPost = kPostQueue;

    if (QueueWithOverflow_Pop_DeferredDeleter_2(&kInputQueue, kInHandle))
    {
        eResult = rProcess.Process(kInHandle, kOutHandle) ? kSuccess : kFailure;
        if (eResult == kSuccess)
        {
            QueueWithOverflow_Push_DeferredDeleter(&rPost, kOutHandle);
        }
    }

    return eResult != kEmpty;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_DeferredDeleter

// @f4 0x140d32ec0
namespace ns_CleanupQueue_ProcessNextItem_DeferredDeleter_2 {
struct TempEffect
{
    virtual void unk00();
    virtual void Release();

    long refCount;
};

static inline void IncRef(TempEffect* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void DecRef(TempEffect* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->Release();
    }
}

struct OverflowQueue
{
    uint8_t unk00[0x80];
};

struct Filter
{
    virtual bool unk00(TempEffect** popped, TempEffect** output);

    uint8_t unk08[0x78];
    OverflowQueue overflow;
};

struct PrimaryQueue
{
    uint8_t unk00[0x100];
};

struct NextQueue
{
    uint8_t unk00[0x300];
};

struct Arena
{
    uint8_t unk00[0x80];
};

bool QueueWithOverflow_NiPointer_BSTempEffect_2048_Pop(OverflowQueue* queue, TempEffect** result);
TempEffect** BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next(NextQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(PrimaryQueue* queue, TempEffect** slot);
TempEffect** BSTObjectArena_Reserve_DeferredDeleter_5(Arena* arena);

struct Processor
{
    uint8_t unk000[0x100];
    PrimaryQueue primaryQueue;
    uint8_t unk200[0x200];
    NextQueue nextQueue;
    BSSpinLock lock;
    Arena arena;
    uint8_t unk788[0x78];
    Filter filter;
};

// src: PC_PDB_2019 0x140d32ec0
bool CleanupQueue_ProcessNextItem_DeferredDeleter_2(Processor* processor)
{
    Filter* filter = &processor->filter;
    TempEffect* output = 0;
    TempEffect* popped = 0;
    int status = 2;

    if (QueueWithOverflow_NiPointer_BSTempEffect_2048_Pop(&filter->overflow, &popped))
        status = !filter->unk00(&popped, &output);
    DecRef(popped);

    if (status == 0)
    {
        TempEffect** slot = BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next(&processor->nextQueue);
        if (slot)
        {
            TempEffect* previous = (&slot[0])[0];
            TempEffect* outgoing = (&output)[0];
            if (previous != outgoing)
            {
                IncRef(outgoing);
                (&slot[0])[0] = outgoing;
                DecRef(previous);
            }
            BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(&processor->primaryQueue, slot);
        }
        else
        {
            BSSpinLock* lock = &processor->lock;
            lock->Lock();
            TempEffect** freeSlot = BSTObjectArena_Reserve_DeferredDeleter_5(&processor->arena);
            if (freeSlot)
            {
                (&freeSlot[0])[0] = output;
                TempEffect* held = output;
                IncRef(held);
                (&freeSlot[0])[0] = held;
            }
            if (lock)
                lock->Unlock();
        }
    }

    bool result = status != 2;
    DecRef(output);
    return result;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_DeferredDeleter_2

// @f4 0x140d33020
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_Actor3DQueuePolicy_ProcessNow(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ProcessNow

// @f4 0x140d33060
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_AnimationQueuePolicy_ProcessNow(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value1 != value2) {
        if (value1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value1;
        if (value2 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value2);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
            }
        }
    }
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ProcessNow

// @f4 0x140d330b0
namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow {
void BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void*, void*, void*);

int DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(apArg3, apArg2, apArg3);
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow

// @f4 0x140d330d0
namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_CloneReserverQueuePolicy_ProcessNow(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_ProcessNow

// @f4 0x140d33140
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_QueuedFileQueuePolicy_ProcessNow(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x30)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x30)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
            }
        }
    }
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ProcessNow

// @f4 0x140d33180
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_ReferenceQueuePolicy_ProcessNow(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ProcessNow

// @f4 0x140d331a0
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ProcessNow {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_TempEffectQueuePolicy_ProcessNow(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ProcessNow

// @f4 0x140d33390
namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_3 {
extern __declspec(thread) int etMemContextS_2;

struct TESBoundObject : TESForm
{
};

struct QueueWithOverflowTESBoundObject64
{
    bool Pop(TESBoundObject** item);
};

struct IGCQueue
{
    unsigned char pad[0x80];
    QueueWithOverflowTESBoundObject64 ItemQueue;
};

bool QueueWithOverflow_TESBoundObject_64_Pop(void* queue, TESBoundObject** item);
void TESDataHandler_ReleaseForm(void* manager, TESForm* form);
extern void* BSTSingletonSDMBase_pinstanceS_17;

struct SavedMarker
{
    int value;
};

struct PoppedItem
{
    TESBoundObject* value;
};

// Real name: CleanupQueue<BaseObjectQueuePolicy,FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue  // src: PC_PDB_2019 0x140d33390
bool CleanupQueue_PumpQueue_DeferredDeleter_2(IGCQueue* self)
{
    SavedMarker marker;
    marker.value = etMemContextS_2;
    etMemContextS_2 = 0x56;

    PoppedItem popped;
    if (QueueWithOverflow_TESBoundObject_64_Pop(&self->ItemQueue, &popped.value))
    {
        TESBoundObject* savedItem = popped.value;
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_17, savedItem);
        delete savedItem;
        etMemContextS_2 = marker.value;
        return true;
    }
    etMemContextS_2 = marker.value;
    return false;
}
}   // namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_3

// @f4 0x140d33420
namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_4 {
// Per-thread mode word at .tls offset 0x9c0.  src: reasoned name
extern "C" { extern __declspec(thread) int32_t etMemContextS_2; }

// Runs the operation in the alternate mode.  src: reasoned name
bool CleanupQueue_CleanNextItem_DeferredDeleter_2(void* self);

// Runs the operation with the mode word switched to 0x56.  src: reasoned name
bool CleanupQueue_PumpQueue_DeferredDeleter_3(void* self)
{
    int32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    bool result = CleanupQueue_CleanNextItem_DeferredDeleter_2(self);
    etMemContextS_2 = saved;
    return result != 0;
}
}   // namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_4

// @f4 0x140d334f0
namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_6 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~AllocationContextScope() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct CleanupQueue;
uint8_t CleanupQueue_CleanNextItem_DeferredDeleter_3(CleanupQueue* queue) throw();

// A queue of resources waiting to be cleaned up.
struct CleanupQueue {
    bool PumpQueue() throw();
};

// Processes the queue with the thread's allocation context set to 0x46; true when anything was done.
bool CleanupQueue::PumpQueue() throw()
{
    AllocationContextScope scope(0x46);
    return CleanupQueue_CleanNextItem_DeferredDeleter_3(this) != 0;
}
}   // namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_6

// @f4 0x140d33620
namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_9 {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct Queue;
uint8_t CleanupQueue_ProcessNextItem_DeferredDeleter(Queue* queue) throw();
uint8_t CleanupQueue_CleanNextItem_DeferredDeleter_6(Queue* queue) throw();

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~Scope() throw() { etMemContextS_2 = saved; }
};

uint8_t CleanupQueue_PumpQueue_DeferredDeleter_6(Queue* queue)
{
    Scope scope(0x56);
    uint8_t first = CleanupQueue_ProcessNextItem_DeferredDeleter(queue);
    uint8_t second = CleanupQueue_CleanNextItem_DeferredDeleter_6(queue);
    return second || first;
}
}   // namespace ns_CleanupQueue_PumpQueue_DeferredDeleter_9

// @f4 0x140d33840
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_Push {
// ProcessQueuePolicyBase_ReferenceQueuePolicy_Push: 20 bytes.
// Forwarder: steps the incoming pointer 0x80 bytes forward to the subobject
// the callee works on. Always returns true.

struct Subobject;

void QueueWithOverflow_Push_DeferredDeleter_2(Subobject* object);

bool ProcessQueuePolicyBase_ReferenceQueuePolicy_Push(Subobject* object)
{
    QueueWithOverflow_Push_DeferredDeleter_2(reinterpret_cast<Subobject*>(reinterpret_cast<char*>(object) + 0x80));
    return true;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_Push

// @f4 0x140d33860
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_Push {
void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_Push(char* arg0)
{
    QueueWithOverflow_NiPointer_BSTempEffect_2048_Push((arg0 + 0x80));
    return 1;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_Push

// @f4 0x140d33880
namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_Push {
// src: reasoned name

void QueueWithOverflow_MovieResource_4_Push();

bool QueuePostCleanupPolicy_MovieResourceQueuePolicy_Push()
{
    QueueWithOverflow_MovieResource_4_Push();
    return 1;
}
}   // namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_Push

// @f4 0x140d33890
namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_Push {
// src: reasoned name

void QueueWithOverflow_Push_DeferredDeleter();

bool QueuePostCleanupPolicy_ReferenceQueuePolicy_Push()
{
    QueueWithOverflow_Push_DeferredDeleter();
    return 1;
}
}   // namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_Push

// @f4 0x140d338a0
namespace ns_QueueWithOverflow_TESBoundObject_64_Push {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Node
{
    void* value;
};

struct Pool
{
    char data[8];
};

Node* BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(void* pool) throw();
Node* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(void* pool) throw();
void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* list, Node* node) throw();

struct Owner
{
    void QueueWithOverflow_TESBoundObject_64_Push(void** value) throw();

    char pad000[0x200];
    char list[0x600];           // 0x200
    char pool[0x600];           // 0x800
    BSSpinLock lock;            // 0xe00
    char overflow[8];           // 0xe08
};

void Owner::QueueWithOverflow_TESBoundObject_64_Push(void** value) throw()
{
    Node* node = BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(pool);
    if (node)
    {
        node->value = *value;
        BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(list, node);
        return;
    }
    BSAutoLock guard(&lock);
    node = BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(overflow);
    if (node)
        node->value = *value;
}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_Push

// @f4 0x140d33ac0
namespace ns_QueueWithOverflow_Push_DeferredDeleter {
// One pool slot.  src: reasoned name
struct Slot
{
    uint32_t m_uiValue;  // 0x00
};

// A pool of slots.  src: reasoned name
struct SlotPool
{
    uint8_t m_auUnk000[0x10];
};

// The queue the slots are pushed onto.  src: reasoned name
struct SlotQueue
{
    uint8_t m_auUnk000[0x10];
};

// The owner of the pools, the queue and the lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x100];
    SlotQueue m_kQueue;      // 0x100
    uint8_t m_auUnk110[0x5f0];
    SlotPool m_kPoolA;       // 0x700
    uint8_t m_auUnk710[0x5f0];
    BSSpinLock m_kLock;      // 0xd00
    SlotPool m_kPoolB;       // 0xd08
};

extern "C" Slot* BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2(SlotPool* pPool);
extern "C" Slot* BSTObjectArena_Reserve_DeferredDeleter(SlotPool* pPool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(SlotQueue* pQueue, Slot* pSlot);
extern "C" void BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiFlags);

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Pushes a value onto the queue, or stores it into a fresh pool slot.  src: reasoned name
void QueueWithOverflow_Push_DeferredDeleter(Owner* pOwner, const uint32_t* puiValue)
{
    Slot* pSlot = BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2(&pOwner->m_kPoolA);
    if (pSlot != NULL)
    {
        pSlot->m_uiValue = *puiValue;
        BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(&pOwner->m_kQueue, pSlot);
        return;
    }

    BSSpinLock* pLock = &pOwner->m_kLock;
    BSSpinLock_Lock(pLock, 0);
    Slot* pOther = BSTObjectArena_Reserve_DeferredDeleter(&pOwner->m_kPoolB);
    if (pOther != NULL)
        pOther->m_uiValue = *puiValue;
    if (pLock != NULL)
        Unlock(pLock);
}
}   // namespace ns_QueueWithOverflow_Push_DeferredDeleter

// @f4 0x140d33c20
namespace ns_QueueWithOverflow_Push_DeferredDeleter_3 {
extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter(void* self, void* a);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t a);
extern "C" void* BSTObjectArena_Reserve_DeferredDeleter_2(void* self);

struct Cls {
    uint8_t unk00[0xe00];
    BSSpinLock lock;
    uint8_t unk_e08[8];
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push_DeferredDeleter_3(Cls* self, void** value)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter(self, value)) {
        return;
    }
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);
    void* slot = BSTObjectArena_Reserve_DeferredDeleter_2(&self->unk_e08);
    if (slot != nullptr) {
        *static_cast<void**>(slot) = *value;
        void* obj = *value;
        if (obj != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(obj)->refCount);
        }
    }
    if (lock != nullptr) {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, static_cast<long>(next), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_DeferredDeleter_3

// @f4 0x140d33cb0
namespace ns_QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Push  // src: PDB 1.10.155

struct BipedAnimSmartPointer  // src: PDB 1.10.155
{
    long* pPtr;
};

struct LocklessItemQueue  // src: PDB 1.10.155
{
    char pad00[0x200];
    char Queued[0x600];  // +0x200 (absolute 0x200)
    char Free[0x600];    // +0x800 (absolute 0x800)
};

struct QueueWithOverflow  // src: PDB 1.10.155
{
    LocklessItemQueue ItemQueue;  // 0x000
    BSSpinLock OverflowLock;      // 0xe00
    char OverflowA[8];            // 0xe08
};

extern "C" BipedAnimSmartPointer* BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3(void* apFree);
extern "C" void BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(BipedAnimSmartPointer* apDest, const BipedAnimSmartPointer* apItem);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* apQueued, BipedAnimSmartPointer* apItem);
extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" BipedAnimSmartPointer* BSTObjectArena_Reserve_DeferredDeleter_3(void* apArena);

void QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(QueueWithOverflow* apQueue, const BipedAnimSmartPointer* apItem)
{
    BipedAnimSmartPointer* slot = BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3(&apQueue->ItemQueue.Free);
    if (slot != nullptr)
    {
        BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(slot, apItem);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&apQueue->ItemQueue.Queued, slot);
        return;
    }

    BSSpinLock* lock = &apQueue->OverflowLock;
    BSSpinLock_Lock(lock, nullptr);

    BipedAnimSmartPointer* overflow = BSTObjectArena_Reserve_DeferredDeleter_3(&apQueue->OverflowA);
    if (overflow != nullptr)
    {
        overflow->pPtr = apItem->pPtr;
        if (apItem->pPtr != nullptr)
            _InterlockedIncrement(apItem->pPtr);
    }

    if (lock != nullptr)
    {
        long lockCount = lock->lockCount;
        long decremented = lockCount - 1;
        if (decremented == 0)
        {
            lock->owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, decremented, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d33d80
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_DeferredDeleter_4(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_DeferredDeleter_4(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_Push

// @f4 0x140d33e20
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_Push {
struct Observer
{
    const void* dispatch;
    volatile long references;
};

struct ObserverPointer
{
    Observer* observer;

    ObserverPointer(const ObserverPointer& source) : observer(source.observer)
    {
        Observer* retained = source.observer;
        if (retained)
            _InterlockedIncrement(&retained->references);
        observer = retained;
    }
};

struct ObserverArray;
struct ObserverRegistry
{
    unsigned char registryState[0x680];
    BSSpinLock lock;
    void* observerArrayStorage;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_3(ObserverRegistry* registry, const ObserverPointer& observer);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
ObserverPointer* BSTObjectArena_Reserve_DeferredDeleter_5(ObserverArray* array);

void QueueWithOverflow_NiPointer_BSTempEffect_16_Push(ObserverRegistry* registry, const ObserverPointer& observer)
{
    if (!BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_3(registry, observer))
    {
        BSSpinLock* lock = &registry->lock;
        BSSpinLock_Lock(lock, 0);
        ObserverArray* array = reinterpret_cast<ObserverArray*>(&registry->observerArrayStorage);
        ObserverPointer* added = BSTObjectArena_Reserve_DeferredDeleter_5(array);
        if (added)
        {
            added->ObserverPointer::ObserverPointer(observer);
        }

        if (lock)
        {
            long* lockCount = (long*)&lock->lockCount;
            const long count = lock->lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement(lockCount);
            }
        }
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_Push

// @f4 0x140d33ec0
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0x14400];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_DeferredDeleter_5(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_DeferredDeleter_5(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_Push

// @f4 0x140d33f60
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_NiAVObject(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_NiAVObject_64_Push(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_NiAVObject(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_Push

// @f4 0x140d34000
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x30];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_QueuedFile(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_QueuedFile_64_Push(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_QueuedFile(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_Push

// @f4 0x140d34630
namespace ns_CleanupQueue_QueueSize_DeferredDeleter {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_DeferredDeleter()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter

// @f4 0x140d34640
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_2 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_DeferredDeleter_2()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_2

// @f4 0x140d34650
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_3 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_DeferredDeleter_3()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_3

// @f4 0x140d34660
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_4 {
// src: reasoned — constant 0x40
int CleanupQueue_QueueSize_DeferredDeleter_4()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_4

// @f4 0x140d34670
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_5 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_DeferredDeleter_5()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_5

// @f4 0x140d34680
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_6 {
// Reports the fixed element size of 4 bytes.
int CleanupQueue_QueueSize_DeferredDeleter_6()
{
    return 4;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_6

// @f4 0x140d34690
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_7 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_DeferredDeleter_7()
{
    return 0x20;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_7

// @f4 0x140d346a0
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_8 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_DeferredDeleter_8()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_8

// @f4 0x140d346b0
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_9 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_DeferredDeleter_9()
{
    return 0x840;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_9

// @f4 0x140d346c0
namespace ns_CleanupQueue_QueueSize_DeferredDeleter_10 {
// Returns the fixed value 0x810; what the value means is not known yet.
int CleanupQueue_QueueSize_DeferredDeleter_10()
{
    return 0x810;
}
}   // namespace ns_CleanupQueue_QueueSize_DeferredDeleter_10

// @f4 0x140d346d0
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_Actor3DQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_QueueSize

// @f4 0x140d346e0
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_AnimationQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_QueueSize

// @f4 0x140d346f0
namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_BaseObjectQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_QueueSize

// @f4 0x140d34700
namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_BipedAnimQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_QueueSize

// @f4 0x140d34710
namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_CloneReserverQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_QueueSize

// @f4 0x140d34720
namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_MovieResourceQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_QueueSize
