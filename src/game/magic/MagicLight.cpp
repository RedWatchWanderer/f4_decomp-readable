// Functions of game/magic/MagicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "shared/RefCounted.h"
#include "TESObjectREFR.h"
#include "types/NiNode.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

// @f4 0x140c6a1d0  game/magic/MagicLight.cpp:35
namespace ns_MagicLight_ctor_TESObjectREFR {
struct NiRefObject {
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}
    uint32_t m_uiRefCount; // +8
};

struct TESObjectREFR {
    void** vtable;
};

static inline void ReleaseRef(NiRefObject*& ref) {
    NiRefObject* old = ref;
    if (old) {
        ref = 0;
        uint32_t remaining = _InterlockedDecrement((long*)&old->m_uiRefCount);
        if (remaining == 0) old->DeleteThis();
    }
}

struct MagicLight {
    void* pParent;
    void* pLightObject;
    NiRefObject* first;   // +0x10
    NiRefObject* LightData_spBSLight;  // +0x18
    float LightData_fWantDimmer;         // +0x20
    uint32_t pad24;
    void* field28;
    uint8_t bFadeIn;
};

extern void MagicLight_Init(MagicLight* self, uint32_t id, void* target);

MagicLight* MagicLight_ctor(MagicLight* self, uint32_t aiLightID, TESObjectREFR* apRef)
{
    NiRefObject** slots = &self->first;
    self->pParent = 0;
    slots[0] = 0;
    slots[1] = 0;
    self->pLightObject = 0;
    ReleaseRef(slots[0]);
    ReleaseRef(slots[1]);
    self->LightData_fWantDimmer = 1.0f;
    self->bFadeIn = 0;
    self->field28 = 0;
    typedef void* (*GetTarget)(TESObjectREFR*);
    if (((GetTarget)apRef->vtable[0x460 / 8])(apRef))
        MagicLight_Init(self, aiLightID, ((GetTarget)apRef->vtable[0x460 / 8])(apRef));
    return self;
}
}   // namespace ns_MagicLight_ctor_TESObjectREFR

// @f4 0x140c6a290  game/magic/MagicLight.cpp:51
namespace ns_MagicLight_ctor_NiAVObject {
// addr: 0x140c6a290
// src: public, PC_PDB_2019 0x140c6a290
// MagicLight::MagicLight(aiLightID, apObj)



struct NiPointer
{
    NiPointer() throw() : m_pObject(0) {}

    void Reset() throw()
    {
        NiRefObject* pObject = m_pObject;
        if (pObject)
        {
            m_pObject = 0;
            pObject->DecRefCount();
        }
    }

    NiRefObject* m_pObject;
};

struct REFR_LIGHT
{
    void Clear() throw()
    {
        spLight.Reset();
        spBSLight.Reset();
    }

    NiPointer spLight;
    NiPointer spBSLight;
    float fWantDimmer;
};

struct MagicLight
{
    MagicLight(unsigned int aiLightID, NiAVObject* apObj);
    void MagicLight_Init(unsigned int aiLightID, NiAVObject* apObj) throw();

    NiPointer pParent;
    void* pLightObject;
    REFR_LIGHT LightData;
    float fFadeTimer;
    float fFadeTargetTime;
    bool bFadeIn;
};

MagicLight::MagicLight(unsigned int aiLightID, NiAVObject* apObj)
{
    pLightObject = 0;
    LightData.Clear();
    LightData.fWantDimmer = 1.0f;
    bFadeIn = false;
    fFadeTimer = 0.0f;
    fFadeTargetTime = 0.0f;
    MagicLight_Init(aiLightID, apObj);
}
}   // namespace ns_MagicLight_ctor_NiAVObject

// @f4 0x140c6a330  game/magic/MagicLight.cpp:96
struct Object2;
struct NiLight;
struct Object4;

class TESObjectLIGH;
struct MagicLight
{
    Object2* pParent;
    TESObjectLIGH* pLightObject;
    NiLight* LightData;
    Object4* LightData_spBSLight_m_pObject;
};

struct Object2
{
    virtual void vf0();
    virtual void DeleteThis();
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
    virtual void vf51() throw();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void DetachChild(void*);
    int m_uiRefCount;
};

struct NiLight
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(void*, void*);

void MagicLight_dtor(MagicLight* apThis)
{
    if (apThis->pParent != 0)
    {
        apThis->pParent->DetachChild(apThis->LightData);
    }
    if ((&apThis->pParent)[0] != 0)
    {
        Object2* parent = apThis->pParent;
        (&apThis->pParent)[0] = 0;
        unsigned long count0 = _InterlockedDecrement((long*)&parent->m_uiRefCount);
        if (count0 == 0)
        {
            parent->DeleteThis();
        }
    }
    if (BSShaderManager_St != 0)
    {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, apThis->LightData);
    }
    if (apThis->LightData != 0)
    {
        NiLight* lightData = apThis->LightData;
        (&apThis->LightData)[0] = 0;
        if (_InterlockedDecrement((long*)&lightData->m_uiRefCount) == 0)
        {
            lightData->DeleteThis();
        }
    }
    if (apThis->LightData_spBSLight_m_pObject != 0)
    {
        Object4* field18 = apThis->LightData_spBSLight_m_pObject;
        (&apThis->LightData_spBSLight_m_pObject)[0] = 0;
        if (_InterlockedDecrement((long*)&field18->m_uiRefCount) == 0)
        {
            field18->DeleteThis();
        }
    }
    (&apThis->pLightObject)[0] = 0;
    if (apThis->LightData_spBSLight_m_pObject != 0)
    {
        Object4* field18 = apThis->LightData_spBSLight_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->LightData_spBSLight_m_pObject->m_uiRefCount) == 0)
        {
            field18->DeleteThis();
        }
    }
    if (apThis->LightData != 0)
    {
        NiLight* lightData = apThis->LightData;
        if (_InterlockedDecrement((long*)&apThis->LightData->m_uiRefCount) == 0)
        {
            lightData->DeleteThis();
        }
    }
    if (apThis->pParent != 0)
    {
        Object2* parent = apThis->pParent;
        if (_InterlockedDecrement((long*)&apThis->pParent->m_uiRefCount) == 0)
        {
            parent->DeleteThis();
        }
    }
}

// @f4 0x140c6a550  game/magic/MagicLight.cpp:166
namespace ns_MagicLight_Transfer_TESObjectREFR {
class TESObjectREFR;
class NiNode;
class TESObjectLIGH;
class NiLight;
struct MagicLight {
    void* pParent;
    TESObjectLIGH* pLightObject;
    NiLight* LightData_spLight;
};


extern "C" void MagicLight_Transfer_TESObjectREFR(MagicLight* self, TESObjectREFR* apRef)
{
    void* rax = reinterpret_cast< ::TESObjectREFR*>(apRef)->Get3D();
    if (rax != nullptr) {
        void* rax2 = reinterpret_cast< ::TESObjectREFR*>(apRef)->Get3D();
        if (self->pLightObject != nullptr) {
            void* rcx = self->pParent;
            if (rcx != rax2) {
                if (rax2 != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax2)->refCount);
                }
                self->pParent = rax2;
                if (rcx != nullptr) {
                    reinterpret_cast<NiRefObject*>(rcx)->DecRefCount();
                }
            }
            void* rcx2 = self->pParent;
            void* rdx = self->LightData_spLight;
            reinterpret_cast< ::NiNode*>(rcx2)->AttachChild(reinterpret_cast<NiAVObject*>(rdx), true);
        }
    }
}
}   // namespace ns_MagicLight_Transfer_TESObjectREFR

// @f4 0x140c6a5d0  game/magic/MagicLight.cpp:174
namespace ns_MagicLight_Transfer_NiAVObject {

class TESObjectLIGH;
class NiLight;
struct MagicLight {
    RefCounted* pParent;
    TESObjectLIGH* pLightObject;
    NiLight* LightData_spLight;
};

struct NiNode {
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void AttachChild(void*, bool);
};

extern "C" void MagicLight_Transfer_NiAVObject(MagicLight* self, RefCounted* apObj)
{
    if (self->pLightObject == nullptr) {
        return;
    }
    RefCounted* old = self->pParent;
    if (old != apObj) {
        if (apObj != nullptr) {
            _InterlockedIncrement(&apObj->refCount);
        }
        self->pParent = apObj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<NiNode*>(old)->DeleteThis();
            }
        }
    }
    RefCounted* p = self->pParent;
    void* arg = self->LightData_spLight;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<NiNode*>(p)->AttachChild(arg, true);
}
}   // namespace ns_MagicLight_Transfer_NiAVObject

// @f4 0x140c6a860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicLight_lambda_a430e8e0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MagicLight_lambda_a430e8e0_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MagicLight_lambda_a430e8e0_operator_call

// @f4 0x140c6a8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicLight_lambda_ff080bf8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MagicLight_lambda_ff080bf8_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MagicLight_lambda_ff080bf8_operator_call

// @f4 0x140c6a990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicLight_lambda_edec4906_operator_call {
struct ResourceCache;
struct ResourceManager
{
    uint8_t cacheHeader[0x100];

    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(this + 1);
    }
};

struct BSResource_Entry
{
    const void* dispatch;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

struct BSResource_RHandleType
{
    BSResource_Entry* pEntry;
};

struct ResourceVisitor;
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceCache* cache, BSResource_Entry* entry);

bool MagicLight_lambda_edec4906_operator_call(ResourceVisitor* visitor, const BSResource_RHandleType& aHandle)
{
    BSResource_Entry* entry = aHandle.pEntry;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->Cache(), entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_MagicLight_lambda_edec4906_operator_call

// @f4 0x140c6a9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicLight_lambda_edec4906_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicLight_lambda_edec4906_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicLight_lambda_edec4906_helper_func_cdecl

// @f4 0x140c6aa60  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicLight_lambda_0eff11d8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}

// @f4 0x140c6aa80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicLight_lambda_0eff11d8_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MagicLight_lambda_0eff11d8_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicLight_lambda_0eff11d8_helper_func_cdecl

// @f4 0x142a96ce0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight

// @f4 0x142a96d10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicLight()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96d20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight);
}

// @f4 0x142a96d30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight

// @f4 0x142a96d40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight

// @f4 0x142a96d50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicLight[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicLight()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicLight, 0);
}

// @f4 0x142bd55f0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bd5650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicLight

// @f4 0x142bd5660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicLight

// @f4 0x142bd5670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicLight
