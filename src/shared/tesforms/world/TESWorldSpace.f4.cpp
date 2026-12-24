// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>

// @f4 0x1404902c0
namespace ns_TESWorldSpace_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's texture.  src: PC_PDB_2019 (class name)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    void* textureName;
};
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};
// Gamebryo's heap.  src: PC_PDB_2019 (bound name)
void* NiMalloc(size_t size);

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct WorldArray {
    WorldArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    // One slot: key, value and the next slot of its chain (0 when the slot is free).  src: reasoned
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    // Starts with room for at least 16 entries (a power of two).
    __forceinline explicit BSTHashMap(uint32_t minCapacity)
    {
        uint32_t size = 1;
        uint32_t bits = 31;
        do {
            if (bits-- == 0)
                break;
            size *= 2;
        } while (size < minCapacity);
        capacity = size;
        free = size;
        lastFree = size;
        sentinel = Sentinel;
        entries = static_cast<Entry*>(MemoryManager::GetSingleton().Allocate(size * sizeof(Entry), 0, false));
        if (entries) {
            Entry* entry = entries;
            for (uint32_t i = capacity; i; --i, ++entry)
                entry->next = 0;
        }
    }

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    Entry* entries;
};
// The end marks of the world space's maps.  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_99;
extern uint32_t BSTScatterTableKernel_deadbeef_100;
extern uint32_t BSTScatterTableKernel_deadbeef_101;
extern uint32_t BSTScatterTableKernel_deadbeef_102;

// Gamebryo's default map item allocator.  src: PC_PDB_2019 (class name)
template <class T>
class DFALL {
};
// One entry of a Gamebryo map.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class TKEY, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};
// Gamebryo's chained hash map.  src: PC_PDB_2019 (class name); layout and constructor src: modding community
// (CommonLibF4, Gamebryo's NiTMapBase)
template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase {
public:
    typedef NiTMapItem<TKEY, TVAL> ItemType;
    NiTMapBase(unsigned int uiHashSize = 37)
    {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        unsigned int uiSize = sizeof(ItemType*) * m_uiHashSize;
        m_ppkHashTable = static_cast<ItemType**>(NiMalloc(uiSize));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(ItemType*));
    }
    virtual ~NiTMapBase();

    unsigned int m_uiHashSize;     // +08
    ItemType** m_ppkHashTable;     // +10
    unsigned int m_uiCount;        // +18
};
// A Gamebryo map with the default allocator.  src: PC_PDB_2019 (class name)
template <class TKEY, class TVAL>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL> {
public:
    NiTMap(unsigned int uiHashSize = 37) : NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL>(uiHashSize) {}
    virtual ~NiTMap();
};
// The persistent references of a world space.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLargeRefData();
    ~BGSLargeRefData();
    void* data00;
    uint8_t pad08[0x58];
};

// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
// A point on the floor.  src: reasoned (one 2-D point; NiPoint2's layout)
struct NiPoint2 {
    float x;
    float y;
};
// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

class TESFile;
class TESObjectCELL;
class BGSTerrainManager;
class TESClimate;
class BSPortalGraph;
class BSMultiBoundNode;
class NiNode;
class BGSLightingTemplate;
class TESWaterForm;
class BGSMusicType;
class BGSEncounterZone;
class BGSLocation;
// A world space.  src: PC_PDB_2019 (class name, bases and layout)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019 (bound name)
    TESWorldSpace();
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // Where a file's records for this world space are.  src: PC_PDB_2019 (struct name)
    struct OFFSET_DATA;
    // A cell position.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ShortPoint {
        ShortPoint() : x(0), y(0) {}
        int16_t x;
        int16_t y;
    };
    // The world map's size and corners.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_DATA {
        uint8_t data[0x10];
    };
    // The world map's offset and scale.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_OFFSET_DATA {
        uint8_t data[0x14];
    };

    BSTHashMap<&BSTScatterTableKernel_deadbeef_99> CellMap;                     // +40   (int to TESObjectCELL*)
    TESObjectCELL* pPersistentCell;                         // +70
    BGSTerrainManager* pTerrainManager;                     // +78
    TESClimate* pClimate;                                   // +80
    uint8_t cFlags;                                         // +88
    uint16_t sParentUseFlags;                               // +8A
    uint8_t cWorldFlags;                                    // +8C
    ShortPoint FixedCenter;                                 // +8E
    BSTHashMap<&BSTScatterTableKernel_deadbeef_100> FixedPersistentRefMap;       // +98   (uint32_t to a reference array)
    WorldArray MobilePersistentRefs;                        // +C8
    BSTHashMap<&BSTScatterTableKernel_deadbeef_101> OverlappedMultiboundMap;     // +E0   (uint32_t to a reference list)
    TESObjectCELL* pSkyCell;                                // +110
    BSTHashMap<&BSTScatterTableKernel_deadbeef_102> LocationMap;                 // +118  (uint32_t to BGSLocation*)
    WorldArray TeleportDoorCache;                           // +148
    NiPointer<BSPortalGraph> spPortalGraph;                 // +160
    void* pMultiboundRefMap;                                // +168
    void* pRefMultiboundMap;                                // +170
    NiPointer<NiNode> spMultiboundNode;                     // +178
    NiPointer<NiNode> spPortalSharedNode;                   // +180
    TESWorldSpace* pParentWorld;                            // +188
    BGSLightingTemplate* pLightingTemplate;                 // +190
    TESWaterForm* pWorldWater;                              // +198
    TESWaterForm* pLODWater;                                // +1A0
    float fLODWaterHeight;                                  // +1A8
    WORLD_MAP_DATA WorldMapData;                            // +1AC
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;               // +1BC
    BGSMusicType* pMusicType;                               // +1D0
    NiPoint2 MinimumCoords;                                 // +1D8
    NiPoint2 MaximumCoords;                                 // +1E0
    NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;           // +1E8
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID; // +208
    float fDefaultLandHeight;                               // +218
    float fDefaultWaterHeight;                              // +21C
    float fDistantLODMult;                                  // +220
    BGSEncounterZone* pEncounterZone;                       // +228
    BGSLocation* pLocation;                                 // +230
    TESTexture CanopyShadowTexture;                         // +238
    TESTexture WaterEnvMap;                                 // +248
    BGSLargeRefData LargeRefData;                           // +258
    float fNorthRotation;                                   // +2B8
    char LvlDataCellStartX;                                 // +2BC
    char LvlDataCellStartY;                                 // +2BD
    uint8_t LvlDataCellWidthX;                              // +2BE
    uint8_t LvlDataCellWidthY;                              // +2BF
    uint8_t* pLvlDataCellA;                                 // +2C0
    uint8_t* pMaxHeightData;                                // +2C8
};

// Builds an empty world space with an unbounded area, then sets the data defaults.
// src: PC_PDB_2019 0x1404902c0
TESWorldSpace::TESWorldSpace()
    : CellMap(16), pPersistentCell(0), pTerrainManager(0), pSkyCell(0), pMaxHeightData(0)
{
    formType = 0x4a;
    MinimumCoords.y = 3.402823466e+38f;
    MinimumCoords.x = 3.402823466e+38f;
    MaximumCoords.y = -3.402823466e+38f;
    MaximumCoords.x = -3.402823466e+38f;
    InitializeData();
}
}   // namespace ns_TESWorldSpace_ctor

// @f4 0x140490540
namespace ns_TESWorldSpace_dtor {
// Destroys a worldspace: clears its references, cells and terrain under the worldspace memory context, then its
// members and base components.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT {
    MC_UNK_68 = 0x68
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext {
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 0x141b3d920
void NiFree(void* memory);

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        // The game keeps the decremented count in a local; testing the call result directly gives a different frame.
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t unk0C;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    const char* data;
};

// Destructors of the shared array types (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

// The engine's array destructor, written out from the template (defined outside the class, as the game's header does:
// the compiler inlines it for plain elements and calls it for NiPointer elements).
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    if (allocator.data) {
        T* items = static_cast<T*>(allocator.data);
        for (uint32_t i = 0; i < base.size; ++i) {
            items[i].~T();
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    typename Traits::EntryType* sentinel;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    // src: PC_PDB_2019 (one instantiation per table: 0x14049b0d0, 0x14049b190, 0x14049b250, 0x14049b310)
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// src: PC_PDB_2019 (Gamebryo)
template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key key;
    Value value;
};

// src: PC_PDB_2019 (Gamebryo)
template <class T>
class DFALL {
};

// src: RTTI
template <class TheAllocator, class Key, class Value>
class NiTMapBase {
public:
    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(hashTable);
    }

    // src: PC_PDB_2019 0x14049dd30 (this instantiation)
    void RemoveAll();

protected:
    virtual uint32_t KeyToHashCode(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* item, Key key, Value value);
    virtual void ClearValue(NiTMapItem<Key, Value>* item);
    virtual NiTMapItem<Key, Value>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<Key, Value>* item) = 0;

public:
    uint32_t hashSize;
    NiTMapItem<Key, Value>** hashTable;
    uint32_t count;
};

// src: RTTI
template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value> {
public:
    virtual ~NiTMap() { this->RemoveAll(); }

protected:
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* item);
};

class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class BGSLocation;

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};

// src: RTTI
class TESForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140152030
    virtual ~TESForm();
    // src: PC_PDB_2019 0x140152220
    virtual void ClearData();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
};

// src: RTTI (first two bases; the event sinks and interfaces that follow are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI
class TESFullName : public BaseFormComponent {
public:
    BSFixedStringCS fullName;
};

// src: RTTI
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x1401690c0
    virtual ~TESTexture();

    BSFixedStringCS textureName;
};

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    // The engine's heap operator delete, which the class declares.
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    // src: PC_PDB_2019 0x1407c1640
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 (class name)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 0x140374640
    ~BGSLargeRefData();

    uint64_t unk00;
};

// An object the worldspace owns through a pointer (deleted through its virtual destructor); the class is not
// identified yet.
class Unknown_Object {
public:
    virtual ~Unknown_Object();
};

// A heap block the worldspace owns; the member's type is not identified yet, so this stands in for it with the
// destructor the game inlines here.
struct Unknown_Block {
    ~Unknown_Block()
    {
        // The game reads the pointer once and frees that value.
        void* block = memory;
        if (block) {
            MemoryManager::Instance().Deallocate(block, false);
            memory = 0;
        }
    }

    void* memory;
};

// src: RTTI
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019
    struct OFFSET_DATA;

    // src: PC_PDB_2019 0x140490540
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 0x140490910
    virtual void ClearData();

    // src: PC_PDB_2019 0x1404956d0
    void ClearPersistentRefData();
    // src: PC_PDB_2019 0x1404948c0
    void ClearMultiBoundRefs();
    // src: PC_PDB_2019 0x140494260
    void ClearCellMap();

protected:
    // src: PC_PDB_2019 0x140498410
    void FreeOffsetData();

public:
    uint64_t unk040;
    BSTHashMap<int, TESObjectCELL*> cellMap;                                                // 048
    Unknown_Object* unk070;                                                         // 070
    BGSTerrainManager* terrainManager;                                                      // 078
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    BSTHashMap<uint32_t, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>*> unk0a0;  // 0a0
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> unk0c8;                       // 0c8
    uint64_t unk0e0;
    BSTHashMap<uint32_t, BSSimpleList<TESObjectREFR*>*> unk0e8;                             // 0e8
    Unknown_Object* unk110;                                                         // 110
    uint64_t unk118;
    BSTHashMap<uint32_t, BGSLocation*> unk120;                                              // 120
    BSTArray<uint32_t, BSTArrayHeapAllocator> unk148;                                       // 148
    NiPointer<NiRefObject> unk160;                                                          // 160
    uint64_t unk168;
    uint64_t unk170;
    NiPointer<NiRefObject> unk178;                                                          // 178
    NiPointer<NiRefObject> unk180;                                                          // 180
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    NiTMap<TESFile*, OFFSET_DATA*> offsetMap;                                              // 1e8
    Unknown_Block unk208;                                                           // 208
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    TESTexture unk238;                                                                      // 238
    TESTexture unk248;                                                                      // 248
    BGSLargeRefData largeRefData;                                                           // 258
};

// The worldspace the game is in.  src: reasoned name
extern TESWorldSpace* pLastFoundWorld;

// src: PC_PDB_2019 0x140490540
TESWorldSpace::~TESWorldSpace()
{
    AutoMemContext context(MC_UNK_68, false, 0, 0);
    ClearPersistentRefData();
    ClearMultiBoundRefs();
    delete unk110;
    unk110 = 0;
    if (terrainManager) {
        delete terrainManager;
        terrainManager = 0;
    }
    ClearData();
    ClearCellMap();
    delete unk070;
    unk070 = 0;
    if (pLastFoundWorld == this) {
        pLastFoundWorld = 0;
    }
    FreeOffsetData();
}
}   // namespace ns_TESWorldSpace_dtor

// @f4 0x140490b10
namespace ns_TESWorldSpace_CreateDuplicateForm {
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class TESObjectCELL;

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(const int& arKey, TESObjectCELL* const& arValue);

struct BSTDefaultScatterTable;

template <class Key, class T, class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    class iterator
    {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable)
            {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pCur != arRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    __forceinline void Clear()
    {
        if (pEntries)
        {
            uint32_t uiCount = uiCapacity;
            Entry* pEntry = pEntries;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(pEntry->key, pEntry->value);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
            Entry* pOld = pEntries;
            GetMemoryManager().Deallocate(pOld, false);
            uiCapacity = 0;
            pEntries = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESWorldSpace;

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void Unk_0b();
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual void Unk_0d();
    virtual void Unk_0e();
    virtual void Unk_0f();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1a();
    virtual void Unk_1b();
    virtual void Unk_1c();
    virtual void Unk_1d();
    virtual void Unk_1e();
    virtual void Unk_1f();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void SetAltered(bool abAltered);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectCELL : public TESForm
{
public:
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld);
};

class TESWorldSpace : public TESForm
{
public:
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    bool AddCell(TESObjectCELL* apCell);

    char pad20[0x40 - 0x20];
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

TESForm* TESWorldSpace::CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap)
{
    MemoryContextScope context(0x68);
    TESWorldSpace* pNewWorld = dynamic_cast<TESWorldSpace*>(TESForm::CreateDuplicateForm(abCreateEditorID, apCopyMap));
    pNewWorld->CellMap.Clear();
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::iterator it = CellMap.begin(), e = CellMap.end(); it != e; ++it)
    {
        TESObjectCELL* pCell = it.pCur ? it->value : 0;
        if (pCell)
        {
            TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pCell->CreateDuplicateForm(false, apCopyMap));
            if (pNewCell)
            {
                pNewCell->SetAltered(true);
                pNewWorld->AddCell(pNewCell);
            }
        }
    }
    if (pPersistentCell)
    {
        TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pPersistentCell->CreateDuplicateForm(false, apCopyMap));
        if (pNewCell)
        {
            pNewWorld->pPersistentCell = pNewCell;
            pNewCell->SetAltered(true);
        }
    }
    if (pNewWorld->pPersistentCell)
        pNewWorld->pPersistentCell->AssignPersistentRefsToCellsInWorld(pNewWorld);
    return pNewWorld;
}
}   // namespace ns_TESWorldSpace_CreateDuplicateForm

// @f4 0x140492870
namespace ns_TESWorldSpace_UnLoadCell {
// addr: 0x140492870
// src: reasoned; PC_PDB_2019 0x140492870 (TESWorldSpace::UnLoadCell)

struct TESForm;
struct TESFile;
struct TESObjectCELL;
struct TESDataHandler;
struct BGSSaveLoadGame;
struct BGSLargeRefData;

extern __declspec(thread) unsigned int etMemContextS_2;

struct ContextGuard
{
    unsigned int saved;
    ContextGuard(unsigned int id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    ~ContextGuard() { etMemContextS_2 = saved; }
};

struct TESWorldSpace140492870
{
    char pad0[0x258];
    char largeRefData[8];
    void TESWorldSpace_UnLoadCell(TESObjectCELL* apCell);
};

struct TESObjectCELL
{
    virtual void Destroy(unsigned int auiFlags);
    char pad8[0x14 - 8];
    unsigned int iFormID;
    char pad18[0x40 - 0x18];
    unsigned char cCellFlags;
    char pad41[0xc8 - 0x41];
    TESWorldSpace140492870* pWorldSpace;
};

void BGSLargeRefData_DemoteLargeRefsForCell(void* apLargeRefData, TESObjectCELL* apCell);
TESFile* TESForm_GetFile(TESObjectCELL* apForm, int aiIndex);
bool TESFile_GetMaster(const TESFile* apFile);
bool TESDataHandler_IsFormIDCreated(TESDataHandler* apHandler, unsigned int aiFormID);
void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame* apSaveLoad, TESObjectCELL* apForm, bool abFlag);
void TESWorldSpace_ReleaseCell(TESWorldSpace140492870* apWorld, TESObjectCELL* apCell);

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern BGSSaveLoadGame* pSaveLoadGame_2;

void TESWorldSpace140492870::TESWorldSpace_UnLoadCell(TESObjectCELL* apCell)
{
    ContextGuard guard(0x67);
    if (apCell)
    {
        TESWorldSpace140492870* pWorld = (apCell->cCellFlags & 1) ? 0 : apCell->pWorldSpace;
        if (pWorld == this)
        {
            BGSLargeRefData_DemoteLargeRefsForCell(largeRefData, apCell);
            TESFile* pFile = TESForm_GetFile(apCell, -1);
            if (!pFile || TESFile_GetMaster(pFile))
            {
                if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, apCell->iFormID))
                    BGSSaveLoadGame_UnloadForm(pSaveLoadGame_2, apCell, false);
                TESWorldSpace_ReleaseCell(this, apCell);
                apCell->Destroy(1);
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_UnLoadCell

// @f4 0x140492950
namespace ns_TESWorldSpace_GetExtCellDataFromFileByEditorID {
// src: FO3 world-cell editor-ID grid-search reference. Target file/grid layouts, coordinate floor conversion, CELL63 and heap/TLS bindings recovered from FO4.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}inline void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}
struct File{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;int chunkSize;File* TESFile_GetThreadSafeFile(unsigned);void TESFile_SetOffset(unsigned);unsigned TESFile_GetTESForm();unsigned TESFile_GetTESChunk();void TESFile_GetChunkData_char(void*);};
struct Grid{unsigned* offsets;void* field8;float minX,minY,maxX,maxY;unsigned base;};struct FileList{void* data;unsigned count;};
inline int Coordinate(float value){float integer=(float)(int)value;if(!(value-integer>=0.f))integer-=1.f;return (int)integer>>12;}
struct World{void* field0;FileList* sources;File* TESForm_GetFile(unsigned);Grid* TESWorldSpace_GetOffsetData(File*);int TESWorldSpace_GetIndexForCellCoord(File*,int,int);bool TESWorldSpace_GetExtCellDataFromFileByEditorID(const char*,int*,int*);};
bool World::TESWorldSpace_GetExtCellDataFromFileByEditorID(const char* name,int* outX,int* outY){Tag tag(0x68);unsigned count=sources?sources->count:0;for(unsigned i=0;i<count;++i){File* file=TESForm_GetFile(i)->TESFile_GetThreadSafeFile(0x4000);Grid* grid=TESWorldSpace_GetOffsetData(file);if(!grid)continue;int x=Coordinate(grid->minX);int startY=Coordinate(grid->minY);int endX=Coordinate(grid->maxX);int endY=Coordinate(grid->maxY);for(;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=TESWorldSpace_GetIndexForCellCoord(file,x,y);if(index==-1)continue;unsigned offset=grid->offsets[(unsigned)index];if(!offset)continue;file->TESFile_SetOffset(offset+grid->base);if(file->TESFile_GetTESForm()!=63)continue;if(file->TESFile_GetTESChunk()!=0x44494445)continue;int bytes=file->chunkSize+1;char* buffer=(char*)Allocate(bytes);memset(buffer,0,bytes);file->TESFile_GetChunkData_char(buffer);if(_stricmp(buffer,name)!=0){Free(buffer);continue;}*outX=x;*outY=y;Free(buffer);return true;}}}return false;}
}   // namespace ns_TESWorldSpace_GetExtCellDataFromFileByEditorID

// @f4 0x140493070
namespace ns_TESWorldSpace_GetTerrainManager {
class TESWorldSpace;

// The terrain and LOD manager of a world space.  src: PC_PDB_2019 (size 0x100)
class BGSTerrainManager
{
public:
    BGSTerrainManager(TESWorldSpace* apWorld);         // 0x1407c0ec0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    char cData[0x100];
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x78];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, pPersistentCell
    BGSTerrainManager* pTerrainManager;                 // 0x78
    char cClimateData[0x8A - 0x80];                     // 0x80 pClimate, cFlags
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x188 - 0x8C];                      // 0x8C cWorldFlags ... spPortalSharedNode
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x140493070
// The terrain manager of the top world this one takes its LOD data from; created there on request.
BGSTerrainManager* TESWorldSpace::GetTerrainManager(bool abAllowCreate)
{
    TESWorldSpace* pWorld = this;
    while (pWorld->GetParentWorld(PARENT_USE_LOD))
        pWorld = pWorld->GetParentWorld(PARENT_USE_LOD);
    if (abAllowCreate && !pWorld->pTerrainManager)
        pWorld->pTerrainManager = new BGSTerrainManager(pWorld);
    return pWorld->pTerrainManager;
}
}   // namespace ns_TESWorldSpace_GetTerrainManager

// @f4 0x1404937f0
namespace ns_TESWorldSpace_ClearSharableData {
// src: PC_PDB_2019 0x1404937f0
// Shared/TESForms/World/TESWorldSpace.cpp

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;  // 0x00
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString name;  // 0x08
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString name;  // 0x08
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
};

struct WORLD_MAP_DATA
{
    uint32_t unk00;  // 0x00
    uint32_t unk04;  // 0x04
    uint32_t unk08;  // 0x08
    uint32_t unk0c;  // 0x0c
};

class TESClimate;
class TESWaterForm;

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    void ClearSharableData();

    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t unk68;  // 0x68
    uint64_t unk70;  // 0x70
    uint64_t unk78;  // 0x78
    TESClimate* pClimate;  // 0x80
    uint64_t unk88;  // 0x88
    uint64_t unk90;  // 0x90
    uint64_t unk98;  // 0x98
    uint64_t unkA0;  // 0xA0
    uint64_t unkA8;  // 0xA8
    uint64_t unkB0;  // 0xB0
    uint64_t unkB8;  // 0xB8
    uint64_t unkC0;  // 0xC0
    uint64_t unkC8;  // 0xC8
    uint64_t unkD0;  // 0xD0
    uint64_t unkD8;  // 0xD8
    uint64_t unkE0;  // 0xE0
    uint64_t unkE8;  // 0xE8
    uint64_t unkF0;  // 0xF0
    uint64_t unkF8;  // 0xF8
    uint64_t unk100; // 0x100
    uint64_t unk108; // 0x108
    uint64_t unk110; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t unk130; // 0x130
    uint64_t unk138; // 0x138
    uint64_t unk140; // 0x140
    uint64_t unk148; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t unk160; // 0x160
    uint64_t unk168; // 0x168
    uint64_t unk170; // 0x170
    uint64_t unk178; // 0x178
    uint64_t unk180; // 0x180
    uint64_t unk188; // 0x188
    uint64_t unk190; // 0x190
    TESWaterForm* pWorldWater;  // 0x198
    TESWaterForm* pLODWater;    // 0x1A0
    float fLODWaterHeight;      // 0x1A8
    WORLD_MAP_DATA WorldMapData;  // 0x1AC
    uint32_t unk1BC;  // 0x1BC
    uint32_t unk1C0;  // 0x1C0
    uint32_t unk1C4;  // 0x1C4
    uint32_t unk1C8;  // 0x1C8
    uint32_t unk1CC;  // 0x1CC
    void* pMusicType;  // 0x1D0
    uint64_t MinimumCoords;  // 0x1D8
    uint64_t MaximumCoords;  // 0x1E0
    uint64_t unk1E8;  // 0x1E8
    uint64_t unk1F0;  // 0x1F0
    uint64_t unk1F8;  // 0x1F8
    uint64_t unk200;  // 0x200
    BSFixedString cEditorID;  // 0x208
    uint64_t unk210;  // 0x210
    float fDefaultLandHeight;   // 0x218
    float fDefaultWaterHeight;  // 0x21C
};

void TESWorldSpace::ClearSharableData()
{
    fDefaultLandHeight = -2048.0f;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0.0f;
    fDefaultWaterHeight = 0.0f;

    {
        BSMemoryContext context(0x62);
        TESTexture::name = 0;
    }

    memset(&WorldMapData, 0, sizeof(WorldMapData));
}
}   // namespace ns_TESWorldSpace_ClearSharableData

// @f4 0x140493f20
namespace ns_TESWorldSpace_AddCell {
extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class T>
    int SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a2a0
template <class Traits>
template <class T>
int BSTScatterTableKernel<Traits>::SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return 1;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                previous = current->GetValue();
                return -1;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    template <class T>
    __forceinline bool SetAtIfNotPresent(const typename Kernel::Key& key, const T& value, typename Kernel::Value& previous)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        int result;
        while (!(result = Kernel::SetAtIfNotPresent(this->entries, hash, key, value, previous)))
            Rehash();
        return result == 1;
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    template <class T>
    bool SetAtIfNotPresent(const K& key, const T& value, V& previous) { return table.SetAtIfNotPresent(key, value, previous); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESWorldSpace;

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return sCellFlags & 1; }
    bool GetPersistentCell() const;
    void GetDataXandY(int& ariCellX, int& ariCellY) const;
    void SetWorldSpace(TESWorldSpace* apWorldSpace);

    uint64_t unk20;
    uint64_t unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
};

class TESWorldSpace {
public:
    bool AddCell(TESObjectCELL* apCell);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

extern BSSpinLock CellMapLock;

// src: PC_PDB_2019 0x140493f20
bool TESWorldSpace::AddCell(TESObjectCELL* apCell)
{
    AutoMemContext context(0x68);

    if (!apCell || apCell->IsInterior())
        return false;

    if (apCell->GetPersistentCell()) {
        if (pPersistentCell)
            return false;
        pPersistentCell = apCell;
    } else {
        BSAutoLock<BSSpinLock> lock(CellMapLock);
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        int key = (static_cast<int16_t>(icellx) << 16) | static_cast<uint16_t>(icelly);
        TESObjectCELL* pprev;
        if (!CellMap.SetAtIfNotPresent(key, apCell, pprev))
            return false;
    }

    apCell->SetWorldSpace(this);
    return true;
}
}   // namespace ns_TESWorldSpace_AddCell

// @f4 0x140494260
namespace ns_TESWorldSpace_ClearCellMap {
typedef uint64_t vfunc_t(...);

class TESWorldSpace;
class TESWorldSpace {
public:
    void ClearCellMap();
};

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline bool bit_0xe(uint32_t f) { return (f >> 0xe) & 1; }

// src: PC_PDB_2019 0x140494260
void TESWorldSpace::ClearCellMap()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;
    int v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x68);
    if (!bit_0xe(*(uint32_t *)(self + 0x10))) {
        if (*(int64_t *)(self + 0x68) != 0) {
            v3 = *(int *)(self + 0x4c);
            if (v3 != 0) {
                v4 = (int64_t *)(*(int64_t *)(self + 0x68) + 0x10);
                do {
                    v3 = v3 + -1;
                    if (*v4 != 0) {
                        v2 = (uint64_t *)v4[-1];
                        if (v2 != (uint64_t *)0x0) {
                            (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
                        }
                        *v4 = 0;
                    }
                    v4 = v4 + 3;
                } while (v3 != 0);
            }
        }
        else {
            *(uint32_t *)(self + 0x4c) = 0;
        }
        *(uint32_t *)(self + 0x50) = *(uint32_t *)(self + 0x4c);
        *(uint32_t *)(self + 0x54) = *(uint32_t *)(self + 0x4c);
    }
    return;
}
}   // namespace ns_TESWorldSpace_ClearCellMap

// @f4 0x140494d50
namespace ns_TESWorldSpace_ClearPortalGraph {
class BSPortalGraph : public NiRefObject {};
class NiNode : public NiRefObject {};
class BSMultiBound : public NiRefObject {};

class BSMultiBoundNode : public NiNode
{
public:
    char pad10[0x140 - 0x10];
    BSMultiBound* pMultiBound;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedExchangeAdd(&uiRefCount, -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR
{
public:
    void FreeMultiBound();

    void DecRefCount() { handleRefObject.DecRefCount(); }

    char pad00[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    void Acquire(const NiPointer& other)
    {
        if (other.pObject) {
            pObject = other.pObject;
            pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    void Reset()
    {
        T* object = pObject;
        if (object) {
            pObject = 0;
            object->DecRefCount();
        }
    }

    T* pObject;
};

extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& map)
        {
            Entry* current = 0;
            Entry* limit = 0;
            if (map.pEntries) {
                limit = map.pEntries + map.uiCapacity;
                current = map.pEntries;
                bool done = false;
                do {
                    if (current < limit && !current->pNext)
                        ++current;
                    else
                        done = true;
                } while (!done);
            }
            pCurrent = current;
            pLimit = limit;
        }
        explicit const_iterator(Entry* end) : pCurrent(end), pLimit(end) {}
        bool operator!=(const const_iterator& other) const { return pCurrent != other.pCurrent; }


        static __forceinline void Advance(Entry*& current, Entry* limit)
        {
            do {
                ++current;
            } while (current < limit && !current->pNext);
        }

        void Get(K& key, V& value) const
        {
            if (pCurrent) {
                key = pCurrent->key;
                value.Acquire(pCurrent->value);
            }
        }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;
    char pad10[0x18];
    Entry* pEntries;
};

typedef BSTHashMap<RefHandle, NiPointer<BSMultiBoundNode> > MultiboundRefMap;

class MultiboundEntryAdvance
{
public:
    __forceinline MultiboundEntryAdvance(MultiboundRefMap::Entry*& current, MultiboundRefMap::Entry* limit)
        : pCurrent(current), pLimit(limit) {}

    __forceinline void operator()() const
    {
        MultiboundRefMap::const_iterator::Advance(pCurrent, pLimit);
    }

private:
    MultiboundRefMap::Entry*& pCurrent;
    MultiboundRefMap::Entry* pLimit;
};

class ShadowSceneNode
{
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;
    virtual void Reserved52() = 0;
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;
    virtual void Reserved55() = 0;
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;
    virtual void Reserved60() = 0;
    virtual void DetachChild(NiNode* child) = 0;

    void SetPortalGraph(BSPortalGraph* graph);

    char pad08[0x238 - 8];
    NiPointer<BSPortalGraph> spPortalGraph;
};

extern "C" ShadowSceneNode* BSShaderManager_St;

class TESWorldSpace
{
public:
    void ClearPortalGraph();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;
    MultiboundRefMap* pMultiboundRefMap;
    void* pRefMultiboundMap;
    NiPointer<NiNode> spMultiboundNode;
    NiPointer<NiNode> spPortalSharedNode;
};

// src: PC_PDB_2019 0x140494d50
void TESWorldSpace::ClearPortalGraph()
{
    if (!spPortalGraph || spPortalGraph->GetRefCount() != 1)
        return;

    ShadowSceneNode* scene = BSShaderManager_St;
    if (scene->spPortalGraph == spPortalGraph)
        scene->SetPortalGraph(0);

    spPortalGraph.Reset();
    BSShaderManager_St->DetachChild(spMultiboundNode);
    BSShaderManager_St->DetachChild(spPortalSharedNode);
    spMultiboundNode.Reset();
    spPortalSharedNode.Reset();

    if (pMultiboundRefMap) {
        auto iter = pMultiboundRefMap->begin();
        const auto limit = iter.pLimit;
        const auto end = pMultiboundRefMap->end();
        while (iter != end) {
            RefHandle href;
            NiPointer<BSMultiBoundNode> spNode;
            iter.Get(href, spNode);
            __forceinline MultiboundEntryAdvance(iter.pCurrent, limit)();

            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
            if (spref && spNode && spNode->pMultiBound->GetRefCount() == 2)
                spref->FreeMultiBound();
        }
    }
}
}   // namespace ns_TESWorldSpace_ClearPortalGraph

// @f4 0x140495050
namespace ns_TESWorldSpace_AttachMultiBoundNodes {
// src: PC_PDB_2019 0x140495050


template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap)
        {
            Entry* pEntry = 0;
            Entry* pEnd = 0;
            if (arMap.pEntries) {
                pEnd = arMap.pEntries + arMap.uiCapacity;
                pEntry = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pEntry < pEnd && !pEntry->pNext)
                        ++pEntry;
                    else
                        bDone = true;
                } while (!bDone);
            }
            pCurrent = pEntry;
            pLimit = pEnd;
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        typename V::element_type* GetValue() const
        {
            typename V::element_type* pValue = 0;
            if (pCurrent)
                pValue = pCurrent->value;
            return pValue;
        }
        static __forceinline void Advance(Entry*& arpEntry, Entry* apLimit)
        {
            do {
                ++arpEntry;
            } while (arpEntry < apLimit && !arpEntry->pNext);
        }
        const_iterator& operator++()
        {
            Advance(pCurrent, pLimit);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    typedef T element_type;
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    char pad10[0x28 - 0x10];
    NiNode* pParent;   // +0x28
};

class NiNode : public NiAVObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
};

class BSMultiBoundNode : public NiNode
{
};

class BSPortalGraph;

typedef BSTHashMap<unsigned int, NiPointer<BSMultiBoundNode> > MultiboundMap;

class TESWorldSpace
{
public:
    void AttachMultiBoundNodes();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;   // +0x160
    MultiboundMap* pMultiboundMap;            // +0x168
    void* pRefMultiboundMap;                  // +0x170
    NiPointer<NiNode> spMultiboundNode;       // +0x178
};

struct EntryAdvance
{
    __forceinline EntryAdvance(MultiboundMap::Entry*& arpEntry, MultiboundMap::Entry* apLimit) : rpEntry(arpEntry), pLimit(apLimit) {}
    __forceinline void operator()() const { MultiboundMap::const_iterator::Advance(rpEntry, pLimit); }
    MultiboundMap::Entry*& rpEntry;
    MultiboundMap::Entry* pLimit;
};


void TESWorldSpace::AttachMultiBoundNodes()
{
    if (spMultiboundNode && spPortalGraph) {
        MultiboundMap::const_iterator kIter = pMultiboundMap->begin();
        MultiboundMap::Entry* const pLimit = kIter.pLimit;
        const MultiboundMap::const_iterator kEnd = pMultiboundMap->end();
        while (kIter != kEnd) {
            NiPointer<BSMultiBoundNode> spNode;
            spNode = kIter.GetValue();
            EntryAdvance(kIter.pCurrent, pLimit)();
            if (spNode && !spNode->pParent)
                spMultiboundNode->AttachChild(spNode, true);
        }
    }
}
}   // namespace ns_TESWorldSpace_AttachMultiBoundNodes

// @f4 0x140495410
namespace ns_TESWorldSpace_RemoveFromPersistentRefData {
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
class NiPointer
{
public:
    bool operator==(const T* apObject) const { return pObject == apObject; }

    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }

    template <class U>
    __forceinline uint32_t GetItemIndex(const U& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class U>
    __forceinline void Remove(const U& arItem)
    {
        uint32_t uiIndex = GetItemIndex(arItem);
        if (uiIndex != 0xFFFFFFFF)
            RemoveFast(uiIndex, 1);
    }
};

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class T>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    static unsigned int Hash(Key aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
         Entry* pResult = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESObjectREFR;
typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> RefArray;

class TESObjectREFR
{
public:
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xd0 - 0x14];
    NiPoint3 location;
};

extern BSSpinLock TESWorldSpace_PersistentDataLock;

class TESWorldSpace
{
public:
    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arPoint);

    void RemoveFromPersistentRefData(TESObjectREFR* apRef);

    char pad0[0x98];
    BSTHashMap<unsigned int, RefArray*> FixedPersistentRefMap;
    RefArray MobilePersistentRefs;
};

