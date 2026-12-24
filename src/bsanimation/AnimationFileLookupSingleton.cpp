// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x1416e8770
namespace ns_AnimationFileLookupSingleton_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_203[];
extern void* BSTSingletonSDMBase_pinstanceS_327;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void AnimationFileLookupSingleton_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_327 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_327 = AnimationFileLookupSingletonHelper_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_203);
    }
}
}   // namespace ns_AnimationFileLookupSingleton_InitSDM

// @f4 0x1416e87a0
namespace ns_AnimationFileLookupSingleton_KillSDM {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_327;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationFileLookupSingleton_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_327) {
        BSTSingletonSDMBase_pinstanceS_327->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_327 = nullptr;
    }
}
}   // namespace ns_AnimationFileLookupSingleton_KillSDM

// @f4 0x1416e87d0
namespace ns_AnimationFileLookupSingleton_GetProjectRootBehavior {
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_327;

void AnimationFileLookupSingletonHelper_GetProjectRootBehavior(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationFileLookupSingleton_GetProjectRootBehavior(void* first, void* second)
{
    AnimationFileLookupSingletonHelper_GetProjectRootBehavior(BSTSingletonSDMBase_pinstanceS_327, first, second);
}
}   // namespace ns_AnimationFileLookupSingleton_GetProjectRootBehavior

// @f4 0x1416e87f0
namespace ns_AnimationFileLookupSingleton_GetBehaviorProjectFilenames {
extern void* BSTSingletonSDMBase_pinstanceS_327;
void AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(void*, void*);

void AnimationFileLookupSingleton_GetBehaviorProjectFilenames(void* apArg1)
{
    AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(BSTSingletonSDMBase_pinstanceS_327, apArg1);
}
}   // namespace ns_AnimationFileLookupSingleton_GetBehaviorProjectFilenames

// @f4 0x1416e8810
namespace ns_AnimationFileLookupSingleton_GetSubgraphFilenames {
extern void* BSTSingletonSDMBase_pinstanceS_327;
void AnimationFileLookupSingletonHelper_GetSubgraphFilenames(void*, void*);

void AnimationFileLookupSingleton_GetSubgraphFilenames(void* apArg1)
{
    AnimationFileLookupSingletonHelper_GetSubgraphFilenames(BSTSingletonSDMBase_pinstanceS_327, apArg1);
}
}   // namespace ns_AnimationFileLookupSingleton_GetSubgraphFilenames

// @f4 0x1416e8830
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

struct HelperObject {
    void* setupSinkVtable;
    void* cleanupSinkVtable;
    EightBytes unk10;
    EightBytes unk18;
    uint32_t unk20;
    EightBytes unk24;
    uint32_t unk2c;
    void* dataPtr30;
    EightBytes unk38;
    EightBytes unk40;
    EightBytes unk48;
    uint32_t unk50;
    EightBytes unk54;
    uint32_t unk5c;
    void* dataPtr60;
    EightBytes unk68;
    EightBytes unk70;
};

static inline void zeroEight(EightBytes* field)
{
    *(uint64_t*)field = 0;
}

extern uint64_t AnimationFileLookupSingletonHelper_vftable;
extern uint64_t AnimationFileLookupSingletonHelper_vftable_2;
extern uint64_t BSTScatterTableKernel_deadbeef_338;
extern uint64_t BSTScatterTableKernel_deadbeef_339;
extern void* BSTSingletonSDMBase_pinstanceS_327;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_8;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_2;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_3;
extern SinkManager* BSTSingletonSDMBase_pinstanceS_10;
extern SinkManager* BSTSingletonSDMBase_pinstanceS_11;

extern "C" SinkManager* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void* type, void* context);
extern "C" SinkManager* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void* type, void* context);
extern "C" void BSTEventSource_AnimationDataSetupEvent_RegisterSink(void* dispatcher, void* sink);
extern "C" void BSTEventSource_AnimationDataCleanupEvent_RegisterSink(void* dispatcher, void* sink);

HelperObject* AnimationFileLookupSingletonHelper_ctor(HelperObject* self)
{
    void* base = &self->unk10;
    if (base != 0)
        BSTSingletonSDMBase_pinstanceS_327 = (char*)base - 0x10;
    else
        BSTSingletonSDMBase_pinstanceS_327 = 0;

    self->setupSinkVtable = &AnimationFileLookupSingletonHelper_vftable;
    (&self->cleanupSinkVtable)[0] = &AnimationFileLookupSingletonHelper_vftable_2;
    zeroEight(&self->unk24);
    self->unk2c = 0;
    zeroEight(&self->unk40);
    (&self->dataPtr30)[0] = &BSTScatterTableKernel_deadbeef_338;
    zeroEight(&self->unk54);
    self->unk5c = 0;
    zeroEight(&self->unk70);
    (&self->dataPtr60)[0] = &BSTScatterTableKernel_deadbeef_339;

    SinkManager* manager = BSTSingletonSDMBase_pinstanceS_10;
    if (manager == 0) {
        manager = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_2, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_10 = manager;
    }
    BSTEventSource_AnimationDataSetupEvent_RegisterSink(&manager->dispatcher, self);

    SinkManager* manager2 = BSTSingletonSDMBase_pinstanceS_11;
    if (manager2 == 0) {
        manager2 = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_3, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_11 = manager2;
    }
    BSTEventSource_AnimationDataCleanupEvent_RegisterSink(&manager2->dispatcher, &self->cleanupSinkVtable);

    return self;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ctor

// @f4 0x1416e8a80
namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton {
struct EventSource;
struct EventListener;
struct FixedString;
struct EventRegistry
{
    // Only the registry address is used here.
};

struct EventBinding
{
    EventSource* source;
    EventListener* listener;

    EventBinding(EventSource* eventSource, EventListener* eventListener)
        : source(eventSource), listener(eventListener) {}
};

struct StringView
{
    const char* text;
    uint32_t length;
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
extern EventManager* BSTSingletonSDMBase_pinstanceS;

EventSource* AnimationSystemUtils_GetDirectoryFileID();
const char* BSFixedString_QString(const FixedString* string);
StringView* BSResource_ID_ctor_char(StringView* view, const char* text);
void BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_4e87f40f(EventRegistry* registry, uint32_t key, const EventBinding& binding);

uint32_t AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton(EventListener* listener)
{
    Registration registration(AnimationSystemUtils_GetDirectoryFileID(), listener);
    const char* text = BSFixedString_QString(&ProjectFileInfoRootPathSC);
    StringView* key = BSResource_ID_ctor_char(&registration.key, text);
    BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_4e87f40f(&BSTSingletonSDMBase_pinstanceS->registry, key->length, registration.binding);
    return 0;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton

// @f4 0x1416e8ae0
namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 {
uint8_t * BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(uint8_t *, uint32_t);
void BSFixedString_dtor(uint8_t *);

struct Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 {
    uint32_t unk00;
    uint32_t count;
    uint32_t used;
    uint32_t free;
    uint8_t pad10[0x10];
    uint8_t *data;
};

static __forceinline void ClearA(Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 *pool)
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

static __forceinline void ClearB(Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 *pool)
{
    if (pool->data != 0) {
        int n = pool->count;
        if (n != 0) {
            int64_t *v1 = (int64_t *)(pool->data + 0x10);
            do {
                n = n - 1;
                if (*v1 != 0) {
                    if ((uint8_t *)v1[-1] != 0) {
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

uint64_t AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2(int64_t a1)
{
    ClearA((Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 *)(a1 + 0x18));
    ClearB((Pool_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2 *)(a1 + 0x48));
    return 0;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_ProcessEvent_AnimationFileLookupSingleton_2

// @f4 0x1416e8bc0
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

// @f4 0x1416e8c80
namespace ns_AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames {
struct Arg1;
struct Object;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x18];
	HashTable0 k18;
};
#pragma pack(pop)

extern char EmptyAS[];

unsigned __int64 AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->k18, apArg1->u0, hv0);
	return hv0 ? hv0 : (unsigned __int64)EmptyAS;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames

// @f4 0x1416e8d20
namespace ns_AnimationFileLookupSingletonHelper_GetSubgraphFilenames {
struct Entry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

extern char EmptyAS[];

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, int arg) throw();

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline bool Get(Table* table, const uint64_t& key, void*& out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    Entry* found = Find(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

struct Owner
{
    char pad00[0x50];
    Table table;            // 0x50

    void* AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& key);
};

void* Owner::AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& key)
{
    void* value = 0;
    Get(&table, key, value);
    return value ? value : EmptyAS;
}
}   // namespace ns_AnimationFileLookupSingletonHelper_GetSubgraphFilenames

// @f4 0x1416e8dc0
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
    void* data;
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
bool ReadAnimiationFileData_AnimationFileLookupSingleton(BSResourceNiBinaryStream* arGeneratorDataFile, uint32_t* arVersion,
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

        bool bResult = uiNumFiles != 0;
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
            return bResult;
        }
        return bResult;
    }
    return false;
}
}   // namespace ns_ReadAnimiationFileData

// @f4 0x1416e93c0
namespace ns_lambda_bbdb6974_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bbdb6974_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_bbdb6974_operator_call

// @f4 0x1416e9450
namespace ns_lambda_5da2a4ec_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5da2a4ec_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_5da2a4ec_operator_call

// @f4 0x1416e94a0
namespace ns_lambda_5da2a4ec_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5da2a4ec_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_5da2a4ec_helper_func_cdecl

// @f4 0x1416e9500
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void BSFixedString_ctor_char(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* data;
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
uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton(FixedStringArray* aArray, char* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 8);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu)
    {
        BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(aArray->allocator.data) + index;
        if (slot != nullptr)
            BSFixedString_ctor_char(slot, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_AnimationFileLookupSingleton

// @f4 0x1416e9750
namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton

// @f4 0x1416e97c0
namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_2 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_2

// @f4 0x1416e9830
namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_AnimationFileLookupSingleton(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton

// @f4 0x1416e98f0
namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_2 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_2

// @f4 0x1416e99b0
namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_3 {
struct HeldObject;
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry
{
    void* key;                      // 0x00
    HeldObject* value;    // 0x08
    HashEntry* next;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry* buckets;   // 0x20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(HeldObject* object, uint32_t flags);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_3(HashTable* table, void* unused, bool freeBuckets)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                if (entry->value != 0)
                    BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(entry->value, 1);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry* block = table->buckets;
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
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_3

// @f4 0x1416e9a80
namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_4 {
struct MemoryManager;
struct StringData;
struct StringArray;

struct FixedString {
    StringData* data;
};

StringArray* BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(StringArray* array, uint32_t destructionFlags);
void BSFixedString_dtor(FixedString* string);

struct StringBucket {
    FixedString key;
    StringArray* values;
    StringBucket* next;

    void Clear()
    {
        if (values)
            BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(values, 1);
        next = 0;
        BSFixedString_dtor(&key);
    }
};

struct StringTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringBucket* chainEnd;
    void* allocator;
    StringBucket* buckets;

    void BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_4(void*, bool releaseBuckets);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseBuckets(StringBucket* buckets)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buckets, false);
}

void StringTable::BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_4(void*, bool releaseBuckets)
{
    StringBucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; ++bucket)
        {
            --remaining;
            if (bucket->next)
                bucket->Clear();
        }
        if (releaseBuckets)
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
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationFileLookupSingleton_4

// @f4 0x1416e9b50
namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable::InsertEntry  // src: reasoned
    bool InsertEntry(
        ScatterTableEntry* entries,
        uint32_t hash,
        const uint64_t* key,
        const uint64_t* value);
};

bool BSTScatterTable::InsertEntry(
    ScatterTableEntry* entries,
    uint32_t hash,
    const uint64_t* key,
    const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterTableEntry), entry, sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton

// @f4 0x1416e9cc0
namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2

// @f4 0x1416e9e30
namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton {
struct ScatterTableEntry;

struct BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Hash* result, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton(BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_Hash result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&result, *key, 0);
    uint32_t hash = result.value;
    while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(table, table->entries, hash, key, value, extra)) {
        BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton

// @f4 0x1416e9ec0
namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_2

// @f4 0x1416ea0b0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator

// @f4 0x1416ea100
namespace ns_BSTScatterTableEntry_ctor_AnimationFileLookupSingleton {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_AnimationFileLookupSingleton(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_AnimationFileLookupSingleton(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_AnimationFileLookupSingleton

// @f4 0x1416ea290
namespace ns_BSTScatterTableBase_dtor_AnimationFileLookupSingleton {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_AnimationFileLookupSingleton(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_AnimationFileLookupSingleton(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_AnimationFileLookupSingleton(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_AnimationFileLookupSingleton

// @f4 0x1416ea350
namespace ns_BSTScatterTableBase_dtor_AnimationFileLookupSingleton_2 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_AnimationFileLookupSingleton_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_AnimationFileLookupSingleton_2

// @f4 0x1416ea4e0
namespace ns_BSContainer_HashMapDeleter_operator_call_AnimationFileLookupSingleton {
void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(void*, int, void*);

int BSContainer_HashMapDeleter_operator_call_AnimationFileLookupSingleton(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_AnimationFileLookupSingleton

// @f4 0x1416ea500
namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator {
void BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(void*, int, void*);

int BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator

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
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSTArrayHeapAllocator_dtor(Object*);
void* BSFixedString_dtor(void*);

Object* BSTArray_BSFixedString_BSTArrayHeapAllocator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value8 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value6 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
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
        apArg1->m10 = 0;
        value8 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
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
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton

// @f4 0x1416ea630
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton_2(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationFileLookupSingleton_2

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

// @f4 0x1416ea6f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton

// @f4 0x1416ea740
namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationFileLookupSingleton_2

// @f4 0x1416ea7b0
namespace ns_BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_AnimationFileLookupSingleton

// @f4 0x1416ea810
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton

// @f4 0x1416ea850
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimationFileLookupSingleton_2

// @f4 0x1416ea8e0
namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_3 {
struct Bucket
{
    const void* key;
    void* value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    Bucket* buckets;
    Bucket* end;
};

Bucket* BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_3(const HashTable* table, Bucket* buckets, uint32_t hash, const void* const& key)
{
    Bucket* found = 0;
    if (buckets)
    {
        const size_t index = (table->capacity - 1) & static_cast<size_t>(hash);
        Bucket* bucket = buckets + index;
        if (bucket && bucket->next)
        {
            do
            {
                if (bucket->key == key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket && bucket != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_3

// @f4 0x1416ea940
namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationFileLookupSingleton_4

// @f4 0x1416ea9a0
namespace ns_BSTScatterTableBase_GetAtImpl_AnimationFileLookupSingleton {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_AnimationFileLookupSingleton(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AnimationFileLookupSingleton

// @f4 0x1416eaa40
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator

// @f4 0x1416eaae0
namespace ns_BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton

// @f4 0x1416eab40
namespace ns_BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2 {
// One entry of the animation file lookup scatter table: the interned file name, the
// file's animation list and the chain link used by the free-entry search.
// src: PDB 1.10.155 BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *, BSTScatterTableDefaultKVStorage>
struct AnimationFileLookupEntry {
    void* Key;                                  // BSFixedString
    const void* Value;                          // animation list of the file
    AnimationFileLookupEntry* pNext;            // next entry of the bucket chain
};

// The animated-file map itself: bucket count, number of free buckets and where the
// probe for a free bucket starts. The leading gap is taken by the empty traits and
// hash-policy bases.
// src: PDB 1.10.155 BSTScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *>
struct AnimationFileLookupScatterTable {
    unsigned char gap0[4];                      // empty traits and hash policy bases
    unsigned int uiSize;                        // bucket count
    unsigned int uiFree;                        // buckets left to hand out
    unsigned int uiLastFree;                    // probe start of the next search
};

// Hands out the next free bucket, stepping backwards over the buckets that are taken.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::GetNewEntry
AnimationFileLookupEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2(AnimationFileLookupScatterTable* thisptr, AnimationFileLookupEntry* apTable)
{
    unsigned int uiFree = thisptr->uiFree;
    AnimationFileLookupEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiMask = thisptr->uiSize - 1;
        do
        {
            thisptr->uiLastFree = (thisptr->uiLastFree - 1) & uiMask;
            if (apTable[thisptr->uiLastFree].pNext == nullptr)
                result = &apTable[thisptr->uiLastFree];
        } while (result == nullptr);
        thisptr->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2

// @f4 0x1416eac40
namespace ns_BSTSingletonSDM_InitSDM_AnimationFileLookupSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_203[];
extern void* BSTSingletonSDMBase_pinstanceS_327;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void BSTSingletonSDM_InitSDM_AnimationFileLookupSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_327 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_327 = AnimationFileLookupSingletonHelper_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_203);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationFileLookupSingleton

// @f4 0x1416eac70
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingleton {
// Creates the animation file lookup singleton helper in its static storage on first use.
struct AnimationFileLookupSingletonHelper;

AnimationFileLookupSingletonHelper* AnimationFileLookupSingletonHelper_ctor(void* storage);

extern AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_327;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_203;

void BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_327)
        BSTSingletonSDMBase_pinstanceS_327 = AnimationFileLookupSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_203);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileLookupSingleton

// @f4 0x1416eace0
namespace ns_BSTSingletonSDM_KillSDM_AnimationFileLookupSingleton {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_327;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_AnimationFileLookupSingleton() {
    if (BSTSingletonSDMBase_pinstanceS_327) {
        BSTSingletonSDMBase_pinstanceS_327->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_327 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationFileLookupSingleton

// @f4 0x1416ead10
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileLookupSingleton {
// `anonymous_namespace'::AnimationFileLookupSingletonHelper: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileLookupSingletonHelper {
public:
    virtual ~Anonymous_namespace_AnimationFileLookupSingletonHelper();
};

extern Anonymous_namespace_AnimationFileLookupSingletonHelper* BSTSingletonSDMBase_pinstanceS_327_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileLookupSingletonHelper>>>
struct Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_327_global) {
        BSTSingletonSDMBase_pinstanceS_327_global->~Anonymous_namespace_AnimationFileLookupSingletonHelper();
        BSTSingletonSDMBase_pinstanceS_327_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileLookupSingleton

// @f4 0x1416ead40
namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationFileLookupSingleton {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AnimationFileLookupSingleton()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationFileLookupSingleton

// @f4 0x1416ead50
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator

// @f4 0x1416ead60
namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_203;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_203;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationFileLookupSingletonHelper_QBuffer

// @f4 0x1416ead70
namespace ns_BSTSingletonSDM_QInstance_AnimationFileLookupSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_327;

void* BSTSingletonSDM_QInstance_AnimationFileLookupSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_327;
}
}   // namespace ns_BSTSingletonSDM_QInstance_AnimationFileLookupSingleton

// @f4 0x1416ead80
namespace ns_BSTSingletonSDMBase_QInstance_AnimationFileLookupSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_327;

void* BSTSingletonSDMBase_QInstance_AnimationFileLookupSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_327;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_AnimationFileLookupSingleton

// @f4 0x1416ead90
namespace ns_BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingleton {
extern char BSTSingletonSDMBase_pinstanceS_327;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingleton() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingleton() const
{
    return &BSTSingletonSDMBase_pinstanceS_327;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AnimationFileLookupSingleton

// @f4 0x1416eada0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton {
void* BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton

// @f4 0x1416eadb0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton_2 {
void* BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_AnimationFileLookupSingleton_2

// @f4 0x1416eadc0
namespace ns_BSTScatterTableEntry_QKey_AnimationFileLookupSingleton {
void* BSTScatterTableEntry_QKey_AnimationFileLookupSingleton(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_AnimationFileLookupSingleton

// @f4 0x1416eadd0
namespace ns_BSTScatterTableEntry_QKey_AnimationFileLookupSingleton_2 {
void* BSTScatterTableEntry_QKey_AnimationFileLookupSingleton_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_AnimationFileLookupSingleton_2

// @f4 0x1416eade0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton {
extern char BSTScatterTableKernel_deadbeef_339;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton() const
{
    return &BSTScatterTableKernel_deadbeef_339;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton

// @f4 0x1416eadf0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton_2 {
extern char BSTScatterTableKernel_deadbeef_338;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton_2() const
{
    return &BSTScatterTableKernel_deadbeef_338;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AnimationFileLookupSingleton_2

// @f4 0x1416eae00
namespace ns_BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton

// @f4 0x1416eae10
namespace ns_BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_AnimationFileLookupSingleton_2

// @f4 0x1416eae20
namespace ns_BSTScatterTableEntry_QValue_AnimationFileLookupSingleton {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_AnimationFileLookupSingleton(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AnimationFileLookupSingleton

// @f4 0x1416eae30
namespace ns_BSTScatterTableEntry_QValue_AnimationFileLookupSingleton_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_AnimationFileLookupSingleton_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AnimationFileLookupSingleton_2

// @f4 0x1416eae40
namespace ns_BSTScatterTableBase_Rehash_AnimationFileLookupSingleton {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimationFileLookupSingleton

// @f4 0x1416eaf50
namespace ns_BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2

// @f4 0x1416eb080
namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_3 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_3

// @f4 0x1416eb1d0
namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_4 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationFileLookupSingleton_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_4

// @f4 0x1416eb320
namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(HashMap* map);

void BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AnimationFileLookupSingleton_3

// @f4 0x1416eb3b0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTArray_BSFixedString_BSTArrayHeapAllocator
