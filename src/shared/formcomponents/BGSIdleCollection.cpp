// Functions of shared/formcomponents/BGSIdleCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include "TESObjectREFR.h"
#include <new>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "enums/BGSIdleCollection_PICK_TYPE.h"

// @f4 0x14013fdb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSIdleCollection_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSIdleCollection_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSIdleCollection_lambda_3917b636_operator_call

// @f4 0x14013fe00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIdleCollection_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSIdleCollection_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSIdleCollection_lambda_4b841932_operator_call

// @f4 0x14013fe50  shared/formcomponents/BGSIdleCollection.cpp:54
// Constructs an empty idle collection.
// Written after the matched Skyrim SE source of the same constructor (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESIdleForm;


// src: RTTI (BGSIdleCollection), members after CommonLibF4 FormComponents.h
class BGSIdleCollection : public BaseFormComponent
{
public:
    BGSIdleCollection();

    void InitializeDataComponent();
    void ClearDataComponent();

    int8_t cIdleFlags;             // 08
    int8_t cIdleCount;             // 09
    TESIdleForm** pIdleArray;      // 10
    float fTimerCheckForIdle;      // 18
};

BGSIdleCollection::BGSIdleCollection() :
    cIdleFlags(0),
    cIdleCount(0),
    pIdleArray(NULL),
    fTimerCheckForIdle(0.0f)
{
}

// @f4 0x14013fe80  shared/formcomponents/BGSIdleCollection.cpp:60
namespace ns_BGSIdleCollection_dtor {
// BGSIdleCollection destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSIdleCollection;

void BGSIdleCollection_ClearDataComponent(BGSIdleCollection* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSIdleCollection : BaseFormComponent
{
    ~BGSIdleCollection();
};

BGSIdleCollection::~BGSIdleCollection()
{
    BGSIdleCollection_ClearDataComponent(this);
}
}   // namespace ns_BGSIdleCollection_dtor

// @f4 0x14013feb0  shared/formcomponents/BGSIdleCollection.cpp:66
namespace ns_BGSIdleCollection_InitializeDataComponent {
// BGSIdleCollection virtual slot 2: resets the collection to empty. // src: RTTI

struct BGSIdleCollection {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();

    unsigned short unk08 : 8;
    unsigned short unk09 : 8;
    void* pIdleArray;
    float fTimerCheckForIdle;
};

void BGSIdleCollection::Unk10()
{
    unk08 = 0;
    unk09 = 0;
    pIdleArray = 0;
    fTimerCheckForIdle = 0;
}
}   // namespace ns_BGSIdleCollection_InitializeDataComponent

// @f4 0x140140520  shared/formcomponents/BGSIdleCollection.cpp:256
struct Object
{
    bool BGSIdleCollection_GetPickType() const;

    uint8_t unk00[0x8];
    uint8_t cIdleFlags; // 0x08
};

// Whether flag bit 0 is set.
bool Object::BGSIdleCollection_GetPickType() const
{
    return (cIdleFlags & 1) != 0;
}

// @f4 0x140140530  shared/formcomponents/BGSIdleCollection.cpp:265
// Object whose two selectable state bits live in the byte at offset 8.
// Bits 0 and 1 are cleared first, then bit 0 is set for state 1.
struct StateFlags {
    uint64_t reserved;
    uint8_t cIdleFlags;
};

void BGSIdleCollection_SetPickType(StateFlags* self, int aeType) {
    self->cIdleFlags &= 0xFC;
    uint8_t flags = self->cIdleFlags;
    switch (aeType) {
    case BGSIdleCollection_PICK_TYPE::SEQUENCE:
        flags |= 1;
        self->cIdleFlags = flags;
        break;
    default:
        break;
    }
}

// @f4 0x1401408a0  shared/formcomponents/BGSIdleCollection.cpp:819
namespace ns_BGSIdleCollection_HasIdleForActor {
class TESIdleForm
{
public:
	bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abForceTest) const;
};

class Actor : public TESObjectREFR
{
public:
	bool CanUseIdle(TESIdleForm* apIdle) const;
};


class BGSIdleCollection : public BaseFormComponent
{
public:
	bool HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef);

	unsigned char cIdleFlags;
	unsigned char cIdleCount;
	TESIdleForm** pIdleArray;
	float fTimerCheckForIdle;
};

// src: PC_PDB_2019 0x1401408a0
bool BGSIdleCollection::HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef)
{
	bool bFound = (cIdleCount == 0);
	if (apActor)
	{
		for (int i = 0; i < cIdleCount && !bFound; ++i)
		{
			TESIdleForm* pidle = pIdleArray[i];
			if (pidle && apActor->CanUseIdle(pidle))
			{
				if (pidle->CheckConditions(apActor, apTargetRef, true))
				{
					bFound = true;
				}
			}
		}
	}
	return bFound;
}
}   // namespace ns_BGSIdleCollection_HasIdleForActor

// @f4 0x140140990  shared/formcomponents/BGSIdleCollection.cpp:847
namespace ns_BGSIdleCollection_GetIdlesForActor {
// addr: 0x140140990
// src: reasoned from PC_PDB_2019 0x140140990

class Actor;
class TESObjectREFR;

struct TESIdleForm {
    char dummy;
};

struct LocalActor {
    char dummy;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

extern "C" bool Actor_CanUseIdle(void* aActor, TESIdleForm* aIdle);
extern "C" bool TESIdleForm_CheckConditions(TESIdleForm* aIdle, void* aTarget, TESObjectREFR* aSelf, bool aBool);

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

struct BSScrapArray_TESIdleForm_ptr {
    void* pScrapHeap;
    TESIdleForm** pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad014;
    uint32_t size;
};

struct BGSIdleCollection {
    char pad00[8];
    unsigned char cIdleFlags;
    unsigned char cIdleCount;
    char pad0a[6];
    TESIdleForm** pIdleArray;
    float fTimerCheckForIdle;
    char pad1c[4];
    unsigned int GetIdlesForActor(Actor* apActor, TESObjectREFR* apTargetRef, BSScrapArray_TESIdleForm_ptr* apOutIdleArray);
};

unsigned int BGSIdleCollection::GetIdlesForActor(Actor* apActor,
    TESObjectREFR* apTargetRef, BSScrapArray_TESIdleForm_ptr* apOutIdleArray)
{
    unsigned int iidlecount = 0;
    while (true) {
        if (!apActor)
            break;
        for (int i = 0; i < cIdleCount; ++i) {
            TESIdleForm* pidle = pIdleArray[i];
            if (!pidle)
                continue;
            if (!Actor_CanUseIdle(apActor, pidle))
                continue;
            if (!TESIdleForm_CheckConditions(pidle, apActor, apTargetRef, true))
                continue;
            if (apOutIdleArray) {
                uint32_t capacity = apOutIdleArray->uiAllocSize;
                AllocatorFunctor functor;
                functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = apOutIdleArray;
                uint32_t index = BSTArrayBase_AddUninitialized(&apOutIdleArray->size, functor, capacity, sizeof(TESIdleForm*));
                functor.vtbl = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != 0xffffffff) {
                    TESIdleForm** slot = &apOutIdleArray->pBuffer[index];
                    if (slot)
                        *slot = pidle;
                }
            }
            ++iidlecount;
        }
        break;
    }
    return iidlecount;
}
}   // namespace ns_BGSIdleCollection_GetIdlesForActor

// @f4 0x140140ab0  shared/formcomponents/BGSIdleCollection.cpp:36
namespace ns_LoadBGSIdleCollectionHelper_LoadIdleArray {
class TESIdleForm;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment) throw();
        ~AutoScrapBuffer() throw();

        void* GetBuffer() const throw() { return pPtr; }

    private:
        void* pPtr;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    char pad00[0x2b8];
    uint32_t m_actualChunkSize;     // 0x2b8
};

namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray);
}

// src: PC_PDB_2019 0x140140ab0
void LoadBGSIdleCollectionHelper::LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray)
{
    if (!arpIdleArray)
        return;
    MemoryManager::AutoScrapBuffer buf((size_t)acIdleCountC * 4, 8);
    uint32_t* pidArrayA = (uint32_t*)buf.GetBuffer();
    if (apFile->m_actualChunkSize == (uint32_t)acIdleCountC * 4)
    {
        apFile->GetChunkData(pidArrayA, (uint32_t)acIdleCountC * 4);
        for (uint32_t i = 0; i < acIdleCountC; ++i)
            arpIdleArray[i] = (TESIdleForm*)(uint64_t)pidArrayA[i];
    }
}
}   // namespace ns_LoadBGSIdleCollectionHelper_LoadIdleArray

// @f4 0x140140b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSIdleCollection_lambda_65e6845d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSIdleCollection_lambda_65e6845d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSIdleCollection_lambda_65e6845d_operator_call

// @f4 0x140140bf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSIdleCollection_lambda_de11cc67_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSIdleCollection_lambda_de11cc67_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSIdleCollection_lambda_de11cc67_operator_call

// @f4 0x140140c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIdleCollection_lambda_63b9d3bb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSIdleCollection_lambda_63b9d3bb_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSIdleCollection_lambda_63b9d3bb_operator_call

// @f4 0x140140ca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIdleCollection_lambda_63b9d3bb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSIdleCollection_lambda_63b9d3bb_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSIdleCollection_lambda_63b9d3bb_helper_func_cdecl

