// Functions of shared/facegen/BGShkPhonemeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include <atomic>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "shared/BShkNonTransformController.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/IBSTCreator.h"
#include "shared/OwnerStandIn.h"
#include "BSFixedString.h"
#include "types/NiRTTI.h"
#include "BSTSingletonImplicit.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140666780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGShkPhonemeController_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGShkPhonemeController_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGShkPhonemeController_lambda_3917b636_operator_call

// @f4 0x1406667d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGShkPhonemeController_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGShkPhonemeController_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGShkPhonemeController_lambda_4b841932_operator_call

// @f4 0x1406668e0  shared/facegen/BGShkPhonemeController.cpp:155
namespace ns_BGShkPhonemeController_Init {
// The phoneme source data passed in by the caller.  src: layout derived from the
// field offsets used by this function.
struct ConstructionInfo {
    void*    rName;   // 0x00
    void*    pRoot;   // 0x08
    uint32_t uiSource;  // 0x10
    uint32_t field_14;  // 0x14
    uint32_t field_18;  // 0x18
    uint32_t field_1C;  // 0x1C
    uint32_t field_20;  // 0x20
    uint32_t field_24;  // 0x24
    uint32_t field_28;  // 0x28
    uint32_t field_2C;  // 0x2C
    uint32_t field_30;  // 0x30
    uint8_t  field_34;  // 0x34
};

struct BGShkPhonemeController;

// First three slots are unused here; slot 3 receives the phoneme setup data.
struct BGShkPhonemeControllerVTable {
    void* slot0;
    void* slot1;
    void* slot2;
    void (*FindTarget)(BGShkPhonemeController* self, void* data, void* field8);
};

struct BGShkPhonemeController {
    BGShkPhonemeControllerVTable* vtable;  // 0x00
    uint32_t uiSource;                      // 0x08
    uint32_t field_C;                      // 0x0C
    uint32_t field_10;                     // 0x10
    uint32_t field_14;                     // 0x14
    uint32_t field_18;                     // 0x18
    uint32_t field_1C;                     // 0x1C
    uint16_t nTarget;                     // 0x20
};

extern "C" uint16_t BSFaceGenUtils_GetFaceGenMorphFromText(void* arg);

bool BGShkPhonemeController_Init(BGShkPhonemeController* pThis, ConstructionInfo* arCInfo)
{
    pThis->uiSource = arCInfo->uiSource;
    pThis->vtable->FindTarget(pThis, (char*)arCInfo + 0x54, arCInfo->pRoot);
    if (arCInfo->field_34) {
        pThis->nTarget = BSFaceGenUtils_GetFaceGenMorphFromText(&arCInfo->field_34);
        return true;
    }
    return false;
}
}   // namespace ns_BGShkPhonemeController_Init

// @f4 0x140666940  shared/facegen/BGShkPhonemeController.cpp:185
namespace ns_BGShkPhonemeController_FindTarget {

// NiRefObject.h is layout-only for the reference count; BSFixedString.h has no members yet, so the
// string handle is declared here with the members this controller uses.
class BSFixedString  // src: CommonLibF4
{
public:
    BSFixedString(const char* apString) throw();                 // Q14: nothrow callees
    BSFixedString& operator=(BSFixedString&& arString) throw();  // Q14: nothrow callees
    ~BSFixedString() throw();                                    // Q14: nothrow callees
    const char* pData;
};

extern const NiRTTI BSFaceGenNiNode_ms_RTTI;   // BSFaceGenNiNode::ms_RTTI


class NiObject : public NiRefObject  // src: CommonLibF4
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return true;
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
    {
        if (!apObject)
            return false;
        return apObject->IsKindOf(apRTTI);
    }
};

class NiAVObject : public NiObject  // src: PDB 1.10.155
{
public:
};

template <class T>
class NiPointer  // src: CommonLibF4
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BShkNonTransformController  // src: PDB 1.10.155
{
public:
    virtual ~BShkNonTransformController();
    virtual void Init();
    virtual void Sync();
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x8
    unsigned char pad_000c[0x4];
    NiPointer<NiAVObject> spTarget;     // 0x10 (the base declares NiPointer<NiRefObject>)
};

class BShkFloatController : public BShkNonTransformController  // src: PDB 1.10.155
{
public:
};

class BGShkPhonemeController : public BShkFloatController  // src: PDB 1.10.155
{
public:
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    BSFixedString TargetName;
    unsigned short nTarget;
    short iTargetState;
};

// Moves the phoneme controller onto apRoot (or onto the face gen node when apName is "F") and keeps
// the target string and the countdown state in step with the base controller's lookup.
// src: PC_PDB_2019 0x140666940
bool BGShkPhonemeController::FindTarget(const char* apName, NiAVObject* apRoot)
{
    if (_stricmp(apName, "F") == 0)
        apName = "BSFaceGenNiNodeSkinned";

    // The base looks the name up; a phoneme target has to be a BSFaceGenNiNode to stay attached.

    bool bres = BShkNonTransformController::FindTarget(apName, apRoot);
    if (bres)
    {
        iTargetState = -1;
        bres = NiObject::IsKindOf(&BSFaceGenNiNode_ms_RTTI, spTarget.m_pObject);
        if (!bres)
            spTarget = 0;
    }
    else
    {
        // Nothing found yet: hold the countdown and keep the current root as a provisional target.
        iTargetState--;
        if (iTargetState >= 1)
        {
            spTarget = apRoot;
            TargetName = BSFixedString(apName);
        }
        else
        {
            spTarget = 0;
            iTargetState = 0;
        }
    }
    return bres;
}
}   // namespace ns_BGShkPhonemeController_FindTarget

// @f4 0x140666b00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BShkNonTransformController {

struct BSTScatterTableEntry {
    FixedString Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

void BSFixedString_dtor(FixedString* name);

struct NameTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    BSTScatterTableEntry* endOfChain;
    BSTScatterTableEntry inlineEntries[32];
    BSTScatterTableEntry* entries;
};

typedef void (*ReleaseEntry)(FixedString& name, void*& value);

void BSTScatterTableBase_KillTable_BShkNonTransformController(NameTable* table, ReleaseEntry aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->capacity;
        if (uisize) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry->Key, pentry->Value);
                    pentry->pNext = 0;
                    BSFixedString_dtor(&pentry->Key);
                }
                ++pentry;
            } while (uisize);
        }

        if (abFreeMemory) {
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }

    const uint32_t capacity = table->capacity;
    table->freeCount = capacity;
    table->nextFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BShkNonTransformController

// @f4 0x140666ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry
{
	BSFixedString Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry* pNext;     // 10

	BSTScatterTableEntry(const BSFixedString& a_key, void* const& a_value, BSTScatterTableEntry* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BShkNonTransformController(BSTScatterTableEntry* a_entry, BSTScatterTableEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry* m_eolPtr;   // 10

	BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BShkNonTransformController(BSTScatterTableEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry* Find(BSTScatterTableEntry* a_start, const BSFixedString& a_key) const
	{
		BSTScatterTableEntry* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(BSTScatterTableEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(BSTScatterTableEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkNonTransformController(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BShkNonTransformController(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BShkNonTransformController(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController

// @f4 0x140666d10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController {
void BSCRC32_GenerateCRC_uint64(uint32_t* crc, const void* key, uint32_t seed); // CRC-32 of a pointer

// src: modding community (BSTHashMap)
struct BSTScatterTableBase
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(void* const* key, void* value, void* extra);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(void* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_BShkNonTransformController();                                                                       // grows the table

    uint8_t unk000[0x318];
    void*   pTable; // 0x318
};

// insert: retries after growing the table until the entry fits.
void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(void* const* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(pTable, h, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BShkNonTransformController();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController

// @f4 0x140666db0  bssystem/bstcreatefactory.h:124
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const AutoRegisterFactory_vftable_BGShkPhonemeController;
// vtable of AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const AutoRegisterCreator_vftable_BGShkPhonemeController;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BShkNonTransformController();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BShkNonTransformController
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGShkPhonemeController(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGShkPhonemeController;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BShkNonTransformController()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGShkPhonemeController;
    return creator;
}

// @f4 0x140666e00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGShkPhonemeController {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const AutoRegisterFactory_vftable_BGShkPhonemeController;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BShkNonTransformController();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// (constructor): registers the creator under its key with the BShkNonTransformController factory manager.
const void** AutoRegisterFactory_BGShkPhonemeController(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGShkPhonemeController;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BShkNonTransformController()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGShkPhonemeController

// @f4 0x140666f00  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BShkNonTransformController(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}

// @f4 0x140666f30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BShkNonTransformController {
struct BSFixedString
{
    void BSFixedString_ctor_2(const char* text); // constructor

    const char* pData;
};

struct BSTScatterTableEntry
{
    BSTScatterTableEntry* BSTScatterTableEntry_ctor_BShkNonTransformController(void* value, const char* name, const uint64_t* data);

    BSFixedString Key;  // 0x00
    uint64_t                Value;  // 0x08
    void*                   pNext; // 0x10
};

// Constructor: the name, a copy of the data and the value.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_ctor_BShkNonTransformController(void* apNext, const char* aKey, const uint64_t* aValue)
{
    this->Key.BSFixedString_ctor_2(aKey);
    this->Value = *aValue;
    this->pNext = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkNonTransformController

// @f4 0x140667000  shared/facegen/BGShkPhonemeController.cpp:53
namespace ns_BGShkPhonemeController_ctor {
struct BGShkPhonemeController;

struct BSFixedString
{
	char data[0xa];
};

struct BGShkPhonemeController
{
	void** pVtable;
	unsigned int uiSource;
	char pad0c[0x4];
	unsigned __int64 spTarget;
	BSFixedString TargetName;
	unsigned short iTargetState;
};

extern void* BGShkPhonemeController_vftable[];
void BSFixedString_ctor(void*);

BGShkPhonemeController* BGShkPhonemeController_ctor(BGShkPhonemeController* apThis)
{
	apThis->uiSource = 0;
	apThis->spTarget = 0;
	apThis->pVtable = BGShkPhonemeController_vftable;
	BSFixedString_ctor(&apThis->TargetName);
	apThis->iTargetState = 6;
	return apThis;
}
}   // namespace ns_BGShkPhonemeController_ctor

// @f4 0x1406670f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BShkNonTransformController {
struct Entry {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTScatterTableKernel_NoOpFunctor_BShkNonTransformController(void* self, void** slot);
void BSFixedString_dtor(void* self);

class BSTScatterTableBase {
public:
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x308];
    Entry* pTable;
};

void BSTScatterTableBase_dtor_BShkNonTransformController(BSTScatterTableBase* self)
{
    Entry* e = self->pTable;
    if (e) {
        uint32_t n = self->uiSize;
        while (n != 0) {
            --n;
            if (e->unk10 != 0) {
                BSTScatterTableKernel_NoOpFunctor_BShkNonTransformController(e, &e->unk08);
                e->unk10 = 0;
                BSFixedString_dtor(e);
            }
            ++e;
        }
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = 0;
        self->uiLastFree = 0;
    } else {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkNonTransformController

// @f4 0x140667200
namespace ns_BGShkPhonemeController_dtor {
uint64_t BSFixedString_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BShkNonTransformController_vftable[];

void BGShkPhonemeController_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x18));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BShkNonTransformController_vftable);
    if (value2 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
    return;
}
}   // namespace ns_BGShkPhonemeController_dtor

// @f4 0x1406672a0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiRefObject_operator_assign(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x1406672f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGShkPhonemeController {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BShkNonTransformController>* AutoRegisterCreator_BGShkPhonemeController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGShkPhonemeController

// @f4 0x140667340
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGShkPhonemeController {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BShkNonTransformController>* AutoRegisterFactory_BSTDerivedCreator_BGShkPhonemeController_BShkNonTransformController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* object, uint32_t flags)
{
    object->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGShkPhonemeController

// @f4 0x140667390
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGShkPhonemeController {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BShkNonTransformController>* BSTDerivedCreator_BGShkPhonemeController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGShkPhonemeController

// @f4 0x1406673e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkNonTransformController {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkNonTransformController(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkNonTransformController

// @f4 0x140667440
namespace ns_IBSTCreator_BShkNonTransformController_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BShkNonTransformController> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BShkNonTransformController>* IBSTCreator_BShkNonTransformController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BShkNonTransformController_scalar_deleting_dtor

// @f4 0x140667490
namespace ns_BGShkPhonemeController_scalar_deleting_dtor {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// Destroys the interned string at +0x18.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// The base class's vtable, restored by the destructor.  src: RTTI
extern "C" char BShkNonTransformController_vftable[];  // ??_7BShkNonTransformController@@6B@

// One reference-counted object held by the controller.  src: reasoned name
class NiRefObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();  // vtable slot 1

    long m_uiRefCount;  // +0x08
};

// The controller: a reference-counted object and an interned name.  src: RTTI
struct BGShkPhonemeController {
    void** m_vtable;    // +0x00
    uint8_t m_pad08[8];
    NiRefObject* spTarget;  // +0x10
    void* TargetName;       // +0x18
};

// Destroys the controller and frees its storage when the deleting flag is set.
// src: RTTI (BGShkPhonemeController scalar deleting destructor)
void* DestroyPhonemeController(BGShkPhonemeController* self, unsigned int flags)
{
    BSFixedString_dtor(&self->TargetName);
    self->m_vtable = reinterpret_cast<void**>(BShkNonTransformController_vftable);

    NiRefObject* ref = self->spTarget;
    if (ref != NULL && _InterlockedDecrement(&ref->m_uiRefCount) == 0)
        ref->DeleteThis();

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_BGShkPhonemeController_scalar_deleting_dtor

// @f4 0x140667510
namespace ns_BShkFloatController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BShkFloatController
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* spTarget;
};
extern void* BShkNonTransformController_vftable[];

BShkFloatController* BShkFloatController_scalar_deleting_dtor(BShkFloatController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BShkNonTransformController_vftable;
	if (NiRefObject* p10 = apThis->spTarget)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BShkFloatController_scalar_deleting_dtor

// @f4 0x140667580
namespace ns_BShkNonTransformController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BShkNonTransformController
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* spTarget;
};
extern void* BShkNonTransformController_vftable[];

BShkNonTransformController* BShkNonTransformController_scalar_deleting_dtor(BShkNonTransformController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BShkNonTransformController_vftable;
	if (NiRefObject* p10 = apThis->spTarget)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BShkNonTransformController_scalar_deleting_dtor

// @f4 0x140667600  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkNonTransformController {
struct Owner;
struct Target;

void BSFixedString_ctor_2(FixedString* string, const char* text);

// Named link: a name, its target and the owner.
struct BSTScatterTableEntry
{
    FixedString name;
    Target* Value;  // 0x08
    Owner* pNext;    // 0x10
};

// Builds a link in the given storage, if any.
void BSTScatterTableKernel_ConstructEntry_BShkNonTransformController(BSTScatterTableEntry* apEntry, Owner* apNext, const char* aKey, Target* const* aValue)
{
    if (apEntry)
    {
        BSFixedString_ctor_2(&apEntry->name, aKey);
        apEntry->Value = *aValue;
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkNonTransformController

// @f4 0x140667650  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BGShkPhonemeController {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSFixedString_ctor(void* self) throw();

// src: RTTI (BShkNonTransformController base of BGShkPhonemeController)
class BShkNonTransformController
{
public:
    BShkNonTransformController() throw() : uiSource(0), spTarget_m_pObject(0) {}
    virtual ~BShkNonTransformController();
    uint32_t uiSource;
    uint64_t spTarget_m_pObject;
};

// src: RTTI
class BGShkPhonemeController : public BShkNonTransformController
{
public:
    BGShkPhonemeController() throw()
    {
        BSFixedString_ctor(&sub);
        flags = 6;
    }
    virtual ~BGShkPhonemeController();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint8_t sub[0x8];       // 0x18
    uint8_t pad20[2];
    uint16_t flags;         // 0x22
    uint8_t pad24[4];
};

BShkNonTransformController* BSTDerivedCreator_Create_BGShkPhonemeController()
{
    return new BGShkPhonemeController;
}
}   // namespace ns_BSTDerivedCreator_Create_BGShkPhonemeController

// @f4 0x1406676e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BShkNonTransformController_DESTRUCTOR_DECLARED
#define BShkNonTransformController_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGShkPhonemeController(void*, BShkNonTransformController* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")

// @f4 0x140667700  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BShkNonTransformController {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_BShkNonTransformController();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_BShkNonTransformController()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BShkNonTransformController

// @f4 0x140667710  bsanimation/BShkNonTransformController.h:120
namespace ns_BShkNonTransformController_FindTarget_ConstructionInfo {
struct ConstructionInfo;
class BShkNonTransformController;

struct Member54_Arg1
{
	char data[0x8];
};

struct ConstructionInfo
{
	char pad00[0x8];
	unsigned __int64 pRoot;
	char pad10[0x44];
	Member54_Arg1 k54;
};

class BShkNonTransformController
{

public:
	virtual void V0();
	virtual void Init();
	virtual void Sync();
	virtual void FindTarget(void*, unsigned __int64);
};

void BShkNonTransformController_FindTarget(BShkNonTransformController* apThis, ConstructionInfo* arCInfo)
{
	apThis->FindTarget(&arCInfo->k54, arCInfo->pRoot);
}
}   // namespace ns_BShkNonTransformController_FindTarget_ConstructionInfo

// @f4 0x140667720  shared/facegen/BSFaceGenAnimationData.h:162

struct TargetStruct
{
    uint8_t unk00[0x18];
    float CurrentMorphData[54];
};

extern "C" float BSFaceGenAnimationData_GetMorphValue(TargetStruct* self, uint32_t auiMorph)
{
    if (auiMorph < 0x36)
    {
        return self->CurrentMorphData[auiMorph];
    }

    return -1.0f;
}

// @f4 0x140667740  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkNonTransformController {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BShkNonTransformController(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkNonTransformController

// @f4 0x1406677d0  bsanimation/BShkNonTransformController.h:102
class DispatchSlots {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t FindTarget(uint64_t, uint64_t, uint64_t) = 0;
};

uint8_t BShkNonTransformController_Init(uint64_t self, uint64_t arCInfo, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arCInfo + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arCInfo + 0x8);
    reinterpret_cast<DispatchSlots*>(self)->FindTarget((arCInfo + 0x54), value3, arg4);
    return 1;
}

// @f4 0x140667820  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BShkNonTransformController {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BShkNonTransformController()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BShkNonTransformController

// @f4 0x140667830  shared/facegen/BGShkPhonemeController.cpp:63
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* spTarget;
};

void* BGShkPhonemeController_QFaceGenNiNodeTarget(UnkObject* self) {
    return self->spTarget;
}

// @f4 0x140667840  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140667840
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BShkNonTransformController>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BShkNonTransformController;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BShkNonTransformController), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<BShkNonTransformController>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BShkNonTransformController;
extern uint32_t BSTSingletonImplicit_local_static_guard_BShkNonTransformController;
extern FactoryInstance BSTSingletonImplicit_instance_BShkNonTransformController;
void atexit_BSTSingletonImplicit_instance_BShkNonTransformController();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_BShkNonTransformController;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BShkNonTransformController, 1, 0);
        if (witness == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                witness = BSTSingletonImplicit_initBarrier_BShkNonTransformController;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BShkNonTransformController & 1))
    {
        BSTSingletonImplicit_local_static_guard_BShkNonTransformController |= 1;
        new (&BSTSingletonImplicit_instance_BShkNonTransformController) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BShkNonTransformController);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BShkNonTransformController = 2;
    }
    return BSTSingletonImplicit_instance_BShkNonTransformController;
}

// @f4 0x140667980  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BShkNonTransformController {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BShkNonTransformController(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BShkNonTransformController(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BShkNonTransformController

// @f4 0x1406679a0  bscore/BSTScatterTable.h:916
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BShkNonTransformController(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t uioldsize = oldCap;
        do {
            --uioldsize;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (uioldsize != 0);
    }
}

// @f4 0x140667a60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkNonTransformController(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BShkNonTransformController(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2

// @f4 0x140667bb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC_uint64(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_BShkNonTransformController(void* self);

// The owning object: it keeps a list handle at 0x318.
struct BSTScatterTableBase {
    uint8_t unknown[0x318];
    void* pTable;
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(BSTScatterTableBase* self, void** aKey, void* aValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_uint64(&scratch, *aKey, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController(self, self->pTable, value, aKey, aValue, &out))
        BSTScatterTableBase_Rehash_BShkNonTransformController(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2

// @f4 0x142bb6190
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGShkPhonemeController;
void BSTScatterTableBase_dtor_BShkNonTransformController(void *object);

void atexit_BSTSingletonImplicit_instance_BShkNonTransformController() { BSTScatterTableBase_dtor_BShkNonTransformController(&instance_at_8_BGShkPhonemeController); }

// @f4 0x142bb61a0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BShkNonTransformController_vftable;
extern void* registerPhonemeController;

void atexit_registerPhonemeController()
{
    registerPhonemeController = &IBSTCreator_BShkNonTransformController_vftable;
}
