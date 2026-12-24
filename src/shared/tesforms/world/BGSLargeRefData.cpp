// Functions of shared/tesforms/world/BGSLargeRefData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140374430
namespace ns_BGSLargeRefData_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSLargeRefData_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSLargeRefData_lambda_3763db3e_ctor

// @f4 0x140374450
namespace ns_BGSLargeRefData_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSLargeRefData_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSLargeRefData_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSLargeRefData_lambda_3763db3e_operator_call

// @f4 0x140374490
namespace ns_BGSLargeRefData_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSLargeRefData_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSLargeRefData_lambda_3917b636_ctor

// @f4 0x1403744a0
namespace ns_BGSLargeRefData_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLargeRefData_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSLargeRefData_lambda_3917b636_operator_call

// @f4 0x1403744f0
namespace ns_BGSLargeRefData_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSLargeRefData_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_4b841932_operator_call

// @f4 0x140374560
namespace ns_BGSLargeRefData_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSLargeRefData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_b4f61d57_operator_call

// @f4 0x1403745c0
namespace ns_BGSLargeRefData_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSLargeRefData_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_BGSLargeRefData_lambda_8070c6ed_operator_call

// @f4 0x140374600
namespace ns_BGSLargeRefData_ctor {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_BGSLargeRefData;
extern uint32_t BSTScatterTableKernel_deadbeef_QueuedPromoteLargeReferencesTask;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// The large references of a world space, by cell and by reference.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class BGSLargeRefData {
public:
    BGSLargeRefData();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_BGSLargeRefData> cellRefs;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_QueuedPromoteLargeReferencesTask> refCells;
};

// src: modding community (Buffout 4 PDB)
BGSLargeRefData::BGSLargeRefData()
{
}
}   // namespace ns_BGSLargeRefData_ctor

// @f4 0x140374640
namespace ns_BGSLargeRefData_dtor {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member38_Object k38;
};

void BGSLargeRefData_ClearAllOverlapData();
void BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask(void*);
void BSTScatterTableBase_dtor_BGSLargeRefData(void*);

void BGSLargeRefData_dtor(Object* apThis)
{
	BGSLargeRefData_ClearAllOverlapData();
	BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask(&apThis->k38);
	BSTScatterTableBase_dtor_BGSLargeRefData(&apThis->k8);
}
}   // namespace ns_BGSLargeRefData_dtor

// @f4 0x140374be0
namespace ns_BGSLargeRefData_RemoveOverlapDataForRef {
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
	uint32_t uiValue;
};

class BGSLargeRefData
{
public:
	struct REF_CELL_DATA
	{
		uint32_t uiRefID;
		uint32_t uiCellID;
	};

	typedef BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator> RefCellArray;

	struct OverlapEntry
	{
		uint32_t uiKey;
		RefCellArray* pValue;
		OverlapEntry* pNext;
	};

	struct OverlapMap
	{
		struct iterator
		{
			iterator(OverlapEntry* apEntry, OverlapEntry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

			iterator& operator++()
			{
				do
				{
					++pEntry;
				} while (pEntry < pEnd && !pEntry->pNext);
				return *this;
			}

			bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
			OverlapEntry* operator->() const { return pEntry; }

			OverlapEntry* pEntry;
			OverlapEntry* pEnd;
		};

		iterator begin()
		{
			OverlapEntry* pentry = 0;
			OverlapEntry* plast = 0;
			if (pEntries)
			{
				pentry = pEntries;
				plast = pEntries + uiCapacity;
				bool bFound = false;
				while (!bFound && pentry < plast)
				{
					if (pentry->pNext)
						bFound = true;
					else
						++pentry;
				}
			}
			return iterator(pentry, plast);
		}

		iterator end()
		{
			OverlapEntry* plast = 0;
			if (pEntries)
				plast = pEntries + uiCapacity;
			return iterator(plast, plast);
		}

		template <class F>
		void ForEach(F& arFunc)
		{

		}

		uint32_t uiPad00;
		uint32_t uiSize;
		uint32_t uiFree;
		uint32_t uiCapacity;
		uint64_t unk10;
		const OverlapEntry* pSentinel;
		uint64_t unk20;
		OverlapEntry* pEntries;
	};

	void RemoveOverlapDataForRef(unsigned int auiRefID);

	OverlapMap CellOverlappingRefMap;
	OverlapMap CellPromoteTaskMap;
};

class OverlapRefDataRemoverFunc
{
public:
	OverlapRefDataRemoverFunc(unsigned int auiRefID) : uiRefID(auiRefID) {}

	BSContainer::ForEachResult operator()(BGSLargeRefData::RefCellArray* apArray);

	unsigned int uiRefID;
};

// src: PC_PDB_2019 0x140374be0
void BGSLargeRefData::RemoveOverlapDataForRef(unsigned int auiRefID)
{
	SavedContext ksaved = { etMemContextS };
	etMemContextS = 0x68;
	OverlapRefDataRemoverFunc refremover(auiRefID);
	OverlapMap::iterator it = CellOverlappingRefMap.begin();
	OverlapMap::iterator itEnd = CellOverlappingRefMap.end();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != itEnd && eResult == BSContainer::kContinue)
	{
		eResult = refremover(it->pValue);
		++it;
	}
	etMemContextS = ksaved.uiValue;
}
}   // namespace ns_BGSLargeRefData_RemoveOverlapDataForRef

// @f4 0x140374cc0
#pragma push_macro("LocalMemoryManager")
namespace ns_BGSLargeRefData_ClearAllOverlapData {
// addr: 0x140374cc0
// src: PC_PDB_2019 0x140374cc0
// src: public symbol name BGSLargeRefData::ClearAllOverlapData

#define LocalMemoryManager MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
public:
    static LocalMemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

void BSTArrayHeapAllocator_Deallocate(void* apAllocator) throw();   // BSTArrayHeapAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase) throw();        // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* apAllocator) throw();   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// An array of overlapping references: heap allocator followed by the array base.
struct OverlapArray {
    ~OverlapArray() {
        if (pBuffer) {
            BSTArrayHeapAllocator_Deallocate(this);
            uiSize = 0;
        }
        BSTArrayBase_dtor(&uiSize);
        BSTArrayHeapAllocator_dtor(this);
    }

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

// One slot of the overlap map.
struct OverlapEntry {
    uint32_t key;
    OverlapArray* value;
    OverlapEntry* pNext;
};

class LocalBGSLargeRefData {
public:
    void BGSLargeRefData_ClearAllOverlapData();

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    OverlapEntry* pSentinel;
    void* pAllocator;
    OverlapEntry* pTable;
};

void LocalBGSLargeRefData::BGSLargeRefData_ClearAllOverlapData() {
    ScopedMemoryContext memoryContext(0x68);
    if (pTable) {
        OverlapEntry* pEntry = pTable;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                OverlapArray* pArray = pEntry->value;
                if (pArray) {
                    pArray->~OverlapArray();
                    LocalMemoryManager::Free(pArray);
                }
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace ns_BGSLargeRefData_ClearAllOverlapData
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140374de0
namespace ns_BGSLargeRefData_AddOverlapDataForRef {
extern __declspec(thread) int32_t etMemContextS;

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// A cell of the exterior grid.
struct TESObjectCELL
{
    void GetDataXandY(int16_t* cellX, int16_t* cellY);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// An array of cells built on the stack: constructed and destroyed explicitly.
struct CellArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// Placement data embedded in a reference; its home cell follows from it.
struct PositionData
{
    float x;
    float y;
    float z;
};

uint32_t TESWorldSpace_GetKeyForWorldCoord(PositionData* position);

struct WorldReference
{
    bool BGSLargeRefData_IsLargeRef();
    bool IsDeleted() const { return (flags >> 5) & 1; }
    void TESObjectREFR_FindOverlappedCells(CellArray* cells);

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t formID;
    uint8_t unknown18[0xa0];
    TESObjectCELL* parentCell;
    uint8_t unknownC0[0x10];
    PositionData position;
};

inline uint32_t PackCellCoordinates(int16_t cellX, int16_t cellY)
{
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}

void BGSLargeRefData_AddOverlapData(void* occupancyMap, uint32_t formID, uint32_t homeCell, uint32_t cell);

// Records, for every cell the reference spans, that the reference from its home cell occupies it.
void BGSLargeRefData_AddOverlapDataForRef(void* occupancyMap, WorldReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x68);
    if (reference && reference->BGSLargeRefData_IsLargeRef() && !reference->IsDeleted())
    {
        CellArray cells;
        cells.Construct();
        reference->TESObjectREFR_FindOverlappedCells(&cells);
        uint32_t count = cells.base.size;
        if (count)
        {
            uint32_t formID = reference->formID;
            uint32_t homeCell;
            int16_t cellX;
            int16_t cellY;
            if (reference->parentCell)
            {
                reference->parentCell->GetDataXandY(&cellX, &cellY);
                homeCell = PackCellCoordinates(cellX, cellY);
            }
            else
            {
                homeCell = TESWorldSpace_GetKeyForWorldCoord(&reference->position);
            }
            for (uint32_t index = 0; index < count; ++index)
            {
                static_cast<TESObjectCELL**>(cells.allocator.data)[index]->GetDataXandY(&cellX, &cellY);
                BGSLargeRefData_AddOverlapData(occupancyMap, formID, homeCell, PackCellCoordinates(cellX, cellY));
            }
        }
        cells.Destroy();
    }
    scope.Leave();
}
}   // namespace ns_BGSLargeRefData_AddOverlapDataForRef

// @f4 0x140375030
namespace ns_BGSLargeRefData_ShouldAttachLargeRef {
struct Cell {
    char field_00[0x10];
    uint32_t flags;
    bool IsLarge() const { return ((flags >> 13) & 1) != 0; }
};

struct Reference {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void slot_72();
    virtual void slot_73();
    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual bool IsDisabled();
    char field_08[0xb0];
    Cell* parentCell;
};

struct ExtraData {
    char field_00[0x18];
    char entries[8];
};

struct OwnerCellChecker {
    Reference* reference;
    bool result;
};

extern BSSpinLock ExtraLargeRefOwnerCells_Lock;
ExtraData* TESObjectREFR_GetExtraData(Reference* reference, uint8_t type);
void BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(void* entries, OwnerCellChecker* checker);

bool BGSLargeRefData_ShouldAttachLargeRef(Reference* reference)
{
    if (reference) {
        Cell* cell = reference->parentCell;
        if (cell && cell->IsLarge() && !reference->IsDisabled()) {
            ExtraData* extra = TESObjectREFR_GetExtraData(reference, 0xa5);
            if (extra) {
                OwnerCellChecker checker;
                checker.reference = reference;
                checker.result = false;
                ExtraLargeRefOwnerCells_Lock.Lock();
                BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(extra->entries, &checker);
                ExtraLargeRefOwnerCells_Lock.Unlock();
                return checker.result;
            }
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BGSLargeRefData_ShouldAttachLargeRef

// @f4 0x140375b20
namespace ns_BGSLargeRefData_ClearPromoteTask {
// Memory context id of the calling thread.
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int seed);
}

class TESObjectCELL
{
public:
    void GetDataXandY(int& x, int& y) const;
};

class QueuedPromoteLargeReferencesTask;

struct PromoteTaskEntry
{
    unsigned int key;
    QueuedPromoteLargeReferencesTask* task;
    PromoteTaskEntry* next;
};

// BSTScatterTableKernel<..., NiPointer<QueuedPromoteLargeReferencesTask>, ...>
struct PromoteTaskKernel
{
    struct AlwaysMatchFunctor
    {
    };

    bool BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(PromoteTaskEntry* entries, unsigned int hash, const unsigned int& key, AlwaysMatchFunctor& functor);

    bool Remove(const unsigned int& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(entries, crc, key, functor);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    PromoteTaskEntry* sentinel;
    uint64_t unk18;
    PromoteTaskEntry* entries;
};

// BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable>
struct PromoteTaskMap
{
    uint64_t unk00;
    PromoteTaskKernel kernel;
};

struct OverlappingRefMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

class BGSLargeRefData
{
public:
    void ClearPromoteTask(TESObjectCELL* apCell);

    OverlappingRefMap CellOverlappingRefMap;
    PromoteTaskMap CellPromoteTaskMap;
};

// src: PC_PDB_2019 0x140375b20
void BGSLargeRefData::ClearPromoteTask(TESObjectCELL* apCell)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x68;
    if (apCell)
    {
        int icellX;
        int icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned int uicellkey = (static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY);
        CellPromoteTaskMap.kernel.Remove(uicellkey);
    }
    etMemContextS = saved.value;
}
}   // namespace ns_BGSLargeRefData_ClearPromoteTask

// @f4 0x140375bd0
namespace ns_BGSLargeRefData_lambda_2cbeff40_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLargeRefData_lambda_2cbeff40_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSLargeRefData_lambda_2cbeff40_operator_call

// @f4 0x140375c50
namespace ns_BGSLargeRefData_lambda_f735bd7a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLargeRefData_lambda_f735bd7a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSLargeRefData_lambda_f735bd7a_operator_call

// @f4 0x140375cd0
namespace ns_BGSLargeRefData_lambda_3612e03b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLargeRefData_lambda_3612e03b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSLargeRefData_lambda_3612e03b_operator_call

// @f4 0x140375d60
namespace ns_BGSLargeRefData_lambda_fdd6f4e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLargeRefData_lambda_fdd6f4e2_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_fdd6f4e2_operator_call

// @f4 0x140375d80
namespace ns_BGSLargeRefData_lambda_fdd6f4e2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLargeRefData_lambda_fdd6f4e2_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_fdd6f4e2_helper_func_cdecl

// @f4 0x140375e10
namespace ns_BGSLargeRefData_lambda_fca242d3_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool BGSLargeRefData_lambda_fca242d3_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_fca242d3_operator_call

// @f4 0x140375e60
namespace ns_BGSLargeRefData_lambda_fca242d3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLargeRefData_lambda_fca242d3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_fca242d3_helper_func_cdecl

// @f4 0x140375f00
namespace ns_BGSLargeRefData_lambda_45edbe28_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSLargeRefData_lambda_45edbe28_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSLargeRefData_lambda_45edbe28_operator_call

// @f4 0x140375f50
namespace ns_BGSLargeRefData_lambda_45edbe28_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLargeRefData_lambda_45edbe28_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSLargeRefData_lambda_45edbe28_helper_func_cdecl

// @f4 0x140375fd0
namespace ns_AllocateSufficient_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace ns_AllocateSufficient_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator

// @f4 0x140376060
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask {
struct RefObj {
    virtual ~RefObj();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    RefObj* ptr;

    __forceinline ~NiPtr() {
        RefObj* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct AlwaysMatch {};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140376060
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask

// @f4 0x1403761b0
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker {
// addr: 0x1403761b0
// src: public symbol name, PC_PDB_2019 0x1403761b0
// BSTArray<TESForm*>::ForEach with the functor that looks for a loaded owner cell
// holding the reference as a combined object

class TESObjectREFR;

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

class TESObjectCELL : public TESForm
{
public:
    // IsCombinedObjectRef
    bool TESObjectCELL_IsCombinedObjectRef(const TESObjectREFR& arRef) const;
};

class TES
{
public:
    // IsCellLoaded
    bool TES_IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    // IsCellInLoadedArea
    bool TES_IsCellInLoadedArea(TESObjectCELL* apCell, bool abCheckAttached);
};

extern TES* tes_2;

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct OwnerCellChecker
{
    const TESObjectREFR* pRef;                                  // 0x00
    bool bLoadedOwnerMissing;                                   // 0x08

    ForEachResult operator()(TESForm* apForm)
    {
        bool bFound = false;
        if (apForm && apForm->ucFormType == 0x3f)
        {
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(apForm);
            if (tes_2->TES_IsCellLoaded(pCell, true) || tes_2->TES_IsCellInLoadedArea(pCell, false))
            {
                bLoadedOwnerMissing = true;
                if (pCell->TESObjectCELL_IsCombinedObjectRef(*pRef))
                {
                    bFound = true;
                    bLoadedOwnerMissing = false;
                }
            }
        }
        return bFound ? kStop : kContinue;
    }
};

struct FormArray
{
    TESForm** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator
    {
        TESForm** p;
        TESForm*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(TESForm** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : data; return r; }
    TESForm** end() { return size == 0 ? 0 : data + size; }

    ForEachResult BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(OwnerCellChecker& arFunctor);
};

ForEachResult FormArray::BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(OwnerCellChecker& arFunctor)
{
    iterator it = begin();
    TESForm** itEnd = end();
    ForEachResult eResult = kContinue;
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker

// @f4 0x1403762b0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSLargeRefData {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BGSLargeRefData {
// The large-reference data of one cell.  src: modding community (Buffout 4 PDB, name)
struct REF_CELL_DATA;
}

// Removes overlapping large-reference data.  src: modding community (Buffout 4 PDB, name)
struct OverlapRefDataRemoverFunc {
    // OverlapRefDataRemoverFunc::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult OverlapRefDataRemoverFunc_operator_call(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data);

    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data)
    {
        return OverlapRefDataRemoverFunc_operator_call(data);
    }
};

namespace BSContainer {
// Calls a functor with the key of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachKeyFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(key); }

    F& functor;
};

// Calls a functor with the value of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachValueFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(value); }

    F& functor;
};
}

// A hash table: cell ids to large reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class LargeRefTable {
public:
    struct Entry {
        uint32_t key;
        BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachValueFunctor<uint,BSTArray<BGSLargeRefData::REF_CELL_DATA,  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSLargeRefData(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void LargeRefTable::BSTScatterTableBase_ForEachImpl_BGSLargeRefData<BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>>(BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSLargeRefData

// @f4 0x140376350
namespace ns_ExtraLargeRefOwnerCells_ForEachOwner_OwnerCellChecker {
extern BSSpinLock ExtraLargeRefOwnerCells_Lock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct GlobalLock
{
    GlobalLock() throw() { BSSpinLock_Lock(&ExtraLargeRefOwnerCells_Lock, 0); }
    ~GlobalLock() throw()
    {
        uint32_t expected = ExtraLargeRefOwnerCells_Lock.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            ExtraLargeRefOwnerCells_Lock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ExtraLargeRefOwnerCells_Lock.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ExtraLargeRefOwnerCells_Lock.lockCount);
        }
    }
};

struct Inner
{
    void BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(void* arg) throw();
};

struct Owner
{
    char pad00[0x18];
    Inner inner;      // 0x18

    void ExtraLargeRefOwnerCells_ForEachOwner_OwnerCellChecker(void* arg);
};

void Owner::ExtraLargeRefOwnerCells_ForEachOwner_OwnerCellChecker(void* arg)
{
    GlobalLock guard;
    inner.BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_OwnerCellChecker(arg);
}
}   // namespace ns_ExtraLargeRefOwnerCells_ForEachOwner_OwnerCellChecker

// @f4 0x1403763c0
namespace ns_BSContainer_ForEachValue {
// Calls a functor on every value of a hash map until it asks to stop.

template <class T, class Allocator>
class BSTArray;

class BGSLargeRefData {
public:
    struct REF_CELL_DATA;
};

namespace BSContainer {
// What a visitor returns: keep walking or stop.  src: reasoned name
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Removes the overlapping large-reference data held in one array.  src: modding community
class OverlapRefDataRemoverFunc {
public:
    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* cells);
};

// The scatter table policy of BSTHashMap.  src: modding community
struct BSTDefaultScatterTable;

// A hash map stored as a scatter table; a slot is free while its `next` is null.  src: modding community
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    // Walks the used slots of the table.
    struct Iterator {
        Iterator(Entry* first, uint32_t count) : current(0), end(0)
        {
            if (first) {
                current = first;
                end = first + count;
                SkipFree();
            }
        }

        bool OnFreeSlot() const { return current < end && !current->next; }
        void SkipFree()
        {
            while (OnFreeSlot()) {
                ++current;
            }
        }
        Iterator& operator++()
        {
            do {
                ++current;
            } while (OnFreeSlot());
            return *this;
        }

        Entry* current;
        Entry* end;
    };

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const { return entries ? entries + capacity : 0; }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint64_t sentinel;
    uint64_t allocator;
    Entry* entries;
};

namespace BSContainer {
// src: PC_PDB_2019 0x1403763c0
template <class Key, class Value, class Table, class Func>
void ForEachValue(const BSTHashMap<Key, Value, Table>& map, Func& func)
{
    typename BSTHashMap<Key, Value, Table>::Iterator it = map.begin();
    typename BSTHashMap<Key, Value, Table>::Entry* last = map.end();
    ForEachResult result = kContinue;
    for (; it.current != last && result == kContinue; ++it) {
        result = func(it.current->value);
    }
}

template void ForEachValue<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable, OverlapRefDataRemoverFunc>(
    const BSTHashMap<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>& map,
    OverlapRefDataRemoverFunc& func);
}
}   // namespace ns_BSContainer_ForEachValue

// @f4 0x140376460
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData

// @f4 0x1403764d0
namespace ns_BSTScatterTableKernel_GetAt_BGSLargeRefData {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_BGSLargeRefData(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLargeRefData

// @f4 0x140376570
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BGSLargeRefData_REF_CELL_DATA {
struct Node {
    uint8_t unknown0[8];
    void* f8;
    void* f10;
};

struct Cont {
    uint8_t unknown0[4];
    int count;
    int f8;
    int fC;
    uint8_t unknown10[0x10];
    Node* list;
};

struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Invokes the callback on each active node, optionally returns the list to the cache, and syncs the counts.
void BSTScatterTableBase_KillTable_uint_BSTArray_BGSLargeRefData_REF_CELL_DATA(Cont* cont, void (*cb)(Node*, void*), bool releaseFlag)
{
    Node* node = cont->list;
    if (node) {
        int i = cont->count;
        if (i != 0) {
            do {
                --i;
                if (node->f10) {
                    cb(node, &node->f8);
                    node->f10 = 0;
                }
                ++node;
            } while (i != 0);
        }
        if (releaseFlag) {
            Node* head = cont->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, head, 0);
            cont->count = 0;
            cont->list = 0;
        }
    } else {
        cont->count = 0;
    }
    int c = cont->count;
    cont->f8 = c;
    cont->fC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BGSLargeRefData_REF_CELL_DATA

// @f4 0x140376630
namespace ns_BSTScatterTableBase_KillTable_QueuedPromoteLargeReferencesTask {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class RefTarget
{
public:
	virtual ~RefTarget() throw();
	char pad08[0x30 - 8];
	volatile long refCount;        // 0x30
};

struct Entry
{
	void* key;                     // 0x00
	RefTarget* value;    // 0x08
	void* next;                    // 0x10: null when the slot is empty
};

struct Table
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry* entries;      // 0x20

	void BSTScatterTableBase_KillTable_QueuedPromoteLargeReferencesTask(void (*destroyKey)(Entry*, RefTarget**), bool freeStorage);
};

void Table::BSTScatterTableBase_KillTable_QueuedPromoteLargeReferencesTask(void (*destroyKey)(Entry*, RefTarget**), bool freeStorage)
{
	Entry* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					destroyKey(entry, &entry->value);
					RefTarget* v = entry->value;
					entry->next = 0;
					if (v && AtomicDecrement(&v->refCount) == 0)
						delete v;
				}
				++entry;
			} while (n);
		}
		if (freeStorage)
		{
			Entry* storage = entries;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedPromoteLargeReferencesTask

// @f4 0x140376710
namespace ns_BSTScatterTableBase_KillTable_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSContainer {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSContainer(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSContainer

// @f4 0x140376830
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor

// @f4 0x1403769a0
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor {
struct RefObj {
    virtual ~RefObj();
    uint64_t unk08[5];
    volatile long refCount;
};

struct Ptr {
    RefObj* ptr;

    __forceinline Ptr& operator=(const Ptr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr(const Ptr& other) : ptr(other.ptr) {
        RefObj* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    Ptr value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const Ptr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Ptr* value);
};

// src: PC_PDB_2019 0x1403769a0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Ptr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor

// @f4 0x140376b70
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSLargeRefData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSLargeRefData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData

// @f4 0x140376c00
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableKernel {
struct Entry;
struct FormReference;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key,
                   const FormReference& value, void* insertionResult);
void BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask(FormTable* table);

inline uint32_t HashFormKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableKernel(FormTable* table, const uint32_t& key,
                   const FormReference& value, void* insertionResult)
{
    const uint32_t hash = HashFormKey(key);
    while (!BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor(table, table->entries, hash, key, value, insertionResult))
        BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableKernel

// @f4 0x140376c90
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor_uint {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140376cf0
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x140376d10
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_ctor

// @f4 0x140376fe0
namespace ns_QueuedPromoteLargeReferencesTask_ctor {
class TESObjectCELL;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_NORMAL = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY priority, bool flag);
    virtual void Run();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct PromoteArray
{
    PromoteArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESObjectCELL* apOwner)
        : IOTask(IO_TASK_PRIORITY_NORMAL, true)
        , references()
        , largeReferences()
        , owner(apOwner)
    {
    }

    virtual void Run();

    PromoteArray references;
    PromoteArray largeReferences;
    TESObjectCELL* owner;
};

class QueuedPromoteLargeReferencesTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner);
    virtual void Run();
};

// src: PC_PDB_2019 0x140376fe0
QueuedPromoteLargeReferencesTask::QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner)
    : QueuedPromoteReferencesTask(apOwner)
{
}
}   // namespace ns_QueuedPromoteLargeReferencesTask_ctor

// @f4 0x140377060
namespace ns_QueuedPromoteReferencesTask_ctor {
// src: PC_PDB_2019 0x140377060

class TESForm;
struct UnloadedRefData;
class TESObjectREFR;

void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayBase_ctor(void* apThis);

enum IO_TASK_PRIORITY
{
    kIOTaskPriorityTwo = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abFlag);
    virtual void Unk00();

private:
    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
    uint64_t m_unk20; // +0x20
    uint64_t m_unk28; // +0x28
    uint64_t m_unk30; // +0x30
    uint64_t m_unk38; // +0x38
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&m_kAllocator);
        BSTArrayBase_ctor(&m_kBase);
    }

private:
    Allocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;   // +0x10
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner);

private:
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;     // +0x40
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> PromotedRefsArray; // +0x58
    TESForm* pOwner;                                                   // +0x70
};

QueuedPromoteReferencesTask::QueuedPromoteReferencesTask(TESForm* apOwner)
    : IOTask(kIOTaskPriorityTwo, true)
{
    pOwner = apOwner;
}
}   // namespace ns_QueuedPromoteReferencesTask_ctor

// @f4 0x1403770d0
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_dtor {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLargeRefData_REF_CELL_DATAArray::BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x140377190
namespace ns_BSTScatterTableBase_dtor_BGSLargeRefData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

inline void ReleaseTableStorage(void* storage) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
}

struct ShutdownEntry;
void BSTScatterTableKernel_NoOpFunctor_BGSLargeRefData(ShutdownEntry*, void**);

struct ShutdownEntry {
    void* key;
    void* value;
    ShutdownEntry* next;

    void Clear() {
        if (next) {
            BSTScatterTableKernel_NoOpFunctor_BGSLargeRefData(this, &value);
            next = nullptr;
        }
    }
};

struct ShutdownTable {
    uint32_t allocatorState;
    struct Bounds {
        uint32_t capacity;
        uint32_t freeCount;
    } bounds;
    uint32_t freeHint;
    void* endOfChain;
    void* allocatorContext;
    ShutdownEntry* entries;

    void BSTScatterTableBase_dtor_BGSLargeRefData();
};

void ShutdownTable::BSTScatterTableBase_dtor_BGSLargeRefData() {
    ShutdownEntry* entry = entries;
    if (entry) {
        uint32_t remaining = bounds.capacity;
        if (remaining) {
            do {
                --remaining;
                entry->Clear();
                ++entry;
            } while (remaining);
        }

        ReleaseTableStorage(entries);
        bounds.capacity = 0;
        bounds.freeCount = 0;
        entries = nullptr;
        freeHint = 0;
    } else {
        bounds.capacity = 0;
        bounds.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSLargeRefData

// @f4 0x140377250
namespace ns_BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

class QueuedResource
{
public:
    virtual ~QueuedResource();
    uint8_t unk08[0x28];
    long refCount;  // 30
};

struct ResourceEntry;
void BSTScatterTableKernel_NoOpFunctor_QueuedPromoteLargeReferencesTask(ResourceEntry* entry, QueuedResource** value);

struct ResourceEntry
{
    uint64_t key;              // 00
    QueuedResource* value;     // 08
    ResourceEntry* next;       // 10
};

struct ResourceTable
{
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ResourceEntry* sentinel;   // 10
    void* allocator;           // 18
    ResourceEntry* entries;    // 20

    void FreeMemory(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    void BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask();
};

// Releases every occupied entry and frees the entry storage.
void ResourceTable::BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask()
{
    ResourceEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_QueuedPromoteLargeReferencesTask(entry, &entry->value);
                QueuedResource* value = entry->value;
                entry->next = 0;
                if (value)
                {
                    long count = _InterlockedDecrement(&value->refCount);
                    if (count == 0)
                        delete value;
                }
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_QueuedPromoteLargeReferencesTask

// @f4 0x140377410
namespace ns_NiPointer_QueuedPromoteLargeReferencesTask_operator_assign {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_QueuedPromoteLargeReferencesTask_operator_assign(RefCounted** apThis, RefCounted* const* apOther)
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
}   // namespace ns_NiPointer_QueuedPromoteLargeReferencesTask_operator_assign

// @f4 0x1403774c0
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSLargeRefData {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_BGSLargeRefData(Alloc* self, void* unused, Alloc* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSLargeRefData

// @f4 0x140377540
namespace ns_OverlapRefDataRemoverFunc_operator_call {
struct KeyedItem {
    uint32_t key;
    uint32_t value;
};

struct KeyedArray {
    BSTArrayHeapAllocator alloc;    // data +0, capacity +8
    BSTArrayBase count;             // size +0x10
};

int OverlapRefDataRemoverFunc_operator_call(const uint32_t* key, KeyedArray* array)
{
    if (array) {
        uint32_t n = array->count.size;
        for (uint32_t i = 0; i < n; ++i) {
            KeyedItem* items = (KeyedItem*)array->alloc.data;
            if (items[i].key == *key) {
                uint32_t remaining = array->count.size - i - 1;
                uint32_t moved = remaining < 1 ? remaining : 1;
                array->count.MoveItems(items, i, array->count.size - moved, moved, 8);
                --array->count.size;
                --i;
                --n;
            }
        }
    }
    return 1;
}
}   // namespace ns_OverlapRefDataRemoverFunc_operator_call

// @f4 0x1403775f0
namespace ns_OwnerCellChecker_operator_call {
struct Form {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct State {
    void* unk00;
    bool unk08;
};

extern "C" void* tes_2;

bool TES_IsCellLoaded(void* manager, Form* form, bool flag);
bool TES_IsCellInLoadedArea(void* manager, Form* form, bool flag);
bool TESObjectCELL_IsCombinedObjectRef(Form* form, void* arg);

int OwnerCellChecker_operator_call(State* state, Form* form)
{
    bool succeeded = false;
    if (form != 0 && form->type == 0x3f)
    {
        if (TES_IsCellLoaded(tes_2, form, true) ||
            TES_IsCellInLoadedArea(tes_2, form, false))
        {
            state->unk08 = true;
            if (TESObjectCELL_IsCombinedObjectRef(form, state->unk00))
            {
                succeeded = true;
                state->unk08 = false;
            }
        }
    }
    return !succeeded;
}
}   // namespace ns_OwnerCellChecker_operator_call

// @f4 0x140377670
namespace ns_BSTArray_scalar_deleting_dtor_BGSLargeRefData {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BGSLargeRefData(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BGSLargeRefData

// @f4 0x1403776f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLargeRefData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSLargeRefData(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSLargeRefData(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLargeRefData

// @f4 0x140377740
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QueuedPromoteLargeReferencesTask {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Object counted at 0x30 and deleted through its first virtual (the deleting destructor).
class SharedResource
{
public:
    virtual void DeleteThis(uint32_t flags);

    uint8_t pad08[0x28];
    volatile long refCount;  // 0x30
};

// Counted pointer to a shared resource.
struct ResourcePointer
{
    ~ResourcePointer()
    {
        SharedResource* current = resource;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    SharedResource* resource;
};

// Heap-allocated reference to a shared resource with a cached view.
struct ResourceHandle
{
    ~ResourceHandle() { view = 0; }

    void* unk00;
    ResourcePointer resource;  // 0x08
    void* view;                // 0x10

    ResourceHandle* BSTScatterTableEntry_scalar_deleting_dtor_QueuedPromoteLargeReferencesTask(uint32_t flags);
};

// Deleting destructor: drops the view and the resource reference, then frees the handle when asked to.
ResourceHandle* ResourceHandle::BSTScatterTableEntry_scalar_deleting_dtor_QueuedPromoteLargeReferencesTask(uint32_t flags)
{
    this->~ResourceHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QueuedPromoteLargeReferencesTask

// @f4 0x1403777c0
namespace ns_QueuedPromoteLargeReferencesTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteLargeReferencesTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedPromoteLargeReferencesTask_scalar_deleting_dtor

// @f4 0x140377830
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_Add

// @f4 0x140377890
namespace ns_BSTArray_AddUninitialized_BGSLargeRefData {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLargeRefData_REF_CELL_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSLargeRefData

// @f4 0x1403778d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLargeRefData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>>
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSLargeRefData(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSLargeRefData(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLargeRefData

// @f4 0x140377920
namespace ns_BSTScatterTableHeapAllocator_Allocate_QueuedPromoteLargeReferencesTask {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>: one slot of the hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>>
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_QueuedPromoteLargeReferencesTask(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerQueuedPromoteLargeReferencesTaskEntryAllocator::BSTScatterTableHeapAllocator_Allocate_QueuedPromoteLargeReferencesTask(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(UintNiPointerQueuedPromoteLargeReferencesTaskEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_QueuedPromoteLargeReferencesTask

// @f4 0x1403779b0
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_Clear {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLargeRefData_REF_CELL_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_Clear

// @f4 0x140377a40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLargeRefData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLargeRefData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLargeRefData

// @f4 0x140377a80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_QueuedPromoteLargeReferencesTask {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_QueuedPromoteLargeReferencesTask(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_QueuedPromoteLargeReferencesTask

// @f4 0x140377b40
namespace ns_QueuedPromoteLargeReferencesTask_Finish {
extern void* pIOManager_2;
void QueuedPromoteReferencesTask_Finish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void QueuedPromoteLargeReferencesTask_Finish(void* apArg1)
{
    QueuedPromoteReferencesTask_Finish(apArg1);
    IOManager_AddPostProcessTask(pIOManager_2, apArg1);
}
}   // namespace ns_QueuedPromoteLargeReferencesTask_Finish

// @f4 0x140377b90
namespace ns_BSTHashMapBase_GetAt_QueuedPromoteLargeReferencesTask {
// BSTHashMapBase_GetAt_QueuedPromoteLargeReferencesTask: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSLargeRefData(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_QueuedPromoteLargeReferencesTask(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_QueuedPromoteLargeReferencesTask(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSLargeRefData(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTHashMapBase_GetAt_QueuedPromoteLargeReferencesTask

// @f4 0x140377bf0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData_2(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSLargeRefData_BGSLargeRefData_2

// @f4 0x140377c50
namespace ns_BSTScatterTableKernel_GetAt_BGSLargeRefData_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSLargeRefData_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSLargeRefData_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLargeRefData_2

// @f4 0x140377cb0
namespace ns_BSTScatterTableBase_GetAtImpl_BGSLargeRefData {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BGSLargeRefData(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSLargeRefData

// @f4 0x140377d40
namespace ns_BSTScatterTableBase_GetAtImpl_QueuedPromoteLargeReferencesTask {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry;
struct MapValue;

// Hash map keyed by 32-bit values; the bucket array sits at 0x20.
struct HashMap
{
    uint8_t header[0x20];
    HashEntry* entries;  // 0x20

    bool BSTScatterTableKernel_GetAt_BGSLargeRefData(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue** value);
    bool BSTScatterTableBase_GetAtImpl_QueuedPromoteLargeReferencesTask(const uint32_t* key, MapValue** value);
};

// Hashes the key and looks it up, copying the value out on success.
bool HashMap::BSTScatterTableBase_GetAtImpl_QueuedPromoteLargeReferencesTask(const uint32_t* key, MapValue** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_BGSLargeRefData(entries, hash, key, value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_QueuedPromoteLargeReferencesTask

// @f4 0x140377d90
namespace ns_QueuedPromoteLargeReferencesTask_GetDescription {
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern "C" const char str_QueuedPromoteLargeReferencesTask_for_i_i[];

struct Target_QueuedPromoteLargeReferencesTask_GetDescription {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual const char* GetName();  // +0x1d0

    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;  // +0x14
};

uint32_t TESObjectCELL_GetDataY(Target_QueuedPromoteLargeReferencesTask_GetDescription* target);
uint32_t TESObjectCELL_GetDataX(Target_QueuedPromoteLargeReferencesTask_GetDescription* target);

struct Owner_QueuedPromoteLargeReferencesTask_GetDescription {
    uint8_t unk00[0x70];
    Target_QueuedPromoteLargeReferencesTask_GetDescription* target;  // +0x70
};

bool QueuedPromoteLargeReferencesTask_GetDescription(Owner_QueuedPromoteLargeReferencesTask_GetDescription* owner, char* buffer, uint32_t size)
{
    Target_QueuedPromoteLargeReferencesTask_GetDescription* target = owner->target;
    uint32_t value = target->value;
    FormatTextBuffer(buffer, size, str_QueuedPromoteLargeReferencesTask_for_i_i, TESObjectCELL_GetDataX(target), TESObjectCELL_GetDataY(target), target->GetName(), value);
    return true;
}
}   // namespace ns_QueuedPromoteLargeReferencesTask_GetDescription

// @f4 0x140377e20
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLargeRefData {
// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLargeRefData

// @f4 0x140377e80
namespace ns_BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask {
// BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>: one slot of the hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<QueuedPromoteLargeReferencesTask>: the counts of a hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerQueuedPromoteLargeReferencesTaskEntry* UintNiPointerQueuedPromoteLargeReferencesTaskEntryKernel::BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entries)
{
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask

// @f4 0x140377fa0
namespace ns_BSTArray_InitialReserve_BGSLargeRefData {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BGSLargeRefData(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BGSLargeRefData

// @f4 0x140378030
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_MoveItems {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSLargeRefData_REF_CELL_DATAArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_MoveItems

// @f4 0x140378060
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLargeRefData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLargeRefData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLargeRefData

// @f4 0x140378070
namespace ns_BSTScatterTableKernel_NoOpFunctor_QueuedPromoteLargeReferencesTask {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_QueuedPromoteLargeReferencesTask()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_QueuedPromoteLargeReferencesTask

// @f4 0x140378080
namespace ns_QueuedPromoteLargeReferencesTask_PostProcess {
struct QueuedPromoteLargeReferencesTask;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct QueuedPromoteLargeReferencesTask
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0x8];
    unsigned int m68;
    uint8_t pad6c[0x4];
    Object5* m70;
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
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void* vf132(int);
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0x97];
    void* mb8;
    uint8_t padc0[0x40];
    void* m100;
};

struct Object3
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
    virtual void vf45(unsigned char);
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0x87];
    Object6* mc8;
};

struct Object6
{
    uint8_t pad0[0x258];
    unsigned char m258;
};

extern void* tes_2;
void* TESObjectCELL_GetWorldSpace(void*);
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* ExtraDataList_AddLargeRefOwnerCell(void*, void*);
void* TES_GetSkyCell(void*);
void* BGSLargeRefData_IsLargeRef(void*);
void BGSLargeRefData_ClearPromoteTask(void*, void*);
unsigned char TESObjectCELL_IsCombinedObjectRef(void*, void*);
void* TESWorldSpace_AddToSky(void*, void*);

void QueuedPromoteLargeReferencesTask_PostProcess(QueuedPromoteLargeReferencesTask* apThis)
{
    Object5* lrd = apThis->m70;
    void* skyCell = TES_GetSkyCell(tes_2);
    void* nullRef = 0;
    unsigned int i = (unsigned int)(uintptr_t)nullRef;
    if (apThis->m68 > (unsigned int)(uintptr_t)nullRef)
    {
        do
        {
            void* spref = nullRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((uint8_t*)apThis->m58 + ((unsigned __int64)i) * 4, &spref);
            Object2* refr = (Object2*)spref;
            if (spref != 0)
            {
                BGSLargeRefData_IsLargeRef(spref);
                ExtraDataList_AddLargeRefOwnerCell(refr->m100, lrd);
                if (refr->mb8 != skyCell && skyCell != 0)
                {
                    void* worldSpace = TESObjectCELL_GetWorldSpace(skyCell);
                    TESWorldSpace_AddToSky(worldSpace, refr);
                }
                Object3* refrBase = refr->vf140();
                if (refrBase != 0)
                {
                    unsigned char combined = TESObjectCELL_IsCombinedObjectRef(lrd, refr);
                    if (combined != 0)
                    {
                        Object3* combinedBase = refr->vf140();
                        combinedBase->vf45(1);
                        refr->vf132(0);
                    }
                }
                Object4* sub = (Object4*)((uint8_t*)refr + 0x20);
                long result12 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        } while (++i < apThis->m68);
    }
    if ((lrd->m40 & 1) == 0 && lrd->mc8 != 0)
    {
        BGSLargeRefData_ClearPromoteTask(&lrd->mc8->m258, lrd);
        return;
    }
}
}   // namespace ns_QueuedPromoteLargeReferencesTask_PostProcess

// @f4 0x1403782a0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSLargeRefData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSLargeRefData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLargeRefData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403783b0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403784e0
namespace ns_BSTHashMapBase_Remove_QueuedPromoteLargeReferencesTask {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_QueuedPromoteLargeReferencesTask(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_QueuedPromoteLargeReferencesTask

// @f4 0x140378530
namespace ns_BSTScatterTableKernel_Remove_QueuedPromoteLargeReferencesTask {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_QueuedPromoteLargeReferencesTask(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_QueuedPromoteLargeReferencesTask

// @f4 0x140378550
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_RemoveFast {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSLargeRefData_REF_CELL_DATAArray::BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
    size -= count;
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1403785b0
namespace ns_BSTScatterTableBase_RemoveImpl_QueuedPromoteLargeReferencesTask {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_QueuedPromoteLargeReferencesTask(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_QueuedPromoteLargeReferencesTask

// @f4 0x140378600
namespace ns_BSTArray_SetAllocSize_BGSLargeRefData {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSLargeRefData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSLargeRefData(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSLargeRefData

// @f4 0x140378670
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLargeRefData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTScatterTableHeapAllocator

// @f4 0x1403787c0
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QueuedPromoteLargeReferencesTask(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_BSTScatterTableHeapAllocator

// @f4 0x140378910
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSLargeRefData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_BGSLargeRefData_REF_CELL_DATA_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSLargeRefData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_BGSLargeRefData_2

// @f4 0x1403789a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_QueuedPromoteLargeReferencesTask {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_QueuedPromoteLargeReferencesTask(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_QueuedPromoteLargeReferencesTask_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_QueuedPromoteLargeReferencesTask(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_QueuedPromoteLargeReferencesTask

// @f4 0x140378a30
namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSLargeRefData_REF_CELL_DATA_BSTArrayHeapAllocator_SetSize

// @f4 0x1429cac00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLargeRefData {
extern unsigned char EmptyIdentifierSC_BGSLargeRefData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLargeRefData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLargeRefData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLargeRefData

// @f4 0x142b68030
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLargeRefData {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLargeRefData()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLargeRefData
