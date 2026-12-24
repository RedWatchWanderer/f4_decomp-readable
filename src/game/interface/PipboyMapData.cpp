// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <vector>
#include <functional>
#include <xmmintrin.h>
#include <xutility>
#include "BSFixedString.h"

// @f4 0x140c233f0
namespace ns_PipboyMapData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapData_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyMapData_lambda_3917b636_operator_call

// @f4 0x140c23440
namespace ns_PipboyMapData_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMapData_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PipboyMapData_lambda_4b841932_operator_call

// @f4 0x140c23640
namespace ns_PipboyMapData_GetPlayerMarker {
// Reasoned: one of two objects by index (0: 0x200, 1: 0x1f8), else NULL.
struct PipboyMapData_GetPlayerMarker_Object
{
    void* PipboyMapData_GetPlayerMarker(int32_t index) const;

    uint8_t unk000[0x1f8];
    void*   second; // 0x1f8
    void*   first;  // 0x200
};

void* PipboyMapData_GetPlayerMarker_Object::PipboyMapData_GetPlayerMarker(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace ns_PipboyMapData_GetPlayerMarker

// @f4 0x140c23670
namespace ns_PipboyMapData_GetCustomMarker {
struct Object;

struct Object
{
	char pad00[0x208];
	unsigned __int64 u208;
	unsigned __int64 u210;
};

unsigned __int64 PipboyMapData_GetCustomMarker(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 uResult = 0;
	switch (auiArg1)
	{
	case 0:
		uResult = apThis->u210;
		break;
	case 1:
		uResult = apThis->u208;
		break;
	}
	return uResult;
}
}   // namespace ns_PipboyMapData_GetCustomMarker

// @f4 0x140c236a0
namespace ns_PipboyMapData_GetPowerArmorMarker {
// Reasoned: one of two objects by index (0: 0x220, 1: 0x218), else NULL.
struct PipboyMapData_GetPowerArmorMarker_Object
{
    void* PipboyMapData_GetPowerArmorMarker(int32_t index) const;

    uint8_t unk000[0x218];
    void*   second; // 0x218
    void*   first;  // 0x220
};

void* PipboyMapData_GetPowerArmorMarker_Object::PipboyMapData_GetPowerArmorMarker(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace ns_PipboyMapData_GetPowerArmorMarker

// @f4 0x140c236d0
namespace ns_PipboyMapData_GetTravelLocationRefr {
struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct IdMap {
    uint8_t unk00[1];
};

struct Result {
    uint32_t value;
};

struct TableOwner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    uint32_t capacity;
    uint64_t unk130;
    HashEntry* sentinel;
    uint64_t unk140;
    HashEntry* entries;

    Result* PipboyMapData_GetTravelLocationRefr(Result* out, uint32_t key);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

Result* TableOwner::PipboyMapData_GetTravelLocationRefr(Result* out, uint32_t key)
{
    out->value = BSUntypedPointerHandle_21_5_hNull;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    HashEntry* found = 0;
    if (entries) {
        HashEntry* e = entries + ((uint64_t)(capacity - 1) & hash);
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    HashEntry* t = 0;
    if (found)
        t = found;
    {
        bool ok = t != 0;
        if (ok)
            out->value = t->value;
    }
    return out;
}
}   // namespace ns_PipboyMapData_GetTravelLocationRefr

// @f4 0x140c23780
namespace ns_PipboyMapData_GetCurrWorldspaceName {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_CurrWorldspaceNameKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrWorldspaceName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23780
const char* PipboyMapData::GetCurrWorldspaceName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_CurrWorldspaceNameKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_CurrWorldspaceNameKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace ns_PipboyMapData_GetCurrWorldspaceName

// @f4 0x140c23850
namespace ns_PipboyMapData_GetCurrCellName {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_CurrCellNameKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrCellName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23850
const char* PipboyMapData::GetCurrCellName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_CurrCellNameKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_CurrCellNameKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace ns_PipboyMapData_GetCurrCellName

// @f4 0x140c23920
namespace ns_PipboyMapData_GetWorldMapTextureName {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_WorldMapTextureKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetWorldMapTextureName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23920
const char* PipboyMapData::GetWorldMapTextureName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_WorldMapTextureKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_WorldMapTextureKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace ns_PipboyMapData_GetWorldMapTextureName

// @f4 0x140c23ff0
namespace ns_PipboyMapData_DoClearData {
// Empties the map data: clears its four hash tables and two arrays, calls the shared reset and zeroes the
// remaining pointers.

// A hash table whose slots chain through "next"; a slot with no next link is empty.
template <class Entry>
struct HashTable
{
    uint32_t unk00;      // 00
    uint32_t capacity;   // 04
    uint32_t freeCount;  // 08
    uint32_t goodCount;  // 0C
    Entry* sentinel;     // 10
    uint64_t unk18;      // 18
    Entry* entries;      // 20
};

struct MarkerEntry;
struct SmallEntry;

void BSTScatterTableKernel_NoOpFunctor_MapMarkerData(MarkerEntry* entry, uint64_t* value);
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(SmallEntry* entry, uint32_t* value);
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject(uint32_t* key, uint64_t* value);

// A table entry keyed by a 32-bit value.
struct MarkerEntry
{
    void Destroy() { BSTScatterTableKernel_NoOpFunctor_MapMarkerData(this, &value); }

    uint32_t key;        // 00
    uint64_t value;      // 08
    MarkerEntry* next;   // 10
};

// A table entry with a small value.
struct SmallEntry
{
    void Destroy() { BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(this, &value); }

    uint32_t key;        // 00
    uint32_t value;      // 04
    SmallEntry* next;    // 08
};

// A table entry whose key is passed by copy when it is destroyed.
struct KeyedEntry
{
    void Destroy()
    {
        uint32_t keyCopy = key;
        BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject(&keyCopy, &value);
    }

    uint32_t key;        // 00
    uint64_t value;      // 08
    KeyedEntry* next;    // 10
};

void PipboyObject_Clear(void* owner);
void MapMarker_DeletePlayerMarker();

// An array of records.
struct RecordArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10

    // Frees the records.
    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

struct MapData
{
    uint8_t unk000[0xE8];                // 000
    void* unkE8;                         // 0E8
    uint64_t unkF0;                      // 0F0
    HashTable<MarkerEntry> markers;      // 0F8
    uint64_t unk120;                     // 120
    HashTable<SmallEntry> unk128;        // 128
    RecordArray unk150;                  // 150
    RecordArray unk168;                  // 168
    uint64_t unk180;                     // 180
    HashTable<KeyedEntry> unk188;        // 188
    uint64_t unk1B0;                     // 1B0
    HashTable<KeyedEntry> unk1B8;        // 1B8
    uint8_t unk1E0[0x1F8 - 0x1E0];       // 1E0
    void* unk1F8[8];                     // 1F8
};

void PipboyMapData_DoClearData(MapData* data)
{
    PipboyObject_Clear(data->unkE8);
    {
        HashTable<MarkerEntry>* table = &data->markers;
        if (table->entries) {
            MarkerEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<SmallEntry>* table = &data->unk128;
        if (table->entries) {
            SmallEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    data->unk150.Clear();
    data->unk168.Clear();
    {
        HashTable<KeyedEntry>* table = &data->unk188;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<KeyedEntry>* table = &data->unk1B8;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    MapMarker_DeletePlayerMarker();
    for (int i = 0; i < 8; ++i)
        data->unk1F8[i] = 0;
}
}   // namespace ns_PipboyMapData_DoClearData

// @f4 0x140c24200
namespace ns_PipboyMapData_DoClearSink {
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0x60 - 0x30];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) throw() : entry(entry) {}
        const T& operator*() const throw() { return *entry; }
        const_iterator& operator++() throw() { ++entry; return *this; }
        bool operator!=(const const_iterator& other) const throw() { return entry != other.entry; }
        const T* entry;
    };
    const_iterator begin() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const_iterator end() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
namespace Workshop {
const BSTArray<ObjectRefHandle>& QAllWorkshopsArray() throw();
}

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent {
    static void UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw();
};
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;

extern void TravelMarkerStateChange_UnregisterSink(BSTEventSink<TravelMarkerStateChange::Event>* apSink) throw();
extern void TESQuestEvent_UnregisterSink(BSTEventSink<TESQuestEvent::Event>* apSink) throw();
extern void PlayerCharacterQuestEvent_UnregisterSink(BSTEventSink<PlayerCharacterQuestEvent::Event>* apSink) throw();
extern void CustomMarkerUpdate_UnregisterSink(BSTEventSink<CustomMarkerUpdate::Event>* apSink) throw();
extern void LocationMarkerArrayUpdate_UnregisterSink(BSTEventSink<LocationMarkerArrayUpdate::Event>* apSink) throw();
extern void LocalMapCameraUpdate_UnregisterSink(BSTEventSink<LocalMapCameraUpdate::Event>* apSink) throw();
extern void TESObjectREFR_Events_UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* apSink) throw();

struct PlayerUpdateSourceHolder {
    char pad[0x10];
    BSTEventSource<PlayerUpdateEvent> source;
};
struct ActorCellSourceHolder {
    char pad[0x4c8];
    BSTEventSource<BGSActorCellEvent> source;
};
extern PlayerUpdateSourceHolder* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
inline void PlayerUpdateEvent::UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->source.UnregisterSink(apSink);
}
extern ActorCellSourceHolder* pPlayer_2;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    virtual void DoClearSink();
    char pad[0x98 - 8];
};

class PipboyMapData : public PipboyDataGroup,
                      public BSTEventSink<TravelMarkerStateChange::Event>,
                      public BSTEventSink<PlayerUpdateEvent>,
                      public BSTEventSink<BGSActorCellEvent>,
                      public BSTEventSink<TESQuestEvent::Event>,
                      public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      public BSTEventSink<CustomMarkerUpdate::Event>,
                      public BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      public BSTEventSink<LocalMapCameraUpdate::Event>,
                      public BSTEventSink<TESLocationClearedEvent>,
                      public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void DoClearSink();
};

// src: PC_PDB_2019 0x140c24200
void PipboyMapData::DoClearSink()
{
    TravelMarkerStateChange_UnregisterSink(this);
    PlayerUpdateEvent::UnregisterSink(this);
    if (pPlayer_2)
        pPlayer_2->source.UnregisterSink(this);
    TESQuestEvent_UnregisterSink(this);
    PlayerCharacterQuestEvent_UnregisterSink(this);
    CustomMarkerUpdate_UnregisterSink(this);
    LocationMarkerArrayUpdate_UnregisterSink(this);
    LocalMapCameraUpdate_UnregisterSink(this);
    TESObjectREFR_Events_UnregisterForLocationCleared(this);
    const BSTArray<ObjectRefHandle>& workshops = Workshop::QAllWorkshopsArray();
    for (BSTArray<ObjectRefHandle>::const_iterator it = workshops.begin(), last = workshops.end(); it != last; ++it) {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*it, spworkshop);
        if (spworkshop)
            spworkshop->actorValueEvents.UnregisterSink(this);
    }
}
}   // namespace ns_PipboyMapData_DoClearSink

// @f4 0x140c24730
namespace ns_PipboyMapData_ProcessEvent_PlayerUpdateEvent {
uint8_t PlayerCamera_QCameraEquals(char*, uint32_t);
void PipboyMapData_UpdatePlayerMarkerPosition(char*);
void PipboyMapData_UpdatePlayerMarkerRotation(char*);
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);
void PipboyMapData_UpdateCurrLocationNames(char*);
extern char* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern char* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_PlayerUpdateEvent(char* arg0)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x1E0));
    if (value2 <= 0) {
        char* value3 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
        uint8_t result4 = PlayerCamera_QCameraEquals(value3, 1);
        if (result4 == 0) {
            PipboyMapData_UpdatePlayerMarkerPosition((arg0 - 0xA0));
            PipboyMapData_UpdatePlayerMarkerRotation((arg0 - 0xA0));
            PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xA0));
            PipboyMapData_UpdateCurrLocationNames((arg0 - 0xA0));
        }
    }
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_PlayerUpdateEvent

// @f4 0x140c247a0
namespace ns_PipboyMapData_ProcessEvent_BGSActorCellEvent {
extern "C" void* PipboyObject_GetMember_PipboyObject(void* self, void* name);
extern "C" void* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(void* self, void* name);
extern "C" void PipboyMapData_PopulateDoors(void* self, void* arg);
extern "C" void* PipboyMapData_LocalMarkerKeySC;
extern "C" void* PipboyMapData_DoorMarkersKeySC;

extern "C" int32_t PipboyMapData_ProcessEvent_BGSActorCellEvent(void* self, void* arg)
{
    if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        void* a = PipboyObject_GetMember_PipboyObject(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40), &PipboyMapData_LocalMarkerKeySC);
        void* b = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(a, &PipboyMapData_DoorMarkersKeySC);
        PipboyMapData_PopulateDoors(reinterpret_cast<uint8_t*>(self) - 0xA8, b);
    }
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_BGSActorCellEvent

// @f4 0x140c247f0
namespace ns_PipboyMapData_ProcessEvent_TESQuestEvent {
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_TESQuestEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 != 0) {
        if (value1 == 3) {
            PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB0));
        }
        return 0;
    }
    PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB0));
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_TESQuestEvent

// @f4 0x140c24820
namespace ns_PipboyMapData_ProcessEvent_PlayerCharacterQuestEvent {
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_PlayerCharacterQuestEvent(char* arg0)
{
    PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB8));
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_PlayerCharacterQuestEvent

// @f4 0x140c24840
namespace ns_PipboyMapData_ProcessEvent_CustomMarkerUpdate {
void PipboyMapData_UpdateCustomMarker(char*);
void PipboyMapData_UpdatePowerArmorMarker(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_CustomMarkerUpdate(char* arg0)
{
    PipboyMapData_UpdateCustomMarker((arg0 - 0xC0));
    PipboyMapData_UpdatePowerArmorMarker((arg0 - 0xC0));
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_CustomMarkerUpdate

// @f4 0x140c24870
namespace ns_PipboyMapData_ProcessEvent_LocationMarkerArrayUpdate {
struct PipboyMapData;
struct PipboyObject;
struct PipboyArray;
struct FixedText;
struct ObjectWithValue28;

namespace LocationMarkerArrayUpdate {
    struct Event {
        uint8_t clear;
    };
}

template <class Event>
class BSTEventSource;

enum BSEventNotifyControl {
    kContinue = 0
};

struct Entry {
    uint32_t handle;
    uint8_t pad4[0x4];
    PipboyObject* marker;
    Entry* next;
};

extern uint64_t PipboyMapData_WorldMarkerKeySC;
extern FixedText PipboyMapData_TravelLocationMarkersKeySC;

void BSTScatterTableKernel_NoOpFunctor_MapMarkerData(const uint32_t&, PipboyObject* const&);
PipboyObject* PipboyObject_GetMember_PipboyObject(PipboyObject*, const uint64_t&);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject*, FixedText*);
void PipboyMapData_PopulateTravelLocations(PipboyMapData*, PipboyArray*);
void PipboyMapData_UpdateWorldMapExtents(PipboyMapData*);

struct Object {
    uint8_t pad0[0x20];
    PipboyObject* rMapObject;
    uint8_t pad28[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t pad40[0x10];
    Entry* entries;

    BSEventNotifyControl PipboyMapData_ProcessEvent_LocationMarkerArrayUpdate(
        const LocationMarkerArrayUpdate::Event& arEvent,
        BSTEventSource<LocationMarkerArrayUpdate::Event>*);
};

BSEventNotifyControl Object::PipboyMapData_ProcessEvent_LocationMarkerArrayUpdate(
    const LocationMarkerArrayUpdate::Event& arEvent,
    BSTEventSource<LocationMarkerArrayUpdate::Event>*)
{
    if (arEvent.clear != 0) {
        Entry* cursor = entries;
        if (cursor != 0) {
            uint32_t count = capacity;
            if (count == 0)
                goto done;
            do {
                --count;
                if (cursor->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_MapMarkerData(cursor->handle, cursor->marker);
                    cursor->next = 0;
                }
                ++cursor;
            } while (count != 0);
            goto done;
        }
        capacity = 0;

    done:
        uint32_t value = capacity;
        freeCount = value;
        freeIndex = value;
    }

    uint32_t size = capacity - freeCount;
    if (size == 0) {
        PipboyMapData_PopulateTravelLocations(
            reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8),
            reinterpret_cast<PipboyArray*>(
                PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject_GetMember_PipboyObject(rMapObject, PipboyMapData_WorldMarkerKeySC), &PipboyMapData_TravelLocationMarkersKeySC)));
    }

    PipboyMapData_UpdateWorldMapExtents(reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8));
    return kContinue;
}
}   // namespace ns_PipboyMapData_ProcessEvent_LocationMarkerArrayUpdate

// @f4 0x140c24930
namespace ns_PipboyMapData_ProcessEvent_LocalMapCameraUpdate {
void PipboyMapData_UpdateLocalMapExtents(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_LocalMapCameraUpdate(char* arg0)
{
    PipboyMapData_UpdateLocalMapExtents((arg0 - 0xD0));
    return 0;
}
}   // namespace ns_PipboyMapData_ProcessEvent_LocalMapCameraUpdate

// @f4 0x140c24950
namespace ns_PipboyMapData_ProcessEvent_TESLocationClearedEvent {
class BGSKeyword;
class TBO_InstanceData;
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class BGSLocation {
    char formData[0x38];
public:
    BGSKeywordForm keywords;
};
class BGSDefaultObjectManager {
    char precedingObjects[0x818];
public:
    BGSKeyword* clearableLocationKeyword;
};
template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};
struct TESLocationClearedEvent { const BGSLocation* pLoc; };
template<class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue, kStop };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

class PipboyObject;
class MapMarkerData;
struct TravelMarkerTable {
    struct Entry {
        const MapMarkerData* marker;
        PipboyObject* object;
        Entry* next;
    };
    char allocator[12];
    unsigned capacity;
    char bookkeeping[24];
    Entry* entries;

    struct Iterator {
        Entry* current;
        Entry* limit;
        // Q14: Both iterator paths use the same empty-slot predicate.
        bool OnEmptySlot() const { return current < limit && !current->next; }
        Iterator(const TravelMarkerTable& table, bool atEnd) : current(0), limit(0) {
            if (table.entries) {
                limit = table.entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = table.entries;
                    while (OnEmptySlot())
                        ++current;
                }
            }
        }
        void operator++() {
            do {
                ++current;
            } while (OnEmptySlot());
        }
    };
};

class PipboyDataGroup {
protected:
    virtual ~PipboyDataGroup();
    char data[0x90];
};
class PipboyMapEventSinks : public PipboyDataGroup {
    char otherSinks[0x40];
};
class PipboyMapData : public PipboyMapEventSinks, public BSTEventSink<TESLocationClearedEvent> {
    void* actorValueSink;
    PipboyObject& rMapObject;
    TravelMarkerTable TravelLocationsMarkers;
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
};

void PipboyDataGroup_LockDataGroup(PipboyDataGroup*); // Locks the data group.
void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup*); // Unlocks the data group.
namespace BSContainer {
    enum ForEachResult { kStopIteration, kContinueIteration };
}
struct UpdateClearedMarker {
    PipboyMapData* map;
    const TESLocationClearedEvent& event;
    BSContainer::ForEachResult PipboyMapData_lambda_9253dbdd_operator_call(const MapMarkerData*, PipboyObject*) const;
};

// src: PC_PDB_2019 0x140c24950
BSEventNotifyControl PipboyMapData::ProcessEvent(const TESLocationClearedEvent& arEvt, BSTEventSource<TESLocationClearedEvent>*)
{
    const BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().clearableLocationKeyword;
    if (keyword && arEvt.pLoc->keywords.HasKeyword(keyword, 0)) {
        PipboyDataGroup_LockDataGroup(this);
        UpdateClearedMarker visit = { this, arEvt };
        TravelMarkerTable::Iterator iter(TravelLocationsMarkers, false);
        TravelMarkerTable::Iterator end(TravelLocationsMarkers, true);
        BSContainer::ForEachResult result = BSContainer::kContinueIteration;
        while (iter.current != end.current && result == BSContainer::kContinueIteration) {
            result = visit.PipboyMapData_lambda_9253dbdd_operator_call(iter.current->marker, iter.current->object);
            ++iter;
        }
        PipboyDataGroup_UnlockDataGroup(this);
    }
    return kContinue;
}
}   // namespace ns_PipboyMapData_ProcessEvent_TESLocationClearedEvent

// @f4 0x140c252d0
namespace ns_PipboyMapData_AddDoorFunctor_operator_call {
void TESObjectCELL_BuildLocalMapDoorList(void*, void*);

int PipboyMapData_AddDoorFunctor_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_BuildLocalMapDoorList(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace ns_PipboyMapData_AddDoorFunctor_operator_call

// @f4 0x140c25300
namespace ns_PipboyMapData_UpdateQuestTargetFunctor_ctor {
class TESObjectREFR;
class PipboyObject;
class PipboyArray;
class BGSInstancedQuestObjective;
class PipboyThrottleManager;
struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultHashPolicy;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle;
template <class K, class V, class S> class BSTHashMap;
template <class K, class P> class BSTSet;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace MapMarker
{
    enum MARKER_SCOPE
    {
    };
}

// The per-value change test vtables.
extern "C" char std_Func_impl_vftable_lambda_d254e71f[];
extern "C" char std_Func_impl_vftable_lambda_ed11d247[];
extern "C" char std_Func_impl_vftable_lambda_203712f3[];

struct FuncImplBase
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void DoCall() = 0;
    virtual void TargetType() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0;
};

// The change test callback: a small callable is constructed in place in the storage.
struct ThrottleCompare
{
    union
    {
        void* Pfn[3];
        void* pObj;
    } Space;
    FuncImplBase* pImpl;

    ThrottleCompare() { Reset(); }
    bool Local() const { return (void*)pImpl == (void*)&Space; }
    void Set(FuncImplBase* pPtr) { pImpl = pPtr; }
    void Reset() { Set(0); }
    void Tidy()
    {
        if (pImpl != 0)
        {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
    void Clear()
    {
        Tidy();
        Reset();
    }
    void Assign(void* pVTable)
    {
        Tidy();
        void* pVptr = &Space;
        *(void**)pVptr = pVTable;
        Set((FuncImplBase*)pVptr);
    }
};

template <class T>
struct PipboyThrottleSettings
{
    float fThreshold;
    ThrottleCompare Compare;

    PipboyThrottleSettings() { fThreshold = -1.0f; Compare.Clear(); }
};

class PipboyMapData
{
public:
    class UpdateQuestTargetFunctor
    {
    public:
        UpdateQuestTargetFunctor(
            BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
            PipboyArray& arQuestMarkers,
            const BGSInstancedQuestObjective& arObjective,
            BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
            MapMarker::MARKER_SCOPE aeScope,
            float afHeightReference,
            PipboyThrottleManager& arThrottleManager);

        BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;
        PipboyArray& rQuestMarkers;
        BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& rActiveMarkerHandles;
        const BGSInstancedQuestObjective& rObjective;
        MapMarker::MARKER_SCOPE eScope;
        const float fHeightReference;
        PipboyThrottleManager& rThrottleManager;
        PipboyThrottleSettings<float> LocalPositionThrottleSettings;
        PipboyThrottleSettings<float> WorldPositionThrottleSettings;
        PipboyThrottleSettings<unsigned char> HeightThrottleSettings;
        PipboyThrottleSettings<bool> SharedFlagThrottleSettings;
    };
};

// src: PC_PDB_2019 0x140c25300
PipboyMapData::UpdateQuestTargetFunctor::UpdateQuestTargetFunctor(
    BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
    PipboyArray& arQuestMarkers,
    const BGSInstancedQuestObjective& arObjective,
    BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
    MapMarker::MARKER_SCOPE aeScope,
    float afHeightReference,
    PipboyThrottleManager& arThrottleManager)
    : rQuestMarkerMap(arQuestMarkerMap),
      rQuestMarkers(arQuestMarkers),
      rActiveMarkerHandles(arActiveMarkerHandles),
      rObjective(arObjective),
      eScope(aeScope),
      fHeightReference(afHeightReference),
      rThrottleManager(arThrottleManager)
{
    LocalPositionThrottleSettings.Compare.Assign(std_Func_impl_vftable_lambda_d254e71f);
    LocalPositionThrottleSettings.fThreshold = 500.0f;
    WorldPositionThrottleSettings.Compare.Assign(std_Func_impl_vftable_lambda_ed11d247);
    WorldPositionThrottleSettings.fThreshold = 500.0f;
    HeightThrottleSettings.fThreshold = 500.0f;
    SharedFlagThrottleSettings.Compare.Assign(std_Func_impl_vftable_lambda_203712f3);
}
}   // namespace ns_PipboyMapData_UpdateQuestTargetFunctor_ctor

// @f4 0x140c25560
namespace ns_PipboyMapData_CreatePlayerMarker {
// Builds a node under parent and attaches three weighted children to it.

struct Impl;
struct ImplVtbl { void* pad[4]; void (*Destroy)(Impl*, bool heap); };
struct Impl { const ImplVtbl* vtbl; };

struct Weighted {               // a weight plus a small-buffer callable (40 bytes)
    float weight;               // +0x00
    char pad4[4];
    const void* storage[3];     // +0x08: the callable lives here
    Impl* impl;                 // +0x20: points at storage when set
};
struct Frame { Weighted a; Weighted b; };

struct Owner { char pad[136]; __int64 world; };   // +0x88

extern unsigned char std_Func_impl_vftable_lambda_c0f98d04[];
extern unsigned char std_Func_impl_vftable_lambda_b1f3e94a[];
extern float real_43a6aa3d;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyMapData_PlayerMarkerKeySC[];
extern unsigned char PipboyMapData_MarkerPositionXKeySC[];
extern unsigned char PipboyMapData_MarkerPositionYKeySC[];
extern unsigned char PipboyMapData_MarkerRotationKeySC[];
__int64 PipboyPrimitiveThrottledValue_float_ctor(void*, __int64, float, __int64, Weighted*);
__int64 PipboyObject_ctor(void*, __int64);
void PipboyObject_AddMember(__int64, const void*, __int64);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, int*);

static inline void* Allocate(int size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

static inline void Destroy(Weighted* w)
{
    Impl* impl = w->impl;
    if (impl)
        impl->vtbl->Destroy(impl, impl != (Impl*)w->storage);
}

__int64 PipboyMapData_CreatePlayerMarker(Owner* self, __int64 parent, float value)
{
    Frame f;
    void* mem = Allocate(152);
    __int64 node = mem ? PipboyObject_ctor(mem, parent) : 0;
    PipboyObject_AddMember(parent, PipboyMapData_PlayerMarkerKeySC, node);

    __int64 world = self->world;
    float v = value;
    f.a.weight = real_43a6aa3d;
    f.a.storage[0] = std_Func_impl_vftable_lambda_c0f98d04;
    *(unsigned int*)&f.a.storage[1] = *(unsigned int*)&v;
    f.a.impl = (Impl*)f.a.storage;
    __int64 child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_float_ctor((void*)child, world, 0.0f, node, &f.a);
    PipboyObject_AddMember(node, PipboyMapData_MarkerPositionXKeySC, child);

    world = self->world;
    child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_float_ctor((void*)child, world, 0.0f, node, &f.a);
    PipboyObject_AddMember(node, PipboyMapData_MarkerPositionYKeySC, child);

    world = self->world;
    f.b.weight = real_43a6aa3d;
    f.b.storage[0] = std_Func_impl_vftable_lambda_b1f3e94a;
    f.b.impl = (Impl*)f.b.storage;
    child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_float_ctor((void*)child, world, 0.0f, node, &f.b);
    PipboyObject_AddMember(node, PipboyMapData_MarkerRotationKeySC, child);

    if (f.b.impl) {
        Destroy(&f.b);
        f.b.impl = 0;
    }
    Destroy(&f.a);
    return node;
}
}   // namespace ns_PipboyMapData_CreatePlayerMarker

// @f4 0x140c25a50
namespace ns_PipboyMapData_UpdateCurrLocationNames {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
typedef void (*StoredCallback5)(uint64_t);
extern uint8_t str_empty[];
extern uint8_t PipboyMapData_CurrWorldspaceNameKeySC[];
extern uint8_t PipboyMapData_CurrCellNameKeySC[];
extern uint8_t PipboyMapData_WorldMapTextureKeySC[];
extern uint64_t pPlayer_2;
uint64_t WorldCameraMode_DetermineMapWorld();
uint64_t BSFixedStringCS_ctor_char(uint64_t, uint64_t);
uint64_t PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS(uint64_t, uint64_t);
void BSFixedStringCS_operator_assign(uint64_t, uint64_t);
void BSFixedStringCS_dtor(uint64_t);
uint64_t TESWorldSpace_GetWorldMapTextureName(uint64_t);
uint64_t PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(uint64_t, uint64_t);

void PipboyMapData_UpdateCurrLocationNames(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t *value4;
  uint8_t *value5;
  uint8_t *value6;
  uint8_t auStackX_10 [8];

  value1 = WorldCameraMode_DetermineMapWorld();
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)BSFixedStringCS_ctor_char((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_CurrWorldspaceNameKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_operator_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
    value5 = (uint8_t *)TESWorldSpace_GetWorldMapTextureName((uint64_t)(value1));
    value6 = str_empty;
    if (value5 != (uint8_t *)0x0) {
      value6 = value5;
    }
    value3 = (int64_t *)BSFixedStringCS_ctor_char((uint64_t)(auStackX_10),(uint64_t)(value6));
    value4 = (int64_t *)PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_WorldMapTextureKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_operator_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback3*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
  }
  value1 = *(int64_t *)(pPlayer_2 + 0xb8);
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback4*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)BSFixedStringCS_ctor_char((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_CurrCellNameKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_operator_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback5*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
  }
  return;
}
}   // namespace ns_PipboyMapData_UpdateCurrLocationNames

// @f4 0x140c269c0
namespace ns_PipboyMapData_UpdateQuestAndDoorMarkers {
struct CriticalSection {
  void *state[5];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection *);
struct PipboyValue {
  void *vtable;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
struct PipboyObject;
struct Entry {
  const char *key;
  PipboyObject *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const char *, unsigned);
struct MemberMap {
  bool lookup(const char *const &key, Entry *&result) const {
    result = find(key);
    return result != 0;
  }
  void *allocatorBase;
  unsigned flags;
  unsigned capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(const char *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    if (!entries)
      return 0;
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      while (entry && entry->key != key) {
        entry = entry->next;
        if (!entry)
          break;
        if (entry == sentinel)
          return 0;
      }
      return entry;
    }
    return 0;
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  PipboyObject *get(const char *const &key) const {
    PipboyObject *value = 0;
    Entry *entry = 0;
    members.lookup(key, entry);
    if (entry)
      value = static_cast<PipboyObject *>(entry->value);
    return value;
  }
};
extern const char *PipboyMapData_LocalMarkerKeySC, *PipboyMapData_WorldMarkerKeySC, *PipboyMapData_QuestMarkersKeySC;
struct BSCriticalSectionGuard {
  CriticalSection *section;
  explicit BSCriticalSectionGuard(CriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  ~BSCriticalSectionGuard() {
    if (section)
      LeaveCriticalSection(section);
  }
};

struct MarkerGroup {
  char state[0x30];
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
struct PipboyMapData {
  char base[0x60];
  CriticalSection lock;
  char sourceState[0x60];
  PipboyObject *root;
  char channels[0x60];
  void **markers;
  size_t capacity;
  unsigned count;
  ObjectRefHandle *handles;
  char channelState[0x10];
  MarkerGroup localMarkers, worldMarkers;
  char interpolation[8];
  float localScale;
  float blendParameters[2];
  float worldScale;
  void UpdateQuestMarkers(PipboyObject *, MarkerGroup *, unsigned, float);
  void UpdateDoorVisibility(void *, ObjectRefHandle);
  void UpdateQuestAndDoorMarkers() throw();
};
// src: Pipboy object layout and the Local, World and Quests property names.
void PipboyMapData::UpdateQuestAndDoorMarkers() throw() {
  PipboyObject *localMap = root->get(PipboyMapData_LocalMarkerKeySC);
  PipboyObject *localQuests = localMap->get(PipboyMapData_QuestMarkersKeySC);
  UpdateQuestMarkers(localQuests, &localMarkers, true, localScale);
  PipboyObject *worldMap = root->get(PipboyMapData_WorldMarkerKeySC);
  PipboyObject *worldQuests = worldMap->get(PipboyMapData_QuestMarkersKeySC);
  UpdateQuestMarkers(worldQuests, &worldMarkers, false, worldScale);
  BSCriticalSectionGuard guard(lock);
  for (unsigned i = 0; i < count; ++i) {
    void *marker = markers[i];
    ObjectRefHandle handle = handles[i];
    UpdateDoorVisibility(marker, handle);
  }
}
}   // namespace ns_PipboyMapData_UpdateQuestAndDoorMarkers

// @f4 0x140c26c40
namespace ns_PipboyMapData_CreateCustomMarker {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// member names (BSFixedString)
extern char PipboyMapData_CustomMarkerKeySC;
extern char PipboyMapData_MarkerPositionXKeySC;
extern char PipboyMapData_MarkerPositionYKeySC;
extern char PipboyMapData_MarkerHeightStateKeySC;
extern char PipboyMapData_MarkerVisibleKeySC;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char PipboyPrimitiveValue_float_vftable;
extern char PipboyPrimitiveValue_unsigned_char_vftable;
extern char PipboyPrimitiveValue_bool_vftable;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_PipboyMapData_CreateCustomMarker
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_PipboyMapData_CreateCustomMarker : PipboyValue_PipboyMapData_CreateCustomMarker
{
	T value; // 0x18
};

PipboyValue_PipboyMapData_CreateCustomMarker* PipboyObject_ctor(void* memory, PipboyValue_PipboyMapData_CreateCustomMarker* parent);
void PipboyValue_ctor(void* memory, PipboyValue_PipboyMapData_CreateCustomMarker* parent);
void PipboyObject_AddMember(PipboyValue_PipboyMapData_CreateCustomMarker* object, void* name, PipboyValue_PipboyMapData_CreateCustomMarker* value);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <class T>
static PipboyValue_PipboyMapData_CreateCustomMarker* NewPrimitive(PipboyValue_PipboyMapData_CreateCustomMarker* parent, void* vtbl)
{
	PipboyPrimitive_PipboyMapData_CreateCustomMarker<T>* value = (PipboyPrimitive_PipboyMapData_CreateCustomMarker<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_PipboyMapData_CreateCustomMarker* PipboyMapData_CreateCustomMarker(PipboyValue_PipboyMapData_CreateCustomMarker* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_PipboyMapData_CreateCustomMarker* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_CustomMarkerKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionXKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionYKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerHeightStateKeySC, NewPrimitive<uint8_t>(object, &PipboyPrimitiveValue_unsigned_char_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerVisibleKeySC, NewPrimitive<bool>(object, &PipboyPrimitiveValue_bool_vftable));
	return object;
}
}   // namespace ns_PipboyMapData_CreateCustomMarker

// @f4 0x140c27150
namespace ns_PipboyMapData_CreatePowerArmorMarker {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// member names (BSFixedString)
extern char PipboyMapData_PowerArmorMarkerKeySC;
extern char PipboyMapData_MarkerPositionXKeySC;
extern char PipboyMapData_MarkerPositionYKeySC;
extern char PipboyMapData_MarkerHeightStateKeySC;
extern char PipboyMapData_MarkerVisibleKeySC;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char PipboyPrimitiveValue_float_vftable;
extern char PipboyPrimitiveValue_unsigned_char_vftable;
extern char PipboyPrimitiveValue_bool_vftable;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_PipboyMapData_CreatePowerArmorMarker
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_PipboyMapData_CreatePowerArmorMarker : PipboyValue_PipboyMapData_CreatePowerArmorMarker
{
	T value; // 0x18
};

PipboyValue_PipboyMapData_CreatePowerArmorMarker* PipboyObject_ctor(void* memory, PipboyValue_PipboyMapData_CreatePowerArmorMarker* parent);
void PipboyValue_ctor(void* memory, PipboyValue_PipboyMapData_CreatePowerArmorMarker* parent);
void PipboyObject_AddMember(PipboyValue_PipboyMapData_CreatePowerArmorMarker* object, void* name, PipboyValue_PipboyMapData_CreatePowerArmorMarker* value);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <class T>
static PipboyValue_PipboyMapData_CreatePowerArmorMarker* NewPrimitive(PipboyValue_PipboyMapData_CreatePowerArmorMarker* parent, void* vtbl)
{
	PipboyPrimitive_PipboyMapData_CreatePowerArmorMarker<T>* value = (PipboyPrimitive_PipboyMapData_CreatePowerArmorMarker<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_PipboyMapData_CreatePowerArmorMarker* PipboyMapData_CreatePowerArmorMarker(PipboyValue_PipboyMapData_CreatePowerArmorMarker* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_PipboyMapData_CreatePowerArmorMarker* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_PowerArmorMarkerKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionXKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionYKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerHeightStateKeySC, NewPrimitive<uint8_t>(object, &PipboyPrimitiveValue_unsigned_char_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerVisibleKeySC, NewPrimitive<bool>(object, &PipboyPrimitiveValue_bool_vftable));
	return object;
}
}   // namespace ns_PipboyMapData_CreatePowerArmorMarker

// @f4 0x140c27660
namespace ns_PipboyMapData_UpdateMarkerPositionFromRef {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object3
{
    uint8_t pad0[0x88];
    unsigned char m88;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj28
{
    float m0;
    float m4;
    float m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*, int);
void* TESObjectREFR_GetWorldSpace(void*);
void* TESWorldSpace_AdjustMapMarkerCoord(void*, void*, bool);
void* PipboyMapData_UpdateMarkerPosition(void*, void*, float);

void PipboyMapData_UpdateMarkerPositionFromRef(void* rMarker, Object* aObjectRefr, int aeScope, float afHeightReference)
{
    Object2* tmp;
    int tmp2;
    StackObj28 tmp3;
    int value = aObjectRefr->m0;
    tmp = 0;
    tmp2 = value;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&tmp2, &tmp, aeScope);
    tmp3.m0 = tmp->md0;
    tmp3.m4 = tmp->md4;
    tmp3.m8 = tmp->md8;
    Object4* value5 = (Object4*)tmp;
    Object3* result2 = (Object3*)TESObjectREFR_GetWorldSpace(tmp);
    if (result2 != 0)
    {
        if (aeScope == 0 || (result2->m88 & 0x40) == 0)
        {
            TESWorldSpace_AdjustMapMarkerCoord(result2, &tmp3, false);
        }
    }
    if (value5 != 0)
    {
        Object5* sub = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    PipboyMapData_UpdateMarkerPosition(rMarker, &tmp3, afHeightReference);
}
}   // namespace ns_PipboyMapData_UpdateMarkerPositionFromRef

// @f4 0x140c279a0
namespace ns_PipboyMapData_CreateMapExtents {
// Adds a Pipboy object under `parent` and fills it with six float members, all zero;
// returns the new object.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// member names (BSFixedString)
extern char PipboyMapData_MapExtentsKeySC;
extern char PipboyMapData_MapExtentsNorthWestXKeySC;
extern char PipboyMapData_MapExtentsNorthWestYKeySC;
extern char PipboyMapData_MapExtentsNorthEastXKeySC;
extern char PipboyMapData_MapExtentsNorthEastYKeySC;
extern char PipboyMapData_MapExtentsSouthWestXKeySC;
extern char PipboyMapData_MapExtentsSouthWestYKeySC;
// PipboyPrimitiveValue<float> vtable
extern char PipboyPrimitiveValue_float_vftable;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_PipboyMapData_CreateMapExtents
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_PipboyMapData_CreateMapExtents : PipboyValue_PipboyMapData_CreateMapExtents
{
	T value; // 0x18
};

PipboyValue_PipboyMapData_CreateMapExtents* PipboyObject_ctor(void* memory, PipboyValue_PipboyMapData_CreateMapExtents* parent);
void PipboyValue_ctor(void* memory, PipboyValue_PipboyMapData_CreateMapExtents* parent);
void PipboyObject_AddMember(PipboyValue_PipboyMapData_CreateMapExtents* object, void* name, PipboyValue_PipboyMapData_CreateMapExtents* value);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <class T>
static PipboyValue_PipboyMapData_CreateMapExtents* NewPrimitive(PipboyValue_PipboyMapData_CreateMapExtents* parent, void* vtbl)
{
	PipboyPrimitive_PipboyMapData_CreateMapExtents<T>* value = (PipboyPrimitive_PipboyMapData_CreateMapExtents<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_PipboyMapData_CreateMapExtents* PipboyMapData_CreateMapExtents(PipboyValue_PipboyMapData_CreateMapExtents* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_PipboyMapData_CreateMapExtents* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_MapExtentsKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthWestXKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthWestYKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthEastXKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthEastYKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsSouthWestXKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsSouthWestYKeySC, NewPrimitive<float>(object, &PipboyPrimitiveValue_float_vftable));
	return object;
}
}   // namespace ns_PipboyMapData_CreateMapExtents

// @f4 0x140c27c90
namespace ns_PipboyMapData_UpdateWorldMapExtents {
struct PipboyDataGroup;
struct PipboyMembers;

struct MapPoint {
    MapPoint(int16_t px, int16_t py) : x((float)(px << 12)), y((float)(py << 12)) {}
    float x;
    float y;
};

struct MapCell {
    char pad00[8];
    int16_t left;               // 0x08
    int16_t top;                // 0x0a
    int16_t right;              // 0x0c
    int16_t bottom;             // 0x0e
};

struct PipboyMapOwner {
    char pad00[0x228];
    PipboyMembers* members;     // 0x228
    void PipboyMapData_UpdateWorldMapExtents();
};

void* WorldCameraMode_DetermineMapWorld(PipboyMapOwner* owner) throw();
MapCell* TESWorldSpace_GetWorldMapData(void* world) throw();
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* members, const MapPoint& a, const MapPoint& b, const MapPoint& c);

void PipboyMapOwner::PipboyMapData_UpdateWorldMapExtents()
{
    void* world = WorldCameraMode_DetermineMapWorld(this);
    if (world)
    {
        MapCell* cell = TESWorldSpace_GetWorldMapData(world);
        if (cell)
        {
            UpdatePipboyMapCorners((PipboyDataGroup*)this, members,
                MapPoint(cell->left, cell->top),
                MapPoint(cell->right, cell->top),
                MapPoint(cell->left, cell->bottom));
        }
    }
}
}   // namespace ns_PipboyMapData_UpdateWorldMapExtents

// @f4 0x140c27d40
namespace ns_PipboyMapData_UpdateLocalMapExtents {
// A 3D point returned by the first helper.  src: reasoned name
struct Vec3 {
    float x, y, z;
};

// A 2D point handed to the second helper.  src: reasoned name
struct Vec2 {
    float x, y;
};

// The object holding the target pointer at +0x230.  src: reasoned name
struct Source {
    uint8_t pad000[0x230];
    void*   field230;  // +0x230
};

extern "C" void nsPipboy_LocalMap_GetLocalMapCameraExtents(Vec3* c, Vec3* b, Vec3* a);
extern "C" void PipboyMapData_UpdateMapExtents(Source* self, void* target, Vec2* c, Vec2* b, Vec2* a);

// Projects the three helper points to 2D and forwards them.
// src: reasoned name
void PipboyMapData_UpdateLocalMapExtents(Source* self)
{
    Vec3 a, b, c;
    nsPipboy_LocalMap_GetLocalMapCameraExtents(&c, &b, &a);

    Vec2 pa = { a.x, a.y };
    Vec2 pb = { b.x, b.y };
    Vec2 pc = { c.x, c.y };

    PipboyMapData_UpdateMapExtents(self, self->field230, &pc, &pb, &pa);
}
}   // namespace ns_PipboyMapData_UpdateLocalMapExtents

// @f4 0x140c28140
namespace ns_PipboyMapData_lambda_4d7452ac_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PipboyMapData_lambda_4d7452ac_operator_call: notify the optional object, then report success.
int PipboyMapData_lambda_4d7452ac_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_PipboyMapData_lambda_4d7452ac_operator_call

// @f4 0x140c28170
namespace ns_PipboyMapData_lambda_4d7452ac_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int PipboyMapData_lambda_4d7452ac_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_PipboyMapData_lambda_4d7452ac_helper_func_cdecl

// @f4 0x140c28250
namespace ns_PipboyMapData_lambda_ab494eda_operator_call {
class BGSKeyword;
class TBO_InstanceData;

enum MARKER_TYPE
{
    kMarkerType_None = 0
};

class IKeywordFormBase
{
public:
    virtual void Unused0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void Unused2();
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pUnk00;                  // 0x00
    void* pUnk08;                  // 0x08
    void* pUnk10;                  // 0x10
    unsigned short usUnk18;        // 0x18
    unsigned char cFormType;       // 0x1a
    unsigned char ucUnk1b;         // 0x1b
    unsigned int uiUnk1c;          // 0x1c
    void* pUnk20;                  // 0x20
    void* pUnk28;                  // 0x28
    void* pUnk30;                  // 0x30
    void* pUnk38;                  // 0x38
    void* pUnk40;                  // 0x40
    void* pUnk48;                  // 0x48
    IKeywordFormBase keywordForm;  // 0x50
};

class MapMarkerData
{
public:
    MARKER_TYPE GetMarkerType() const;
};

struct MapMarkerKeywordEntry
{
    const BGSKeyword* pKeyword;  // 0x00
    unsigned int formID;         // 0x08
    unsigned int uiUnk0C;        // 0x0c
};

struct TravelMarkerStateChangeEvent
{
    unsigned int uiUnk00;              // 0x00
    unsigned int uiUnk04;              // 0x04
    MapMarkerData* pMapMarkerData;     // 0x08
};

template <typename T>
class PipboyPrimitiveValue
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void OnValueChanged();
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    T value;        // 0x18

    void SetValue(T avValue)
    {
        if (value != avValue)
        {
            value = avValue;
            OnValueChanged();
        }
    }
};

struct MapMarkerPipboyClosure
{
    bool* pTravelLocFound;                                  // 0x00
    bool* pMarkerFound;                                     // 0x08
    BGSKeyword** ppKeyword;                                 // 0x10
    PipboyPrimitiveValue<unsigned int>** ppMarkerType;      // 0x18
    TravelMarkerStateChangeEvent* pEvent;                   // 0x20
};

extern BGSKeyword* WorkshopLocRefType_DO_pForm;
extern BGSKeyword* MapMarkerAlwaysExclude_DO_pForm;
extern BGSKeyword* MapMarkerVassal_DO_pForm;

// src: PC_PDB_2019 0x140c28250
int PipboyMapData_lambda_ab494eda_operator_call(MapMarkerPipboyClosure* self, MapMarkerKeywordEntry* arData)
{
    if (WorkshopLocRefType_DO_pForm && arData->pKeyword == WorkshopLocRefType_DO_pForm)
    {
        *self->pTravelLocFound = true;

        TESForm* pForm = TESForm::GetFormByNumericID(arData->formID);
        if (pForm && pForm->cFormType == 0x40)
        {
            BGSKeyword* pTravelKeyword = MapMarkerAlwaysExclude_DO_pForm;
            BGSKeyword* pCityKeyword = MapMarkerVassal_DO_pForm;
            IKeywordFormBase* pKeywords = &pForm->keywordForm;

            if (pKeywords->HasKeyword(pTravelKeyword, 0))
                *self->pMarkerFound = true;
            else if (pKeywords->HasKeyword(*self->ppKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x42);
            else if (pKeywords->HasKeyword(pCityKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x43);
            else
            {
                unsigned long long mt = (unsigned int)self->pEvent->pMapMarkerData->GetMarkerType();
                (*self->ppMarkerType)->SetValue((unsigned int)mt);
            }
        }

        return 0;
    }

    return 1;
}
}   // namespace ns_PipboyMapData_lambda_ab494eda_operator_call

// @f4 0x140c283a0
namespace ns_PipboyMapData_lambda_f6114e88_operator_call {
struct TESObjectREFR;

struct FormEvent
{
    void* source;
    uint32_t formID;
};

struct FormMatcher
{
    virtual void Unk00();
    virtual bool Matches(TESObjectREFR* ref, void* context);
};

struct TESForm
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    FormMatcher matcher;
};

extern void* WorkshopLocRefType_DO_pForm;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct MatchFunctor
{
    TESObjectREFR** ref;
    bool* found;

    int PipboyMapData_lambda_f6114e88_operator_call(const FormEvent* event);
};

int MatchFunctor::PipboyMapData_lambda_f6114e88_operator_call(const FormEvent* event)
{
    if (!WorkshopLocRefType_DO_pForm || event->source != WorkshopLocRefType_DO_pForm)
        return 1;
    TESForm* form = TESForm_GetFormByNumericID(event->formID);
    if (form && form->formType == 0x40 && form->matcher.Matches(*ref, 0))
        *found = true;
    return 0;
}
}   // namespace ns_PipboyMapData_lambda_f6114e88_operator_call

// @f4 0x140c28e80
namespace ns_PipboyMapData_lambda_5aa250a8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapData_lambda_5aa250a8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyMapData_lambda_5aa250a8_operator_call

// @f4 0x140c28f00
namespace ns_PipboyMapData_lambda_d66dfcb6_operator_call {
extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* destination, void* source, uint32_t identifier);

// PipboyMapData_lambda_d66dfcb6_operator_call: looks up a non-null handle and, when present, forwards it
// together with the context identifier to the object at the fixed global slot.
bool PipboyMapData_lambda_d66dfcb6_operator_call(uint32_t* identifier, void** handleOut)
{
    void* handle = *handleOut;
    if (handle)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, handle, *identifier);
    }
    return false;
}
}   // namespace ns_PipboyMapData_lambda_d66dfcb6_operator_call

// @f4 0x140c28f80
namespace ns_PipboyMapData_lambda_cb9c432b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapData_lambda_cb9c432b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyMapData_lambda_cb9c432b_operator_call

// @f4 0x140c29010
namespace ns_PipboyMapData_lambda_4da13f46_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyMapData_lambda_4da13f46_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PipboyMapData_lambda_4da13f46_operator_call

// @f4 0x140c29030
namespace ns_PipboyMapData_lambda_4da13f46_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyMapData_lambda_4da13f46_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PipboyMapData_lambda_4da13f46_helper_func_cdecl

// @f4 0x140c29080
namespace ns_PipboyMapData_lambda_81f7546c_operator_call {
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
bool PipboyMapData_lambda_81f7546c_operator_call(void* context, Entry** item)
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
}   // namespace ns_PipboyMapData_lambda_81f7546c_operator_call

// @f4 0x140c290d0
namespace ns_PipboyMapData_lambda_81f7546c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMapData_lambda_81f7546c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PipboyMapData_lambda_81f7546c_helper_func_cdecl

// @f4 0x140c29130
namespace ns_PipboyMapData_lambda_fee687d2_operator_call {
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
bool PipboyMapData_lambda_fee687d2_operator_call(void* context, Entry** item)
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
}   // namespace ns_PipboyMapData_lambda_fee687d2_operator_call

// @f4 0x140c29180
namespace ns_PipboyMapData_lambda_fee687d2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMapData_lambda_fee687d2_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PipboyMapData_lambda_fee687d2_helper_func_cdecl

// @f4 0x140c29240
namespace ns_PipboyMapData_lambda_1bc76ee0_operator_call {
extern "C" uint32_t PipboyMapData_lambda_ab494eda_operator_call(void* self, void* param);

struct BGSLocation_lambda_8bef89a6_operator_call_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t PipboyMapData_lambda_1bc76ee0_operator_call(BGSLocation_lambda_8bef89a6_operator_call_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = PipboyMapData_lambda_ab494eda_operator_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace ns_PipboyMapData_lambda_1bc76ee0_operator_call

// @f4 0x140c292a0
namespace ns_PipboyMapData_lambda_4d0a7437_operator_call {
// A reference to a form: its owner and its form ID.
struct FormEntry
{
	void* m_owner;
	uint32_t m_formID;
};

// The interface at +0x50 of the form that answers the test.
struct FormTest
{
	virtual void Vfunc00();
	virtual bool Test(void* a_subject, void* a_extra);
};

// A form as far as this code reads it.
struct Form
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint16_t m_unk18;
	uint8_t m_formType;
	uint8_t m_unk1B;
	uint32_t m_unk1C;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	FormTest m_test;
};

Form* TESForm_GetFormByNumericID(uint32_t a_formID);

extern void* WorkshopLocRefType_DO_pForm;

// What the test is asked about and where its answer goes.
struct TestContext
{
	void** m_subject;
	bool* m_passed;
};

// The visitor: where the visited entry is copied, where the result goes, and the test.
struct FormVisitor
{
	FormEntry* m_current;
	uint32_t* m_result;
	TestContext* m_context;

	uint32_t PipboyMapData_lambda_4d0a7437_operator_call(const FormEntry* a_entry);
};

// Copies the visited entry; when it belongs to the owner in WorkshopLocRefType_DO_pForm, looks its form up and, for a form of
// type 0x40, asks the form's test about the subject, noting a pass; such an entry ends the visit (0).
uint32_t FormVisitor::PipboyMapData_lambda_4d0a7437_operator_call(const FormEntry* a_entry)
{
	m_current->m_owner = a_entry->m_owner;
	m_current->m_formID = a_entry->m_formID;
	FormEntry* entry = m_current;
	TestContext* context = m_context;
	uint32_t result = 1;
	if (WorkshopLocRefType_DO_pForm && entry->m_owner == WorkshopLocRefType_DO_pForm)
	{
		Form* form = TESForm_GetFormByNumericID(entry->m_formID);
		if (form && form->m_formType == 0x40)
		{
			if (form->m_test.Test(*context->m_subject, 0))
				*context->m_passed = true;
		}
		result = 0;
	}
	*m_result = result;
	return *m_result;
}
}   // namespace ns_PipboyMapData_lambda_4d0a7437_operator_call

// @f4 0x140c29350
namespace ns_PipboyMapData_lambda_ed30ce91_operator_call {
extern "C" uint32_t PipboyMapData_lambda_dce3c2e4_operator_call(void* self, void* param);

struct BGSLocation_lambda_8bef89a6_operator_call_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t PipboyMapData_lambda_ed30ce91_operator_call(BGSLocation_lambda_8bef89a6_operator_call_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = PipboyMapData_lambda_dce3c2e4_operator_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace ns_PipboyMapData_lambda_ed30ce91_operator_call

// @f4 0x140c29590
namespace ns_std_function_bool_cdecl_bool_bool_operator_assign_lambda_203712f3 {
// src: PC_PDB_2019 0x140c29590
extern uint8_t std_Func_impl_vftable_lambda_203712f3[];
struct Obj { void** vtable; char pad[0x10]; void* self; };
void* ObjDtor(Obj* self)
{
    void** tail = &self->self;
    void* p = *tail;
    if (p) {
        void** vt = *(void***)p;
        bool ne = (p != self);
        ((void(__fastcall*)(void*, bool))vt[4])(p, ne);
        *tail = 0;
    }
    void* r = self;
    self->vtable = (void**)std_Func_impl_vftable_lambda_203712f3;
    *tail = r;
    return r;
}
}   // namespace ns_std_function_bool_cdecl_bool_bool_operator_assign_lambda_203712f3

// @f4 0x140c295d0
namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_b1f3e94a {
extern "C" void* std_Func_impl_vftable_lambda_b1f3e94a;

struct Cls {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* obj18;
};

extern "C" Cls* std_function_bool_cdecl_float_float_operator_assign_lambda_b1f3e94a(Cls* self)
{
    void* p = self->obj18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(p, p != self);
        self->obj18 = nullptr;
    }
    self->vtable = &std_Func_impl_vftable_lambda_b1f3e94a;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->obj18 = self;
    return self;
}
}   // namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_b1f3e94a

// @f4 0x140c29610
namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_c0f98d04 {
extern "C" void* std_Func_impl_vftable_lambda_c0f98d04;

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" Cls* std_function_bool_cdecl_float_float_operator_assign_lambda_c0f98d04(Cls* self, uint32_t* src)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->unk18 = nullptr;
    }
    self->vtable = &std_Func_impl_vftable_lambda_c0f98d04;
    uint32_t v = *src;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = v;
    self->unk18 = self;
    return self;
}
}   // namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_c0f98d04

// @f4 0x140c29660
namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_d254e71f {
extern "C" void* std_Func_impl_vftable_lambda_d254e71f;

struct Cls {
    void* vtable;
    uint8_t unk08[0x10];
    void* unk18;
};

extern "C" Cls* std_function_bool_cdecl_float_float_operator_assign_lambda_d254e71f(Cls* self)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
        self->unk18 = nullptr;
    }
    void* vtable = &std_Func_impl_vftable_lambda_d254e71f;
    self->vtable = vtable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk18 = self;
    return self;
}
}   // namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_d254e71f

// @f4 0x140c296a0
namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_ed11d247 {
extern "C" void* std_Func_impl_vftable_lambda_ed11d247;

struct Cls {
    void** vtbl;
    uint8_t unk08[0x10];
    void* target;
};

extern "C" Cls* std_function_bool_cdecl_float_float_operator_assign_lambda_ed11d247(Cls* self)
{
    void* p = self->target;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        uint8_t dl = (p != self) ? 1 : 0;
        reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[4])(p, dl);
        self->target = nullptr;
    }
    self->vtbl = &std_Func_impl_vftable_lambda_ed11d247;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->target = self;
    return self;
}
}   // namespace ns_std_function_bool_cdecl_float_float_operator_assign_lambda_ed11d247

// @f4 0x140c29740
namespace ns_BSCRC32_CRC_MapMarkerData_PipboyMapData {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_MapMarkerData_PipboyMapData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_MapMarkerData_PipboyMapData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_MapMarkerData_PipboyMapData

// @f4 0x140c29760
namespace ns_BSCRC32_CRC_MapMarkerData_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_MapMarkerData_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_MapMarkerData_BSIntToType

// @f4 0x140c297f0
namespace ns_PipboyObject_CreateMember_unsigned_char_PipboyMapData {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_unsigned_char_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember_unsigned_char_PipboyMapData(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = apArg2->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = PipboyPrimitiveValue_unsigned_char_vftable;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace ns_PipboyObject_CreateMember_unsigned_char_PipboyMapData

// @f4 0x140c29890
namespace ns_PipboyObject_CreateMember_unsigned_char_PipboyThrottleManager {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_unsigned_char_ctor(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_unsigned_char_PipboyThrottleManager(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_unsigned_char_PipboyThrottleManager(void* key,const unsigned char& kind,void* arg,void* last){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);Object* memory=(Object*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_unsigned_char_ctor(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace ns_PipboyObject_CreateMember_unsigned_char_PipboyThrottleManager

// @f4 0x140c299f0
namespace ns_PipboyObject_CreateMember_BSStringT_char_1_DynamicMemoryManagementPol {
struct BSStringPool {
	struct Entry;
};

class BSFixedString {
public:
	BSStringPool::Entry* pData;
};

template <class T, int N>
class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0)
	{
		Set(other.pString ? other.pString : "", 0);
	}
	bool Set(const char* str, unsigned long long len) throw();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class PipboyValue {
public:
	char header[24]; // src: PC_PDB_2019 0x140c299f0
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
	T value;
	PipboyPrimitiveValue(T val, PipboyValue* parent) throw();
	static void* operator new(size_t size) throw();
};

template <class T>
class PipboyPrimitiveValue;

class MemoryManager {
	template <class T>
	friend class PipboyPrimitiveValue;

protected:
	static void UpdateInitState(char* buf, unsigned* fence);

public:
	void* Allocate(unsigned long long size, unsigned align, bool aligned);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

template <class T>
void* PipboyPrimitiveValue<T>::operator new(size_t size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class PipboyObject : public PipboyValue {
public:
	char MemberMap[48];
	char AddedMemberIds[48];
	char RemovedMemberIds[24];
	bool bNewlyCreated;
private:
	void AddMember(const BSFixedString& name, PipboyValue* value);
public:
	template <class T>
	PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue);
};

template <>
PipboyPrimitiveValue<BSString>& PipboyObject::CreateMember<BSString>(const BSFixedString& arName, const BSString& aValue)
{
	PipboyPrimitiveValue<BSString>* member = new PipboyPrimitiveValue<BSString>(aValue, this);
	AddMember(arName, member);
	return *member;
}
}   // namespace ns_PipboyObject_CreateMember_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x140c29ac0
namespace ns_PipboyObject_CreateMember_BGSLocalizedString {
// Opaque forward declarations
struct PipboyValue; // src: PDB 1.10.155
struct PipboyObject; // src: PDB 1.10.155
struct BSFixedString; // src: PDB 1.10.155
struct BSFixedStringCS; // src: PDB 1.10.155
struct PipboyPrimitiveValue_BGSLocalizedString; // src: reasoned
struct BGSLocalizedString; // src: PDB 1.10.155

// MemoryManager globals (from disassembly)
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Vtable
extern const unsigned char PipboyPrimitiveValue_BGSLocalizedString_vftable[];

// Callees
extern void MemoryManager_UpdateInitState(char* aBuffer, unsigned int* aInitFence);
extern void* MemoryManager_Allocate(char* aBuffer, unsigned int aSize, unsigned int aAlign, char aFlag);
extern void BSFixedStringCS_ctor_2(void* dst, const void* src);
extern void BSFixedStringCS_dtor(void* thisPtr);
extern void PipboyValue_ctor(void* thisPtr, void* pParent);
extern void PipboyObject_AddMember(PipboyObject* thisPtr, const BSFixedString* arName, PipboyValue* aValue);

PipboyPrimitiveValue_BGSLocalizedString* PipboyObject_CreateMember_BGSLocalizedString(
    PipboyObject* thisPtr,
    const BSFixedString* arName,
    const BGSLocalizedString* aValue)
{
    void* v6;
    __int64 aRhs[1];

    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    v6 = MemoryManager_Allocate((char*)MemoryManager_Instance_cbuffer, 0x20, 0, false);

    if (v6 != nullptr)
    {
        BSFixedStringCS_ctor_2(aRhs, (const void*)aValue);
        PipboyValue_ctor(v6, thisPtr);
        *(__int64*)v6 = (__int64)PipboyPrimitiveValue_BGSLocalizedString_vftable;
        BSFixedStringCS_ctor_2((void*)((char*)v6 + 0x18), aRhs);
        BSFixedStringCS_dtor(aRhs);
    }
    else
    {
        v6 = nullptr;
    }

    PipboyObject_AddMember(thisPtr, arName, (PipboyValue*)v6);
    return (PipboyPrimitiveValue_BGSLocalizedString*)v6;
}
}   // namespace ns_PipboyObject_CreateMember_BGSLocalizedString

// @f4 0x140c29b80
namespace ns_PipboyObject_CreateMember_bool_PipboyThrottleManager {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_bool_ctor(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_bool_PipboyThrottleManager(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_bool_PipboyThrottleManager(void* key,const unsigned char& kind,void* arg,void* last){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);Object* memory=(Object*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_bool_ctor(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace ns_PipboyObject_CreateMember_bool_PipboyThrottleManager

// @f4 0x140c29c30
namespace ns_Find_BGSActorCellEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSActorCellEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSActorCellEvent_ArrayEqualFunctor

// @f4 0x140c29c80
namespace ns_Find_BSTEventSink_BGSActorCellEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BGSActorCellEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSActorCellEvent

// @f4 0x140c29cd0
namespace ns_Find_PlayerUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PlayerUpdateEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerUpdateEvent_ArrayEqualFunctor

// @f4 0x140c29d20
namespace ns_Find_BSTEventSink_PlayerUpdateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerUpdateEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerUpdateEvent

// @f4 0x140c29d70
namespace ns_PipboyArray_FindElement_PipboyObject {
extern "C" int PipboyValue_GetId(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void** data;
    uint8_t unk20[8];
    uint32_t count;
};

extern "C" int PipboyArray_FindElement_PipboyObject(Cls* self, void* key)
{
    uint32_t i = 0;
    if (i < self->count) {
        do {
            void** data = self->data;
            if (PipboyValue_GetId(data[i]) == PipboyValue_GetId(key)) {
                return static_cast<int>(i);
            }
            ++i;
        } while (i < self->count);
    }
    return -1;
}
}   // namespace ns_PipboyArray_FindElement_PipboyObject

// @f4 0x140c29dd0
namespace ns_BSTArray_ForEach_lambda_1bc76ee0 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int PipboyMapData_lambda_ab494eda_operator_call(void* target, Entry* e);

int BSTArray_ForEach_lambda_1bc76ee0(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = PipboyMapData_lambda_ab494eda_operator_call(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_1bc76ee0

// @f4 0x140c29e60
namespace ns_BSTArray_ForEach_lambda_4d0a7437 {
// Looks up a form by id.  src: reasoned name
extern "C" void* TESForm_GetFormByNumericID(uint32_t formID);

// Special form id.  src: reasoned name
extern "C" void* WorkshopLocRefType_DO_pForm;

// One 0x10-byte array element.  src: reasoned name
struct Elem {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Copied element.  src: reasoned name
struct A {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Extra result/output pointers.  src: reasoned name
struct C {
    void** p0;          // +0
    uint8_t* p8;        // +8
};

// Output block.  src: reasoned name
struct Out {
    A* a;               // +0
    uint32_t* b;        // +8
    C* c;               // +0x10
};

// Form with a type byte at +0x1a and a sub-object at +0x50.  src: reasoned name
struct Form {
    char pad000[0x1a];
    uint8_t type;       // +0x1a
    char pad01b[0x35];
};

// Array with data at +0 and count at +0x10.  src: reasoned name
struct Arr {
    Elem* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10

    Elem* begin() const { return count == 0 ? 0 : data; }
    Elem* end() const { return count == 0 ? 0 : data + count; }
};

// Scans the array for the special form.  src: reasoned name
int BSTArray_ForEach_lambda_4d0a7437(Arr* self, Out* out)
{
    Elem* first = self->begin();
    Elem* last = self->end();

    if (first != last) {
    int result = 1;
    for (Elem* it = first; it != last; ++it) {
        uint32_t b = 1;
        void* elemP0 = it->p0;
        out->a->p0 = elemP0;
        out->a->f8 = it->f8;

        void* special = WorkshopLocRefType_DO_pForm;
        A* pa = out->a;
        C* c = out->c;
        if (special && pa->p0 == special) {
            Form* form = (Form*)TESForm_GetFormByNumericID(pa->f8);
            if (form && form->type == 0x40) {
                void* sub = (char*)form + 0x50;
                void** vtbl = *(void***)sub;
                if (((bool (*)(void*, void*, int))vtbl[1])(sub, *c->p0, 0))
                    *c->p8 = 1;
            }
            b = 0;
        }

        *out->b = b;
        result = (int)*out->b;
        if (result != 1)
            break;
    }
    return result;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_4d0a7437

// @f4 0x140c29f60
namespace ns_BSTArray_ForEach_lambda_c0c602dd {
struct Item;
struct Context;

uint32_t PipboyMapData_lambda_c0c602dd_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_c0c602dd(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyMapData_lambda_c0c602dd_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c0c602dd

// @f4 0x140c29fd0
namespace ns_BSTArray_ForEach_lambda_ed30ce91 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int PipboyMapData_lambda_dce3c2e4_operator_call(void* target, Entry* e);

int BSTArray_ForEach_lambda_ed30ce91(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = PipboyMapData_lambda_dce3c2e4_operator_call(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_ed30ce91

// @f4 0x140c2a060
namespace ns_BSTArray_ForEach_PipboyMapData {
// Predicate applied to one array element; returns 1 on success.
extern int PipboyMapData_AddTravelLocationFunctor_operator_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach_PipboyMapData: walks the array until the predicate reports a failure.
int BSTArray_ForEach_PipboyMapData(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = PipboyMapData_AddTravelLocationFunctor_operator_call(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace ns_BSTArray_ForEach_PipboyMapData

// @f4 0x140c2a0d0
namespace ns_GridCellArray_ForEachAttachedCell_PipboyMapData_AddDoorFunctor {
extern "C" void* GridCellArray_Get(void* self, uint32_t a, uint32_t b);
extern "C" void TESObjectCELL_BuildLocalMapDoorList(void* self, void* a);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" int GridCellArray_ForEachAttachedCell_PipboyMapData_AddDoorFunctor(Cls* self, void** a, void* b)
{
    uint32_t eax = self->count;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = GridCellArray_Get(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (b != nullptr) {
                            if (b != rcx) {
                                goto next;
                            }
                            b = nullptr;
                        }
                        TESObjectCELL_BuildLocalMapDoorList(rcx, *a);
                    }
                next:
                    ++ebx;
                } while (ebx < self->count);
            }
            eax = self->count;
            ++ebp;
        } while (ebp < eax);
    }
    return 1;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_PipboyMapData_AddDoorFunctor

// @f4 0x140c2a170
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9253dbdd {
extern "C" uint32_t PipboyMapData_lambda_9253dbdd_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* visitor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = PipboyMapData_lambda_9253dbdd_operator_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9253dbdd

// @f4 0x140c2a250
namespace ns_BGSLocation_ForEachSpecialRef_lambda_ab494eda {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int PipboyMapData_lambda_ab494eda_operator_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_lambda_ab494eda(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = PipboyMapData_lambda_ab494eda_operator_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = PipboyMapData_lambda_ab494eda_operator_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_ab494eda

// @f4 0x140c2a340
namespace ns_BGSLocation_ForEachSpecialRef_lambda_dce3c2e4 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int PipboyMapData_lambda_dce3c2e4_operator_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_lambda_dce3c2e4(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = PipboyMapData_lambda_dce3c2e4_operator_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = PipboyMapData_lambda_dce3c2e4_operator_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_dce3c2e4

// @f4 0x140c2a430
namespace ns_BGSLocation_ForEachSpecialRef_lambda_f6114e88 {
struct HandlerInterface {
    virtual void Unk00();
    virtual bool Unk01(void* target, uint32_t flags);
};

struct FormStandIn {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    HandlerInterface handler;
};

struct Entry {
    void* key;
    uint32_t formID;
    uint32_t unk0C;
    int16_t minValue;
    int16_t maxValue;
    uint32_t unk14;
};

struct VisitContext {
    void** target;
    bool* found;
};

struct EntryVisitor {
    Entry* entry;
    uint32_t* result;
    VisitContext* context;
};

struct EntryList {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

extern void* WorkshopLocRefType_DO_pForm;
FormStandIn* TESForm_GetFormByNumericID(uint32_t formID);
void BSTArray_ForEach_lambda_4d0a7437(EntryList* list, EntryVisitor* visitor);

static inline uint32_t VisitEntry(const Entry& entry, VisitContext* context)
{
    uint32_t result = 1;
    if (WorkshopLocRefType_DO_pForm && entry.key == WorkshopLocRefType_DO_pForm) {
        FormStandIn* form = TESForm_GetFormByNumericID(entry.formID);
        if (form && form->formType == 0x40) {
            if (form->handler.Unk01(*context->target, 0)) {
                *context->found = true;
            }
        }
        result = 0;
    }
    return result;
}

struct Owner {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Entry* entries;
    uint32_t entryCapacity;
    uint32_t pad8C;
    uint32_t entryCount;
    uint32_t pad94;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    EntryList list;

    uint32_t BGSLocation_ForEachSpecialRef_lambda_f6114e88(VisitContext* context);
};

uint32_t Owner::BGSLocation_ForEachSpecialRef_lambda_f6114e88(VisitContext* context)
{
    uint32_t result = 1;
    uint32_t count = entryCount;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        result = VisitEntry(entries[i], context);
    }
    if (result == 1) {
        Entry temp;
        temp.key = 0;
        temp.formID = 0;
        temp.unk0C = 0;
        temp.minValue = 0x7fff;
        temp.maxValue = 0x7fff;
        EntryVisitor visitor;
        visitor.entry = &temp;
        visitor.result = &result;
        visitor.context = context;
        BSTArray_ForEach_lambda_4d0a7437(&list, &visitor);
    }
    return result;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_f6114e88

// @f4 0x140c2a560
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData {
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

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData

// @f4 0x140c2a5d0
namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData {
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
bool BSTScatterTableKernel_GetAt_PipboyMapData(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData

// @f4 0x140c2a640
namespace ns_BSTScatterTableKernel_GetAt_PipboyObject_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_PipboyObject_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c2a760
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_float {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_float

// @f4 0x140c2a7f0
namespace ns_PipboyObject_GetMember {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember

// @f4 0x140c2a880
namespace ns_PipboyObject_GetMember_PipboyObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyObject

// @f4 0x140c2a910
namespace ns_PipboyObject_GetPrimitiveMember_unsigned_char_PipboyMapData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_unsigned_char_PipboyMapData

// @f4 0x140c2a9a0
namespace ns_BSTSingletonSDM_InitSDM_PlayerUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
void* BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_PlayerUpdateEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PlayerUpdateEvent

// @f4 0x140c2a9d0
namespace ns_BSTSingletonSDMBase_InitSDM_PlayerUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
void* BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_PlayerUpdateEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PlayerUpdateEvent

// @f4 0x140c2aa00
namespace ns_IsInArray_BGSActorCellEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent>*, BSTEventSink<BGSActorCellEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorCellEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorCellEvent* a, const BSTEventSinkBGSActorCellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key, BSTEventSinkBGSActorCellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSActorCellEvent_ArrayEqualFunctor

// @f4 0x140c2aa60
namespace ns_IsInArray_BSTEventSink_BGSActorCellEvent {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSActorCellEvent

// @f4 0x140c2aac0
namespace ns_IsInArray_PlayerUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent>*, BSTEventSink<PlayerUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPlayerUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerUpdateEvent* a, const BSTEventSinkPlayerUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key, BSTEventSinkPlayerUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerUpdateEvent_ArrayEqualFunctor

// @f4 0x140c2ab20
namespace ns_IsInArray_BSTEventSink_PlayerUpdateEvent {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerUpdateEvent

// @f4 0x140c2ab80
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BSPointerHandle_BSTSetKeyValuePolicy(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_BSTSetKeyValuePolicy

// @f4 0x140c2ac40
namespace ns_BSTGlobalEvent_RegisterSink_PlayerUpdateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent[];
Manager* BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(void* storage, void* source);
void BSTEventSource_PlayerUpdateEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_PlayerUpdateEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = manager;
    }
    BSTEventSource_PlayerUpdateEvent_RegisterSink(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_PlayerUpdateEvent

// @f4 0x140c2ac90
namespace ns_BSBinarySerializer_Serialize_unsigned_char {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_unsigned_char(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}
}   // namespace ns_BSBinarySerializer_Serialize_unsigned_char

// @f4 0x140c2acb0
namespace ns_BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_MapMarkerData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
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
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MapMarkerData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c2ae20
namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData

// @f4 0x140c2af90
namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_2 {
struct HandleKey {
    uint32_t raw;
    HandleKey() : raw(0) {}
    HandleKey(const HandleKey& o) : raw(o.raw) {}
};

struct ScatterEntry {
    HandleKey key;
    ScatterEntry* next;
    ScatterEntry(const HandleKey& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyMapData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const HandleKey* key);
};

// src: PC_PDB_2019 0x140c2af90
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const HandleKey* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyMapData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.raw, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_2

// @f4 0x140c2b0c0
namespace ns_BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_MapMarkerData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_MapMarkerData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableKernel

// @f4 0x140c2b150
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyMapData(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PipboyMapData(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData

// @f4 0x140c2b1e0
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PipboyMapData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyMapData_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PipboyMapData_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_PipboyMapData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_2

// @f4 0x140c2b2a0
namespace ns_BGSQuestObjective_VisitTargets_PipboyMapData_UpdateQuestTargetFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor.PipboyMapData_lambda_c0c602dd_operator_call(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESObjectREFR;

// src: reasoned (a quest target: the references it currently points at in an array at 0x20)
class TESQuestTarget
{
public:
    char cData[0x20];
    BSTArray<TESObjectREFR*> kTargetRefs;   // 0x20
};

namespace PipboyMapData
{
    class UpdateQuestTargetFunctor;
}

// Passes each target reference on to the caller's functor.
template <class F>
struct QuestTargetRefVisitor
{
    explicit QuestTargetRefVisitor(F& arFunctor) : rFunctor(arFunctor) {}
    BSContainer::ForEachResult PipboyMapData_lambda_c0c602dd_operator_call(TESObjectREFR* apRef) throw();   // calls the functor

    F& rFunctor;
};

// src: PC_PDB_2019 (BGSQuestObjective: its targets at 0x10, their count at 0x18)
class BGSQuestObjective
{
public:
    template <class F>
    void VisitTargets(F& arFunc);

    char cData[0x10];
    TESQuestTarget** ppTargets;   // 0x10
    unsigned int uiNumTargets;    // 0x18
};

// Calls the functor on every reference of every target, each target under the quest memory context.
// src: PC_PDB_2019 0x140c2b2a0
template <class F>
void BGSQuestObjective::VisitTargets(F& arFunc)
{
    unsigned int i = 0;
    if (i < uiNumTargets)
    {
        QuestTargetRefVisitor<F> kVisitor(arFunc);
        do
        {
            TESQuestTarget* pTarget = ppTargets[i];
            ScopedMemoryContext kContext(0x42);
            pTarget->kTargetRefs.ForEach(kVisitor);
            ++i;
        } while (i < uiNumTargets);
    }
}

template void BGSQuestObjective::VisitTargets<PipboyMapData::UpdateQuestTargetFunctor>(PipboyMapData::UpdateQuestTargetFunctor& arFunc);
}   // namespace ns_BGSQuestObjective_VisitTargets_PipboyMapData_UpdateQuestTargetFunctor

// @f4 0x140c2b380
namespace ns_std_Allocate_lambda_203712f3 {
// std_Allocate_lambda_203712f3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_203712f3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_203712f3

// @f4 0x140c2b3f0
namespace ns_std_Allocate_lambda_b1f3e94a {
// std_Allocate_lambda_b1f3e94a: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_b1f3e94a(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_b1f3e94a

// @f4 0x140c2b460
namespace ns_std_Allocate_lambda_c0f98d04 {
// std_Allocate_lambda_c0f98d04: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_c0f98d04(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_c0f98d04

// @f4 0x140c2b4d0
namespace ns_std_Allocate_lambda_d254e71f {
// std_Allocate_lambda_d254e71f: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_d254e71f(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_d254e71f

// @f4 0x140c2b540
namespace ns_std_Allocate_lambda_ed11d247 {
// std_Allocate_lambda_ed11d247: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_ed11d247(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_ed11d247

// @f4 0x140c2ba70
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140c2bb60
namespace ns_BSTEventSource_PlayerUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C2BB60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C2BB60();
};

// Starts unlocked with empty lists.
LockedLists140C2BB60::LockedLists140C2BB60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_ctor

// @f4 0x140c2c2a0
namespace ns_PipboyPrimitiveValue_unsigned_char_ctor {
void PipboyValue_ctor(char*, void*);
extern char PipboyPrimitiveValue_unsigned_char_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_unsigned_char_ctor(char* arg0, uint8_t arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = PipboyPrimitiveValue_unsigned_char_vftable;
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_ctor

// @f4 0x140c2c390
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_ctor {
void PipboyValue_ctor(char*, void*);
void BSFixedStringCS_ctor_2(char*, void*);
void BSFixedStringCS_dtor(void*);
extern char PipboyPrimitiveValue_BGSLocalizedString_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BGSLocalizedString_ctor(char* arg0, void* arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = PipboyPrimitiveValue_BGSLocalizedString_vftable;
    BSFixedStringCS_ctor_2((arg0 + 0x18), arg1);
    BSFixedStringCS_dtor(arg1);
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_ctor

// @f4 0x140c2c430
namespace ns_PipboyThrottleSettings_float_ctor {
// src: PC_PDB_2019 0x140c2c430
// Game/Interface/PipboyMapData.cpp

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings() throw();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyThrottleSettings<float>::PipboyThrottleSettings() throw()
{
	DelayMs = -1.0f;
	Predicate = nullptr;
}
}   // namespace ns_PipboyThrottleSettings_float_ctor

// @f4 0x140c2c6d0
namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_ctor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_unsigned_char_unsigned_char_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_ctor

// @f4 0x140c2c730
namespace ns_std_function_bool_cdecl_float_float_ctor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_float_float_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace ns_std_function_bool_cdecl_float_float_ctor

// @f4 0x140c2c790
namespace ns_std_function_bool_cdecl_bool_bool_ctor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_bool_bool_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace ns_std_function_bool_cdecl_bool_bool_ctor

// @f4 0x140c2c810
namespace ns_BSScrapList_NiPointer_TESObjectREFR_dtor {
extern "C" void BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void BSScrapList_NiPointer_TESObjectREFR_dtor(void* self)
{
    BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace ns_BSScrapList_NiPointer_TESObjectREFR_dtor

// @f4 0x140c2c870
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerUpdateEventPtrArray::BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140c2c8b0
namespace ns_BSTEventSource_PlayerUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerUpdateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_dtor

// @f4 0x140c2c950
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_dtor {
// Global state and the manager object used by the free path.
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
}

extern "C" void BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_Clear(void* a);
extern "C" void MemoryManager_UpdateInitState(void* a, int* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* a);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Obj {
    void* ptr;
};

void BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_dtor(Obj* self)
{
    BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_Clear(self);
    void* p = self->ptr;
    if (p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mgr = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(mgr, p);
        self->ptr = 0;
    }
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_dtor

// @f4 0x140c2c9e0
namespace ns_BSTScatterTableBase_dtor_PipboyMapData {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_PipboyMapData(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_PipboyMapData(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_PipboyMapData(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyMapData

// @f4 0x140c2cb30
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PlayerUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PlayerUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PlayerUpdateEvent_dtor()
{
    BSTEventSource_PlayerUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_dtor

// @f4 0x140c2cb60
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_dtor {
extern "C" void* PipboyPrimitiveThrottledValue_unsigned_char_vftable_PipboyPrimitiveValue;
extern "C" void* PipboyPrimitiveThrottledValue_unsigned_char_vftable_IPipboyThrottledValue;
extern "C" void* PipboyPrimitiveValue_unsigned_char_vftable;
extern "C" uint32_t PipboyValue_GetId();
extern "C" void PipboyThrottleManager_Unregister(void* self, void* ptr, uint32_t value);
extern "C" void PipboyValue_dtor(void* self);

struct PipboyPrimitiveThrottledValue_unsigned_char_dtor_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_unsigned_char_dtor(PipboyPrimitiveThrottledValue_unsigned_char_dtor_Struct* self)
{
    self->vtable = &PipboyPrimitiveThrottledValue_unsigned_char_vftable_PipboyPrimitiveValue;
    self->vtable20 = &PipboyPrimitiveThrottledValue_unsigned_char_vftable_IPipboyThrottledValue;
    uint32_t value = PipboyValue_GetId();
    PipboyThrottleManager_Unregister(self->unk28, &self->vtable20, value);

    void* p = self->unk68;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        uint8_t flag = (p != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        uint8_t flag = (q != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(q, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    self->vtable = &PipboyPrimitiveValue_unsigned_char_vftable;
    PipboyValue_dtor(self);
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_dtor

// @f4 0x140c2cc00
namespace ns_PipboyPrimitiveThrottledValue_float_dtor {
extern "C" void* PipboyPrimitiveThrottledValue_float_vftable_PipboyPrimitiveValue;
extern "C" void* PipboyPrimitiveThrottledValue_float_vftable_IPipboyThrottledValue;
extern "C" void* PipboyPrimitiveValue_float_vftable;
extern "C" uint32_t PipboyValue_GetId(void* self);
extern "C" void PipboyThrottleManager_Unregister(void* a, void* b, uint32_t c);
extern "C" void PipboyValue_dtor(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x20];
    void* unk50;
    uint8_t unk58[0x10];
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_float_dtor(Cls* self)
{
    self->vtable = &PipboyPrimitiveThrottledValue_float_vftable_PipboyPrimitiveValue;
    self->vtable20 = &PipboyPrimitiveThrottledValue_float_vftable_IPipboyThrottledValue;
    uint32_t v = PipboyValue_GetId(self);
    PipboyThrottleManager_Unregister(self->unk28, &self->vtable20, v);
    void* p = self->unk68;
    void* base = &self->unk50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    self->vtable = &PipboyPrimitiveValue_float_vftable;
    PipboyValue_dtor(self);
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_dtor

// @f4 0x140c2cca0
namespace ns_PipboyPrimitiveThrottledValue_bool_dtor {
extern "C" void* PipboyPrimitiveThrottledValue_bool_vftable_PipboyPrimitiveValue;
extern "C" void* PipboyPrimitiveThrottledValue_bool_vftable_IPipboyThrottledValue;
extern "C" void* PipboyPrimitiveValue_bool_vftable;
extern "C" void PipboyValue_dtor(void* self);
extern "C" uint32_t PipboyValue_GetId();
extern "C" void PipboyThrottleManager_Unregister(void* a, void* b, uint32_t c);

struct Cls {
    void* vtbl;
    uint8_t unk08[0x18];
    void* unk20;
    void* unk28;
    uint8_t unk30[0x20];
    uint8_t unk50[0x18];
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_bool_dtor(Cls* self)
{
    self->vtbl = &PipboyPrimitiveThrottledValue_bool_vftable_PipboyPrimitiveValue;
    self->unk20 = &PipboyPrimitiveThrottledValue_bool_vftable_IPipboyThrottledValue;
    uint32_t r = PipboyValue_GetId();
    PipboyThrottleManager_Unregister(self->unk28, &self->unk20, r);
    void* rcx = self->unk68;
    uint8_t* rbx = self->unk50;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    void* rcx2 = *reinterpret_cast<void**>(rbx + 0x18);
    if (rcx2 != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx2);
        bool dl2 = (rcx2 != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[4])(rcx2, dl2);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    self->vtbl = &PipboyPrimitiveValue_bool_vftable;
    PipboyValue_dtor(self);
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_dtor

// @f4 0x140c2cd50
namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_dtor {
extern uint8_t PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void PipboyValue_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_dtor(uint64_t *argument1)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_vftable);
  value1 = argument1[3];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
    argument1[3] = 0;
  }
  PipboyValue_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_dtor

// @f4 0x140c2cdc0
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_dtor {
void PipboyValue_dtor(char*);
void BSFixedStringCS_dtor(void*);
extern char PipboyPrimitiveValue_BGSLocalizedString_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_BGSLocalizedString_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = PipboyPrimitiveValue_BGSLocalizedString_vftable;
    BSFixedStringCS_dtor((arg0 + 0x18));
    PipboyValue_dtor(arg0);
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_dtor

// @f4 0x140c2cdf0
namespace ns_PipboyThrottleSettings_unsigned_char_dtor {
extern "C" void PipboyThrottleSettings_unsigned_char_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace ns_PipboyThrottleSettings_unsigned_char_dtor

// @f4 0x140c2ce40
namespace ns_PipboyThrottleSettings_float_dtor {
extern "C" void PipboyThrottleSettings_float_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace ns_PipboyThrottleSettings_float_dtor

// @f4 0x140c2ce90
namespace ns_PipboyThrottleSettings_bool_dtor {
extern "C" void PipboyThrottleSettings_bool_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace ns_PipboyThrottleSettings_bool_dtor

// @f4 0x140c2cf00
namespace ns_std_Func_class_dtor_bool_uchar {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_bool_uchar(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_bool_uchar

// @f4 0x140c2cf30
namespace ns_std_Func_class_dtor_bool_float {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_bool_float(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_bool_float

// @f4 0x140c2cf60
namespace ns_std_Func_class_dtor_bool {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_bool(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_bool

// @f4 0x140c2cfe0
namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_unsigned_char_unsigned_char_dtor();
};

void ObjectStub::std_function_bool_cdecl_unsigned_char_unsigned_char_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_dtor

// @f4 0x140c2d030
namespace ns_std_function_bool_cdecl_float_float_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_float_float_dtor();
};

void ObjectStub::std_function_bool_cdecl_float_float_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_float_float_dtor

// @f4 0x140c2d080
namespace ns_std_function_bool_cdecl_bool_bool_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_bool_bool_dtor();
};

void ObjectStub::std_function_bool_cdecl_bool_bool_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_bool_bool_dtor

// @f4 0x140c2d0e0
namespace ns_PipboyMapData_UpdateQuestTargetFunctor_dtor {
typedef std::function<void()> Callback;

// Object holding four callbacks from +0x38.
class CallbackSet {
public:
    void PipboyMapData_UpdateQuestTargetFunctor_dtor();

    uint8_t unk00[0x38];
    Callback first;   // 38
    uint64_t unk58;
    Callback second;  // 60
    uint64_t unk80;
    Callback third;   // 88
    uint64_t unka8;
    Callback fourth;  // b0
};

// Destroys the four callbacks, last member first (the member-destruction part of the owner's destructor).
void CallbackSet::PipboyMapData_UpdateQuestTargetFunctor_dtor()
{
    fourth.~Callback();
    third.~Callback();
    second.~Callback();
    first.~Callback();
}
}   // namespace ns_PipboyMapData_UpdateQuestTargetFunctor_dtor

// @f4 0x140c2d210
namespace ns_PipboyPrimitiveValue_unsigned_char_operator_assign {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_unsigned_char_operator_assign(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_operator_assign

// @f4 0x140c2d230
namespace ns_PipboyPrimitiveValue_operator_assign {
// src: PC_PDB_2019 0x140c2d230 (Game/Interface/PipboyMapData.cpp)

extern char MemoryManager_Instance_cbuffer[];           // MemoryManager singleton storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;     // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

template <class CharT, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class CharT, int N, template <class, int> class Pol>
class BSStringT : public Pol<CharT, N>
{
public:
    ~BSStringT()
    {
        CharT* p = pString;
        if (p)
        {
            MemoryManager::GetSingleton().Deallocate(p, false);
            pString = 0;
        }
    }

    const CharT* c_str() const { return pString ? pString : ""; }

    bool Set(const CharT* apString, unsigned __int64 auiMaxLen) throw();

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.c_str(), 0);
        return *this;
    }

    bool operator!=(const BSStringT& arString) const
    {
        const CharT* pOther = arString.c_str();
        const CharT* pMine = c_str();
        if (pOther)
        {
            if (_stricmp(pMine, pOther) == 0)
                return false;
        }
        else if (!pString)
            return false;
        return true;
    }

    CharT* pString;            // 00
    unsigned short sLen;       // 08
    unsigned short sMaxLen;    // 0A
};

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty() throw();   // slot 5: marks the value changed for the next Pipboy update

    PipboyValue* pParent;      // 08
    unsigned int uiID;         // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue) throw();

    T Value;   // 18
};

template <>
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >&
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::operator=(BSStringT<char, -1, DynamicMemoryManagementPol> aValue) throw()
{
    if (Value != aValue)
    {
        Value = aValue;
        SetDirty();
    }
    return *this;
}
}   // namespace ns_PipboyPrimitiveValue_operator_assign

// @f4 0x140c2d300
namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_operator_assign {
// The real std::function type lets the library's own operator=(nullptr_t) supply the body.
typedef bool (*Pred)(float, float);

std::function<bool(float, float)>& std_function_bool_cdecl_unsigned_char_unsigned_char_operator_assign(std::function<bool(float, float)>* self)
{
	return self->operator=(nullptr);
}
}   // namespace ns_std_function_bool_cdecl_unsigned_char_unsigned_char_operator_assign

// @f4 0x140c2d330
namespace ns_std_function_bool_cdecl_float_float_operator_assign_nullptr_t {
// The part of the held object's virtual table this routine reaches.  src: reasoned name
struct HeldVtbl
{
    char pad000[0x20];
    void (*m_pfn20)(void* aSelf, bool aFlag);  // 0x20
};

// The held object.  src: reasoned name
struct Held
{
    HeldVtbl* m_pVtbl;  // 0x00
};

// The object holding it.  src: reasoned name
struct Self : Held
{
    char pad008[0x10];
    Held* m_p18;  // 0x18
};

// Releases the held object and clears it.
// src: reasoned name
Self* std_function_bool_cdecl_float_float_operator_assign_nullptr_t(Self* self)
{
    if (self->m_p18 != NULL)
        self->m_p18->m_pVtbl->m_pfn20(self->m_p18, self->m_p18 != self);
    memset(&self->m_p18, 0, sizeof(self->m_p18));
    return self;
}
}   // namespace ns_std_function_bool_cdecl_float_float_operator_assign_nullptr_t

// @f4 0x140c2d360
namespace ns_std_function_bool_cdecl_bool_bool_operator_assign_nullptr_t {
int64_t * std_function_bool_cdecl_bool_bool_operator_assign(int64_t *argument1)
{
  std::function<bool(bool, bool)> *self;

  self = (std::function<bool(bool, bool)> *)argument1;
  *self = nullptr;
  return argument1;
}
}   // namespace ns_std_function_bool_cdecl_bool_bool_operator_assign_nullptr_t

// @f4 0x140c2d4b0
namespace ns_std_Func_class_operator_call_bool_uchar {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Impl
{
    virtual void V0();
    virtual void V1();
    virtual void DoCall(char& a2, char& a3);
};

struct Func
{
    uint8_t m_auGap00[0x18];
    Impl*   m_pImpl;   // 0x18
};

void std_Func_class_operator_call_bool_uchar(Func* self, char a2, char a3)
{
    Impl* p = self->m_pImpl;
    if (!p)
        std::_Xbad_function_call();
    p->DoCall(a2, a3);
}
}   // namespace ns_std_Func_class_operator_call_bool_uchar

// @f4 0x140c2d4f0
namespace ns_std_Func_class_operator_call_bool_float {
// The standard library's bad-call handler.  src: shared symbol map
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// The part of the callable's virtual table this routine reaches.  src: reasoned name
struct CallableVtbl
{
    char pad000[0x10];
    void (*m_pfn10)(void* aSelf, float* a1, float* a2);  // 0x10
};

// The callable object.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtbl;  // 0x00
};

// The object that holds the callable.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callable* m_p18;  // 0x18
};

// Invokes the held callable with the two values.
// src: reasoned name
void std_Func_class_operator_call_bool_float(Self* self, float a1, float a2)
{
    Callable* callable = self->m_p18;
    if (callable == NULL)
        std::_Xbad_function_call();

    callable->m_pVtbl->m_pfn10(callable, &a1, &a2);
}
}   // namespace ns_std_Func_class_operator_call_bool_float

// @f4 0x140c2d530
namespace ns_std_Func_class_operator_call_bool {
// A std::function-style holder keeps its inline words first and the target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a stored callable.
struct ByteCallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint8_t&, uint8_t&) = 0;
};

class ByteEventCallback {
    void* inlineStorage[3];
    ByteCallbackTarget* target;

public:
    // src: reasoned name — forwards two byte values by reference to the stored target.
    void Dispatch(uint8_t first, uint8_t second) const;
};

void ByteEventCallback::Dispatch(uint8_t first, uint8_t second) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(first, second);
}
}   // namespace ns_std_Func_class_operator_call_bool

// @f4 0x140c2d5e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x140c2d630
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PlayerUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_PlayerUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_scalar_deleting_dtor

// @f4 0x140c2d6a0
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_unsigned_char_dtor(PipboyPrimitiveThrottledValue<unsigned char>* object);  // PipboyPrimitiveThrottledValue<unsigned char>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<unsigned char>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@E@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<unsigned char>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_unsigned_char_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_scalar_deleting_dtor

// @f4 0x140c2d700
namespace ns_PipboyPrimitiveThrottledValue_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_float_dtor(PipboyPrimitiveThrottledValue<float>* object);  // PipboyPrimitiveThrottledValue<float>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<float>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<float>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_float_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_scalar_deleting_dtor

// @f4 0x140c2d760
namespace ns_PipboyPrimitiveThrottledValue_bool_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_bool_dtor(PipboyPrimitiveThrottledValue<bool>* object);  // PipboyPrimitiveThrottledValue<bool>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<bool>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<bool>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_bool_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_scalar_deleting_dtor

// @f4 0x140c2d7c0
namespace ns_PipboyPrimitiveValue_unsigned_char_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_unsigned_char_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_unsigned_char_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_scalar_deleting_dtor

// @f4 0x140c2d820
namespace ns_PipboyPrimitiveValue_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DynamicMemoryManagementPol;

template <class T0, int T1, class T2> class BSStringT;

template <class T> class PipboyPrimitiveValue;

void PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_dtor(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object);  // PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s vtable, .?AV?$PipboyPrimitiveValue@V?$BSStringT@D$0?0VDynamicMemoryManagementPol@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object, unsigned int flags)
{
    PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_scalar_deleting_dtor

// @f4 0x140c2d880
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PipboyPrimitiveValue_BGSLocalizedString_vftable[];
void BSFixedStringCS_dtor(void* ptr);
void PipboyValue_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* PipboyPrimitiveValue_BGSLocalizedString_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = PipboyPrimitiveValue_BGSLocalizedString_vftable;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    PipboyValue_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_scalar_deleting_dtor

// @f4 0x140c2d8f0
namespace ns_std_Func_base_scalar_deleting_dtor_bool_float {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_float[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_bool_float(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_float;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_bool_float

// @f4 0x140c2d940
namespace ns_std_Func_base_scalar_deleting_dtor_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_bool(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_bool

// @f4 0x140c2d990
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_203712f3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_203712f3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_203712f3

// @f4 0x140c2d9e0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b1f3e94a {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_float[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_b1f3e94a(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_float;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b1f3e94a

// @f4 0x140c2da30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c0f98d04 {
extern const unsigned char std_Func_base_vftable_bool_float[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(char* bInitialized, unsigned int* uiinitFence);
void MemoryManager_Deallocate(unsigned char* buffer, void* pObject, bool freeMemory);

void* __fastcall std_Func_impl_scalar_deleting_dtor_lambda_c0f98d04(void* arg_1, int a2)
{
    void** thisPtr = (void**)arg_1;
    *thisPtr = (void*)std_Func_base_vftable_bool_float;
    if (a2 & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg_1, false);
    }
    return arg_1;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c0f98d04

// @f4 0x140c2da80
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d254e71f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_float[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_d254e71f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_float;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d254e71f

// @f4 0x140c2dad0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ed11d247 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_float[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ed11d247(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_float;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ed11d247

// @f4 0x140c2db20
namespace ns_PipboyMapData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyMapData;

void PipboyMapData_dtor(PipboyMapData* object);  // PipboyMapData's destructor

// src: RTTI (slot 0 of PipboyMapData's vtable, .?AVPipboyMapData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapData* object, unsigned int flags)
{
    PipboyMapData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyMapData_scalar_deleting_dtor

// @f4 0x140c2db80
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Add

// @f4 0x140c2dbe0
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140c2dc40
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_PipboyObject_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Add

// @f4 0x140c2dcb0
namespace ns_BSTArray_AddUninitialized_BGSActorCellEvent {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorCellEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSActorCellEvent

// @f4 0x140c2dcf0
namespace ns_BSTArray_AddUninitialized_PlayerUpdateEvent {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerUpdateEvent

// @f4 0x140c2dd30
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_AddUninitialized {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyObject*));
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c2dd70
namespace ns_BSTScatterTableHeapAllocator_Allocate_MapMarkerData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MapMarkerData(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MapMarkerData

// @f4 0x140c2ddc0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_PipboyObject {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_PipboyObject(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_PipboyObject

// @f4 0x140c2de10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x140c2df10
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140c2e0a0
namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate

// @f4 0x140c2e0f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x140c2e140
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList(void** self)
{
    void* ptr = *self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList

// @f4 0x140c2e2f0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MapMarkerData_PipboyObject_PipboyMapData_2

// @f4 0x140c2e350
namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_PipboyMapData_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyMapData_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_2

// @f4 0x140c2e400
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSPointerHandle {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_uint_BSPointerHandle(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSPointerHandle

// @f4 0x140c2e490
namespace ns_BSTScatterTableBase_GetAtImpl_MapMarkerData {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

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

bool BSTScatterTableBase_GetAtImpl_MapMarkerData(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MapMarkerData

// @f4 0x140c2e530
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_PipboyObject {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSPointerHandle_PipboyObject(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_PipboyObject

// @f4 0x140c2e5c0
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSTSetKeyValuePolicy(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSTSetKeyValuePolicy

// @f4 0x140c2e650
namespace ns_BSTSetBase_GetIsElement_TESObjectREFR {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESObjectREFR

// @f4 0x140c2e6f0
namespace ns_BSTScatterTableKernel_GetNewEntry_MapMarkerData {
// BSTScatterTableEntry<MapMarkerData*, PipboyObject*>: one slot of the hash table.
struct MapMarkerDataPipboyObjectEntry {
    void* key;
    void* value;
    MapMarkerDataPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MapMarkerData* and values PipboyObject*: the counts of a hash table.
struct MapMarkerDataPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MapMarkerDataPipboyObjectEntry* GetNewEntry(MapMarkerDataPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MapMarkerDataPipboyObjectEntry* MapMarkerDataPipboyObjectEntryKernel::GetNewEntry(MapMarkerDataPipboyObjectEntry* entries)
{
    MapMarkerDataPipboyObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MapMarkerData

// @f4 0x140c2e750
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject {
// reasoned name: hands out the next free slot of a scatter (hash) table, scanning down from the free offset
struct ScatterEntry {
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeOffset;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->free) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeOffset];
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        table->free--;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject

// @f4 0x140c2e7b0
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_PipboyMapData(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData

// @f4 0x140c2e800
namespace ns_PipboyPrimitiveValue_unsigned_char_GetType {
unsigned char PipboyPrimitiveValue_unsigned_char_GetType(void* self)
{
    return 2;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_GetType

// @f4 0x140c2e810
namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType {
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType()
{
    return 6;
}
}   // namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType

// @f4 0x140c2e820
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_GetType {
// PipboyPrimitiveValue<BGSLocalizedString>, virtual function slot 4 (// src: RTTI):
// returns the primitive value type tag; a localized string value is type 6.

unsigned char PipboyPrimitiveValue_BGSLocalizedString_GetType()
{
    return 6;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_GetType

// @f4 0x140c2e830
namespace ns_BSTHashMapBase_GetValue_PipboyObject {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue_PipboyObject(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_PipboyObject

// @f4 0x140c2e850
namespace ns_BSTScatterTableBase_GetValueImpl_PipboyObject {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl_PipboyObject(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_PipboyObject

// @f4 0x140c2e870
namespace ns_BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash

// @f4 0x140c2ea00
namespace ns_BSTSingletonSDM_KillSDM_PlayerUpdateEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_PlayerUpdateEvent() {
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PlayerUpdateEvent

// @f4 0x140c2ea30
namespace ns_BSTSingletonSDMBase_KillSDM_PlayerUpdateEvent {
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerUpdateEvent* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global->~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PlayerUpdateEvent

// @f4 0x140c2ea60
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorCellEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c2ea90
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c2eac0
namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyMapData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PipboyMapData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyMapData

// @f4 0x140c2ead0
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged

// @f4 0x140c2eae0
namespace ns_PipboyPrimitiveThrottledValue_float_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_float_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_OnValueChanged

// @f4 0x140c2eaf0
namespace ns_PipboyPrimitiveThrottledValue_bool_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_bool_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_OnValueChanged

// @f4 0x140c2eb00
namespace ns_PipboyPrimitiveValue_unsigned_char_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_unsigned_char_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_OnValueChanged

// @f4 0x140c2eb10
namespace ns_PipboyPrimitiveValue_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_OnValueChanged

// @f4 0x140c2eb20
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged

// @f4 0x140c2eb30
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PlayerUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent >* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ProcessEvent

// @f4 0x140c2eb90
namespace ns_BSTScatterTableKernel_QContainsKey_BSPointerHandle_PipboyObject {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_BSPointerHandle_PipboyObject(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSPointerHandle_PipboyObject

// @f4 0x140c2ebf0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSPointerHandle_PipboyObject {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_BSPointerHandle_PipboyObject(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSPointerHandle_PipboyObject

// @f4 0x140c2ed60
namespace ns_BSTEventSource_BGSActorCellEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BGSActorCellEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_RegisterSink

// @f4 0x140c2ef10
namespace ns_BSTEventSource_PlayerUpdateEvent_RegisterSink {
// BSTEventSource<PlayerUpdateEvent>::RegisterSink  // src: PDB 1.10.155

void BSSpinLock_Lock(void* lock, void* param);  // BSSpinLock::Lock  // src: PDB 1.10.155

// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSSpinLock  // src: PDB 1.10.155
struct PlayerUpdateSpinLock {
    unsigned int OwningThread;
    volatile long uiLockCount;
};

// BSTEventSource<PlayerUpdateEvent>  // src: PDB 1.10.155
struct PlayerUpdateEventSource {
    PlayerUpdateSpinLock mLock;                  // +0x00
    PlayerUpdateSinkArray pSinksA;               // +0x08
    PlayerUpdateSinkArray pPendingRegistersA;    // +0x20
    PlayerUpdateSinkArray pPendingUnregistersA;  // +0x38
    unsigned char cNotifying;                    // +0x50
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateAllocatorFunctor {
    const void* vftable;
    BSTArrayHeapAllocator* pAllocator;
};

// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTEventSource_PlayerUpdateEvent_RegisterSink(PlayerUpdateEventSource* pThis, void* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&pThis->mLock, nullptr);

    PlayerUpdateSinkArray* pArray;
    if (pThis->cNotifying > 0) {
        pArray = &pThis->pPendingRegistersA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    } else {
        pArray = &pThis->pSinksA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    }

    uint32_t unregisterCount = pThis->pPendingUnregistersA.size;
    uint32_t unregisterIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < unregisterCount && unregisterIndex == 0xFFFFFFFFu; ++i) {
        if (((void**)pThis->pPendingUnregistersA.data)[i] == pSink)
            unregisterIndex = i;
    }
    if (unregisterIndex != 0xFFFFFFFFu) {
        uint32_t moveCount = unregisterCount - unregisterIndex - 1;
        moveCount = moveCount < 1 ? moveCount : 1;
        pThis->pPendingUnregistersA.MoveItems(pThis->pPendingUnregistersA.data, unregisterIndex,
            unregisterCount - moveCount, moveCount, 8u);
        --pThis->pPendingUnregistersA.size;
    }

    long lockCount = pThis->mLock.uiLockCount;
    if (lockCount - 1 == 0) {
        pThis->mLock.OwningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&pThis->mLock.uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&pThis->mLock.uiLockCount);
    }
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_RegisterSink

// @f4 0x140c2f0c0
namespace ns_BSTScatterTableBase_Rehash_MapMarkerData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_MapMarkerData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_MapMarkerData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MapMarkerData

// @f4 0x140c2f1d0
namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* next;
};

struct Table_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* entries;
};

void BSTScatterTableKernel_SetAt_PipboyMapData_3(Table_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* table, Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* source);

void BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject(Table_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* entries = (Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_PipboyMapData_3(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject

// @f4 0x140c2f2e0
namespace ns_BSTScatterTableBase_Rehash_PipboyMapData {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_PipboyMapData
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_PipboyMapData* next;
};

struct Table_BSTScatterTableBase_Rehash_PipboyMapData
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_PipboyMapData* entries;
};

void BSTScatterTableKernel_SetAt_PipboyMapData_4(Table_BSTScatterTableBase_Rehash_PipboyMapData* table, Entry_BSTScatterTableBase_Rehash_PipboyMapData* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_PipboyMapData* source);

void BSTScatterTableBase_Rehash_PipboyMapData(Table_BSTScatterTableBase_Rehash_PipboyMapData* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_PipboyMapData* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_PipboyMapData* entries = (Entry_BSTScatterTableBase_Rehash_PipboyMapData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_PipboyMapData), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_PipboyMapData* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_PipboyMapData_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyMapData

// @f4 0x140c2f3f0
namespace ns_BSTHashMapBase_RemoveAt_TESObjectREFR_PipboyObject {
void BSTScatterTableBase_RemoveAtImpl_TESObjectREFR_PipboyObject(void*, void*);

void* BSTHashMapBase_RemoveAt_TESObjectREFR_PipboyObject(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_TESObjectREFR_PipboyObject(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESObjectREFR_PipboyObject

// @f4 0x140c2f410
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectREFR_PipboyObject {
// One 0x18-byte entry of the table's bucket chains: key, value and chain link.
// src: reasoned name (same layout as the solved table helpers)
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t pad04;
    uint64_t value;      // +0x08
    HashEntry* next;     // +0x10
};

// The scatter table: bucket count at +0x04, free count at +0x08, chain end at
// +0x10 and the bucket array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t pad000;
    uint32_t bucketCount;  // +0x04
    uint32_t freeCount;    // +0x08
    uint32_t pad00c;
    HashEntry* chainEnd;   // +0x10
    uint64_t pad018;
    HashEntry* buckets;    // +0x20
};

// A scatter-table iterator: the current entry and the end of the array.
// src: reasoned name
struct Iterator {
    HashEntry* node;   // +0x00
    HashEntry* end;    // +0x08
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Erases the iterator's entry and returns the iterator to the next used slot.
// src: reasoned name
Iterator* BSTScatterTableBase_RemoveAtImpl_TESObjectREFR_PipboyObject(HashTable* self, Iterator* out, Iterator* in)
{
    HashEntry* entry = in->node;

    if (entry != NULL)
    {
        HashEntry* next = entry->next;
        if (next != NULL)
        {
            HashEntry* freed;
            if (next == self->chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);

                HashEntry* home = &self->buckets[hash & (self->bucketCount - 1)];
                if (home != entry)
                {
                    HashEntry* prev = home;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = self->chainEnd;
                }

                freed = entry;
                ++entry;
            }
            else
            {
                entry->key = next->key;
                entry->value = next->value;
                entry->next = next->next;
                freed = next;
                if (next < entry)
                    ++entry;
            }

            freed->next = NULL;
            ++self->freeCount;
        }

        for (;;)
        {
            bool stop = entry >= in->end || entry->next != NULL;
            if (stop)
                break;
            ++entry;
        }
    }

    out->end = in->end;
    out->node = entry;
    return out;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectREFR_PipboyObject

// @f4 0x140c2f510
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140c2f570
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140c2f620
namespace ns_PipboyPrimitiveValue_SerialiseString {
extern unsigned char str_empty[];

void* Json_Value_ctor_StaticString(void* output, void** source);
void Json_Value_operator_assign(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void PipboyPrimitiveValue_SerialiseString(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = str_empty;
    if (source != nullptr)
        chosen = source;
    void* value = Json_Value_ctor_StaticString(&output, &chosen);
    Json_Value_operator_assign(destination, value);
}
}   // namespace ns_PipboyPrimitiveValue_SerialiseString

// @f4 0x140c2f660
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_BSBinarySerializer {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BGSLocalizedString_QLength(void* data);
void* BGSLocalizedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_BSBinarySerializer(ObjectData* object, void* source)
{
    uint32_t count = BGSLocalizedString_QLength(&object->unknown018);
    void* data = BGSLocalizedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_BSBinarySerializer

// @f4 0x140c2f6b0
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_Json {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& a_id);

struct TextValue
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue* Json_Value_ctor_StaticString(TextValue* a_this, const char* const* a_text);
void Json_Value_operator_assign(void* a_out, TextValue* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_Json(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId(a_this->name);
    TextValue value;
    Json_Value_operator_assign(a_out, Json_Value_ctor_StaticString(&value, &text));
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerialiseString_Json

// @f4 0x140c2f710
namespace ns_PipboyPrimitiveValue_unsigned_char_Serialize {
struct Source
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* Json_Value_ctor_int(void* destination, uint8_t value);
void Json_Value_operator_assign(void* object, void* value);

void PipboyPrimitiveValue_unsigned_char_Serialize(Source* source, void* object)
{
    Local local;
    void* value = Json_Value_ctor_int(&local, source->unknown018);
    Json_Value_operator_assign(object, value);
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_Serialize

// @f4 0x140c2f790
namespace ns_PipboyPrimitiveValue_Serialize {
extern unsigned char str_empty[];

void* Json_Value_ctor_StaticString(void* output, void** source);
void Json_Value_operator_assign(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void PipboyPrimitiveValue_Serialize(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = str_empty;
    if (source != nullptr)
        chosen = source;
    void* value = Json_Value_ctor_StaticString(&output, &chosen);
    Json_Value_operator_assign(destination, value);
}
}   // namespace ns_PipboyPrimitiveValue_Serialize

// @f4 0x140c2f7d0
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_Serialize_BSBinarySerializer {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BGSLocalizedString_QLength(void* data);
void* BGSLocalizedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BGSLocalizedString_Serialize_BSBinarySerializer(ObjectData* object, void* source)
{
    uint32_t count = BGSLocalizedString_QLength(&object->unknown018);
    void* data = BGSLocalizedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_Serialize_BSBinarySerializer

// @f4 0x140c2f820
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_Serialize_Json {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& a_id);

struct TextValue
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue* Json_Value_ctor_StaticString(TextValue* a_this, const char* const* a_text);
void Json_Value_operator_assign(void* a_out, TextValue* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void PipboyPrimitiveValue_BGSLocalizedString_Serialize_Json(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId(a_this->name);
    TextValue value;
    Json_Value_operator_assign(a_out, Json_Value_ctor_StaticString(&value, &text));
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_Serialize_Json

// @f4 0x140c2f860
namespace ns_PipboyPrimitiveValue_unsigned_char_SerializeChanges {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_unsigned_char_SerializeChanges(char* arg0, char* arg1)
{
    PipboyValue_SerializeChanges(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    BSByteBuffer_Write(value2, (arg0 + 0x18), 1);
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_SerializeChanges

// @f4 0x140c2f8a0
namespace ns_PipboyPrimitiveValue_SerializeChanges {
extern uint8_t str_empty[];
extern void PipboyValue_SerializeChanges(void);
extern void BSBinarySerializer_Serialize(uint64_t, uint64_t, uint64_t);

void PipboyPrimitiveValue_SerializeChanges(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t *value2;

  PipboyValue_SerializeChanges();
  if (*(uint16_t *)(argument1 + 0x20) == 0xffff) {
    value1 = 0xffffffffffffffff;
    do {
      value1 = value1 + 1;
    } while (*(char *)(*(int64_t *)(argument1 + 0x18) + value1) != '\0');
  }
  else {
    value1 = (uint64_t)*(uint16_t *)(argument1 + 0x20);
  }
  value2 = (uint8_t *)str_empty;
  if (*(uint8_t **)(argument1 + 0x18) != (uint8_t *)0x0) {
    value2 = *(uint8_t **)(argument1 + 0x18);
  }
  BSBinarySerializer_Serialize((uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1 & 0xffffffff));
  return;
}
}   // namespace ns_PipboyPrimitiveValue_SerializeChanges

// @f4 0x140c2f910
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerializeChanges {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BGSLocalizedString_QLength(const void* str);
extern "C" const char* BGSLocalizedString_QString(const void* str);
extern "C" void BSBinarySerializer_Serialize(void* dst, const char* src, uint32_t len);

struct Cls {
    uint8_t unk00[0x18];
    uint8_t str18[0x10];
};

extern "C" void PipboyPrimitiveValue_BGSLocalizedString_SerializeChanges(Cls* self, void* dst)
{
    PipboyValue_SerializeChanges(self);
    uint32_t len = BGSLocalizedString_QLength(self->str18);
    const char* text = BGSLocalizedString_QString(self->str18);
    BSBinarySerializer_Serialize(dst, text, len);
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_SerializeChanges

// @f4 0x140c2f990
namespace ns_BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_MapMarkerData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_MapMarkerData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c2fae0
namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_3 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PipboyMapData_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_PipboyObject(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_3

// @f4 0x140c2fc30
namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_4 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_PipboyMapData_4(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyMapData_4

// @f4 0x140c2fdc0
namespace ns_BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MapMarkerData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_MapMarkerData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MapMarkerData_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c2fe50
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_3 {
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
bool BSTScatterTableKernel_SetAt_PipboyMapData(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PipboyMapData_3(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PipboyMapData(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSPointerHandle_PipboyObject(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_3

// @f4 0x140c2fee0
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_4 {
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
bool BSTScatterTableKernel_SetAt_PipboyMapData_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PipboyMapData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PipboyMapData_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_PipboyMapData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyMapData_4

// @f4 0x140c30000
namespace ns_BSTEventSource_BGSActorCellEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_UnregisterSink

// @f4 0x140c301a0
namespace ns_BSTEventSource_PlayerUpdateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_UnregisterSink

// @f4 0x140c30590
namespace ns_std_Func_impl_Copy_lambda_203712f3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_203712f3[];

Object* std_Func_impl_Copy_lambda_203712f3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_203712f3;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_203712f3

// @f4 0x140c305f0
namespace ns_std_Func_impl_Copy_lambda_b1f3e94a {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_b1f3e94a[];

Object* std_Func_impl_Copy_lambda_b1f3e94a(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_b1f3e94a;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b1f3e94a

// @f4 0x140c30650
namespace ns_std_Func_impl_Copy_lambda_c0f98d04 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* std_Func_impl_vftable_lambda_c0f98d04[];

Object* std_Func_impl_Copy_lambda_c0f98d04(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_c0f98d04;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c0f98d04

// @f4 0x140c306c0
namespace ns_std_Func_impl_Copy_lambda_d254e71f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_d254e71f[];

Object* std_Func_impl_Copy_lambda_d254e71f(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_d254e71f;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_d254e71f

// @f4 0x140c30720
namespace ns_std_Func_impl_Copy_lambda_ed11d247 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_ed11d247[];

Object* std_Func_impl_Copy_lambda_ed11d247(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_ed11d247;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ed11d247

// @f4 0x140c30780
namespace ns_std_Func_impl_Delete_this_lambda_203712f3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_203712f3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda203712f3FuncImpl
{
    virtual Lambda203712f3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda203712f3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda203712f3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda203712f3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_203712f3

// @f4 0x140c307e0
namespace ns_std_Func_impl_Delete_this_lambda_b1f3e94a {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b1f3e94a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdab1f3e94aFuncImpl
{
    virtual Lambdab1f3e94aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab1f3e94aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab1f3e94aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdab1f3e94aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b1f3e94a

// @f4 0x140c30840
namespace ns_std_Func_impl_Delete_this_lambda_c0f98d04 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c0f98d04...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdac0f98d04FuncImpl
{
    virtual Lambdac0f98d04FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac0f98d04FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac0f98d04FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac0f98d04FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c0f98d04

// @f4 0x140c308a0
namespace ns_std_Func_impl_Delete_this_lambda_d254e71f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d254e71f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdad254e71fFuncImpl
{
    virtual Lambdad254e71fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad254e71fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad254e71fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad254e71fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d254e71f

// @f4 0x140c30900
namespace ns_std_Func_impl_Delete_this_lambda_ed11d247 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ed11d247...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaed11d247FuncImpl
{
    virtual Lambdaed11d247FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaed11d247FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaed11d247FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaed11d247FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ed11d247

// @f4 0x140c30960
namespace ns_std_Func_impl_Do_call_lambda_203712f3 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool std_Func_impl_Do_call_lambda_203712f3(char* arg0, char* arg1, char* arg2)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>(arg2);
    uint8_t value2 = *reinterpret_cast<uint8_t*>(arg1);
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_203712f3

// @f4 0x140c309f0
namespace ns_std_Func_class_Empty_uchar {
class NiRefObject {
public:
    bool std_Func_class_Empty_uchar();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_uchar()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_uchar

// @f4 0x140c30a00
namespace ns_std_Func_class_Empty_float {
class NiRefObject {
public:
    bool std_Func_class_Empty_float();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_float()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_float

// @f4 0x140c30a10
namespace ns_std_Func_class_Empty_bool {
class NiRefObject {
public:
    bool std_Func_class_Empty_bool();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_bool()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_bool

// @f4 0x140c30a20
namespace ns_std_Callable_base_lambda_203712f3_0_Get_PipboyMapData {
// Returns the object it was called on.
void* std_Callable_base_lambda_203712f3_0_Get_PipboyMapData(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_203712f3_0_Get_PipboyMapData

// @f4 0x140c30a30
namespace ns_std_Callable_base_lambda_203712f3_0_Get_PipboyMapData_2 {
// Returns the object it was called on.
void* std_Callable_base_lambda_203712f3_0_Get_PipboyMapData_2(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_203712f3_0_Get_PipboyMapData_2

// @f4 0x140c30a40
namespace ns_std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData {
// Returns the object it was called on.
void* std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData

// @f4 0x140c30a50
namespace ns_std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData_2 {
// Returns the object it was called on.
void* std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData_2(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_b1f3e94a_0_Get_PipboyMapData_2

// @f4 0x140c30a60
namespace ns_std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData {
// Returns the object it was called on.
void* std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData

// @f4 0x140c30a70
namespace ns_std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData_2 {
// Returns the object it was given; no other state is read.
void* std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_c0f98d04_0_Get_PipboyMapData_2

// @f4 0x140c30a80
namespace ns_std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData {
// Returns its argument unchanged.
void *std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData(void *value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData

// @f4 0x140c30a90
namespace ns_std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData_2 {
// Returns its argument unchanged.
void *std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData_2(void *value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_d254e71f_0_Get_PipboyMapData_2

// @f4 0x140c30aa0
namespace ns_std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData {
// Returns its argument unchanged.
void *std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData(void *value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData

// @f4 0x140c30ab0
namespace ns_std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData_2 {
// Returns its argument unchanged.
void *std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData_2(void *value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ed11d247_0_Get_PipboyMapData_2

// @f4 0x140c30ac0
namespace ns_std_Func_impl_Get_lambda_203712f3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_203712f3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_203712f3

// @f4 0x140c30ad0
namespace ns_std_Func_impl_Get_lambda_b1f3e94a {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b1f3e94a(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b1f3e94a

// @f4 0x140c30ae0
namespace ns_std_Func_impl_Get_lambda_c0f98d04 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c0f98d04(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c0f98d04

// @f4 0x140c30af0
namespace ns_std_Func_impl_Get_lambda_d254e71f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d254e71f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d254e71f

// @f4 0x140c30b00
namespace ns_std_Func_impl_Get_lambda_ed11d247 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ed11d247(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ed11d247

// @f4 0x140c30b10
namespace ns_std_Func_class_Local_uchar {
class NiPointer {
public:
    bool std_Func_class_Local_uchar();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_uchar()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_uchar

// @f4 0x140c30b20
namespace ns_std_Func_class_Local_bool_float {
class NiPointer {
public:
    bool std_Func_class_Local_bool_float();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_bool_float()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_bool_float

// @f4 0x140c30b30
namespace ns_std_Func_class_Local_bool {
class NiPointer {
public:
    bool std_Func_class_Local_bool();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_bool()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_bool

// @f4 0x140c30b40
namespace ns_std_Func_impl_Move_lambda_203712f3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_203712f3[];

Object* std_Func_impl_Move_lambda_203712f3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_203712f3;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_203712f3

// @f4 0x140c30ba0
namespace ns_std_Func_impl_Move_lambda_b1f3e94a {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_b1f3e94a[];

Object* std_Func_impl_Move_lambda_b1f3e94a(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_b1f3e94a;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_b1f3e94a

// @f4 0x140c30c00
namespace ns_std_Func_impl_Move_lambda_c0f98d04 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* std_Func_impl_vftable_lambda_c0f98d04[];

Object* std_Func_impl_Move_lambda_c0f98d04(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_c0f98d04;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_c0f98d04

// @f4 0x140c30c70
namespace ns_std_Func_impl_Move_lambda_d254e71f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_d254e71f[];

Object* std_Func_impl_Move_lambda_d254e71f(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_d254e71f;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_d254e71f

// @f4 0x140c30cd0
namespace ns_std_Func_impl_Move_lambda_ed11d247 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_ed11d247[];

Object* std_Func_impl_Move_lambda_ed11d247(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_lambda_ed11d247;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_ed11d247

// @f4 0x140c30d30
namespace ns_std_Func_class_Reset_bool_uchar {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_bool_uchar(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace ns_std_Func_class_Reset_bool_uchar

// @f4 0x140c30d90
namespace ns_std_Func_class_Reset_bool_float {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_bool_float(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace ns_std_Func_class_Reset_bool_float

// @f4 0x140c30df0
namespace ns_std_Func_class_Reset_bool_Func_class {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_bool_Func_class(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace ns_std_Func_class_Reset_bool_Func_class

// @f4 0x140c30e80
namespace ns_std_Func_impl_Target_type_lambda_203712f3 {
// src: reasoned name

extern unsigned char lambda_203712f3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_203712f3()
{
    return lambda_203712f3_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_203712f3

// @f4 0x140c30e90
namespace ns_std_Func_impl_Target_type_lambda_b1f3e94a {
// src: reasoned name

extern unsigned char lambda_b1f3e94a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b1f3e94a()
{
    return lambda_b1f3e94a_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_b1f3e94a

// @f4 0x140c30ea0
namespace ns_std_Func_impl_Target_type_lambda_c0f98d04 {
// src: reasoned name

extern unsigned char lambda_c0f98d04_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c0f98d04()
{
    return lambda_c0f98d04_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_c0f98d04

// @f4 0x140c30eb0
namespace ns_std_Func_impl_Target_type_lambda_d254e71f {
// src: reasoned name

extern unsigned char lambda_d254e71f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_d254e71f()
{
    return lambda_d254e71f_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_d254e71f

// @f4 0x140c30ec0
namespace ns_std_Func_impl_Target_type_lambda_ed11d247 {
// src: reasoned name

extern unsigned char lambda_ed11d247_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ed11d247()
{
    return lambda_ed11d247_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_ed11d247

// @f4 0x140c30ed0
namespace ns_std_Func_class_Tidy_bool_uchar {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_bool_uchar(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_bool_uchar

// @f4 0x140c30f00
namespace ns_std_Func_class_Tidy_bool_float {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_bool_float(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_bool_float

// @f4 0x140c30f30
namespace ns_std_Func_class_Tidy_bool {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_bool(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_bool

// @f4 0x140c30f60
namespace ns_std_allocator_allocate_lambda_203712f3 {
struct MemoryManager;

struct ArrayEntry
{
    void* key;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline ArrayEntry* AllocateEntries(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<ArrayEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(ArrayEntry), 0, false));
}

ArrayEntry* std_allocator_allocate_lambda_203712f3(void* allocator, size_t count)
{
    ArrayEntry* entries = 0;
    if (count) {
        if (count > SIZE_MAX / sizeof(ArrayEntry) || !(entries = AllocateEntries(count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace ns_std_allocator_allocate_lambda_203712f3

// @f4 0x140c30fd0
namespace ns_std_allocator_allocate_lambda_b1f3e94a {
// std_allocator_allocate_lambda_b1f3e94a: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_b1f3e94a(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_b1f3e94a(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_b1f3e94a

// @f4 0x140c31040
namespace ns_std_allocator_allocate_lambda_c0f98d04 {
// std_allocator_allocate_lambda_c0f98d04: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_c0f98d04(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_c0f98d04(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_c0f98d04

// @f4 0x140c310b0
namespace ns_std_allocator_allocate_lambda_d254e71f {
// std_allocator_allocate_lambda_d254e71f: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_d254e71f(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_d254e71f(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_d254e71f

// @f4 0x140c31120
namespace ns_std_allocator_allocate_lambda_ed11d247 {
// std_allocator_allocate_lambda_ed11d247: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_ed11d247(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_ed11d247(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_ed11d247

// @f4 0x140c31190
namespace ns_std_allocator_deallocate_lambda_203712f3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_203712f3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_203712f3

// @f4 0x140c311d0
namespace ns_std_allocator_deallocate_lambda_b1f3e94a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_b1f3e94a(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_b1f3e94a

// @f4 0x140c31210
namespace ns_std_allocator_deallocate_lambda_c0f98d04 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_c0f98d04(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_c0f98d04

// @f4 0x140c31250
namespace ns_std_allocator_deallocate_lambda_d254e71f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_d254e71f(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_d254e71f

// @f4 0x140c31290
namespace ns_std_allocator_deallocate_lambda_ed11d247 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_ed11d247(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_ed11d247

// @f4 0x142a91470
namespace ns_init_PipboyMapData_CurrCellNameKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_CurrCellNameKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_CurrCellNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrCellFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_CurrCellNameKeySC, "CurrCell");
    atexit_atonexit(atexit_PipboyMapData_CurrCellNameKeySC);
}
}   // namespace ns_init_PipboyMapData_CurrCellNameKeySC

// @f4 0x142a914a0
namespace ns_init_PipboyMapData_CurrWorldspaceNameKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_CurrWorldspaceNameKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_CurrWorldspaceNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrWorldspaceFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_CurrWorldspaceNameKeySC, "CurrWorldspace");
    atexit_atonexit(atexit_PipboyMapData_CurrWorldspaceNameKeySC);
}
}   // namespace ns_init_PipboyMapData_CurrWorldspaceNameKeySC

// @f4 0x142a914d0
namespace ns_init_PipboyMapData_CustomMarkerKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_CustomMarkerKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_CustomMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCustomFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_CustomMarkerKeySC, "Custom");
    atexit_atonexit(atexit_PipboyMapData_CustomMarkerKeySC);
}
}   // namespace ns_init_PipboyMapData_CustomMarkerKeySC

// @f4 0x142a91500
namespace ns_init_PipboyMapData_DoorMarkersKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_DoorMarkersKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_DoorMarkersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDoorsFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_DoorMarkersKeySC, "Doors");
    atexit_atonexit(atexit_PipboyMapData_DoorMarkersKeySC);
}
}   // namespace ns_init_PipboyMapData_DoorMarkersKeySC

// @f4 0x142a91530
namespace ns_init_PipboyMapData_DungeonClearedStatusSC {
class BSFixedString;

extern BSFixedString PipboyMapData_DungeonClearedStatusSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_DungeonClearedStatusSC();

// src: The initializer's string literal supplies the name.
void InitializeClearedStatusFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_DungeonClearedStatusSC, "ClearedStatus");
    atexit_atonexit(atexit_PipboyMapData_DungeonClearedStatusSC);
}
}   // namespace ns_init_PipboyMapData_DungeonClearedStatusSC

// @f4 0x142a915f0
namespace ns_init_PipboyMapData_LocalMarkerKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_LocalMarkerKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_LocalMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocalFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_LocalMarkerKeySC, "Local");
    atexit_atonexit(atexit_PipboyMapData_LocalMarkerKeySC);
}
}   // namespace ns_init_PipboyMapData_LocalMarkerKeySC

// @f4 0x142a91620
namespace ns_init_PipboyMapData_LocationDiscoveredFlagKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationDiscoveredFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_LocationDiscoveredFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDiscoveredFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_LocationDiscoveredFlagKeySC, "Discovered");
    atexit_atonexit(atexit_PipboyMapData_LocationDiscoveredFlagKeySC);
}
}   // namespace ns_init_PipboyMapData_LocationDiscoveredFlagKeySC

// @f4 0x142a91650
namespace ns_init_PipboyMapData_LocationFormIdKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationFormIdKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_LocationFormIdKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationFormIdFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_LocationFormIdKeySC, "LocationFormId");
    atexit_atonexit(atexit_PipboyMapData_LocationFormIdKeySC);
}
}   // namespace ns_init_PipboyMapData_LocationFormIdKeySC

// @f4 0x142a91680
namespace ns_init_PipboyMapData_LocationMarkerFormIdKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_LocationMarkerFormIdKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationMarkerFormIdFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_LocationMarkerFormIdKeySC, "LocationMarkerFormId");
    atexit_atonexit(atexit_PipboyMapData_LocationMarkerFormIdKeySC);
}
}   // namespace ns_init_PipboyMapData_LocationMarkerFormIdKeySC

// @f4 0x142a916b0
namespace ns_init_PipboyMapData_MapExtentsKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeExtentsFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsKeySC, "Extents");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsKeySC

// @f4 0x142a916e0
namespace ns_init_PipboyMapData_MapExtentsNorthEastXKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthEastXKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsNorthEastXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNexFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsNorthEastXKeySC, "NEX");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsNorthEastXKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsNorthEastXKeySC

// @f4 0x142a91710
namespace ns_init_PipboyMapData_MapExtentsNorthEastYKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthEastYKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsNorthEastYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNeyFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsNorthEastYKeySC, "NEY");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsNorthEastYKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsNorthEastYKeySC

// @f4 0x142a91740
namespace ns_init_PipboyMapData_MapExtentsNorthWestXKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthWestXKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsNorthWestXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNwxFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsNorthWestXKeySC, "NWX");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsNorthWestXKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsNorthWestXKeySC

// @f4 0x142a91770
namespace ns_init_PipboyMapData_MapExtentsNorthWestYKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthWestYKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsNorthWestYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNwyFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsNorthWestYKeySC, "NWY");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsNorthWestYKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsNorthWestYKeySC

// @f4 0x142a917a0
namespace ns_init_PipboyMapData_MapExtentsSouthWestXKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsSouthWestXKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsSouthWestXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSwxFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsSouthWestXKeySC, "SWX");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsSouthWestXKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsSouthWestXKeySC

// @f4 0x142a917d0
namespace ns_init_PipboyMapData_MapExtentsSouthWestYKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsSouthWestYKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MapExtentsSouthWestYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSwyFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MapExtentsSouthWestYKeySC, "SWY");
    atexit_atonexit(atexit_PipboyMapData_MapExtentsSouthWestYKeySC);
}
}   // namespace ns_init_PipboyMapData_MapExtentsSouthWestYKeySC

// @f4 0x142a91800
namespace ns_init_PipboyMapData_MarkerHeightStateKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerHeightStateKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MarkerHeightStateKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeightFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerHeightStateKeySC, "Height");
    atexit_atonexit(atexit_PipboyMapData_MarkerHeightStateKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerHeightStateKeySC

// @f4 0x142a91830
namespace ns_init_PipboyMapData_MarkerIconTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerIconTypeKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyMapData_MarkerIconTypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyMapData_MarkerIconTypeKeySC()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerIconTypeKeySC, "Type");
    atexit_atonexit(atexit_PipboyMapData_MarkerIconTypeKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerIconTypeKeySC

// @f4 0x142a91860
namespace ns_init_PipboyMapData_MarkerNameKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyMapData_MarkerNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyMapData_MarkerNameKeySC()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerNameKeySC, "Name");
    atexit_atonexit(atexit_PipboyMapData_MarkerNameKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerNameKeySC

// @f4 0x142a91890
namespace ns_init_PipboyMapData_MarkerPositionXKeySC {
extern unsigned char PipboyMapData_MarkerPositionXKeySC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyMapData_MarkerPositionXKeySC();

void init_PipboyMapData_MarkerPositionXKeySC()
{
    BSFixedString_ctor_char(PipboyMapData_MarkerPositionXKeySC, "X");
    atexit_atonexit(atexit_PipboyMapData_MarkerPositionXKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerPositionXKeySC

// @f4 0x142a918c0
namespace ns_init_PipboyMapData_MarkerPositionYKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerPositionYKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MarkerPositionYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeYFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerPositionYKeySC, "Y");
    atexit_atonexit(atexit_PipboyMapData_MarkerPositionYKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerPositionYKeySC

// @f4 0x142a918f0
namespace ns_init_PipboyMapData_MarkerRotationKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerRotationKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MarkerRotationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRotationFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerRotationKeySC, "Rotation");
    atexit_atonexit(atexit_PipboyMapData_MarkerRotationKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerRotationKeySC

// @f4 0x142a91920
namespace ns_init_PipboyMapData_MarkerVisibleKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerVisibleKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_MarkerVisibleKeySC();

// src: The initializer's string literal supplies the name.
void InitializeVisibleFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_MarkerVisibleKeySC, "Visible");
    atexit_atonexit(atexit_PipboyMapData_MarkerVisibleKeySC);
}
}   // namespace ns_init_PipboyMapData_MarkerVisibleKeySC

// @f4 0x142a919a0
namespace ns_init_PipboyMapData_PlayerMarkerKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_PlayerMarkerKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyMapData_PlayerMarkerKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyMapData_PlayerMarkerKeySC()
{
    BSFixedString_ctor_char(&PipboyMapData_PlayerMarkerKeySC, "Player");
    atexit_atonexit(atexit_PipboyMapData_PlayerMarkerKeySC);
}
}   // namespace ns_init_PipboyMapData_PlayerMarkerKeySC

// @f4 0x142a919d0
namespace ns_init_PipboyMapData_PowerArmorMarkerKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_PowerArmorMarkerKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_PowerArmorMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializePowerArmorFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_PowerArmorMarkerKeySC, "PowerArmor");
    atexit_atonexit(atexit_PipboyMapData_PowerArmorMarkerKeySC);
}
}   // namespace ns_init_PipboyMapData_PowerArmorMarkerKeySC

// @f4 0x142a91a00
namespace ns_init_PipboyMapData_QuestMarkerOnDoorFlagSC {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerOnDoorFlagSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_QuestMarkerOnDoorFlagSC();

// src: The initializer's string literal supplies the name.
void InitializeOnDoorFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_QuestMarkerOnDoorFlagSC, "OnDoor");
    atexit_atonexit(atexit_PipboyMapData_QuestMarkerOnDoorFlagSC);
}
}   // namespace ns_init_PipboyMapData_QuestMarkerOnDoorFlagSC

// @f4 0x142a91a30
namespace ns_init_PipboyMapData_QuestMarkerQuestIdSC {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerQuestIdSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_QuestMarkerQuestIdSC();

// src: The initializer's string literal supplies the name.
void InitializeQuestIdFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_QuestMarkerQuestIdSC, "QuestId");
    atexit_atonexit(atexit_PipboyMapData_QuestMarkerQuestIdSC);
}
}   // namespace ns_init_PipboyMapData_QuestMarkerQuestIdSC

// @f4 0x142a91a60
namespace ns_init_PipboyMapData_QuestMarkerSharedFlagSC {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_QuestMarkerSharedFlagSC();

// src: The initializer's string literal supplies the name.
void InitializeSharedFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_QuestMarkerSharedFlagSC, "Shared");
    atexit_atonexit(atexit_PipboyMapData_QuestMarkerSharedFlagSC);
}
}   // namespace ns_init_PipboyMapData_QuestMarkerSharedFlagSC

// @f4 0x142a91a90
namespace ns_init_PipboyMapData_QuestMarkersKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkersKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyMapData_QuestMarkersKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyMapData_QuestMarkersKeySC()
{
    BSFixedString_ctor_char(&PipboyMapData_QuestMarkersKeySC, "Quests");
    atexit_atonexit(atexit_PipboyMapData_QuestMarkersKeySC);
}
}   // namespace ns_init_PipboyMapData_QuestMarkersKeySC

// @f4 0x142a91ac0
namespace ns_init_PipboyMapData_TravelLocationMarkersKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_TravelLocationMarkersKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_TravelLocationMarkersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationsFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_TravelLocationMarkersKeySC, "Locations");
    atexit_atonexit(atexit_PipboyMapData_TravelLocationMarkersKeySC);
}
}   // namespace ns_init_PipboyMapData_TravelLocationMarkersKeySC

// @f4 0x142a91af0
namespace ns_init_PipboyMapData_WorkshopHappinessPctSC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopHappinessPctSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorkshopHappinessPctSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopHappinessPctFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorkshopHappinessPctSC, "WorkshopHappinessPct");
    atexit_atonexit(atexit_PipboyMapData_WorkshopHappinessPctSC);
}
}   // namespace ns_init_PipboyMapData_WorkshopHappinessPctSC

// @f4 0x142a91b20
namespace ns_init_PipboyMapData_WorkshopLinkedLocationsSC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopLinkedLocationsSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorkshopLinkedLocationsSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopLinkedLocationsFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorkshopLinkedLocationsSC, "WorkshopLinkedLocations");
    atexit_atonexit(atexit_PipboyMapData_WorkshopLinkedLocationsSC);
}
}   // namespace ns_init_PipboyMapData_WorkshopLinkedLocationsSC

// @f4 0x142a91b50
namespace ns_init_PipboyMapData_WorkshopOwnedSC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopOwnedSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorkshopOwnedSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopOwnedFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorkshopOwnedSC, "WorkshopOwned");
    atexit_atonexit(atexit_PipboyMapData_WorkshopOwnedSC);
}
}   // namespace ns_init_PipboyMapData_WorkshopOwnedSC

// @f4 0x142a91b80
namespace ns_init_PipboyMapData_WorkshopPopulationSC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopPopulationSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorkshopPopulationSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopPopulationFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorkshopPopulationSC, "WorkshopPopulation");
    atexit_atonexit(atexit_PipboyMapData_WorkshopPopulationSC);
}
}   // namespace ns_init_PipboyMapData_WorkshopPopulationSC

// @f4 0x142a91bb0
namespace ns_init_PipboyMapData_WorldMapTextureKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorldMapTextureKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorldMapTextureKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorldMapTextureFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorldMapTextureKeySC, "WorldMapTexture");
    atexit_atonexit(atexit_PipboyMapData_WorldMapTextureKeySC);
}
}   // namespace ns_init_PipboyMapData_WorldMapTextureKeySC

// @f4 0x142a91be0
namespace ns_init_PipboyMapData_WorldMarkerKeySC {
class BSFixedString;

extern BSFixedString PipboyMapData_WorldMarkerKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyMapData_WorldMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorldFixedString()
{
    BSFixedString_ctor_char(&PipboyMapData_WorldMarkerKeySC, "World");
    atexit_atonexit(atexit_PipboyMapData_WorldMarkerKeySC);
}
}   // namespace ns_init_PipboyMapData_WorldMarkerKeySC

// @f4 0x142a91c10
namespace ns_init_DEG_15_PipboyMapData {
extern float DEG_1_PipboyMapData;
extern float DEG_15_PipboyMapData;

float init_DEG_15_PipboyMapData()
{
    DEG_15_PipboyMapData = DEG_1_PipboyMapData * 15.0f;
    return DEG_1_PipboyMapData * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyMapData

// @f4 0x142a91c30
namespace ns_init_DEG_1_PipboyMapData {
extern float DEG_TO_RAD_PipboyMapData;
extern float DEG_1_PipboyMapData;

void init_DEG_1_PipboyMapData()
{
    DEG_1_PipboyMapData = DEG_TO_RAD_PipboyMapData;
}
}   // namespace ns_init_DEG_1_PipboyMapData

// @f4 0x142a91c50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyMapData {
extern unsigned char EmptyIdentifierSC_PipboyMapData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyMapData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyMapData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyMapData

// @f4 0x142a91c60
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMapData {
extern float fHk2BSScaleSC_PipboyMapData;
extern float fBS2HkScaleSC_PipboyMapData;

float init_bhkConvert_fBS2HkScaleSC_PipboyMapData()
{
    fBS2HkScaleSC_PipboyMapData = 1.0f / fHk2BSScaleSC_PipboyMapData;
    return 1.0f / fHk2BSScaleSC_PipboyMapData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMapData

// @f4 0x142a91c80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapData {
extern float DEG_15_PipboyMapData;
extern float fMaxAngleToConsiderForwardC_PipboyMapData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapData()
{
    fMaxAngleToConsiderForwardC_PipboyMapData = DEG_15_PipboyMapData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapData

// @f4 0x142a91ca0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMapData {
extern float DEG_1_PipboyMapData;
extern float fSmallAngleS_PipboyMapData;

void init_Movement_Constants_fSmallAngleS_PipboyMapData()
{
    fSmallAngleS_PipboyMapData = DEG_1_PipboyMapData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMapData

// @f4 0x142a91cc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMapData {
extern float DEG_1_PipboyMapData;
extern float fSmallAngleSpeedS_PipboyMapData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyMapData()
{
    fSmallAngleSpeedS_PipboyMapData = DEG_1_PipboyMapData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMapData

// @f4 0x142a91ce0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyMapData {
extern float fBS2HkScaleSC_PipboyMapData;
extern float vBS2HkScaleSC_PipboyMapData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyMapData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyMapData;

void init_bhkConvert_vBS2HkScaleSC_PipboyMapData()
{
	vBS2HkScaleSC_PipboyMapData = fBS2HkScaleSC_PipboyMapData;
	vBS2HkScaleSC_m128_f32_1_PipboyMapData = fBS2HkScaleSC_PipboyMapData;
	vBS2HkScaleSC_m128_f32_2_PipboyMapData = fBS2HkScaleSC_PipboyMapData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyMapData

// @f4 0x142a91d10
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMapData {
extern float fHk2BSScaleSC_PipboyMapData;
extern float vHk2BSScaleSC_PipboyMapData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyMapData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyMapData;

void init_bhkConvert_vHk2BSScaleSC_PipboyMapData()
{
	vHk2BSScaleSC_PipboyMapData = fHk2BSScaleSC_PipboyMapData;
	vHk2BSScaleSC_m128_f32_1_PipboyMapData = fHk2BSScaleSC_PipboyMapData;
	vHk2BSScaleSC_m128_f32_2_PipboyMapData = fHk2BSScaleSC_PipboyMapData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMapData

// @f4 0x142bd3830
namespace ns_atexit_PipboyMapData_CurrCellNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CurrCellNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_CurrCellNameKeySC() { BSFixedString_dtor(&PipboyMapData_CurrCellNameKeySC); }
}   // namespace ns_atexit_PipboyMapData_CurrCellNameKeySC

// @f4 0x142bd3840
namespace ns_atexit_PipboyMapData_CurrWorldspaceNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CurrWorldspaceNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_CurrWorldspaceNameKeySC() { BSFixedString_dtor(&PipboyMapData_CurrWorldspaceNameKeySC); }
}   // namespace ns_atexit_PipboyMapData_CurrWorldspaceNameKeySC

// @f4 0x142bd3850
namespace ns_atexit_PipboyMapData_CustomMarkerKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CustomMarkerKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_CustomMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_CustomMarkerKeySC); }
}   // namespace ns_atexit_PipboyMapData_CustomMarkerKeySC

// @f4 0x142bd3860
namespace ns_atexit_PipboyMapData_DoorMarkersKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_DoorMarkersKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_DoorMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_DoorMarkersKeySC); }
}   // namespace ns_atexit_PipboyMapData_DoorMarkersKeySC

// @f4 0x142bd3870
namespace ns_atexit_PipboyMapData_DungeonClearedStatusSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_DungeonClearedStatusSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_DungeonClearedStatusSC() { BSFixedString_dtor(&PipboyMapData_DungeonClearedStatusSC); }
}   // namespace ns_atexit_PipboyMapData_DungeonClearedStatusSC

// @f4 0x142bd3880
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapData {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapData()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapData

// @f4 0x142bd38e0
namespace ns_atexit_PipboyMapData_LocalMarkerKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocalMarkerKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_LocalMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_LocalMarkerKeySC); }
}   // namespace ns_atexit_PipboyMapData_LocalMarkerKeySC

// @f4 0x142bd38f0
namespace ns_atexit_PipboyMapData_LocationDiscoveredFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationDiscoveredFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_LocationDiscoveredFlagKeySC() { BSFixedString_dtor(&PipboyMapData_LocationDiscoveredFlagKeySC); }
}   // namespace ns_atexit_PipboyMapData_LocationDiscoveredFlagKeySC

// @f4 0x142bd3900
namespace ns_atexit_PipboyMapData_LocationFormIdKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationFormIdKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_LocationFormIdKeySC() { BSFixedString_dtor(&PipboyMapData_LocationFormIdKeySC); }
}   // namespace ns_atexit_PipboyMapData_LocationFormIdKeySC

// @f4 0x142bd3910
namespace ns_atexit_PipboyMapData_LocationMarkerFormIdKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationMarkerFormIdKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_LocationMarkerFormIdKeySC() { BSFixedString_dtor(&PipboyMapData_LocationMarkerFormIdKeySC); }
}   // namespace ns_atexit_PipboyMapData_LocationMarkerFormIdKeySC

// @f4 0x142bd3920
namespace ns_atexit_PipboyMapData_MapExtentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsKeySC

// @f4 0x142bd3930
namespace ns_atexit_PipboyMapData_MapExtentsNorthEastXKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthEastXKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsNorthEastXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthEastXKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsNorthEastXKeySC

// @f4 0x142bd3940
namespace ns_atexit_PipboyMapData_MapExtentsNorthEastYKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthEastYKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsNorthEastYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthEastYKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsNorthEastYKeySC

// @f4 0x142bd3950
namespace ns_atexit_PipboyMapData_MapExtentsNorthWestXKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthWestXKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsNorthWestXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthWestXKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsNorthWestXKeySC

// @f4 0x142bd3960
namespace ns_atexit_PipboyMapData_MapExtentsNorthWestYKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthWestYKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsNorthWestYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthWestYKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsNorthWestYKeySC

// @f4 0x142bd3970
namespace ns_atexit_PipboyMapData_MapExtentsSouthWestXKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsSouthWestXKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsSouthWestXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsSouthWestXKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsSouthWestXKeySC

// @f4 0x142bd3980
namespace ns_atexit_PipboyMapData_MapExtentsSouthWestYKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsSouthWestYKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MapExtentsSouthWestYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsSouthWestYKeySC); }
}   // namespace ns_atexit_PipboyMapData_MapExtentsSouthWestYKeySC

// @f4 0x142bd3990
namespace ns_atexit_PipboyMapData_MarkerHeightStateKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerHeightStateKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerHeightStateKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerHeightStateKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerHeightStateKeySC

// @f4 0x142bd39a0
namespace ns_atexit_PipboyMapData_MarkerIconTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerIconTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerIconTypeKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerIconTypeKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerIconTypeKeySC

// @f4 0x142bd39b0
namespace ns_atexit_PipboyMapData_MarkerNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerNameKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerNameKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerNameKeySC

// @f4 0x142bd39c0
namespace ns_atexit_PipboyMapData_MarkerPositionXKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerPositionXKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerPositionXKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerPositionXKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerPositionXKeySC

// @f4 0x142bd39d0
namespace ns_atexit_PipboyMapData_MarkerPositionYKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerPositionYKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerPositionYKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerPositionYKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerPositionYKeySC

// @f4 0x142bd39e0
namespace ns_atexit_PipboyMapData_MarkerRotationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerRotationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerRotationKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerRotationKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerRotationKeySC

// @f4 0x142bd39f0
namespace ns_atexit_PipboyMapData_MarkerVisibleKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerVisibleKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_MarkerVisibleKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerVisibleKeySC); }
}   // namespace ns_atexit_PipboyMapData_MarkerVisibleKeySC

// @f4 0x142bd3a50
namespace ns_atexit_PipboyMapData_PlayerMarkerKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_PlayerMarkerKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_PlayerMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_PlayerMarkerKeySC); }
}   // namespace ns_atexit_PipboyMapData_PlayerMarkerKeySC

// @f4 0x142bd3a60
namespace ns_atexit_PipboyMapData_PowerArmorMarkerKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_PowerArmorMarkerKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_PowerArmorMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_PowerArmorMarkerKeySC); }
}   // namespace ns_atexit_PipboyMapData_PowerArmorMarkerKeySC

// @f4 0x142bd3a70
namespace ns_atexit_PipboyMapData_QuestMarkerOnDoorFlagSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerOnDoorFlagSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_QuestMarkerOnDoorFlagSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerOnDoorFlagSC); }
}   // namespace ns_atexit_PipboyMapData_QuestMarkerOnDoorFlagSC

// @f4 0x142bd3a80
namespace ns_atexit_PipboyMapData_QuestMarkerQuestIdSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerQuestIdSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_QuestMarkerQuestIdSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerQuestIdSC); }
}   // namespace ns_atexit_PipboyMapData_QuestMarkerQuestIdSC

// @f4 0x142bd3a90
namespace ns_atexit_PipboyMapData_QuestMarkerSharedFlagSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerSharedFlagSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_QuestMarkerSharedFlagSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerSharedFlagSC); }
}   // namespace ns_atexit_PipboyMapData_QuestMarkerSharedFlagSC

// @f4 0x142bd3aa0
namespace ns_atexit_PipboyMapData_QuestMarkersKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkersKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_QuestMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_QuestMarkersKeySC); }
}   // namespace ns_atexit_PipboyMapData_QuestMarkersKeySC

// @f4 0x142bd3ab0
namespace ns_atexit_PipboyMapData_TravelLocationMarkersKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_TravelLocationMarkersKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_TravelLocationMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_TravelLocationMarkersKeySC); }
}   // namespace ns_atexit_PipboyMapData_TravelLocationMarkersKeySC

// @f4 0x142bd3ac0
namespace ns_atexit_PipboyMapData_WorkshopHappinessPctSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopHappinessPctSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorkshopHappinessPctSC() { BSFixedString_dtor(&PipboyMapData_WorkshopHappinessPctSC); }
}   // namespace ns_atexit_PipboyMapData_WorkshopHappinessPctSC

// @f4 0x142bd3ad0
namespace ns_atexit_PipboyMapData_WorkshopLinkedLocationsSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopLinkedLocationsSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorkshopLinkedLocationsSC() { BSFixedString_dtor(&PipboyMapData_WorkshopLinkedLocationsSC); }
}   // namespace ns_atexit_PipboyMapData_WorkshopLinkedLocationsSC

// @f4 0x142bd3ae0
namespace ns_atexit_PipboyMapData_WorkshopOwnedSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopOwnedSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorkshopOwnedSC() { BSFixedString_dtor(&PipboyMapData_WorkshopOwnedSC); }
}   // namespace ns_atexit_PipboyMapData_WorkshopOwnedSC

// @f4 0x142bd3af0
namespace ns_atexit_PipboyMapData_WorkshopPopulationSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopPopulationSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorkshopPopulationSC() { BSFixedString_dtor(&PipboyMapData_WorkshopPopulationSC); }
}   // namespace ns_atexit_PipboyMapData_WorkshopPopulationSC

// @f4 0x142bd3b00
namespace ns_atexit_PipboyMapData_WorldMapTextureKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorldMapTextureKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorldMapTextureKeySC() { BSFixedString_dtor(&PipboyMapData_WorldMapTextureKeySC); }
}   // namespace ns_atexit_PipboyMapData_WorldMapTextureKeySC

// @f4 0x142bd3b10
namespace ns_atexit_PipboyMapData_WorldMarkerKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorldMarkerKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapData_WorldMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_WorldMarkerKeySC); }
}   // namespace ns_atexit_PipboyMapData_WorldMarkerKeySC