// @f4 0x140140cf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIdleCollection_lambda_b04e91e7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSIdleCollection_lambda_b04e91e7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSIdleCollection_lambda_b04e91e7_operator_call

// @f4 0x140140d40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSIdleCollection_lambda_b04e91e7_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140140dd0
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSIdleCollection_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSIdleCollection_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSIdleCollection_scalar_deleting_dtor {
    void* vptr;

    BGSIdleCollection_scalar_deleting_dtor(int flag);
};

BGSIdleCollection_scalar_deleting_dtor::BGSIdleCollection_scalar_deleting_dtor(int flag)
{
    vptr = BGSIdleCollection_vftable;
    BGSIdleCollection_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x140140e40  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSIdleCollection {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSIdleCollection(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSIdleCollection

// @f4 0x140140ea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSIdleCollection {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSIdleCollection();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSIdleCollection()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSIdleCollection

// @f4 0x1429aab70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection

// @f4 0x1429aaba0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSIdleCollection(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429aabb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection

// @f4 0x1429aabc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection

// @f4 0x1429aabd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection

// @f4 0x1429aabe0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSIdleCollection {
extern float DEG_1_BGSIdleCollection;
extern float DEG_15_BGSIdleCollection;

// Derives one global setting from another at startup.
void init_DEG_15_BGSIdleCollection()
{
    DEG_15_BGSIdleCollection = DEG_1_BGSIdleCollection * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSIdleCollection

// @f4 0x1429aac00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSIdleCollection {
extern float DEG_TO_RAD_BGSIdleCollection;
extern float DEG_1_BGSIdleCollection;

void init_DEG_1_BGSIdleCollection()
{
    DEG_1_BGSIdleCollection = DEG_TO_RAD_BGSIdleCollection;
}
}   // namespace ns_init_DEG_1_BGSIdleCollection

// @f4 0x1429aac20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSIdleCollection[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSIdleCollection()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSIdleCollection, 0);
}

// @f4 0x1429aac30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSIdleCollection {
extern float fHk2BSScaleSC_BGSIdleCollection;
extern float fBS2HkScaleSC_BGSIdleCollection;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSIdleCollection()
{
    fBS2HkScaleSC_BGSIdleCollection = 1.0f / fHk2BSScaleSC_BGSIdleCollection;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSIdleCollection

// @f4 0x1429aac50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSIdleCollection {
extern float DEG_15_BGSIdleCollection;
extern float fMaxAngleToConsiderForwardC_BGSIdleCollection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSIdleCollection()
{
    fMaxAngleToConsiderForwardC_BGSIdleCollection = DEG_15_BGSIdleCollection;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSIdleCollection

// @f4 0x1429aac70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSIdleCollection {
extern float DEG_1_BGSIdleCollection;
extern float fSmallAngleS_BGSIdleCollection;

void init_Movement_Constants_fSmallAngleS_BGSIdleCollection()
{
    fSmallAngleS_BGSIdleCollection = DEG_1_BGSIdleCollection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSIdleCollection

// @f4 0x1429aac90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSIdleCollection {
extern float DEG_1_BGSIdleCollection;
extern float fSmallAngleSpeedS_BGSIdleCollection;

void init_Movement_Constants_fSmallAngleSpeedS_BGSIdleCollection()
{
    fSmallAngleSpeedS_BGSIdleCollection = DEG_1_BGSIdleCollection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSIdleCollection

// @f4 0x1429aacb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSIdleCollection {
extern "C" float fBS2HkScaleSC_BGSIdleCollection;
extern "C" float vBS2HkScaleSC_BGSIdleCollection;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSIdleCollection;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSIdleCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSIdleCollection()
{
    float v = fBS2HkScaleSC_BGSIdleCollection;
    vBS2HkScaleSC_BGSIdleCollection = v;
    vBS2HkScaleSC_m128_f32_1_BGSIdleCollection = v;
    vBS2HkScaleSC_m128_f32_2_BGSIdleCollection = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSIdleCollection

// @f4 0x1429aace0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSIdleCollection {
extern "C" float fHk2BSScaleSC_BGSIdleCollection;
extern "C" float vHk2BSScaleSC_BGSIdleCollection;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSIdleCollection;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSIdleCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSIdleCollection()
{
    float v = fHk2BSScaleSC_BGSIdleCollection;
    vHk2BSScaleSC_BGSIdleCollection = v;
    vHk2BSScaleSC_m128_f32_1_BGSIdleCollection = v;
    vHk2BSScaleSC_m128_f32_2_BGSIdleCollection = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSIdleCollection

// @f4 0x142b572d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSIdleCollection

// @f4 0x142b57330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIdleCollection

// @f4 0x142b57340
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSIdleCollection()
{
}

// @f4 0x142b57350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIdleCollection
