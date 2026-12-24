// Functions of game/ai/custompackages/GuardPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <type_traits>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "NiPointer.h"

// @f4 0x140f56700
namespace ns_GuardPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool GuardPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GuardPackage_lambda_3917b636_operator_call

// @f4 0x140f56750
namespace ns_GuardPackage_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GuardPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GuardPackage_lambda_4b841932_operator_call

// @f4 0x140f567f0
namespace ns_GuardPackageData_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    uint8_t unk00[8];
    float unk08;
    uint32_t unk0c;
    uint8_t unk10;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void GuardPackageData_SaveGame(Src* src, Dst* dst)
{
    uint32_t idx = dst->size;
    float f = src->unk08;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v = src->unk0c;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v;
    dst->size = idx;

    uint8_t b = src->unk10;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b;
    dst->size = idx;
}
}   // namespace ns_GuardPackageData_SaveGame

// @f4 0x140f568a0
namespace ns_GuardPackageData_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void GuardPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 1, 1);
}
}   // namespace ns_GuardPackageData_LoadGame

// @f4 0x140f56900
namespace ns_GuardActorPackageData_ctor {
extern "C" uint8_t GuardActorPackageData_vftable;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" float fWarningTimer_uValue_str;

struct GuardActorPackageData {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

extern "C" GuardActorPackageData* GuardActorPackageData_ctor(GuardActorPackageData* self)
{
    self->vtable = &GuardActorPackageData_vftable;
    self->unk08 = 0;
    self->unk0c = BSUntypedPointerHandle_21_5_hNull;
    self->unk10 = 0;
    GuardActorPackageData* result = self;
    float f = fWarningTimer_uValue_str;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk14 = f;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    return result;
}
}   // namespace ns_GuardActorPackageData_ctor

// @f4 0x140f56950
namespace ns_GuardActorPackageData_dtor {
struct Object;
class Type1_20;
class Type2_18;
class Type3_28;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type2_18* p18;
	Type1_20* p20;
	Type3_28* p28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

class Type1_20
{

public:
	virtual void V0(unsigned int);
};

class Type2_18
{

public:
	virtual void V0(unsigned int);
};

class Type3_28
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* GuardActorPackageData_vftable[];
void PackageTarget_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void ActorPackageData_dtor(Object*);

void GuardActorPackageData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	apThis->pVtable = GuardActorPackageData_vftable;
	if (v0)
	{
	PackageTarget_dtor(v0);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	}
	Type1_20* v1 = apThis->p20;
	apThis->u30 = 0;
	if (v1)
	{
	v1->V0(1);
	}
	Type2_18* v2 = apThis->p18;
	apThis->u38 = 0;
	if (v2)
	{
	v2->V0(1);
	}
	Type3_28* v3 = apThis->p28;
	apThis->u38 = 0;
	if (v3)
	{
	v3->V0(1);
	}
	apThis->u38 = 0;
	ActorPackageData_dtor(apThis);
}
}   // namespace ns_GuardActorPackageData_dtor

// @f4 0x140f56a10
namespace ns_GuardActorPackageData_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class IAIWorldLocation;

// src: symbol map (IAIWorldLocationSaveLoadUtils::SaveGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// src: PC_PDB_2019
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class GuardActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum GUARD_STATE
    {
        GUARD_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    GUARD_STATE eState;                                 // 08
    ActorHandle hGuardWarnedActor;                      // 0c
    int32_t iWarningCount;                              // 10
    float fGuardTimer;                                  // 14
    const IAIWorldLocation* pWarnOnlyArea;              // 18
    const IAIWorldLocation* pWarnAndAttackArea;         // 20
    const IAIWorldLocation* pAttackImmediatelyArea;     // 28
    PackageTarget* pSuspiciousOf;                       // 30
    const IAIWorldLocation* pWarnFromLoc;               // 38
    bool bInterruptMode;                                // 40
    bool bWaitingForWarnAnimToFinish;                   // 41
};

// src: PC_PDB_2019 0x140f56a10
void GuardActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    const bool bspecificSuspicions = pSuspiciousOf != 0;
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fGuardTimer);
    apSaveGameBuffer->Write(iWarningCount);
    HandlePointer<Actor> spwarnedActor = LookupHandle(hGuardWarnedActor);
    apSaveGameBuffer->SaveFormID(spwarnedActor.m_pointer, 0);
    if (spwarnedActor.m_pointer)
        spwarnedActor.m_pointer->DecRefCount();
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnAndAttackArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnFromLoc);
    apSaveGameBuffer->Write(bInterruptMode);
    apSaveGameBuffer->Write(bWaitingForWarnAnimToFinish);
    apSaveGameBuffer->Write(bspecificSuspicions);
    if (bspecificSuspicions)
        pSuspiciousOf->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_GuardActorPackageData_SaveGame

// @f4 0x140f56d00
namespace ns_GuardActorPackageData_InitLoadGame {
class GuardPackageBuffer;

// src: reasoned layout from this function: the package data's members (slot 26 takes the buffer)
class GuardPackageMember {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(GuardPackageBuffer* buffer);
};

// src: reasoned layout from this function: the argument holds the buffer first
struct GuardPackageContext {
    GuardPackageBuffer* buffer;
};

// src: RTTI (.?AVGuardActorPackageData@@); fields from this function
struct GuardActorPackageDataView {
    uint8_t unk00[0x18];
    GuardPackageMember* unk18;   // 18
    GuardPackageMember* unk20;   // 20
    GuardPackageMember* unk28;   // 28
    void* unk30;
    GuardPackageMember* unk38;   // 38
};

// src: RTTI (slot 7 of GuardActorPackageData's vtable); the function's name is not known. Calls slot 26 with the
// context's buffer on each member that is set: +0x20, +0x18, +0x28, then +0x38.
void GuardActorPackageData_InitLoadGame(GuardActorPackageDataView* data, GuardPackageContext* context)
{
    GuardPackageBuffer* buffer = context->buffer;
    if (data->unk20) {
        data->unk20->v26(buffer);
    }
    if (data->unk18) {
        data->unk18->v26(buffer);
    }
    if (data->unk28) {
        data->unk28->v26(buffer);
    }
    if (data->unk38) {
        data->unk38->v26(buffer);
    }
}
}   // namespace ns_GuardActorPackageData_InitLoadGame

// @f4 0x140f56df0
namespace ns_GuardActorPackageData_SetAreas {
// src: REASONED stores the three arguments in the observed fields.
void StoreQwordArgumentsAt18And20And28(uint64_t* fields, uint64_t first, uint64_t second, uint64_t third) {
    fields[3] = first;
    fields[4] = second;
    fields[5] = third;
}
}   // namespace ns_GuardActorPackageData_SetAreas

// @f4 0x140f56ee0
namespace ns_GuardActorPackageData_SetWarnFromLoc {
class Cloneable
{
public:
    virtual void* Destroy(uint32_t flags);      // 0x00: scalar deleting destructor
    virtual Cloneable* Clone();       // 0x08
};

struct Owner
{
    char pad00[0x38];
    Cloneable* object;    // 0x38

    void GuardActorPackageData_SetWarnFromLoc(Cloneable* source);
};

void Owner::GuardActorPackageData_SetWarnFromLoc(Cloneable* source)
{
    if (object)
    {
        object->Destroy(1);
        object = 0;
    }
    if (source)
        object = source->Clone();
}
}   // namespace ns_GuardActorPackageData_SetWarnFromLoc

// @f4 0x140f56f40
namespace ns_GuardPackage_lambda_4b021c5f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int GuardPackage_lambda_4b021c5f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_GuardPackage_lambda_4b021c5f_operator_call

// @f4 0x140f56f70
namespace ns_GuardPackage_lambda_d0d9c3a4_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int GuardPackage_lambda_d0d9c3a4_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_GuardPackage_lambda_d0d9c3a4_operator_call

// @f4 0x140f56fa0
namespace ns_GuardPackage_lambda_62ff9289_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool GuardPackage_lambda_62ff9289_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GuardPackage_lambda_62ff9289_operator_call

// @f4 0x140f57020
namespace ns_GuardPackage_lambda_83b8a3e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool GuardPackage_lambda_83b8a3e6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GuardPackage_lambda_83b8a3e6_operator_call

// @f4 0x140f570b0
namespace ns_GuardPackage_lambda_aa0c30e9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GuardPackage_lambda_aa0c30e9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_GuardPackage_lambda_aa0c30e9_operator_call

// @f4 0x140f570d0
namespace ns_GuardPackage_lambda_aa0c30e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool GuardPackage_lambda_aa0c30e9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_GuardPackage_lambda_aa0c30e9_helper_func_cdecl

// @f4 0x140f57120
namespace ns_GuardPackage_lambda_5e4fd111_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool GuardPackage_lambda_5e4fd111_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_GuardPackage_lambda_5e4fd111_operator_call

// @f4 0x140f57170
namespace ns_GuardPackage_lambda_5e4fd111_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GuardPackage_lambda_5e4fd111_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GuardPackage_lambda_5e4fd111_helper_func_cdecl

// @f4 0x140f57210
namespace ns_GuardPackage_lambda_8d59dfbe_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int GuardPackage_lambda_8d59dfbe_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_GuardPackage_lambda_8d59dfbe_operator_call

// @f4 0x140f57250
namespace ns_GuardPackage_lambda_38cb66cb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int GuardPackage_lambda_38cb66cb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_GuardPackage_lambda_38cb66cb_operator_call

// @f4 0x140f57290
namespace ns_GuardPackage_lambda_9c1c5d6b_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t GuardPackage_lambda_9c1c5d6b_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_GuardPackage_lambda_9c1c5d6b_operator_call

// @f4 0x140f572c0
namespace ns_GuardActorPackageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class GuardActorPackageData;

void GuardActorPackageData_dtor(GuardActorPackageData* object);  // GuardActorPackageData's destructor

// src: RTTI (slot 0 of GuardActorPackageData's vtable, .?AVGuardActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GuardActorPackageData* object, unsigned int flags)
{
    GuardActorPackageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GuardActorPackageData_scalar_deleting_dtor

// @f4 0x140f57320
namespace ns_GuardPackageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVTESPackageData@@)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (.?AVGuardPackageData@@)
class GuardPackageData : public TESPackageData {
public:
    virtual ~GuardPackageData() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GuardPackageData's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GuardPackageData::ScalarDeletingDestructor(unsigned int flags)
{
    this->GuardPackageData::~GuardPackageData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_GuardPackageData_scalar_deleting_dtor

// @f4 0x140f57370
namespace ns_GuardActorPackageData_GetPackageType {
class GuardActorPackageData;

unsigned int GuardActorPackageData_GetPackageType(const GuardActorPackageData*)
{
    return 0xeu;
}
}   // namespace ns_GuardActorPackageData_GetPackageType

// @f4 0x142ab1ef0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage

// @f4 0x142ab1f20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuardPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuardPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuardPackage

// @f4 0x142ab1f30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage

// @f4 0x142ab1f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage

// @f4 0x142ab1f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage

// @f4 0x142ab1f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage

// @f4 0x142ab1f70
namespace ns_init_DEG_15_GuardPackage {
extern float DEG_1_GuardPackage;
extern float DEG_15_GuardPackage;

// Derives one global setting from another at startup.
void init_DEG_15_GuardPackage()
{
    DEG_15_GuardPackage = DEG_1_GuardPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_GuardPackage

// @f4 0x142ab1f90
namespace ns_init_DEG_1_GuardPackage {
extern float DEG_TO_RAD_GuardPackage;
extern float DEG_1_GuardPackage;

void init_DEG_1_GuardPackage()
{
    DEG_1_GuardPackage = DEG_TO_RAD_GuardPackage;
}
}   // namespace ns_init_DEG_1_GuardPackage

// @f4 0x142ab1fb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GuardPackage {
extern unsigned char EmptyIdentifierSC_GuardPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GuardPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GuardPackage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GuardPackage

// @f4 0x142ab1fc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_GuardPackage {
extern float fHk2BSScaleSC_GuardPackage;
extern float fBS2HkScaleSC_GuardPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GuardPackage()
{
    fBS2HkScaleSC_GuardPackage = 1.0f / fHk2BSScaleSC_GuardPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GuardPackage

// @f4 0x142ab1fe0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GuardPackage {
extern float DEG_15_GuardPackage;
extern float fMaxAngleToConsiderForwardC_GuardPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GuardPackage()
{
    fMaxAngleToConsiderForwardC_GuardPackage = DEG_15_GuardPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GuardPackage

// @f4 0x142ab2000
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_GuardPackage {
extern float DEG_15_GuardPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_GuardPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_GuardPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_GuardPackage = DEG_15_GuardPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_GuardPackage

// @f4 0x142ab2020
namespace ns_init_Movement_Constants_fSmallAngleS_GuardPackage {
extern float DEG_1_GuardPackage;
extern float fSmallAngleS_GuardPackage;

void init_Movement_Constants_fSmallAngleS_GuardPackage()
{
    fSmallAngleS_GuardPackage = DEG_1_GuardPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GuardPackage

// @f4 0x142ab2040
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GuardPackage {
extern float DEG_1_GuardPackage;
extern float fSmallAngleSpeedS_GuardPackage;

void init_Movement_Constants_fSmallAngleSpeedS_GuardPackage()
{
    fSmallAngleSpeedS_GuardPackage = DEG_1_GuardPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GuardPackage

// @f4 0x142ab2060
namespace ns_init_bhkConvert_vBS2HkScaleSC_GuardPackage {
extern float fBS2HkScaleSC_GuardPackage;
extern float vBS2HkScaleSC_GuardPackage;
extern float vBS2HkScaleSC_m128_f32_1_GuardPackage;
extern float vBS2HkScaleSC_m128_f32_2_GuardPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_GuardPackage()
{
    vBS2HkScaleSC_GuardPackage = fBS2HkScaleSC_GuardPackage;
    vBS2HkScaleSC_m128_f32_1_GuardPackage = fBS2HkScaleSC_GuardPackage;
    vBS2HkScaleSC_m128_f32_2_GuardPackage = fBS2HkScaleSC_GuardPackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GuardPackage

// @f4 0x142ab2090
namespace ns_init_bhkConvert_vHk2BSScaleSC_GuardPackage {
extern float fHk2BSScaleSC_GuardPackage;
extern float vHk2BSScaleSC_GuardPackage;
extern float vHk2BSScaleSC_m128_f32_1_GuardPackage;
extern float vHk2BSScaleSC_m128_f32_2_GuardPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_GuardPackage()
{
    vHk2BSScaleSC_GuardPackage = fHk2BSScaleSC_GuardPackage;
    vHk2BSScaleSC_m128_f32_1_GuardPackage = fHk2BSScaleSC_GuardPackage;
    vHk2BSScaleSC_m128_f32_2_GuardPackage = fHk2BSScaleSC_GuardPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GuardPackage

// @f4 0x142be6860
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuardPackage

// @f4 0x142be68c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuardPackage

// @f4 0x142be68d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuardPackage

// @f4 0x142be68e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GuardPackage

// @f4 0x142be68f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuardPackage
