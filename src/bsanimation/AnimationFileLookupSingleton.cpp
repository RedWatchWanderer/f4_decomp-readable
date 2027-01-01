// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include <string.h>
#include "MemoryManager.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/ChainTarget.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/FixedString.h"
#include "shared/StringView.h"
#include "shared/HeldObject.h"
#include "shared/OwnedObject.h"
#include "shared/StringData.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "shared/SubgraphIdentifier.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "BSTScatterTable.h"

// @f4 0x1416e8770  bsanimation/AnimationFileLookupSingleton.cpp:197
namespace ns_AnimationFileLookupSingleton_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void AnimationFileLookupSingleton_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = AnimationFileLookupSingletonHelper_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper);
    }
}
}   // namespace ns_AnimationFileLookupSingleton_InitSDM

// @f4 0x1416e87a0  bsanimation/AnimationFileLookupSingleton.cpp:202
namespace ns_AnimationFileLookupSingleton_KillSDM {
class AnimationFileLookupSingletonHelper {
public:
    virtual void Destroy(bool releaseStorage);
};
extern AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationFileLookupSingleton_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = nullptr;
    }
}
}   // namespace ns_AnimationFileLookupSingleton_KillSDM

// @f4 0x1416e87d0  bsanimation/AnimationFileLookupSingleton.cpp:218
namespace ns_AnimationFileLookupSingleton_GetProjectRootBehavior {
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

void AnimationFileLookupSingletonHelper_GetProjectRootBehavior(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationFileLookupSingleton_GetProjectRootBehavior(void* arProject, void* arRootBehavior)
{
    AnimationFileLookupSingletonHelper_GetProjectRootBehavior(BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper, arProject, arRootBehavior);
}
}   // namespace ns_AnimationFileLookupSingleton_GetProjectRootBehavior

// @f4 0x1416e87f0  bsanimation/AnimationFileLookupSingleton.cpp:225
namespace ns_AnimationFileLookupSingleton_GetBehaviorProjectFilenames {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
void AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(void*, void*);

void AnimationFileLookupSingleton_GetBehaviorProjectFilenames(void* arProject)
{
    AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper, arProject);
}
}   // namespace ns_AnimationFileLookupSingleton_GetBehaviorProjectFilenames

// @f4 0x1416e8810  bsanimation/AnimationFileLookupSingleton.cpp:232
namespace ns_AnimationFileLookupSingleton_GetSubgraphFilenames {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
void AnimationFileLookupSingletonHelper_GetSubgraphFilenames(void*, void*);

void AnimationFileLookupSingleton_GetSubgraphFilenames(void* arIdentifier)
{
    AnimationFileLookupSingletonHelper_GetSubgraphFilenames(BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper, arIdentifier);
}
}   // namespace ns_AnimationFileLookupSingleton_GetSubgraphFilenames

// @f4 0x1416e8830  bsanimation/AnimationFileLookupSingleton.cpp:97
namespace ns_AnimationFileLookupSingletonHelper_ctor {
struct EightBytes {
    uint32_t unk00;
    uint32_t unk04;
};

struct SinkManager {
    uint64_t unk00;
    uint64_t unk08;
    void* dispatcher;
};

struct AnimationFileLookupSingletonHelper {
    void* setupSinkVtable;
    void* cleanupSinkVtable;
    EightBytes unk10;
    EightBytes unk18;
    uint32_t unk20;
    EightBytes unk24;
    uint32_t mProjectFiles_uiLastFree;
    void* mProjectFiles_pTerminator;
    EightBytes unk38;
    EightBytes mProjectFiles_pTable;
    EightBytes unk48;
    uint32_t unk50;
    EightBytes unk54;
    uint32_t mSubgraphFiles_uiLastFree;
    void* mSubgraphFiles_pTerminator;
    EightBytes unk68;
    EightBytes mSubgraphFiles_pTable;
};

static inline void zeroEight(EightBytes* field)
{
    *(uint64_t*)field = 0;
}

extern uint64_t AnimationFileLookupSingletonHelper_vftable_AnimationDataSetupEvent;
extern uint64_t AnimationFileLookupSingletonHelper_vftable_AnimationDataCleanupEvent;
extern uint64_t BSTScatterTableKernel_deadbeef_BSFixedString_BSTArray;
extern uint64_t BSTScatterTableKernel_deadbeef_SubgraphIdentifier_BSTArray;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent;
extern SinkManager* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern SinkManager* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;

extern "C" SinkManager* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void* type, void* context);
extern "C" SinkManager* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void* type, void* context);
extern "C" void BSTEventSource_AnimationDataSetupEvent_RegisterSink(void* dispatcher, void* sink);
extern "C" void BSTEventSource_AnimationDataCleanupEvent_RegisterSink(void* dispatcher, void* sink);

AnimationFileLookupSingletonHelper* AnimationFileLookupSingletonHelper_ctor(AnimationFileLookupSingletonHelper* self)
{
    void* base = &self->unk10;
    if (base != 0)
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = (char*)base - 0x10;
    else
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = 0;

    self->setupSinkVtable = &AnimationFileLookupSingletonHelper_vftable_AnimationDataSetupEvent;
    (&self->cleanupSinkVtable)[0] = &AnimationFileLookupSingletonHelper_vftable_AnimationDataCleanupEvent;
    zeroEight(&self->unk24);
    self->mProjectFiles_uiLastFree = 0;
    zeroEight(&self->mProjectFiles_pTable);
    (&self->mProjectFiles_pTerminator)[0] = &BSTScatterTableKernel_deadbeef_BSFixedString_BSTArray;
    zeroEight(&self->unk54);
    self->mSubgraphFiles_uiLastFree = 0;
    zeroEight(&self->mSubgraphFiles_pTable);
    (&self->mSubgraphFiles_pTerminator)[0] = &BSTScatterTableKernel_deadbeef_SubgraphIdentifier_BSTArray;

    SinkManager* manager = BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
    if (manager == 0) {
        manager = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = manager;
    }
    BSTEventSource_AnimationDataSetupEvent_RegisterSink(&manager->dispatcher, self);

    SinkManager* manager2 = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (manager2 == 0) {
        manager2 = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = manager2;
    }
    BSTEventSource_AnimationDataCleanupEvent_RegisterSink(&manager2->dispatcher, &self->cleanupSinkVtable);

    return self;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ctor

// @f4 0x1416e8a80  bsanimation/AnimationFileLookupSingleton.cpp:112
namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataSetupEvent {
struct EventSource;
struct EventListener;
struct EventRegistry
{
    // Only the registry address is used here.
};

struct EventBinding
{
    EventSource* rignoreFile;
    EventListener* __this;

    EventBinding(EventSource* eventSource, EventListener* eventListener)
        : rignoreFile(eventSource), __this(eventListener) {}
};


struct Registration
{
    StringView key;
    EventBinding binding;

    Registration(EventSource* source, EventListener* listener) : binding(source, listener) {}
};

struct EventManager
{
    uint8_t managerHeader[0x100];
    EventRegistry registry;
};

extern FixedString ProjectFileInfoRootPathSC;
extern EventManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

EventSource* AnimationSystemUtils_GetDirectoryFileID();
const char* BSFixedString_QString(const FixedString* string);
StringView* BSResource_ID_ctor_char_BSResourceID(StringView* view, const char* text);
void BSResource_EntryDBBase_DirectoryForEachStream_lambda_4e87f40f(EventRegistry* registry, uint32_t key, const EventBinding& binding);

uint32_t AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataSetupEvent(EventListener* listener)
{
    Registration registration(AnimationSystemUtils_GetDirectoryFileID(), listener);
    const char* text = BSFixedString_QString(&ProjectFileInfoRootPathSC);
    StringView* key = BSResource_ID_ctor_char_BSResourceID(&registration.key, text);
    BSResource_EntryDBBase_DirectoryForEachStream_lambda_4e87f40f(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registry, key->length, registration.binding);
    return Continue;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataSetupEvent

// @f4 0x1416e8ae0  bsanimation/AnimationFileLookupSingleton.cpp:155
namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent {
uint8_t * BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(uint8_t *, uint32_t);
void BSFixedString_dtor(uint8_t *);

struct Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent {
    uint32_t unk00;
    uint32_t count;
    uint32_t used;
    uint32_t free;
    uint8_t pad10[0x10];
    uint8_t *data;
};

static __forceinline void ClearA(Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent *pool)
{
    uint8_t *item = pool->data;
    if (item != 0) {
        int n = pool->count;
        while (n != 0) {
            n = n - 1;
            if (*(int64_t *)(item + 0x10) != 0) {
                if (*(uint8_t **)(item + 8) != 0) {
                    BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(*(uint8_t **)(item + 8), 1);
                }
                *(uint64_t *)(item + 0x10) = 0;
                BSFixedString_dtor(item);
            }
            item = item + 0x18;
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

static __forceinline void ClearB(Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent *pool)
{
    if (pool->data != 0) {
        int n = pool->count;
        if (n != 0) {
            int64_t *v1 = (int64_t *)(pool->data + 0x10);
            do {
                n = n - 1;
                if (*v1 != 0) {
                    if (v1[-1] != 0) {
                        BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor((uint8_t *)v1[-1], 1);
                    }
                    *v1 = 0;
                }
                v1 = v1 + 3;
            } while (n != 0);
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

uint64_t AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent(int64_t self)
{
    ClearA((Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent *)(self + 0x18));
    ClearB((Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent *)(self + 0x48));
    return Continue;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationDataCleanupEvent

// @f4 0x1416e8bc0  bsanimation/AnimationFileLookupSingleton.cpp:165
namespace ns_AnimationFileLookupSingletonHelper_GetProjectRootBehavior {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// The behavior files of an animation project (its root behavior first).
typedef BSTArray<BSFixedString> BehaviorList;

namespace
{
    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorList*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorListMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorList* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorList*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (AnimationFileLookupSingletonHelper: the behavior files by project name at 0x18)
    class AnimationFileLookupSingletonHelper
    {
    public:
        bool GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior);

        char cData00[0x18];
        BehaviorListMap kBehaviorsByProject;   // 0x18
    };
}

// Gives the root behavior of an animation project: the first of its behavior files.
// src: PC_PDB_2019 0x1416e8bc0
bool AnimationFileLookupSingletonHelper::GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior)
{
    bool bFound = false;
    BehaviorList* pBehaviors;
    if (kBehaviorsByProject.GetAt(arProject, pBehaviors) && pBehaviors && pBehaviors->size)
    {
        arRootBehavior = (*pBehaviors)[0];
        bFound = true;
    }
    return bFound;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_GetProjectRootBehavior

// @f4 0x1416e8c80  bsanimation/AnimationFileLookupSingleton.cpp:179
namespace ns_AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames {
struct BSFixedString;
struct AnimationFileLookupSingletonHelper;

void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 Key;
	unsigned __int64 value;
	HashEntry0* pNext;
};

struct BSTHashMap
{
	char pad00[0xc];
	unsigned int uiSize;
	char pad10[0x8];
	HashEntry0* pTerminator;
	char pad20[0x8];
	HashEntry0* pTable;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(BSTHashMap& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.pTable)
	{
		HashEntry0* entry = &aTable.pTable[hash & (aTable.uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != aTable.pTerminator);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(BSTHashMap& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct BSFixedString
{
	unsigned __int64 pData;
};

#pragma pack(push, 1)
struct AnimationFileLookupSingletonHelper
{
	char pad00[0x18];
	BSTHashMap mProjectFiles;
};
#pragma pack(pop)

extern char EmptyAS[];

unsigned __int64 AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(AnimationFileLookupSingletonHelper* apThis, const BSFixedString& arProject)
{
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->mProjectFiles, arProject.pData, hv0);
	return hv0 ? hv0 : (unsigned __int64)EmptyAS;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames

// @f4 0x1416e8d20  bsanimation/AnimationFileLookupSingleton.cpp:188
namespace ns_AnimationFileLookupSingletonHelper_GetSubgraphFilenames {
struct BSTScatterTableEntry
{
    uint64_t Key;                     // 0x00
    void* Value;                      // 0x08
    BSTScatterTableEntry* pNext;            // 0x10: null when the slot is empty
};

extern char EmptyAS[];

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, int arg) throw();

struct BSTDefaultScatterTable
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04
    uint32_t uiFree;                    // 0x08
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;        // 0x10
    uint64_t pad18;
    BSTScatterTableEntry* pTable;         // 0x20
};

inline BSTScatterTableEntry* Find(BSTDefaultScatterTable* table, BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableEntry* result = 0;
    if (entries)
    {
        BSTScatterTableEntry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return result;
}

inline bool Get(BSTDefaultScatterTable* table, const uint64_t& key, void*& out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    BSTScatterTableEntry* found = Find(table, table->pTable, hash, &key);
    if (found)
    {
        out = found->Value;
        return true;
    }
    return false;
}

struct AnimationFileLookupSingletonHelper
{
    char pad00[0x50];
    BSTDefaultScatterTable table;            // 0x50

    void* AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& key);
};

void* AnimationFileLookupSingletonHelper::AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& arIdentifier)
{
    void* pfilenameA = 0;
    Get(&table, arIdentifier, pfilenameA);
    return pfilenameA ? pfilenameA : EmptyAS;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_GetSubgraphFilenames

// @f4 0x1416e8dc0  bsanimation/AnimationFileLookupSingleton.cpp:63
namespace ns_ReadAnimiationFileData {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// BSResourceNiBinaryStream::GetLine  // src: PDB 1.10.155
void BSResourceNiBinaryStream_GetLine(BSResourceNiBinaryStream* stream, char* buffer, uint32_t size, uint32_t delimiter);

// BSStringUtilities::Rstrip  // src: PDB 1.10.155
char* BSStringUtilities_Rstrip(char* text);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void BSFixedString_ctor_char(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* pData;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// 'anonymous namespace'::ReadAnimiationFileData  // src: PDB 1.10.155
bool ReadAnimiationFileData(BSResourceNiBinaryStream* arGeneratorDataFile, uint32_t* arVersion,
                   FixedStringArray* arFilesInProjectA, bool* arbForSubgraph, char* aReadFilename)
{
    if (arGeneratorDataFile->operator bool())
    {
        char readData[1024];
        BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
        *arVersion = atoi(readData);
        if (*arVersion >= 2)
        {
            BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
            *arbForSubgraph = atoi(readData) > 0;
        }
        else
        {
            *arbForSubgraph = false;
        }
        if (*arVersion >= 3)
            BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, aReadFilename, 0x400, 10);
        BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
        unsigned int uiNumFiles = atoi(readData);

        {
            HeapAllocatorFunctor arFunctor(arFilesInProjectA);
            BSTArrayBase_SetAllocSize(&arFilesInProjectA->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          arFilesInProjectA->allocator.capacity, uiNumFiles, 8);
        }

        bool returnVal = uiNumFiles != 0;
        if (uiNumFiles != 0)
        {
            int64_t iNumFiles = uiNumFiles;
            do
            {
                BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
                char* stripped = BSStringUtilities_Rstrip(readData);
                HeapAllocatorFunctor functor(arFilesInProjectA);
                uint32_t index = arFilesInProjectA->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                    arFilesInProjectA->allocator.capacity, 8);
                functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != 0xFFFFFFFFu)
                {
                    BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(arFilesInProjectA->allocator.data) + index;
                    if (slot != nullptr)
                        BSFixedString_ctor_char(slot, stripped);
                }
            }
            while (--iNumFiles != 0);
            return returnVal;
        }
        return returnVal;
    }
    return false;
}
}   // namespace ns_ReadAnimiationFileData

// @f4 0x1416e93c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationFileLookupSingleton_lambda_bbdb6974_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AnimationFileLookupSingleton_lambda_bbdb6974_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AnimationFileLookupSingleton_lambda_bbdb6974_operator_call

// @f4 0x1416e9450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationFileLookupSingleton_lambda_5da2a4ec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationFileLookupSingleton_lambda_5da2a4ec_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationFileLookupSingleton_lambda_5da2a4ec_operator_call

// @f4 0x1416e94a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationFileLookupSingleton_lambda_5da2a4ec_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationFileLookupSingleton_lambda_5da2a4ec_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationFileLookupSingleton_lambda_5da2a4ec_helper_func_cdecl

// @f4 0x1416e9500  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void BSFixedString_ctor_char(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* pData;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<char *>  // src: PDB 1.10.155
uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton(FixedStringArray* aArray, char* aP0)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t iindex = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 8);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (iindex != 0xFFFFFFFFu)
    {
        BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(aArray->allocator.data) + iindex;
        if (slot != nullptr)
            BSFixedString_ctor_char(slot, aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton

// @f4 0x1416e9750  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetAt(const BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>*&) const;

// @f4 0x1416e97c0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>*&) const;

// @f4 0x1416e9830  bscore/BSTScatterTable.h:962
struct PoolAllocator;
extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);
template void BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::KillTable(void (&)(const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x1416e98f0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::KillTable(void (&)(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x1416e99b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_BSTArray_BSContainer {

// One chained hash-table slot.
struct BSTScatterTableEntry
{
    void* Key;                      // 0x00
    HeldObject* Value;    // 0x08
    BSTScatterTableEntry* pNext;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int m_version;
    BSTScatterTableEntry* buckets;   // 0x20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(HeldObject* object, uint32_t flags);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_SubgraphIdentifier_BSTArray_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->buckets;
    if (pentry != 0)
    {
        uint32_t uisize = table->count;
        while (uisize != 0)
        {
            --uisize;
            if (pentry->pNext != 0)
            {
                if (pentry->Value != 0)
                    BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(pentry->Value, 1);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            BSTScatterTableEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_BSTArray_BSContainer

// @f4 0x1416e9a80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTArray_BSContainer_HashMapDeleter {
struct StringArray;


StringArray* BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(StringArray* array, uint32_t destructionFlags);
void BSFixedString_dtor(FixedString* string);

struct BSTScatterTableEntry {
    FixedString key;
    StringArray* Value;
    BSTScatterTableEntry* pNext;

    void Clear()
    {
        if (Value)
            BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(Value, 1);
        pNext = 0;
        BSFixedString_dtor(&key);
    }
};

struct StringTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry* chainEnd;
    void* allocator;
    BSTScatterTableEntry* buckets;

    void BSTScatterTableBase_KillTable_BSFixedString_BSTArray_BSContainer_HashMapDeleter(void*, bool releaseBuckets);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseBuckets(BSTScatterTableEntry* buckets)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buckets, false);
}

void StringTable::BSTScatterTableBase_KillTable_BSFixedString_BSTArray_BSContainer_HashMapDeleter(void*, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = buckets;
    if (pentry)
    {
        for (uint32_t uisize = capacity; uisize; ++pentry)
        {
            --uisize;
            if (pentry->pNext)
                pentry->Clear();
        }
        if (abFreeMemory)
        {
            ReleaseBuckets(buckets);
            capacity = 0;
            buckets = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTArray_BSContainer_HashMapDeleter

// @f4 0x1416e9b50  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::SetAt(BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1416e9cc0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1416e9e30  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::SetAtImpl(const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1416e9ec0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::SetAtImpl(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1416ea0b0  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416ea100  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416ea290  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::~BSTScatterTableBase();

// @f4 0x1416ea350  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::~BSTScatterTableBase();

// @f4 0x1416ea4e0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_SubgraphIdentifier_BSFixedString {
void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(void*, int, void*);

int BSContainer_HashMapDeleter_operator_call_SubgraphIdentifier_BSFixedString(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(apItem, 1, apItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_SubgraphIdentifier_BSFixedString

// @f4 0x1416ea500  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray {
void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(void*, int, void*);

int BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(apItem, 1, apItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray

// @f4 0x1416ea520
namespace ns_AnimationFileLookupSingletonHelper_vector_deleting_dtor {
struct PrimaryBase {
    virtual ~PrimaryBase();
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

namespace {
class AnimationFileLookupSingletonHelper : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1416ea520
    virtual ~AnimationFileLookupSingletonHelper();
};
}

template <int>
void InstantiateVtable() {
    AnimationFileLookupSingletonHelper obj;
    (void)&obj;
}

template void InstantiateVtable<0>();
}   // namespace ns_AnimationFileLookupSingletonHelper_vector_deleting_dtor

// @f4 0x1416ea530
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor {
struct BSTArray_BSFixedString;

struct BSTArray_BSFixedString
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x8];
    int iSize; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSTArray_BSFixedString*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(BSTArray_BSFixedString*);
void* BSTArrayHeapAllocator_dtor(BSTArray_BSFixedString*);
void* BSFixedString_dtor(void*);

BSTArray_BSFixedString* BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_BSFixedString* apArg1, int apArg2)
{
    void* value8 = apArg1->pBuffer;
    if (apArg1->pBuffer != 0)
    {
        void* value6 = apArg1->pBuffer;
        if (apArg1->iSize != 0)
        {
            void* value = apArg1->pBuffer;
            int value2 = apArg1->iSize;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->iSize = 0;
        value8 = value6;
    }
    BSTArrayBase_dtor(&apArg1->iSize);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1416ea5e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_BSTArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_BSTArray(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_BSTArray

// @f4 0x1416ea630
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTArray(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTArray

// @f4 0x1416ea690
namespace ns_AnimationFileLookupSingletonHelper_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationFileLookupSingletonHelper_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationFileLookupSingletonHelper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationFileLookupSingletonHelper_dtor(apArg1, apArg2);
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
}   // namespace ns_AnimationFileLookupSingletonHelper_scalar_deleting_dtor

// @f4 0x1416ea6f0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1416ea740  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1416ea7b0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416ea810  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1416ea850  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1416ea8e0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetAt(const BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const SubgraphIdentifier&) const;

// @f4 0x1416ea940  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x1416ea9a0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::GetAtImpl(const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>*&) const;

// @f4 0x1416eaa40  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::GetAtImpl(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>*&) const;

// @f4 0x1416eaae0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*);

// @f4 0x1416eab40  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*);

// @f4 0x1416eac40  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimationFileLookupSingletonHelper {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void BSTSingletonSDM_InitSDM_AnimationFileLookupSingletonHelper()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = AnimationFileLookupSingletonHelper_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationFileLookupSingletonHelper

// @f4 0x1416eac70  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingletonHelper {
// Creates the animation file lookup singleton helper in its static storage on first use.
struct AnimationFileLookupSingletonHelper;

AnimationFileLookupSingletonHelper* AnimationFileLookupSingletonHelper_ctor(void* storage);

extern AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper;

void BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingletonHelper()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper)
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = AnimationFileLookupSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingletonHelper

// @f4 0x1416eace0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationFileLookupSingletonHelper {
class AnimationFileLookupSingletonHelper {
public:
    virtual void Destroy(bool releaseStorage);
};
extern AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_AnimationFileLookupSingletonHelper() {
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationFileLookupSingletonHelper

// @f4 0x1416ead10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileLookupSingletonHelper {
// `anonymous_namespace'::AnimationFileLookupSingletonHelper: the singleton object (destroyed through its virtual destructor).
class AnimationFileLookupSingletonHelper {
public:
    virtual ~AnimationFileLookupSingletonHelper();
};

extern AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileLookupSingletonHelper>>>
struct Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper_global->~AnimationFileLookupSingletonHelper();
        BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileLookupSingletonHelper

// @f4 0x1416ead40  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpFunctor(const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416ead50  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::NoOpFunctor(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416ead60  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileLookupSingletonHelper;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer

// @f4 0x1416ead70  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_AnimationFileLookupSingletonHelper {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

void* BSTSingletonSDM_QInstance_AnimationFileLookupSingletonHelper()
{
    return BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
}
}   // namespace ns_BSTSingletonSDM_QInstance_AnimationFileLookupSingletonHelper

// @f4 0x1416ead80  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_AnimationFileLookupSingletonHelper {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

void* BSTSingletonSDMBase_QInstance_AnimationFileLookupSingletonHelper()
{
    return BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_AnimationFileLookupSingletonHelper

// @f4 0x1416ead90  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingletonHelper {
extern char BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingletonHelper() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingletonHelper() const
{
    return &BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingletonHelper

// @f4 0x1416eada0  bscore/BSTScatterTable.h:1615
template const SubgraphIdentifier& BSTScatterTableDefaultKVStorage<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::QKey() const;

// @f4 0x1416eadb0  bscore/BSTScatterTable.h:1615
template const BSFixedString& BSTScatterTableDefaultKVStorage<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::QKey() const;

// @f4 0x1416eadc0  bscore/BSTScatterTable.h:77
template const SubgraphIdentifier& BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1416eadd0  bscore/BSTScatterTable.h:77
template const BSFixedString& BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1416eade0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::QTerminatorAddr();

// @f4 0x1416eadf0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::QTerminatorAddr();

// @f4 0x1416eae00  bscore/BSTScatterTable.h:1616
template const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::QValue() const;

// @f4 0x1416eae10  bscore/BSTScatterTable.h:1616
template const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::QValue() const;

// @f4 0x1416eae20  bscore/BSTScatterTable.h:78
template const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1416eae30  bscore/BSTScatterTable.h:78
template const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1416eae40  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::Rehash();

// @f4 0x1416eaf50  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::Rehash();

// @f4 0x1416eb080  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::SetAt(BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*);

// @f4 0x1416eb1d0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableEntry*);

// @f4 0x1416eb320  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<SubgraphIdentifier, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::SetAtImpl(const SubgraphIdentifier&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x1416eb3b0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_BSTArray(HashMap* map);
template bool BSTDefaultScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const*>::TableBase::SetAtImpl(const BSFixedString&, const BSTArray<BSFixedString, BSTArrayHeapAllocator>* const&);

// @f4 0x142ae0c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton

// @f4 0x142ae0c90  bsanimation/AnimationFileLookupSingleton.cpp:30
namespace ns_init_EmptyAS {
extern unsigned char EmptyAS[];
extern unsigned char EmptyAS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_EmptyAS();

void init_EmptyAS()
{
    BSTArrayHeapAllocator_ctor(EmptyAS);
    BSTArrayBase_ctor(EmptyAS_iSize);
    atexit_atonexit(atexit_EmptyAS);
}
}   // namespace ns_init_EmptyAS

// @f4 0x142ae0cc0  bsanimation/BSSubGraphDataTypes.h:71
struct StaticObject;
extern StaticObject EmptyIdentifierSC_AnimationFileLookupSingleton;

void SubgraphIdentifier_ctor_uint64(StaticObject* object, void* argument);

// Start-up initialiser: constructs a static object with a null argument.
void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileLookupSingleton()
{
    SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_AnimationFileLookupSingleton, NULL);
}

// @f4 0x142ae0cd0  bsanimation/AnimationFileLookupSingleton.cpp:27
namespace ns_init_ProjectFileInfoRootPathSC {
class BSFixedString;

extern BSFixedString ProjectFileInfoRootPathSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ProjectFileInfoRootPathSC();
extern int atexit_atonexit(void (*cleanup)());

void init_ProjectFileInfoRootPathSC()
{
    BSFixedString_ctor_char(&ProjectFileInfoRootPathSC, "Meshes/AnimTextData/AnimationFileData/");
    atexit_atonexit(atexit_ProjectFileInfoRootPathSC);
}
}   // namespace ns_init_ProjectFileInfoRootPathSC

// @f4 0x142bfc6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton

// @f4 0x142bfc700
namespace ns_atexit_EmptyAS {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* EmptyAS;
extern "C" uint32_t EmptyAS_iSize;

extern "C" void atexit_EmptyAS()
{
    void* data = EmptyAS;
    if (data != nullptr) {
        uint32_t size = EmptyAS_iSize;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&EmptyAS)->Deallocate();
        EmptyAS_iSize = 0;
    }
    BSTArrayBase_dtor(&EmptyAS_iSize);
    BSTArrayHeapAllocator_dtor(&EmptyAS);
}
}   // namespace ns_atexit_EmptyAS

// @f4 0x142bfc770
namespace ns_atexit_ProjectFileInfoRootPathSC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::ProjectFileInfoRootPathSC'

extern char ProjectFileInfoRootPathSC;
void BSFixedString_dtor(void *object);

void atexit_ProjectFileInfoRootPathSC() { BSFixedString_dtor(&ProjectFileInfoRootPathSC); }
}   // namespace ns_atexit_ProjectFileInfoRootPathSC
