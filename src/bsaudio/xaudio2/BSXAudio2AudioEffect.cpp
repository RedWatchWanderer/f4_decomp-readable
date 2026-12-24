// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <atomic>
#include <stdint.h>
#include <math.h>
#include <intrin.h>

// @f4 0x141b037f0
namespace ns_BSXAudio2AudioEffects_GetEffect {
// src: PC_PDB_2019 0x141b037f0
// BSAudio/XAudio2/BSXAudio2AudioEffect.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSCXAPOWrapper;

namespace BSXAudio2AudioEffects
{
    typedef BSCXAPOWrapper* (*CreateEffectFunc)();

    BSCXAPOWrapper* GetEffect(unsigned int auiID);
}

// the registered effect factories, by effect ID
extern BSTHashMap<unsigned int, BSXAudio2AudioEffects::CreateEffectFunc, BSTDefaultScatterTable> BSCXAPOFactory_2;

BSCXAPOWrapper* BSXAudio2AudioEffects::GetEffect(unsigned int auiID)
{
    BSCXAPOWrapper* pEffect = 0;
    CreateEffectFunc pfnCreate;
    if (BSCXAPOFactory_2.GetValue(auiID, pfnCreate))
        pEffect = pfnCreate();
    return pEffect;
}
}   // namespace ns_BSXAudio2AudioEffects_GetEffect

// @f4 0x141b03880
namespace ns_GetBSOverdrive_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSOverdrive_XAPOCache;
void BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject(void *object);

void GetBSOverdrive_XAPOInstance_void() { BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject(&BSOverdrive_XAPOCache); }
}   // namespace ns_GetBSOverdrive_XAPOInstance

// @f4 0x141b038a0
namespace ns_GetBSStateVariableFilter_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSStateVariableFilter_XAPOCache;
void BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(void *object);

void GetBSStateVariableFilter_XAPOInstance() { BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(&BSStateVariableFilter_XAPOCache); }
}   // namespace ns_GetBSStateVariableFilter_XAPOInstance

// @f4 0x141b038c0
namespace ns_GetBSDelayEffect_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDelayEffect_XAPOCache;
void BSCXAPOCache_BSDelayEffect_XAPO_8_QFreeObject(void *object);

void GetBSDelayEffect_XAPOInstance() { BSCXAPOCache_BSDelayEffect_XAPO_8_QFreeObject(&BSDelayEffect_XAPOCache); }
}   // namespace ns_GetBSDelayEffect_XAPOInstance

// @f4 0x141b038d0
namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect {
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
bool BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect

// @f4 0x141b03940
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSCXAPOWrapper_void_bool {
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

void BSTScatterTableBase_KillTable_void_u_int_BSCXAPOWrapper_void_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSCXAPOWrapper_void_bool

// @f4 0x141b03a00
namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* outOld) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    *outOld = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect

// @f4 0x141b03b80
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void

// @f4 0x141b03c10
namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_ctor {
struct XAPO_REGISTRATION_PROPERTIES;
struct XAPOVirtualTable; // src: reasoned name for the effect's virtual interface

extern const XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC;
extern const XAPOVirtualTable BSDelayEffect_XAPO_vftable;

// src: PC_PDB_2019 0x141b016c4
struct CXAPOBase
{
    const XAPOVirtualTable* virtualFunctions;

    // src: reasoned names for the XAPO base state
    long referenceCount;
    int locked;
    const XAPO_REGISTRATION_PROPERTIES* registration;
    unsigned int inputFrameSize;
    unsigned int outputFrameSize;
    const void* mixFunction;
    const void* mixMatrix;
};

extern "C" CXAPOBase* CXAPOBase_ctor(
    CXAPOBase* effect, const XAPO_REGISTRATION_PROPERTIES* registrationProperties);

namespace
{
    // src: RTTI
    struct BSDelayEffect_XAPO
    {
        BSDelayEffect_XAPO()
        {
            CXAPOBase_ctor(&base, &BSDelayEffect_XAPO_RegPropC);
            base.virtualFunctions = &BSDelayEffect_XAPO_vftable;
            delayEnd = delaySamples;
            delayCursor = delaySamples;
            delayDuration = 0.0;
            playbackTime = 0.0;
            memset(delaySamples, 0, sizeof(delaySamples));
        }

        CXAPOBase base;

        // src: reasoned names for the delay line and its state
        float delaySamples[9600];
        float* delayEnd;
        float* delayCursor;
        double delayDuration;
        double playbackTime;
    };

    template <class Effect, int Capacity>
    struct BSCXAPOCache
    {
        BSCXAPOCache();

        // src: reasoned name for the preallocated effects
        Effect effects[Capacity];
    };

    // src: PC_PDB_2019 0x141b03c10
    template <>
    BSCXAPOCache<BSDelayEffect_XAPO, 8>::BSCXAPOCache()
    {
    }
}
}   // namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_ctor

// @f4 0x141b03cb0
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_ctor {
extern "C" void CXAPOBase_ctor(void* element, void* arg);
extern "C" uint8_t BSOverdrive_XAPO_RegPropC[];
extern "C" uint8_t BSOverdrive_XAPO_vftable[];

// One overdrive XAPO element.  src: reasoned name
struct Element
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;   // 0x30
    float m_fField34;      // 0x34
    float m_fField38;      // 0x38
    float m_fField3c;      // 0x3c
    float m_fField40;      // 0x40
    float m_fField44;      // 0x44
    float m_fField48;      // 0x48
    uint8_t m_auGap4c[4];
};

// src: reasoned name
struct Self
{
    Element m_kElements[16];
};

// src: reasoned name — constructs the sixteen XAPO elements.
Self* BSCXAPOCache_BSOverdrive_XAPO_16_ctor(Self* self)
{
    Element* element = self->m_kElements;
    for (int i = 15; i >= 0; --i)
    {
        CXAPOBase_ctor(element, BSOverdrive_XAPO_RegPropC);
        element->m_pVtable = BSOverdrive_XAPO_vftable;
        element->m_uField30 = 0;
        element->m_fField34 = 1.0f;
        element->m_fField38 = 1.0f;
        element->m_fField3c = 0.25f;
        element->m_fField40 = 0.75f;
        element->m_fField44 = 2.0f;
        element->m_fField48 = 3.0f;
        ++element;
    }

    return self;
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_ctor

// @f4 0x141b03f40
namespace ns_AutoRegisterBSCXAPOCreator_ctor {
extern unsigned char BSCXAPOFactory_at_8[];
extern void* BSCXAPOFactory_pTable;
unsigned char BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

void* AutoRegisterBSCXAPOCreator_ctor(void* apArg1, int apArg2, void* apArg3)
{
    int tmp;
    unsigned char tmp2[16];
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp, apArg2, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, tmp, &apArg2, &apArg3, tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(BSCXAPOFactory_at_8);
        } while ((BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, value, &apArg2, &apArg3, tmp2)) == 0);
    }
    return apArg1;
}
}   // namespace ns_AutoRegisterBSCXAPOCreator_ctor

// @f4 0x141b03ff0
namespace ns_BSCXAPOWrapper_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CXAPOBase_ctor(ConstructedObject* object);

extern const char BSCXAPOWrapper_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSCXAPOWrapper_ctor(ConstructedObject* object)
{
    CXAPOBase_ctor(object);
    object->vtable = &BSCXAPOWrapper_vftable;
    return object;
}
}   // namespace ns_BSCXAPOWrapper_ctor

// @f4 0x141b04020
namespace ns_BSDelayEffect_XAPO_ctor {
extern "C" void CXAPOBase_ctor(void* self, void* param);
extern "C" void* memset_2(void* dest, int value, size_t size);
extern "C" void* BSDelayEffect_XAPO_RegPropC;
extern "C" char BSDelayEffect_XAPO_vftable;

struct BSDelayEffect_XAPO {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x95f8];
    void* ptr9630;
    void* ptr9638;
    void* ptr9640;
    void* ptr9648;
};

extern "C" BSDelayEffect_XAPO* BSDelayEffect_XAPO_ctor(BSDelayEffect_XAPO* self)
{
    CXAPOBase_ctor(self, &BSDelayEffect_XAPO_RegPropC);
    self->vtable = &BSDelayEffect_XAPO_vftable;
    void* p = &self->ptr30;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr9630 = p;
    self->ptr9638 = p;
    self->ptr9640 = nullptr;
    self->ptr9648 = nullptr;
    memset_2(&self->ptr30, 0, 0x9600);
    return self;
}
}   // namespace ns_BSDelayEffect_XAPO_ctor

