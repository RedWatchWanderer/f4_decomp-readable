// Functions of shared/tesforms/character/BGSRefCollectionAlias in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "enums/BSContainer.h"
#include "types/BGSRefAlias.h"
#include "layout/BGSRefAlias_GenericFillData.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0, class T1> class BSPointerHandle;
template <int V0, int V1> class BSUntypedPointerHandle;
class TESObjectREFR;

// @f4 0x1402abb90  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSRefCollectionAlias_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1402abbb0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSRefCollectionAlias_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSRefCollectionAlias_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1402abbf0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSRefCollectionAlias_lambda_9c86b252_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1402abc20  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSRefCollectionAlias_lambda_9c86b252_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1402abc50  shared/tesforms/character/BGSRefCollectionAlias.cpp:26
namespace ns_BGSRefCollectionAlias_ctor {
struct BGSRefCollectionAlias
{
	void** pVtable;
	char pad08[0x40];
	unsigned char ucMaxInitialCount;
};
extern void* BGSRefCollectionAlias_vftable[];
void BGSRefAlias_ctor(BGSRefCollectionAlias* apThis);

BGSRefCollectionAlias* BGSRefCollectionAlias_ctor(BGSRefCollectionAlias* apThis)
{
	BGSRefAlias_ctor(apThis);
	apThis->pVtable = BGSRefCollectionAlias_vftable;
	apThis->ucMaxInitialCount = 1;
	return apThis;
}
}   // namespace ns_BGSRefCollectionAlias_ctor

// @f4 0x1402abc80  shared/tesforms/character/BGSRefCollectionAlias.cpp:33
namespace ns_BGSRefCollectionAlias_ctor_TESQuest_uint {
struct BGSRefCollectionAlias
{
	void** pVtable;
	char pad08[0x40];
	unsigned char ucMaxInitialCount;
};
extern void* BGSRefCollectionAlias_vftable[];
void BGSRefAlias_ctor_TESQuest_uint(BGSRefCollectionAlias* apThis);

BGSRefCollectionAlias* BGSRefCollectionAlias_ctor_TESQuest_uint(BGSRefCollectionAlias* apThis)
{
	BGSRefAlias_ctor_TESQuest_uint(apThis);
	apThis->pVtable = BGSRefCollectionAlias_vftable;
	apThis->ucMaxInitialCount = 1;
	return apThis;
}
}   // namespace ns_BGSRefCollectionAlias_ctor_TESQuest_uint

// @f4 0x1402abcb0  shared/tesforms/character/BGSRefCollectionAlias.cpp:40
namespace ns_BGSRefCollectionAlias_ctor_BSFixedString {
struct BGSRefCollectionAlias
{
	void** pVtable;
	char pad08[0x40];
	unsigned char ucMaxInitialCount;
};
extern void* BGSRefCollectionAlias_vftable[];
void BGSRefAlias_ctor_BSFixedString(BGSRefCollectionAlias* apThis, TESQuest*, unsigned int, const BSFixedString&);

BGSRefCollectionAlias* BGSRefCollectionAlias_ctor_BSFixedString(BGSRefCollectionAlias* apThis, TESQuest* apQuest, unsigned int aiID,
    const BSFixedString& aName)
{
	BGSRefAlias_ctor_BSFixedString(apThis, apQuest, aiID, aName);
	apThis->pVtable = BGSRefCollectionAlias_vftable;
	apThis->ucMaxInitialCount = 1;
	return apThis;
}
}   // namespace ns_BGSRefCollectionAlias_ctor_BSFixedString

// @f4 0x1402abd00  shared/tesforms/character/BGSRefCollectionAlias.cpp:52
struct RecordReader;
struct AliasRecord
{
    uint8_t aliasState[0x48];
    uint8_t ucMaxInitialCount;

    bool BGSRefCollectionAlias_Load(RecordReader* reader);
};

uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_NextChunk(RecordReader* reader);
bool TESFile_GetChunkData_uint(RecordReader* reader, void* destination, uint32_t bytes);
bool BGSRefAlias_Load(AliasRecord* alias, RecordReader* reader);

bool AliasRecord::BGSRefCollectionAlias_Load(RecordReader* reader)
{
    bool advanced;
    if (TESFile_GetTESChunk(reader) != 'SCLA')
        goto invalidTag;
    advanced = TESFile_NextChunk(reader);
    if (!advanced)
        goto finished;
    if (TESFile_GetTESChunk(reader) != 'IMLA')
        goto invalidTag;
    TESFile_GetChunkData_uint(reader, &ucMaxInitialCount, sizeof(ucMaxInitialCount));
    advanced = TESFile_NextChunk(reader);
    if (!advanced)
        goto finished;
    if (TESFile_GetTESChunk(reader) == 'TSLA')
        return BGSRefAlias_Load(this, reader);

invalidTag:
    advanced = false;
finished:
    return advanced;
}

// @f4 0x1402ac0e0  shared/tesforms/character/BGSRefCollectionAlias.cpp:106
namespace ns_BGSRefCollectionAlias_lambda_d437f942_operator_call {
// The scrap-heap array: heap, data, capacity and the element count.
struct BSScrapArray
{
    void* pScrapHeap;              // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiAllocSize;       // 0x10
    uint32_t pad14;          // 0x14
    BSTArrayBase base;       // 0x18
};

// The object that owns the array.
struct Holder
{
    BSScrapArray* addrefA;       // 0x00
};

// The allocator functor passed to AddUninitialized.
struct Functor
{
    void* vtable;            // 0x00
    void* allocator;         // 0x08
};

extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

// Appends a copy of the value and returns whether it worked.
extern "C" uint32_t BGSRefCollectionAlias_lambda_d437f942_operator_call(Holder* self, layout::BSPointerHandle_TESObjectREFR* ahRef)
{
    BSScrapArray* array = self->addrefA;
    uint32_t capacity = array->uiAllocSize;

    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = array;

    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, capacity, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = &((uint32_t*)array->pBuffer)[index];
        if (slot != 0)
            *slot = ahRef->iBits;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_d437f942_operator_call

// @f4 0x1402ac290  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefCollectionAlias_lambda_fc954950_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRefCollectionAlias_lambda_fc954950_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_fc954950_operator_call

// @f4 0x1402ac310  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefCollectionAlias_lambda_adbc509b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRefCollectionAlias_lambda_adbc509b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_adbc509b_operator_call

// @f4 0x1402ac3a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefCollectionAlias_lambda_a6711633_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefCollectionAlias_lambda_a6711633_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRefCollectionAlias_lambda_a6711633_operator_call

// @f4 0x1402ac3f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefCollectionAlias_lambda_a6711633_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1402ac470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefCollectionAlias_lambda_5d6c2aef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSRefCollectionAlias_lambda_5d6c2aef_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_5d6c2aef_operator_call

// @f4 0x1402ac490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefCollectionAlias_lambda_5d6c2aef_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSRefCollectionAlias_lambda_5d6c2aef_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_5d6c2aef_helper_func_cdecl

// @f4 0x1402ac4c0  bscore/bstarrayalg.h:197
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator(SearchArray* object, SearchValue* target, uint32_t startIndex,
    const ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >& arFunctor)
{
    uint32_t isize = object->count;
    int result = -1;
    for (; startIndex < isize; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = (int)startIndex;
    }
    return result;
}

// @f4 0x1402ac510  bscore/bstarrayalg.h:220
namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
struct ScrapHeap;

struct IdArray
{
    ScrapHeap* heap;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(const IdArray* arArray, const layout::BSPointerHandle_TESObjectREFR* arValue)
{
    int32_t found = -1;
    for (uint32_t index = 0; index < arArray->count && found == -1; ++index)
    {
        if (arArray->entries[index] == arValue->iBits)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x1402ac560  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_1a7bc838 {
int BGSRefCollectionAlias_lambda_1a7bc838_operator_call( void* target, const uint32_t* item );

struct SmallUIntArray  // src: reasoned
{
	uint32_t flags;
	uint32_t unk04;
	union
	{
		uint32_t inlineItems[2];
		uint32_t* heapItems;
	};
	uint32_t count;

	uint32_t* begin()
	{
		if ( !count )
		{
			return nullptr;
		}
		if ( flags & 0x80000000 )
		{
			return inlineItems;
		}
		return heapItems;
	}
	uint32_t* end() { return count ? ( ( ( flags & 0x80000000 ) ? inlineItems : heapItems ) + count ) : nullptr; }

	int BSTArray_ForEach_lambda_1a7bc838( void* target );  // src: reasoned
};

int SmallUIntArray::BSTArray_ForEach_lambda_1a7bc838( void* functor )
{
	uint32_t* it = begin();
	uint32_t* stop = end();
	int status = 1;
	while ( it != stop )
	{
		uint32_t value = *it;
		status = BGSRefCollectionAlias_lambda_1a7bc838_operator_call( functor, &value );
		if ( status != 1 )
		{
			break;
		}
		++it;
	}
	return status;
}
}   // namespace ns_BSTArray_ForEach_lambda_1a7bc838

// @f4 0x1402ac600  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d437f942 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSScrapArray<BSPointerHandle<TESObjectREFR> >.
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Handle*>(data) + index) Unknown_Handle(item);
        }
    }
};

// The lambda visited on every handle: copies it into a scrap array.
struct Unknown_Lambda {
    Unknown_ScrapArray* pArray;

    BSContainer::ForEachResult operator()(Unknown_Handle hRef) const
    {
        pArray->Add(hRef);
        return BSContainer::Continue;
    }
};

// The allocator of a BSTSmallArray with room for 4 handles in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator<4>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint32_t localData[1];
    };
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_Handle* item) : item(item) {}
    const Unknown_Handle*& Get() { return item; }
    const Unknown_Handle& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_Handle* item;
};

// A BSTSmallArray<BSPointerHandle<TESObjectREFR>, 4>.  src: PC_PDB_2019 0x1402ac600
class BSTArray {
public:
    const Unknown_Handle* Data() const
    {
        const void* items;
        if (ExtendedBuffer.capacity & 0x80000000) {
            items = &ExtendedBuffer.heapData;
        } else {
            items = ExtendedBuffer.heapData;
        }
        return static_cast<const Unknown_Handle*>(items);
    }
    Unknown_Iterator begin() const
    {
        const Unknown_Handle* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_Handle* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every handle with the copying lambda.  src: PC_PDB_2019 0x1402ac600
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d437f942(const Unknown_Lambda& functor) const;

    Unknown_Allocator ExtendedBuffer;
    BSTArrayBase base;
};

BSContainer::ForEachResult BSTArray::BSTArray_ForEach_lambda_d437f942(const Unknown_Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Unknown_Handle& item : *this) {
        if (functor(item) == BSContainer::Stop) {
            result = BSContainer::Stop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d437f942

// @f4 0x1402ac6e0  shared/tesforms/character/TESQuest.h:876
namespace ns_TESQuest_ForEachRefInCollection_lambda_1a7bc838 {
struct TESQuest;
struct Type1_70;
class BGSBaseAlias;
struct Result1;

struct TESQuest
{
	char pad00[0x70];
	Type1_70* pAliasesA_pBuffer;
	char pad78[0x40];
	unsigned __int64 hAliasedHandlesA_pBuffer;
    void ForEachRefInCollection(unsigned __int64 auiArg1, unsigned int auiArg2);
};

struct Type1_70
{
	BGSBaseAlias* a0[1];
};

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual Result1* QType();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BGSRefAlias_CollType;
unsigned int TESQuest_GetAliasIndex_uint(TESQuest*, unsigned int);
void BSTArray_ForEach_lambda_1a7bc838(unsigned __int64, unsigned __int64);

void TESQuest::ForEachRefInCollection(unsigned __int64 arFunc, unsigned int auiAliasID)
{
	unsigned int uint = TESQuest_GetAliasIndex_uint(this, (unsigned int)auiAliasID);
	if ((unsigned int)uint != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)uint;
	BGSBaseAlias* v1 = pAliasesA_pBuffer->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->QType();
	if (r1->u0 == BGSRefAlias_CollType)
	{
	BSTArray_ForEach_lambda_1a7bc838(hAliasedHandlesA_pBuffer + (((unsigned __int64)v0 * 3) * 8), arFunc);
	}
	}
	}
}
}   // namespace ns_TESQuest_ForEachRefInCollection_lambda_1a7bc838

// @f4 0x1402ac750  shared/tesforms/character/TESQuest.h:876
namespace ns_TESQuest_ForEachRefInCollection_lambda_d437f942 {
struct TESQuest;
struct Type1_70;
class BGSBaseAlias;
struct Result1;

struct TESQuest
{
	char pad00[0x70];
	Type1_70* pAliasesA_pBuffer;
	char pad78[0x40];
	unsigned __int64 hAliasedHandlesA_pBuffer;
    void ForEachRefInCollection(unsigned __int64 auiArg1, unsigned int auiArg2);
};

struct Type1_70
{
	BGSBaseAlias* a0[1];
};

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual Result1* QType();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BGSRefAlias_CollType;
unsigned int TESQuest_GetAliasIndex_uint(TESQuest*, unsigned int);
void BSTArray_ForEach_lambda_d437f942(unsigned __int64, unsigned __int64);

void TESQuest::ForEachRefInCollection(unsigned __int64 arFunc, unsigned int auiAliasID)
{
	unsigned int uint = TESQuest_GetAliasIndex_uint(this, (unsigned int)auiAliasID);
	if ((unsigned int)uint != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)uint;
	BGSBaseAlias* v1 = pAliasesA_pBuffer->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->QType();
	if (r1->u0 == BGSRefAlias_CollType)
	{
	BSTArray_ForEach_lambda_d437f942(hAliasedHandlesA_pBuffer + (((unsigned __int64)v0 * 3) * 8), arFunc);
	}
	}
	}
}
}   // namespace ns_TESQuest_ForEachRefInCollection_lambda_d437f942

// @f4 0x1402ac7c0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSScrapArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402ac830  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402ac8d0
namespace ns_BGSRefCollectionAlias_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSRefAlias_dtor(void* object);

// src: RTTI (BGSRefCollectionAlias, vtable slot 0 is its scalar deleting destructor)
class BGSRefCollectionAlias
{
public:
	virtual ~BGSRefCollectionAlias() { BGSRefAlias_dtor(this); }

	void* BGSRefCollectionAlias_scalar_deleting_dtor(unsigned int flags);
};

void* BGSRefCollectionAlias::BGSRefCollectionAlias_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSRefCollectionAlias::~BGSRefCollectionAlias();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSRefCollectionAlias_scalar_deleting_dtor

// @f4 0x1402ac930  shared/tesforms/character/BGSRefAlias.h:211
struct S { char pad[0x20]; uint16_t eFillType; char pad2[6]; void* FillData_iData1; };
void BGSRefAlias_ClearExternalQuest(S* self)
{
    if (self->eFillType == 5) self->FillData_iData1 = 0;
}

// @f4 0x1402ac950  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_InitialReserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x1402ac990  shared/tesforms/character/BGSRefCollectionAlias.h:36
namespace ns_BGSRefCollectionAlias_IsRefCollectionAlias {
extern "C" void* BGSRefAlias_CollType;

struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* (*QType)(void*);
};

struct BGSBaseAlias {
    VTable* vtable;
};

extern "C" void* BGSRefCollectionAlias_IsRefCollectionAlias(BGSBaseAlias* apBase)
{
    void* pretalias = nullptr;
    if (apBase != nullptr) {
        void* type = apBase->vtable->QType(apBase);
        if (*reinterpret_cast<void**>(type) == BGSRefAlias_CollType) {
            pretalias = apBase;
        }
    }
    return pretalias;
}
}   // namespace ns_BGSRefCollectionAlias_IsRefCollectionAlias

// @f4 0x1402ac9d0  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): moves the requested elements in the array’s allocated storage.
void BSTArray_BSPointerHandle_TESObjectREFR_BSScrapArrayAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), aiDestIndex, aiSrcIndex, aiCount, 0x4);
}

// @f4 0x1402aca30  shared/tesforms/character/BGSRefAlias.h:207
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x6];
    void* FillData_iData1;
};

void* BGSRefAlias_QExternalQuest(Obj* self) { return self->eFillType == 5 ? self->FillData_iData1 : 0; }

// @f4 0x1402aca40  shared/tesforms/character/BGSBaseAlias.h:75
struct UnkObject {
    uint64_t unk00;
    uint64_t AliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint16_t eFillType;
};

unsigned int BGSBaseAlias_QFillType(UnkObject* self) {
    return self->eFillType;
}

// @f4 0x1402aca50  shared/tesforms/character/BGSRefAlias.h:435
// src: PDB 1.10.155 name BGSRefAlias::QFromExternalFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QFromExternalFillData(uint16_t* fields) {
    if (fields[16] == 0x5) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x1402aca60  shared/tesforms/character/BGSRefAlias.h:439
namespace ns_BGSRefAlias_QFromExternalFillData_BGSRefCollectionAlias_2 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals5(BGSRefAlias* fields) {
    if (fields->eFillType == 0x5) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromExternalFillData_BGSRefCollectionAlias_2

// @f4 0x1402aca70  shared/tesforms/character/BGSRefCollectionAlias.h:32
namespace ns_BGSRefCollectionAlias_QType {
class BSFixedString;
class BGSRefCollectionAlias;
extern const BSFixedString BGSRefAlias_CollType;

// src: RTTI identifies BGSRefCollectionAlias at BGSRefCollectionAlias_QType_2. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefCollectionAlias_QType(const BGSRefCollectionAlias*)
{
    return BGSRefAlias_CollType;
}
}   // namespace ns_BGSRefCollectionAlias_QType

// @f4 0x1402aca80  bscore/BSTArray.inl:1040
class IntArray
{
public:
    uint64_t pad00;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    BSTArrayBase base;

    void BSTArray_Remove_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t index, uint32_t count);
};

void IntArray::BSTArray_Remove_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (pBuffer)
            base.size = 0;
        return;
    }
    base.MoveItems(pBuffer, index, index + count, base.size - index - count, 4);
    base.size -= count;
}

// @f4 0x1429bfa40  shared/tesforms/character/BGSRefCollectionAlias.cpp:20
namespace ns_init_BGSRefAlias_CollType {
class BSFixedString;

extern BSFixedString BGSRefAlias_CollType;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BGSRefAlias_CollType();
extern int atexit_atonexit(void (*cleanup)());

void init_BGSRefAlias_CollType()
{
    BSFixedString_ctor_char(&BGSRefAlias_CollType, "RefColl");
    atexit_atonexit(atexit_BGSRefAlias_CollType);
}
}   // namespace ns_init_BGSRefAlias_CollType

// @f4 0x1429bfac0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSRefCollectionAlias[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRefCollectionAlias()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSRefCollectionAlias, 0);
}

// @f4 0x142b61eb0
namespace ns_atexit_BGSRefAlias_CollType {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::CollType'

extern char BGSRefAlias_CollType;
void BSFixedString_dtor(void *object);

void atexit_BGSRefAlias_CollType() { BSFixedString_dtor(&BGSRefAlias_CollType); }
}   // namespace ns_atexit_BGSRefAlias_CollType

// @f4 0x142b61ec0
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

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name from releasing every object reference in the global handle table.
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