void TESWorldSpace::RemoveFromPersistentRefData(TESObjectREFR* apRef)
{
    MemoryContextScope context(0x68);
    if (apRef && !apRef->IsTemporary())
    {
        BSAutoLock<BSSpinLock> locker(TESWorldSpace_PersistentDataLock);
        if (!IsFixedRef(apRef))
        {
            MobilePersistentRefs.Remove(apRef);
        }
        else
        {
            unsigned int uiKey = GetKeyForWorldCoord(apRef->location);
            BSTHashMap<unsigned int, RefArray*>::Entry* pEntry = FixedPersistentRefMap.Find(uiKey);
            RefArray* pArray;
            if (pEntry && (pArray = pEntry->value) != 0)
            {
                pArray->Remove(apRef);
                if (pArray->GetSize() == 0)
                {
                    pArray->~RefArray();
                    GetMemoryManager().Deallocate(pArray, false);
                    FixedPersistentRefMap.RemoveAt(uiKey);
                }
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_RemoveFromPersistentRefData

// @f4 0x1404956d0
namespace ns_TESWorldSpace_ClearPersistentRefData {
// src: PC_PDB_2019 0x1404956d0

extern "C" __declspec(thread) int etMemContextS_2;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~MemoryContextScope() { etMemContextS_2 = iOld; }
    int iOld;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static __forceinline void DestructItems(T* apItems, unsigned __int64 auiCount)
    {
        do {
            apItems->~T();
            ++apItems;
        } while (--auiCount);
    }

    __forceinline void clear()
    {
        if (Allocator::data) {
            if (size) {
                DestructItems(static_cast<T*>(Allocator::data), size);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<TESObjectREFR> > RefArray;

namespace BSContainer
{
    template <class K, class V>
    class HashMapDeleter {};
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

class TESWorldSpace;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESWorldSpace;

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFlag);

public:
    char pad00[0x28];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage> >, 8> > RefTable;

struct RefMap
{
    void* pPad00;
    RefTable kTable;   // +0x08
};

extern "C" BSSpinLock TESWorldSpace_PersistentDataLock;

class TESWorldSpace
{
public:
    void ClearPersistentRefData();

    char pad00[0x98];
    RefMap FixedPersistentRefMap;   // +0x98
    RefArray MobilePersistentRefs;  // +0xc8
};

void TESWorldSpace::ClearPersistentRefData()
{
    MemoryContextScope kContext(0x68);
    TESWorldSpace_PersistentDataLock.Lock();
    MobilePersistentRefs.clear();
    BSContainer::HashMapDeleter<unsigned int, RefArray*> kDeleter;
    FixedPersistentRefMap.kTable.KillTable(kDeleter, true);
    TESWorldSpace_PersistentDataLock.Unlock();
}
}   // namespace ns_TESWorldSpace_ClearPersistentRefData

// @f4 0x1404968a0
namespace ns_TESWorldSpace_GetSkyCell {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS_2;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its name is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SKY_CELL = 0x67
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS_2)
    {
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESWorldSpace;

// A cell; only what creating the sky cell touches is declared.  src: PC_PDB_2019 (size 0xF0)
class TESObjectCELL
{
public:
    TESObjectCELL();                                    // 0x1403acbd0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    void SetInterior(bool abInterior);                  // 0x1403b5540
    void CreateCellData();                              // 0x1403aff30
    void SetWorldSpace(TESWorldSpace* apWorld);         // 0x1403bb640

    char cFormHeader[0x10];                             // 0x00 TESForm: vtable, source files
    uint32_t iFormFlags;                                // 0x10 TESForm::iFormFlags
    char cCellData[0xF0 - 0x14];                        // 0x14 the rest of TESForm and the cell
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    TESObjectCELL* GetSkyCell();

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x88];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, ...
    uint8_t cFlags;                                     // 0x88
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x110 - 0x8C];                      // 0x8C cWorldFlags, FixedCenter, the ref maps
    TESObjectCELL* pSkyCell;                            // 0x110
    char cLocationData[0x188 - 0x118];                  // 0x118 LocationMap, TeleportDoorCache, portal and multibound data
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x1404968a0
// The world's sky cell: the parent's when this world uses its parent's sky, else its own, created on first use.
TESObjectCELL* TESWorldSpace::GetSkyCell()
{
    AutoMemContext kMemContext(MEM_CONTEXT_SKY_CELL);
    TESObjectCELL* pResult = pSkyCell;
    if (!pResult)
    {
        TESWorldSpace* pParent = GetParentWorld(PARENT_USE_SKY_CELL);
        if (pParent)
        {
            pResult = pParent->GetSkyCell();
        }
        else
        {
            TESObjectCELL* pCell = new TESObjectCELL();
            pCell->SetInterior(false);
            pCell->iFormFlags |= 0x2000;
            pCell->CreateCellData();
            pCell->SetWorldSpace(this);
            pSkyCell = pCell;
            pResult = pCell;
        }
    }
    return pResult;
}
}   // namespace ns_TESWorldSpace_GetSkyCell

// @f4 0x140496a30
namespace ns_TESWorldSpace_SaveAllSkyCellIDs {
class BSScrapArrayAllocator {
public:
  void Deallocate();
  void *pHeap;
  void *data;
  uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[]; // BSTArrayBase::IAllocatorFunctor vtable

extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

class TESForm {
public:
  char pad00[0x14];
  uint32_t formID;
};
class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {
public:
  char pad18[0x8a - 0x18];
  unsigned short sParentUseFlags;
  TESObjectCELL *GetSkyCell();
  static void SaveAllSkyCellIDs(class BGSSaveGameBuffer *apSaveGameBuffer);
};

struct FormArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  TESForm **begin() {
    TESForm **p = 0;
    if (base.size)
      p = static_cast<TESForm **>(allocator.data);
    return p;
  }
  TESForm **end() {
    TESForm **p;
    if (!base.size)
      p = 0;
    else
      p = static_cast<TESForm **>(allocator.data) + base.size;
    return p;
  }
};
class TESDataHandler {
public:
  char pad00[0x68];
  FormArray formArrays[0x80];
  unsigned int GetSizeOfFormList(unsigned char aeType);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;

class BGSSaveGameBuffer {
public:
  void SaveVariableSizedValue(unsigned int aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
  void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
};

struct SkyCellSaveData {
  TESWorldSpace *pWorldSpace;
  uint32_t uiSkyCellID;
  SkyCellSaveData() : pWorldSpace(0), uiSkyCellID(0) {}
};

struct SkyCellSaveArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  SkyCellSaveData *Data() const { return static_cast<SkyCellSaveData *>(allocator.data); }
  explicit SkyCellSaveArray(unsigned int auiCount) {
    allocator.pHeap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    ScrapArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    base.size = 0;
    if (BSTArrayBase_InitialReserve(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), auiCount, sizeof(SkyCellSaveData)) && auiCount) {
      SkyCellSaveData *p = Data();
      for (unsigned int i = 0; i < auiCount; ++i)
        new (&p[i]) SkyCellSaveData;
      base.size = auiCount;
    }
  }
  ~SkyCellSaveArray() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
  void Push(const SkyCellSaveData &arItem) {
    ScrapArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), allocator.capacity, sizeof(SkyCellSaveData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (&Data()[index]) SkyCellSaveData(arItem);
  }
};

// src: PC_PDB_2019 0x140496a30
void TESWorldSpace::SaveAllSkyCellIDs(BGSSaveGameBuffer *apSaveGameBuffer) {
  SkyCellSaveArray savedataA(BSTSingletonSDMBase_pinstanceS_17->GetSizeOfFormList(0x4a));
  FormArray &worlds = BSTSingletonSDMBase_pinstanceS_17->formArrays[0x4a];
  for (TESForm **pIter = worlds.begin(), **pEnd = worlds.end(); pIter != pEnd; ++pIter) {
    TESWorldSpace *pWorldSpace = static_cast<TESWorldSpace *>(*pIter);
    if (pWorldSpace) {
      TESObjectCELL *pSkyCell = pWorldSpace->GetSkyCell();
      if (pSkyCell && !(pWorldSpace->sParentUseFlags & 0x40)) {
        SkyCellSaveData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->formID;
        savedataA.Push(data);
      }
    }
  }
  unsigned int uiCount = savedataA.base.size;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned int i = 0; i < uiCount; ++i) {
    SkyCellSaveData *pData = savedataA.Data();
    apSaveGameBuffer->SaveFormID(pData[i].pWorldSpace, 0);
    apSaveGameBuffer->SaveFormID(pData[i].uiSkyCellID, 0);
  }
}
}   // namespace ns_TESWorldSpace_SaveAllSkyCellIDs

// @f4 0x140496c20
namespace ns_TESWorldSpace_LoadAllSkyCellIDs {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
    void Deallocate() throw();
};

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern bool BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(void* self, unsigned aiNewSize) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool SetSize(unsigned aiNewSize) { return BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(this, aiNewSize); }
    T* GetData() { return static_cast<T*>(pBuffer); }
    T& operator[](unsigned aiIndex) { return GetData()[aiIndex]; }
};

class TESForm {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual void Pad06();
    virtual void Pad07();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0a();
    virtual void Pad0b();
    virtual void Pad0c();
    virtual void Pad0d();
    virtual void Pad0e();
    virtual void Pad0f();
    virtual void Pad10();
    virtual void Pad11();
    virtual void Pad12();
    virtual void Pad13();
    virtual void Pad14();
    virtual void Pad15();
    virtual void Pad16();
    virtual void Pad17();
    virtual void Pad18();
    virtual void Pad19();
    virtual void Pad1a();
    virtual void Pad1b();
    virtual void Pad1c();
    virtual void Pad1d();
    virtual void Pad1e();
    virtual void Pad1f();
    virtual void Pad20();
    virtual void Pad21();
    virtual void Pad22();
    virtual void Pad23();
    virtual void Pad24();
    virtual void Pad25();
    virtual void Pad26();
    virtual void Pad27();
    virtual void Pad28();
    virtual void Pad29();
    virtual void Pad2a();
    virtual void Pad2b();
    virtual void Pad2c();
    virtual void Pad2d();
    virtual void Pad2e();
    virtual void Pad2f();
    virtual void Pad30();
    virtual void Pad31();
    virtual void Pad32();
    virtual void Pad33();
    virtual void Pad34();
    virtual void Pad35();
    virtual void Pad36();
    virtual void Pad37();
    virtual void Pad38();
    virtual void Pad39();
    virtual void Pad3a();
    virtual void Pad3b();
    virtual void Pad3c();
    virtual void Pad3d();
    virtual void Pad3e();
    virtual void Pad3f();
    virtual void Pad40();
    virtual void SetFormID(unsigned aiFormID, bool abUpdateFile);
    static TESForm* GetFormByNumericID(unsigned aiSearchID) throw();
};
class TESObjectCELL : public TESForm {
};
class BGSLoadGameBuffer {
public:
    unsigned LoadVariableSizedValue() throw();
    bool LoadFormID(unsigned& aiFormID) throw();
};
class BGSSaveLoadGame {
public:
    void ClearFormID(unsigned aiFormID) throw();
    void ClearChanges(unsigned aiFormID) throw();
};
extern BGSSaveLoadGame* pSaveLoadGame_2;

class TESWorldSpace : public TESForm {
public:
    char pad08[0x80];
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    TESObjectCELL* GetSkyCell() throw();
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer);
};

namespace {
struct WorldSkyCellSaveData {
    TESWorldSpace* pWorld;
    unsigned uiSkyCellID;
};
}

// src: PC_PDB_2019 0x140496c20
void TESWorldSpace::LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTArray<WorldSkyCellSaveData, BSScrapArrayAllocator> savedataA;
    unsigned uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    savedataA.SetSize(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        WorldSkyCellSaveData& data = savedataA[i];
        unsigned uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        data.pWorld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(uiFormID));
        apLoadGameBuffer->LoadFormID(data.uiSkyCellID);
    }
    unsigned uiSize = savedataA.size;
    for (unsigned i = 0; i < uiSize; ++i) {
        TESWorldSpace* pWorld = savedataA[i].pWorld;
        if (pWorld && !(pWorld->sParentUseFlags & 0x40))
            pWorld->GetSkyCell()->SetFormID(0, true);
    }
    for (unsigned i = 0; i < uiSize; ++i) {
        if (savedataA[i].pWorld && !(savedataA[i].pWorld->sParentUseFlags & 0x40)) {
            pSaveLoadGame_2->ClearFormID(savedataA[i].uiSkyCellID);
            pSaveLoadGame_2->ClearChanges(savedataA[i].uiSkyCellID);
            savedataA[i].pWorld->GetSkyCell()->SetFormID(savedataA[i].uiSkyCellID, true);
        }
    }
}
}   // namespace ns_TESWorldSpace_LoadAllSkyCellIDs

// @f4 0x140497150
namespace ns_TESWorldSpace_LoadLowResMaxHeightData {
extern __declspec(thread) uint32_t etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

class IOManager;
extern "C" IOManager* pIOManager_2;

class IOManager {
public:
    void Pause();
    void Resume();
    uint32_t GetThreadID() const { return threadId; }

private:
    unsigned char threadState[0x1420];
    uint32_t threadId;
};

class TESFile;

class TESForm {
public:
    TESFile* GetFile(int index);

private:
    unsigned char formState[0x20];
};

enum CHUNK_ID {
    kNoChunk = 0,
    kMaxHeightData = 0x5444484d // MHDT
};

class TESFile {
public:
    bool FindForm(TESForm* form);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);
    uint32_t GetChunkSize() const { return chunkSize; }

private:
    unsigned char fileState[0x2b8];
    uint32_t chunkSize;
};

class TESWorldSpace : public TESForm {
public:
    void LoadLowResMaxHeightData();

private:
    unsigned char worldState[0x2a8];
    void* lowResMaxHeightData;
};

// src: PC_PDB_2019 0x140497150
void TESWorldSpace::LoadLowResMaxHeightData()
{
    AutoMemContext memoryContext(0x68);
    if (!lowResMaxHeightData) {
        IOManager* ioManager = pIOManager_2;
        const unsigned long currentThreadId = GetCurrentThreadId();
        bool paused;
        if (currentThreadId != ioManager->GetThreadID()) {
            ioManager->Pause();
            paused = true;
        } else {
            paused = false;
        }

        TESFile* file = GetFile(-1);
        if (file && file->FindForm(this)) {
            for (CHUNK_ID chunk = file->GetTESChunk(); chunk != kNoChunk; chunk = file->GetTESChunk()) {
                if (chunk == kMaxHeightData) {
                    const uint32_t size = file->GetChunkSize();
                    lowResMaxHeightData = MemoryManager::GetSingleton().Allocate(size, 0, false);
                    file->GetChunkData(lowResMaxHeightData, size);
                    break;
                }
                if (!file->NextChunk())
                    break;
            }
        }

        if (paused)
            pIOManager_2->Resume();
    }
}
}   // namespace ns_TESWorldSpace_LoadLowResMaxHeightData

// @f4 0x1404976f0
namespace ns_TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  void *data;
  unsigned capacity;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray() {
    scrapHeap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  unsigned size() const { return elements.size; }
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void append(const T &value) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class TESObjectCELL {
public:
  void FindQualifyingMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, BSScrapArray<NiPoint3> &) const;
};
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromKey(unsigned) const;
  bool GetFlightMaxHeightAtPoint(const NiPoint3 &, float, float &) const;
  void FindQualifyingFlightMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, float,
      BSScrapArray<NiPoint3> &) const;
};
inline short worldCell(float coord) {
  float whole = float(int(coord));
  return short(int(coord - whole >= 0 ? whole : whole - 1.0f) >> 12);
}
// src: PC_PDB_2019 0x1404976f0
void TESWorldSpace::FindQualifyingFlightMaxHeightLocationsFromPoint(
    const NiPoint3 &arPointC, float afEntityRadiusC, float afRadiusMinC,
    float afRadiusMaxC, float afHeightMaxC,
    BSScrapArray<NiPoint3> &arLocationsA) const {
  short minX = worldCell(arPointC.x - afRadiusMaxC),
        maxX = worldCell(arPointC.x + afRadiusMaxC);
  short minY = worldCell(arPointC.y - afRadiusMaxC),
        maxY = worldCell(arPointC.y + afRadiusMaxC);
  float ceiling = afHeightMaxC - afEntityRadiusC;
  for (short x = minX; x <= maxX; ++x) {
    for (short y = minY; y <= maxY; ++y) {
      TESObjectCELL *cell =
          GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
      if (!cell)
        continue;
      BSScrapArray<NiPoint3> locationsA;
      cell->FindQualifyingMaxHeightLocationsFromPoint(
          arPointC, afRadiusMinC, afRadiusMaxC, ceiling, locationsA);
      for (unsigned i = 0; i < locationsA.size(); ++i) {
        NiPoint3 loc = locationsA[i];
        float fmaxHeight = -3.402823466e38F;
        const NiPoint3 point(loc);
        GetFlightMaxHeightAtPoint(point, afEntityRadiusC, fmaxHeight);
        if (!(fmaxHeight > ceiling)) {
          loc.z = fmaxHeight + afEntityRadiusC;
          arLocationsA.append(loc);
        }
      }
    }
  }
}
}   // namespace ns_TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint

// @f4 0x1404982b0
namespace ns_TESWorldSpace_CreateOffsetData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern __declspec(thread) uint32_t etMemContextS_2;

class TESFile;
TESFile* TESFile_GetThreadSafeParent(TESFile* file);

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    uint32_t saved;
    MemoryContextScope(uint32_t context) {
        saved = etMemContextS_2;
        etMemContextS_2 = context;
    }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
};

// TESWorldSpace::OFFSET_DATA: the cell offset table and coordinate bounds one file gives the worldspace.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
};

struct OffsetData {
    void* unk00;
    void* unk08;
    NiPoint2 minCoords;
    NiPoint2 maxCoords;
    uint32_t unk20;

    OffsetData() : unk00(0), unk08(0), minCoords(FLT_MAX, FLT_MAX), maxCoords(-FLT_MAX, -FLT_MAX), unk20(0) {}
};

struct OffsetDataMapItem {
    OffsetDataMapItem* next;
    TESFile* key;
    OffsetData* value;
};

// NiTPointerMap<TESFile*, OffsetData*>
struct OffsetDataMap {
    virtual ~OffsetDataMap();
    virtual uint32_t KeyToHashIndex(TESFile* key) const;
    virtual bool IsKeysEqual(TESFile* key1, TESFile* key2) const;

    void NiTMapBase_SetAt_TESFile_TESWorldSpace_OFFSET_DATA(TESFile* key, OffsetData* value);

    bool GetAt(TESFile* key, OffsetData*& value) const {
        uint32_t index = KeyToHashIndex(key);
        OffsetDataMapItem* item = table[index];
        while (item) {
            if (IsKeysEqual(key, item->key)) {
                value = item->value;
                return true;
            }
            item = item->next;
        }
        return false;
    }

    uint32_t hashSize;
    OffsetDataMapItem** table;
    uint32_t count;
};

// src: RTTI (TESWorldSpace vtable)
class TESWorldSpace {
public:
    OffsetData* CreateOffsetData(TESFile* file);
};

OffsetData* TESWorldSpace::CreateOffsetData(TESFile* file) {
    TESFile* root = file;
    MemoryContextScope scope(0x68);
    while (root && TESFile_GetThreadSafeParent(root))
        root = TESFile_GetThreadSafeParent(root);
    OffsetDataMap& offsetMap = *reinterpret_cast<OffsetDataMap*>(reinterpret_cast<uint8_t*>(this) + 0x1e8);
    OffsetData* result = 0;
    if (offsetMap.GetAt(root, result) && result)
        return result;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(OffsetData), 0, false);
    result = memory ? new (memory) OffsetData() : 0;
    offsetMap.NiTMapBase_SetAt_TESFile_TESWorldSpace_OFFSET_DATA(root, result);
    return result;
}
}   // namespace ns_TESWorldSpace_CreateOffsetData

// @f4 0x140498410
namespace ns_TESWorldSpace_FreeOffsetData {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS_2){etMemContextS_2=t;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Value{void* first;void* second;};struct Item{Item* next;size_t key;Value* value;};struct Map{virtual void v0();virtual unsigned Hash(size_t)const;unsigned count;Item** buckets;void* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(void*& pos,size_t& key,Value*& value)const{Item* item=(Item*)pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=Hash(item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_TESWorldSpace();};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;Map map;void TESWorldSpace_FreeOffsetData();};void Owner::TESWorldSpace_FreeOffsetData(){Tag tag(0x68);void* pos=map.First();while(pos){size_t key=0;Value* value=0;map.Next(pos,key,value);if(value){Free(value->first);Free(value->second);Free(value);}}map.NiTMapBase_RemoveAll_TESWorldSpace();}
}   // namespace ns_TESWorldSpace_FreeOffsetData

// @f4 0x14049a2a0
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_TESWorldSpace {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESWorldSpace(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* prevVal);
};

// src: PC_PDB_2019 0x14049a2a0
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* prevVal) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    *prevVal = cur->value;
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESWorldSpace(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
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
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_TESWorldSpace

// @f4 0x14049b6c0
namespace ns_CallFunctorForEachDragonMarkerInRefPtrArray_operator_call {
namespace BSContainer
{
    // Tells a for-each walk whether to go on.  src: PC_PDB_2019 (enum name); values: reasoned name
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Base of the engine's intrusively counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// A counted object that can be reached through a handle; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&refCount);
        if ((newRefCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// Base of every game object.  src: PC_PDB_2019 (class name)
class TESForm
{
public:
    virtual ~TESForm();

    // src: reasoned name
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    // src: reasoned name
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
};

class TESBoundObject;

// A placed object in the world.  src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESBoundObject* baseObject;
};

// A counted reference.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer(T* other) : object(other)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// Base object of the reference is the first dragon marker default object.  src: reasoned description
bool TESObjectREFR_IsDragonLandMarker(TESObjectREFR* ref);
// Base object of the reference is the second dragon marker default object.  src: reasoned description
bool TESObjectREFR_IsDragonCrashMarker(TESObjectREFR* ref);

// Picks the closest dragon landing zone.  src: PC_PDB_2019 (class name)
class FindClosestLandingZoneFunctor
{
public:
    // src: PC_PDB_2019
    bool operator()(TESObjectREFR* ref);
};

// Calls the functor for each enabled, not deleted dragon marker in an array of references.
// src: PC_PDB_2019 (class name)
template <class Functor>
class CallFunctorForEachDragonMarkerInRefPtrArray
{
public:
    BSContainer::ForEachResult operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs);

    Functor* functor;
};

// src: PC_PDB_2019 0x14049b6c0
template <class Functor>
BSContainer::ForEachResult CallFunctorForEachDragonMarkerInRefPtrArray<Functor>::operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (refs) {
        uint32_t count = refs->size;
        for (uint32_t i = 0; i < count; ++i) {
            TESObjectREFR* refr = (*refs)[i];
            if (refr) {
                NiPointer<TESObjectREFR> ref(refr);
                if (!ref->IsDisabled() && !ref->IsDeleted() && (TESObjectREFR_IsDragonLandMarker(ref) || TESObjectREFR_IsDragonCrashMarker(ref))) {
                    if (!(*functor)(ref)) {
                        result = BSContainer::kStop;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachDragonMarkerInRefPtrArray<FindClosestLandingZoneFunctor>;
}   // namespace ns_CallFunctorForEachDragonMarkerInRefPtrArray_operator_call

// @f4 0x14049bc10
namespace ns_FlightAvoidAreaCheckFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void UnknownVirtual08();   // pure in BGSPrimitive
    virtual void SetRadii(const NiPoint3& arRadii);
    virtual bool IsInside(const NiPoint3& arPoint) const;

    uint32_t uiUnknown08;      // meaning unknown
    NiPoint3 kRadii;           // name is a guess (set by SetRadii)
    NiAVObject* pNode;         // name is a guess
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace {
struct FlightAvoidAreaCheckFunctor
{
    const NiPoint3& point;
    float radius;
    float& maxHeight;
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arRef) const;
};

// src: PC_PDB_2019 0x14049bc10
BSContainer::ForEachResult FlightAvoidAreaCheckFunctor::operator()(const BSPointerHandle<TESObjectREFR>& arRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arRef, spref);
    if (spref)
    {
        BGSPrimitive* pPrimitive = spref->spExtraList.pPtr->GetPrimitive();
        if (pPrimitive && pPrimitive->pNode)
        {
            float height = pPrimitive->pNode->m_kWorld.m_Translate.z + pPrimitive->kRadii.z;
            if (height > maxHeight)
            {
                const NiPoint3 offset = point - pPrimitive->pNode->m_kWorld.m_Translate;
                NiPoint3 top(offset.x, offset.y, offset.z + radius);
                NiPoint3 bottom(offset.x, offset.y, offset.z - radius);
                if (pPrimitive->IsInside(top) == true || pPrimitive->IsInside(bottom) == true)
                    maxHeight = height;
            }
        }
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_FlightAvoidAreaCheckFunctor_operator_call

// @f4 0x1429cecc0
namespace ns_init_fDragonLandingZoneClearRadius {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace ns_init_fDragonLandingZoneClearRadius

// @f4 0x1429ced90
namespace ns_init_iPrefetchCellBufferSize {
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
}   // namespace ns_init_iPrefetchCellBufferSize

// @f4 0x142b6af50
namespace ns_atexit_fDragonLandingZoneClearRadius {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace ns_atexit_fDragonLandingZoneClearRadius

// @f4 0x142b6af90
namespace ns_atexit_iPrefetchCellBufferSize {
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
}   // namespace ns_atexit_iPrefetchCellBufferSize

// @f4 0x142b6b000
namespace ns_atexit_sWorldSpaceFactory {
// Destroys the global ConcreteFormFactory<TESWorldSpace, 74>: clears the factory slot of form type 74 (0x4a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWorldSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESWorldSpace (form type 74).
extern ConcreteFormFactory<TESWorldSpace, 74> sWorldSpaceFactory;

// Destroys the global factory at shutdown.
void atexit_sWorldSpaceFactory()
{
    sWorldSpaceFactory.ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWorldSpaceFactory
