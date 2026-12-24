// Functions of game/magic/CloakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140c57080
namespace ns_CloakEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CloakEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CloakEffect_lambda_3917b636_operator_call

// @f4 0x140c570d0
namespace ns_CloakEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CloakEffect_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CloakEffect_lambda_4b841932_operator_call

// @f4 0x140c57120
namespace ns_CloakEffect_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 uiValue;
};
extern void* CloakEffect_vftable[];
void ActiveEffect_ctor(Object* apThis);

Object* CloakEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = CloakEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CloakEffect_ctor

// @f4 0x140c57160
namespace ns_CloakEffect_Instantiate {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CloakEffect_vftable[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* CloakEffect_Instantiate(void* actor, void* magicItem, void* effectItem)
{
    ContextGuard guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* obj = MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, actor, magicItem, effectItem);
        *(void**)((uint8_t*)obj + 0x98) = 0;
        ((void**)obj)[0] = (void*)CloakEffect_vftable;
        return obj;
    }
    return obj;
}
}   // namespace ns_CloakEffect_Instantiate

// @f4 0x140c57230
namespace ns_CloakEffect_Start {
class CloakEffect;

// src: RTTI (slot 22 of CloakEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void CloakEffect_Start(CloakEffect* object)
{
}
}   // namespace ns_CloakEffect_Start

// @f4 0x140c57240
namespace ns_CloakEffect_Update {
// Updates the cloak: once the tick count reaches the next check time at +0x98, it looks for targets.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x8];
};

// src: RTTI (CloakEffect); the check time is named in our own words
class CloakEffect : public ActiveEffect
{
public:
    void Update(float elapsed);   // the cloak's Update
    void FindTargets(float elapsed);   // looks for targets

    unsigned char unknown010[0x88];
    ULONGLONG nextCheckTick;   // 098
};

void CloakEffect::Update(float elapsed)
{
    if (GetTickCount64() >= nextCheckTick)
        FindTargets(elapsed);
}
}   // namespace ns_CloakEffect_Update

// @f4 0x140c57690
namespace ns_CloakEffect_lambda_e91a370d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CloakEffect_lambda_e91a370d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CloakEffect_lambda_e91a370d_operator_call

// @f4 0x140c57710
namespace ns_CloakEffect_lambda_177cc764_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CloakEffect_lambda_177cc764_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CloakEffect_lambda_177cc764_operator_call

// @f4 0x140c57790
namespace ns_CloakEffect_lambda_adf91ab5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CloakEffect_lambda_adf91ab5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CloakEffect_lambda_adf91ab5_operator_call

// @f4 0x140c57820
namespace ns_CloakEffect_lambda_ec34e0b9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CloakEffect_lambda_ec34e0b9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CloakEffect_lambda_ec34e0b9_operator_call

// @f4 0x140c57840
namespace ns_CloakEffect_lambda_ec34e0b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CloakEffect_lambda_ec34e0b9_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_CloakEffect_lambda_ec34e0b9_helper_func_cdecl

// @f4 0x140c57890
namespace ns_CloakEffect_lambda_77f1fb54_operator_call {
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
bool CloakEffect_lambda_77f1fb54_operator_call(void* context, Entry** item)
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
}   // namespace ns_CloakEffect_lambda_77f1fb54_operator_call

// @f4 0x140c578e0
namespace ns_CloakEffect_lambda_77f1fb54_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CloakEffect_lambda_77f1fb54_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CloakEffect_lambda_77f1fb54_helper_func_cdecl

// @f4 0x140c57940
namespace ns_CloakEffect_lambda_27489beb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CloakEffect_lambda_27489beb_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CloakEffect_lambda_27489beb_operator_call

// @f4 0x140c57990
namespace ns_CloakEffect_lambda_27489beb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CloakEffect_lambda_27489beb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CloakEffect_lambda_27489beb_helper_func_cdecl

// @f4 0x140c579f0
namespace ns_BSScrapArray_NiPointer_Actor_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPointer<Actor>>: a BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>.
class NiPointerActorScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapArray* NiPointerActorScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace ns_BSScrapArray_NiPointer_Actor_ctor_uint

// @f4 0x140c57a60
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>
class NiPointerActorScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapBSTArray* NiPointerActorScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ctor_uint

// @f4 0x140c57b80
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x140c57b80
// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::~BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>()
// Original source file: Game/Magic/CloakEffect.cpp

class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class Actor
{
public:
	virtual void Function0();

	void* pPad[3];

	BSReferredObject referred;
};

class BSTArrayScrapBase
{
public:
	unsigned int uiSize;
};

class BSScrapArrayAllocator
{
public:
	void* pPad0;
	void* pData;
	void* pPad1;

	void Deallocate();
};

extern "C" void BSTArrayBase_dtor(void* pBase);

class BSTArray : public BSScrapArrayAllocator, public BSTArrayScrapBase
{
public:
	~BSTArray();
};

BSTArray::~BSTArray()
{
	if (pData) {

		if (uiSize) {
			Actor** iter = (Actor**)pData;
			for (size_t i = uiSize; i > 0; --i) {
				Actor* pObj = *iter;
				if (pObj) {
					BSReferredObject* pRef = &pObj->referred;
					if ((_InterlockedDecrement((long*)&pRef->uiReferenceCount) & 0x3ff) == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		Deallocate();
		uiSize = 0;
	}
	BSTArrayBase_dtor(&uiSize);
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_dtor

// @f4 0x140c57c30
namespace ns_CloakEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CloakEffect;

void ActiveEffect_dtor(CloakEffect* object);  // CloakEffect's destructor

// src: RTTI (slot 0 of CloakEffect's vtable, .?AVCloakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CloakEffect_scalar_deleting_dtor

// @f4 0x140c57c90
namespace ns_CloakEffectCallbackFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct CloakEffectCallbackFunctor;

void MagicTarget_IPostCreationModification_dtor(CloakEffectCallbackFunctor* object);  // CloakEffectCallbackFunctor's destructor

// src: RTTI (slot 0 of CloakEffectCallbackFunctor's vtable, .?AUCloakEffectCallbackFunctor@?A0x917278aa@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffectCallbackFunctor* object, unsigned int flags)
{
    MagicTarget_IPostCreationModification_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CloakEffectCallbackFunctor_scalar_deleting_dtor

// @f4 0x140c57cf0
namespace ns_MagicTarget_IPostCreationModification_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicTarget_IPostCreationModification_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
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
}   // namespace ns_MagicTarget_IPostCreationModification_scalar_deleting_dtor

// @f4 0x140c57d50
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Clear {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ItemContainer* container);

void BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Clear(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            BSScrapArrayAllocator_Deallocate(container);
        }
        container->count = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Clear

// @f4 0x140c57de0
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_DestructItems {
// src: PC_PDB_2019 0x140c57de0
// void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
// (Game/Magic/CloakEffect.cpp): releases aiCount actor references starting at aiStartIndex.

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator, reduced)
class BSScrapArrayAllocator
{
public:
    void* pAllocator;        // 00
    void* pBuffer;           // 08
    unsigned int uiBufferSize;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItems = (T*)this->pBuffer + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }
};

template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_DestructItems

// @f4 0x140c57e40
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_NiPointer_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_NiPointer_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_InitialReserve

// @f4 0x140c57e80
namespace ns_CloakEffectCallbackFunctor_ModifyActiveEffect {
void ActiveEffect_EnableAudioVisuals(char*, uint32_t);
void ActiveEffect_Adjust(char*, float, uint32_t);
extern float real_3f800000;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CloakEffectCallbackFunctor_ModifyActiveEffect(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        if (value2 != value1) {
            ActiveEffect_EnableAudioVisuals(arg1, 0);
        }
        float value5 = real_3f800000;
        ActiveEffect_Adjust(arg1, value5, 0);
    }
}
}   // namespace ns_CloakEffectCallbackFunctor_ModifyActiveEffect

// @f4 0x142a948e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect

// @f4 0x142a94910
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect

// @f4 0x142a94920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect

// @f4 0x142a94930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect

// @f4 0x142a94940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect

// @f4 0x142a94950
namespace ns_init_DEG_15_CloakEffect {
extern float DEG_1_CloakEffect;
extern float real_41700000;
extern float DEG_15_CloakEffect;

void init_DEG_15_CloakEffect()
{
	DEG_15_CloakEffect = real_41700000 * DEG_1_CloakEffect;
}
}   // namespace ns_init_DEG_15_CloakEffect

// @f4 0x142a94970
namespace ns_init_DEG_1_CloakEffect {
extern float DEG_TO_RAD_CloakEffect;
extern float DEG_1_CloakEffect;

void init_DEG_1_CloakEffect()
{
    DEG_1_CloakEffect = DEG_TO_RAD_CloakEffect;
}
}   // namespace ns_init_DEG_1_CloakEffect

// @f4 0x142a94990
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect {
extern unsigned char EmptyIdentifierSC_CloakEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CloakEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect

// @f4 0x142a949a0
namespace ns_init_cloakRegistrar {
extern unsigned char cloakRegistrar[];

void CloakEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);

void init_cloakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cloakRegistrar, 35, CloakEffect_Instantiate, 0, 0);
}
}   // namespace ns_init_cloakRegistrar

// @f4 0x142a949d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CloakEffect {
extern float fHk2BSScaleSC_CloakEffect;
extern float fBS2HkScaleSC_CloakEffect;

float init_bhkConvert_fBS2HkScaleSC_CloakEffect()
{
    fBS2HkScaleSC_CloakEffect = 1.0f / fHk2BSScaleSC_CloakEffect;
    return 1.0f / fHk2BSScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CloakEffect

// @f4 0x142a94a60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect {
extern float DEG_15_CloakEffect;
extern float fMaxAngleToConsiderForwardC_CloakEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect()
{
    fMaxAngleToConsiderForwardC_CloakEffect = DEG_15_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect

// @f4 0x142a94a80
namespace ns_init_Movement_Constants_fSmallAngleS_CloakEffect {
extern float DEG_1_CloakEffect;
extern float fSmallAngleS_CloakEffect;

void init_Movement_Constants_fSmallAngleS_CloakEffect()
{
    fSmallAngleS_CloakEffect = DEG_1_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CloakEffect

// @f4 0x142a94aa0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CloakEffect {
extern float DEG_1_CloakEffect;
extern float fSmallAngleSpeedS_CloakEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CloakEffect()
{
    fSmallAngleSpeedS_CloakEffect = DEG_1_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CloakEffect

// @f4 0x142a94ac0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CloakEffect {
extern float fBS2HkScaleSC_CloakEffect;
extern float vBS2HkScaleSC_CloakEffect;
extern float vBS2HkScaleSC_m128_f32_1_CloakEffect;
extern float vBS2HkScaleSC_m128_f32_2_CloakEffect;

void init_bhkConvert_vBS2HkScaleSC_CloakEffect()
{
	vBS2HkScaleSC_CloakEffect = fBS2HkScaleSC_CloakEffect;
	vBS2HkScaleSC_m128_f32_1_CloakEffect = fBS2HkScaleSC_CloakEffect;
	vBS2HkScaleSC_m128_f32_2_CloakEffect = fBS2HkScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CloakEffect

// @f4 0x142a94af0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CloakEffect {
extern float fHk2BSScaleSC_CloakEffect;
extern float vHk2BSScaleSC_CloakEffect;
extern float vHk2BSScaleSC_m128_f32_1_CloakEffect;
extern float vHk2BSScaleSC_m128_f32_2_CloakEffect;

void init_bhkConvert_vHk2BSScaleSC_CloakEffect()
{
	vHk2BSScaleSC_CloakEffect = fHk2BSScaleSC_CloakEffect;
	vHk2BSScaleSC_m128_f32_1_CloakEffect = fHk2BSScaleSC_CloakEffect;
	vHk2BSScaleSC_m128_f32_2_CloakEffect = fHk2BSScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CloakEffect

// @f4 0x142bd4a10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect

// @f4 0x142bd4a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CloakEffect

// @f4 0x142bd4a80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CloakEffect

// @f4 0x142bd4a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CloakEffect