// @f4 0x141b04080
namespace ns_BSOverdrive_XAPO_ctor {
// BSOverdrive_XAPO (anonymous namespace): the effect parameters are stored
// directly behind the base object.  src: RTTI (??_7BSOverdrive_XAPO@?A0xd3ae6fc7@@6B@)
struct BSOverdrive_XAPO {
    void* m_pVtable;          // 0x00
    uint8_t pad008[0x28];     // 0x08
    int32_t m_iField30;       // 0x30
    float m_fGain;            // 0x34
    float m_fField38;         // 0x38
    float m_fField3C;         // 0x3c
    float m_fField40;         // 0x40
    float m_fField44;         // 0x44
    float m_fField48;         // 0x48
};

// Vtable of the class and the base-class descriptor.  src: RTTI / reasoned name
extern "C" char BSOverdrive_XAPO_vftable[];
extern "C" char BSOverdrive_XAPO_RegPropC[];

// Base constructor.  src: reasoned name
extern "C" void CXAPOBase_ctor(void* self, void* descriptor);

// Constructs an overdrive effect with its default parameter set.
// src: RTTI (BSOverdrive_XAPO)
void* BSOverdrive_XAPO_ctor(BSOverdrive_XAPO* self)
{
    CXAPOBase_ctor(self, BSOverdrive_XAPO_RegPropC);
    self->m_pVtable = BSOverdrive_XAPO_vftable;
    self->m_iField30 = 0;
    self->m_fGain = 1.0f;
    self->m_fField38 = 1.0f;
    self->m_fField3C = 0.25f;
    self->m_fField40 = 0.75f;
    self->m_fField44 = 2.0f;
    self->m_fField48 = 3.0f;
    return self;
}
}   // namespace ns_BSOverdrive_XAPO_ctor

// @f4 0x141b040e0
namespace ns_BSStateVariableFilter_XAPO_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    float m74; // +0x74
    __int64 m78; // +0x78
    int m80; // +0x80
};

extern unsigned char BSStateVariableFilter_XAPO_vftable[];
extern unsigned char BSStateVariableFilter_XAPO_RegPropC[];
void CXAPOBase_ctor(void*, void*);
float sinf_2(float);

void* BSStateVariableFilter_XAPO_ctor(Object* apArg1)
{
    CXAPOBase_ctor(apArg1, BSStateVariableFilter_XAPO_RegPropC);
    apArg1->m78 = 0x3f800000;
    apArg1->m0 = BSStateVariableFilter_XAPO_vftable;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m74 = (sinf_2(((*(float*)&apArg1->m70) * 3.1415927f) * 2.0833333e-05f)) * 2.0f;
    return apArg1;
}
}   // namespace ns_BSStateVariableFilter_XAPO_ctor

// @f4 0x141b04170
namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_dtor {
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* BSCXAPOWrapper_vftable;

extern "C" void BSCXAPOCache_BSDelayEffect_XAPO_8_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x4b280;
    for (int i = 7; i >= 0; --i) {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(p);
    }
}
}   // namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_dtor

// @f4 0x141b041c0
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_dtor {
extern "C" void* BSCXAPOWrapper_vftable;
extern "C" void CXAPOBase_dtor(void* self);

struct BSCXAPOWrapper {
    void* vtable;
};

extern "C" void BSCXAPOCache_BSOverdrive_XAPO_16_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSCXAPOWrapper* elem = reinterpret_cast<BSCXAPOWrapper*>(p + 0x500);
    int count = 0xF;
    do {
        elem = reinterpret_cast<BSCXAPOWrapper*>(reinterpret_cast<uint8_t*>(elem) - 0x50);
        elem->vtable = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(elem);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_dtor

// @f4 0x141b04220
namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_dtor {
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* BSCXAPOWrapper_vftable;

extern "C" void BSCXAPOCache_BSStateVariableFilter_XAPO_16_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x880;
    int edi = 0xF;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        rbx -= 0x88;
        *reinterpret_cast<void**>(rbx) = vtable;
        CXAPOBase_dtor(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_dtor

// @f4 0x141b042b0
namespace ns_BSTScatterTableBase_dtor_BSXAudio2AudioEffect {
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

void BSTScatterTableKernel_NoOpFunctor_u_int_BSCXAPOWrapper_void(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSXAudio2AudioEffect(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSCXAPOWrapper_void(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BSXAudio2AudioEffect

// @f4 0x141b043e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2AudioEffect {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2AudioEffect(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSXAudio2AudioEffect

// @f4 0x141b04430
namespace ns_BSCXAPOWrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSCXAPOWrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSCXAPOWrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSCXAPOWrapper_scalar_deleting_dtor

// @f4 0x141b04490
namespace ns_BSDelayEffect_XAPO_scalar_deleting_dtor {
struct MemoryManager;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AudioProcessorWrapper
{
    const void* dispatch;
};

extern const void* BSCXAPOWrapper_vftable;
void CXAPOBase_dtor(AudioProcessorWrapper* wrapper);

inline void FreeWrapper(AudioProcessorWrapper* wrapper)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, wrapper, false);
}

AudioProcessorWrapper* BSDelayEffect_XAPO_scalar_deleting_dtor(AudioProcessorWrapper* wrapper, uint32_t flags)
{
    wrapper->dispatch = &BSCXAPOWrapper_vftable;
    CXAPOBase_dtor(wrapper);

    if (flags & 1)
        FreeWrapper(wrapper);
    return wrapper;
}
}   // namespace ns_BSDelayEffect_XAPO_scalar_deleting_dtor

// @f4 0x141b044f0
namespace ns_BSOverdrive_XAPO_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSOverdrive_XAPO_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSOverdrive_XAPO_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSOverdrive_XAPO_scalar_deleting_dtor

// @f4 0x141b04550
namespace ns_BSStateVariableFilter_XAPO_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSStateVariableFilter_XAPO_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSStateVariableFilter_XAPO_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSStateVariableFilter_XAPO_scalar_deleting_dtor

// @f4 0x141b045b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSXAudio2AudioEffect {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSXAudio2AudioEffect(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSXAudio2AudioEffect

// @f4 0x141b04620
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSXAudio2AudioEffect {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSXAudio2AudioEffect(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSXAudio2AudioEffect

// @f4 0x141b04670
namespace ns_BSDelayEffect_XAPO_DoApplyParams {
struct BSDelayEffect_XAPO_DoApplyParams_Parameters {
    uint8_t base[8];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

struct BSDelayEffect_XAPO_DoApplyParams_Effect {
    uint8_t base[0x9640];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

// Copies the delay, feedback and mix settings from the parameter block into the effect.
void BSDelayEffect_XAPO_DoApplyParams(BSDelayEffect_XAPO_DoApplyParams_Effect* effect, const BSDelayEffect_XAPO_DoApplyParams_Parameters* parameters)
{
    effect->delay = parameters->delay;
    effect->feedback = parameters->feedback;
    effect->mix = parameters->mix;
}
}   // namespace ns_BSDelayEffect_XAPO_DoApplyParams

// @f4 0x141b04690
namespace ns_BSOverdrive_XAPO_DoApplyParams {
struct RangeSource
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t start;
    uint32_t unk0c;
    uint32_t low;
    uint32_t high;
};

struct RangeTarget
{
    char pad00[0x34];
    uint32_t start;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t high;
    float inverseSpan;
    float ratio;
};

void BSOverdrive_XAPO_DoApplyParams(RangeTarget* target, const RangeSource* source)
{
    target->start = source->start;
    target->unk38 = source->unk0c;
    target->unk3c = source->low;
    target->high = source->high;

    float span = *(const float*)&source->high - *(const float*)&source->low;
    target->inverseSpan = 1.0f / span;
    target->ratio = *(const float*)&source->high / *(const float*)&source->low;
}
}   // namespace ns_BSOverdrive_XAPO_DoApplyParams

// @f4 0x141b046e0
namespace ns_BSStateVariableFilter_XAPO_DoApplyParams {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	unsigned int u10;
};

struct Object
{
	char pad00[0x70];
	unsigned int u70;
	char pad74[0x4];
	float f78;
	char pad7c[0x4];
	unsigned int u80;
};

void BSStateVariableFilter_XAPO_DoApplyParams(Object* apThis, Arg1* apArg1)
{
	apThis->u70 = apArg1->u8;
	float v0 = 1.0f / apArg1->fc;
	apThis->f78 = v0;
	unsigned int v1 = apArg1->u10;
	apThis->u80 = v1;
}
}   // namespace ns_BSStateVariableFilter_XAPO_DoApplyParams

// @f4 0x141b04710
namespace ns_BSTHashMapBase_GetAt_u_int_BSCXAPOWrapper_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_int_BSCXAPOWrapper_void(void*);

void BSTHashMapBase_GetAt_u_int_BSCXAPOWrapper_void(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_int_BSCXAPOWrapper_void(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_BSCXAPOWrapper_void

// @f4 0x141b04720
namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2

// @f4 0x141b04780
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSCXAPOWrapper_void {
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
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_u_int_BSCXAPOWrapper_void(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSCXAPOWrapper_void

// @f4 0x141b04810
namespace ns_BSDelayEffect_XAPO_GetKey {
void BSAudioEffects_BSDelayEffectParams_GetKeyS();

void BSDelayEffect_XAPO_GetKey(void)
{
    BSAudioEffects_BSDelayEffectParams_GetKeyS();
    return;
}
}   // namespace ns_BSDelayEffect_XAPO_GetKey

// @f4 0x141b04820
namespace ns_BSOverdrive_XAPO_GetKey {
void BSAudioEffects_BSOverdriveParams_GetKeyS();

void BSOverdrive_XAPO_GetKey(void)
{
    BSAudioEffects_BSOverdriveParams_GetKeyS();
    return;
}
}   // namespace ns_BSOverdrive_XAPO_GetKey

// @f4 0x141b04830
namespace ns_BSStateVariableFilter_XAPO_GetKey {
void BSAudioEffects_BSStateVariableFilterParams_GetKeyS();

void BSStateVariableFilter_XAPO_GetKey(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    return;
}
}   // namespace ns_BSStateVariableFilter_XAPO_GetKey

// @f4 0x141b04840
namespace ns_BSDelayEffect_XAPO_GetName {
void BSAudioEffects_BSDelayEffectParams_GetNameS();

void BSDelayEffect_XAPO_GetName(void)
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    return;
}
}   // namespace ns_BSDelayEffect_XAPO_GetName

// @f4 0x141b04850
namespace ns_BSOverdrive_XAPO_GetName {
void BSAudioEffects_BSOverdriveParams_GetNameS();

void BSOverdrive_XAPO_GetName(void)
{
    BSAudioEffects_BSOverdriveParams_GetNameS();
    return;
}
}   // namespace ns_BSOverdrive_XAPO_GetName

// @f4 0x141b04860
namespace ns_BSStateVariableFilter_XAPO_GetName {
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();

void BSStateVariableFilter_XAPO_GetName(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    return;
}
}   // namespace ns_BSStateVariableFilter_XAPO_GetName

// @f4 0x141b04870
namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect {
struct BSCXAPOWrapper;   // src: PDB 1.10.155

// BSCXAPOWrapper* (__cdecl*)(void): creates one of the engine's XAPO wrappers. // src: PDB 1.10.155
typedef BSCXAPOWrapper* (*BSCXAPOFactory)();

// BSTScatterTableEntry<unsigned int, BSCXAPOFactory, BSTScatterTableDefaultKVStorage>: one bucket of the
// unsigned int -> XAPO factory hash map in BSXAudio2AudioEffect. // src: PDB 1.10.155
struct BSCXFactoryMapEntry
{
    unsigned int      key;      // 0x00
    unsigned int      pad04;    // 0x04
    BSCXAPOFactory    value;    // 0x08
    BSCXFactoryMapEntry* pNext; // 0x10  src: PDB 1.10.155
};

// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage>>>, 8>: the shared scatter table bookkeeping for that map.
// src: PDB 1.10.155
struct BSCXFactoryMapKernel
{
    unsigned int pad00;       // 0x00
    unsigned int uiSize;      // 0x04  src: PDB 1.10.155
    unsigned int uiFree;      // 0x08  src: PDB 1.10.155
    unsigned int uiLastFree;  // 0x0C  src: PDB 1.10.155

    // BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
    BSCXFactoryMapEntry* BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(BSCXFactoryMapEntry* apTable);
};

// Takes a free bucket from the table, walking backwards from uiLastFree and wrapping through the whole
// table; caller stores the entry's key and value and links it.
BSCXFactoryMapEntry* BSCXFactoryMapKernel::BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(BSCXFactoryMapEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSCXFactoryMapEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;  // uiSize is a power of two
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect

// @f4 0x141b04940
namespace ns_BSDelayEffect_XAPO_LockForProcess {
struct BufferHolder
{
    uint32_t buffer[0x258c];
    uint32_t* bufferPtr;
    uint64_t unk9638;
    uint64_t unk9640;
    uint32_t count;
    uint32_t mode;
};

struct AudioInfo
{
    uint8_t unk00;
    uint8_t unk01;
    uint16_t channels;
    uint32_t sampleRate;
};

void CXAPOBase_LockForProcess(BufferHolder* holder, uint32_t arg2, AudioInfo** info, uint32_t arg4, uint32_t arg5);

void BSDelayEffect_XAPO_LockForProcess(BufferHolder* holder, uint32_t arg2, AudioInfo** info, uint32_t arg4, uint32_t arg5)
{
    AudioInfo* audio;
    if (arg2 != 0 && info != 0 && (audio = *info) != 0 &&
        audio->channels <= 2 && audio->sampleRate <= 48000 && holder->count != 0)
    {
        size_t pos = audio->channels * holder->count * audio->sampleRate / 1000;
        holder->bufferPtr = &holder->buffer[pos + 12];
        holder->mode = audio->channels;
    }
    else
    {
        holder->mode = 0;
        holder->bufferPtr = &holder->buffer[12];
    }
    CXAPOBase_LockForProcess(holder, arg2, info, arg4, arg5);
}
}   // namespace ns_BSDelayEffect_XAPO_LockForProcess

// @f4 0x141b049f0
namespace ns_BSOverdrive_XAPO_LockForProcess {
uint64_t CXAPOBase_LockForProcess(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSOverdrive_XAPO_LockForProcess(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
            const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x2);
            *reinterpret_cast<uint32_t*>(arg1 + 0x30) = static_cast<uint32_t>(value2);
            return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
}
}   // namespace ns_BSOverdrive_XAPO_LockForProcess

// @f4 0x141b04a20
namespace ns_BSStateVariableFilter_XAPO_LockForProcess {
// The audio format block of the Windows SDK (the leading fields used here).
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;        // 0x00
    unsigned short nChannels;         // 0x02
    unsigned long nSamplesPerSec;     // 0x04
    unsigned long nAvgBytesPerSec;    // 0x08
    unsigned short nBlockAlign;       // 0x0c
    unsigned short wBitsPerSample;    // 0x0e
    unsigned short cbSize;            // 0x10
};

// src: PC_PDB_2019 (XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS: the buffer parameters an audio processing object is locked with)
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const tWAVEFORMATEX* pFormat;      // 0x00
    unsigned int MaxFrameCount;       // 0x08
};

// The audio processing object base of the XAudio2 SDK.
class CXAPOBase
{
public:
    virtual ~CXAPOBase();
    virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

    char cData08[0x68];
};

namespace
{
    // src: PC_PDB_2019 (BSStateVariableFilter_XAPO: a state variable filter effect; field names assumed)
    class BSStateVariableFilter_XAPO : public CXAPOBase
    {
    public:
        virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
            unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

        float fFrequency;         // 0x70
        float fFrequencyCoef;     // 0x74
        char cData78[4];
        unsigned int uiChannels;  // 0x7c
    };

    // Takes the channel count (at most 8) and the sample rate of the input format, and sets the filter's frequency
    // coefficient 2 sin(pi f / rate); without an input it assumes 48000 Hz.
    // src: PC_PDB_2019 0x141b04a20
    long BSStateVariableFilter_XAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
    {
        if (auiInputParamCount && apInputParams)
        {
            const unsigned short usChannels = apInputParams->pFormat->nChannels;
            uiChannels = usChannels < 8 ? usChannels : 8;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f / static_cast<float>(apInputParams->pFormat->nSamplesPerSec)) * 2.0f;
        }
        else
        {
            uiChannels = 0;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f * (1.0f / 48000.0f)) * 2.0f;
        }
        return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
    }
}
}   // namespace ns_BSStateVariableFilter_XAPO_LockForProcess

// @f4 0x141b04ae0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSCXAPOWrapper_void {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSCXAPOWrapper_void()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSCXAPOWrapper_void

// @f4 0x141b04af0
namespace ns_BSDelayEffect_XAPO_Process {
struct AudioProcessBuffer {
    float* samples;
    unsigned flags;
    unsigned validFrames;
};

struct EchoEffect {
    char processorState[0x30];
    float delay[9600];
    float* delayEnd;
    float* cursor;
    float wetGain;
    float feedback;
    unsigned delayFrames;
    unsigned channels;
};

void BSDelayEffect_XAPO_Process(EchoEffect* effect, unsigned inputCount, const AudioProcessBuffer* inputs,
                   unsigned, AudioProcessBuffer*, int enabled)
{
    if (!enabled || !inputCount || !inputs || inputs->flags != 1 || !effect->channels)
        return;

    float* sample = inputs->samples;
    float* end = sample + inputs->validFrames * effect->channels;
    for (; sample < end; ++sample) {
        if (effect->cursor == effect->delayEnd)
            effect->cursor = effect->delay;
        float delayed = *effect->cursor;
        float input = *sample;
        float output = delayed * effect->wetGain;
        float next = delayed * effect->feedback + input;
        *effect->cursor = next >= 1.0f ? 1.0f : next;
        output += input;
        *sample = output >= 1.0f ? 1.0f : output;
        ++effect->cursor;
    }
}
}   // namespace ns_BSDelayEffect_XAPO_Process

// @f4 0x142bfd020
namespace ns_atexit_BSCXAPOFactory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCXAPOFactory_at_8;
void BSTScatterTableBase_dtor_BSXAudio2AudioEffect(void *object);

void atexit_BSCXAPOFactory() { BSTScatterTableBase_dtor_BSXAudio2AudioEffect(&BSCXAPOFactory_at_8); }
}   // namespace ns_atexit_BSCXAPOFactory

// @f4 0x142bfd030
namespace ns_atexit_BSDelayEffect_XAPOCache {
extern "C" void* BSCXAPOWrapper_vftable;
extern "C" void CXAPOBase_dtor(void* self);
extern "C" uint8_t BSCompanionAutodiscover_IS_BUSY_KEY;

extern "C" void atexit_BSDelayEffect_XAPOCache()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(&BSCompanionAutodiscover_IS_BUSY_KEY);
    int count = 7;
    do {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_BSDelayEffect_XAPOCache

// @f4 0x142bfd080
namespace ns_atexit_BSOverdrive_XAPOCache {
struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" {
    extern Object BSOverdrive_XAPOCreator_2;
    extern void* BSCXAPOWrapper_vftable;
}
void CXAPOBase_dtor(void*);

void atexit_BSOverdrive_XAPOCache()
{
    Object* object = &BSOverdrive_XAPOCreator_2;
    int count = 0xf;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        --object;
        object->vtable = vtable;
        CXAPOBase_dtor((void*)object);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_BSOverdrive_XAPOCache

// @f4 0x142bfd0e0
namespace ns_atexit_BSStateVariableFilter_XAPOCache {
extern "C" {
extern uint8_t BSDelayEffect_XAPOCache;
extern void* BSCXAPOWrapper_vftable;
}

void CXAPOBase_dtor(void* object);

struct WrapperObject
{
    void* vtable;
};

void atexit_BSStateVariableFilter_XAPOCache()
{
    char* cursor = (char*)&BSDelayEffect_XAPOCache;
    int i = 15;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        cursor -= 0x88;
        ((WrapperObject*)cursor)->vtable = vtable;
        CXAPOBase_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_BSStateVariableFilter_XAPOCache
