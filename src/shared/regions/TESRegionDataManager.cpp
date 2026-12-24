// Functions of shared/regions/TESRegionDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028e030
namespace ns_TESRegionDataManager_ctor {
class TESRegionDataManager {
public:
    virtual void dummy() {}
    uint64_t f08;
    TESRegionDataManager() : f08(0) {}
};

TESRegionDataManager* TESRegionDataManager_ctor(TESRegionDataManager* self)
{
    self->TESRegionDataManager::TESRegionDataManager();
    return self;
}
}   // namespace ns_TESRegionDataManager_ctor

// @f4 0x14028e050
namespace ns_TESRegionDataManager_ConstructRegionData {
extern __declspec(thread) uint32_t etMemContextS_2;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;
class TESFile;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound* TESRegionDataSound_ctor_void();                         // constructor (TESRegionDataSound::TESRegionDataSound), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionDataLandscape* TESRegionDataLandscape_ctor_void();                     // constructor, returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    TESRegionDataGrass* TESRegionDataGrass_ctor_void();                         // constructor (TESRegionDataGrass::TESRegionDataGrass), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    TESRegionDataWeather* TESRegionDataWeather_ctor_void();                       // constructor, returns this

    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    TESRegionDataMap* TESRegionDataMap_ctor_void();                           // constructor (TESRegionDataMap::TESRegionDataMap), returns this

    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 2 of TESRegionDataManager; the types follow the getters in slots 4-8)
TESRegionData* TESRegionDataManager::CreateData(uint32_t type)
{
    FormTypeScope scope(0x62);
    TESRegionData* data = 0;
    switch (type) {
    case 3: {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        if (memory)
            data = static_cast<TESRegionDataWeather*>(memory)->TESRegionDataWeather_ctor_void();
        break;
    }
    case 4: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataMap*>(memory)->TESRegionDataMap_ctor_void();
        break;
    }
    case 5: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataLandscape*>(memory)->TESRegionDataLandscape_ctor_void();
        break;
    }
    case 6: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataGrass*>(memory)->TESRegionDataGrass_ctor_void();
        break;
    }
    case 7: {
        void* memory = GetMemoryManager().Allocate(0x30, 0, false);
        if (memory)
            data = static_cast<TESRegionDataSound*>(memory)->TESRegionDataSound_ctor_void();
        break;
    }
    }
    scope.Restore();
    return data;
}
}   // namespace ns_TESRegionDataManager_ConstructRegionData

// @f4 0x14028e220
namespace ns_TESRegionDataManager_IsRegionDataObjects {
// The region data as region objects data when its type is 2, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataObjects* IsRegionDataObjects(TESRegionData* data) const;
};

TESRegionDataObjects* TESRegionDataManager::IsRegionDataObjects(TESRegionData* data) const
{
    if (data && data->unknown018() == 2)
        return static_cast<TESRegionDataObjects*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataObjects

// @f4 0x14028e260
namespace ns_TESRegionDataManager_IsRegionDataWeather {
// The region data as region weather data when its type is 3, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataWeather)
class TESRegionDataWeather : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataWeather* IsRegionDataWeather(TESRegionData* data) const;
};

TESRegionDataWeather* TESRegionDataManager::IsRegionDataWeather(TESRegionData* data) const
{
    if (data && data->unknown018() == 3)
        return static_cast<TESRegionDataWeather*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataWeather

// @f4 0x14028e2a0
namespace ns_TESRegionDataManager_IsRegionDataMap {
// The region data as region map data when its type is 4, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataMap)
class TESRegionDataMap : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataMap* IsRegionDataMap(TESRegionData* data) const;
};

TESRegionDataMap* TESRegionDataManager::IsRegionDataMap(TESRegionData* data) const
{
    if (data && data->unknown018() == 4)
        return static_cast<TESRegionDataMap*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataMap

// @f4 0x14028e2e0
namespace ns_TESRegionDataManager_IsRegionDataLandscape {
// The region data as region landscape data when its type is 5, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataLandscape* IsRegionDataLandscape(TESRegionData* data) const;
};

TESRegionDataLandscape* TESRegionDataManager::IsRegionDataLandscape(TESRegionData* data) const
{
    if (data && data->unknown018() == 5)
        return static_cast<TESRegionDataLandscape*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataLandscape

// @f4 0x14028e320
namespace ns_TESRegionDataManager_IsRegionDataGrass {
// The region data as region grass data when its type is 6, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataGrass)
class TESRegionDataGrass : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataGrass* IsRegionDataGrass(TESRegionData* data) const;
};

TESRegionDataGrass* TESRegionDataManager::IsRegionDataGrass(TESRegionData* data) const
{
    if (data && data->unknown018() == 6)
        return static_cast<TESRegionDataGrass*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataGrass

// @f4 0x14028e360
namespace ns_TESRegionDataManager_IsRegionDataSound {
// The region data as region sound data when its type is 7, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataSound)
class TESRegionDataSound : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataSound* IsRegionDataSound(TESRegionData* data) const;
};

TESRegionDataSound* TESRegionDataManager::IsRegionDataSound(TESRegionData* data) const
{
    if (data && data->unknown018() == 7)
        return static_cast<TESRegionDataSound*>(data);
    return 0;
}
}   // namespace ns_TESRegionDataManager_IsRegionDataSound

// @f4 0x14028e3a0
namespace ns_TESRegionDataManager_LoadRegionData {
enum ChunkID
{
    CHUNK_RDAT = 0x54414452,
    CHUNK_RDWT = 0x54574452,
    CHUNK_RDMP = 0x504D4452,
    CHUNK_RDGS = 0x53474452,
    CHUNK_RDLN = 0x4E4C4452,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_RDSD = 0x44534452,
    CHUNK_RDMD = 0x444D4452,
    CHUNK_RDSA = 0x41534452,
    CHUNK_RDMO = 0x4F4D4452,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool GetChunkData(void* buffer, uint32_t size);              // reads the current chunk
};

extern __declspec(thread) uint32_t etMemContextS_2;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

// stand-in: BSSimpleList<TESRegionData*>
class TESRegionDataList
{
public:
    struct Node
    {
        Node(TESRegionData* item) : m_item(item), m_next(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
        void operator delete(void* memory);

        TESRegionData* m_item;
        Node* m_next;
    };

    __forceinline void PushFront(TESRegionData* const& item)
    {
        if (!item)
            return;
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;            // 00
};

class TESRegion
{
public:
    uint8_t pad00[0x20];
    TESRegionDataList* m_dataList;    // 20
};

extern TESRegionData* pRegData;                              // the region data being loaded

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 9 of TESRegionDataManager)
bool TESRegionDataManager::LoadData(TESFile* file, TESRegion* region)
{
    FormTypeScope scope(0x62);
    if (!file || !region) {
        scope.Restore();
        return false;
    }
    m_region = region;
    switch (file->TESFile_GetTESChunk()) {
    case CHUNK_RDAT: {
        RegionDataHeader header = {};
        file->GetChunkData(&header, sizeof(header));
        pRegData = CreateData(header.m_type);
        if (pRegData) {
            pRegData->LoadHeader(&header);
            region->m_dataList->PushFront(pRegData);
        }
        break;
    }
    case CHUNK_RDWT: {
        TESRegionDataWeather* weather = GetWeatherData(pRegData);
        if (weather)
            weather->Load(file, region);
        break;
    }
    case CHUNK_RDMP: {
        TESRegionDataMap* map = GetMapData(pRegData);
        if (map)
            map->TESRegionDataMap_LoadRegionDataMap(file);
        break;
    }
    case CHUNK_RDGS: {
        TESRegionDataGrass* grass = GetGrassData(pRegData);
        if (grass)
            grass->Load(file);
        break;
    }
    case CHUNK_RDLN:
    case CHUNK_ICON: {
        TESRegionDataLandscape* landscape = GetLandscapeData(pRegData);
        if (landscape)
            landscape->Load(file);
        break;
    }
    case CHUNK_RDSD:
    case CHUNK_RDMD:
    case CHUNK_RDSA:
    case CHUNK_RDMO: {
        TESRegionDataSound* sound = GetSoundData(pRegData);
        if (sound)
            sound->Load(file);
        break;
    }
    }
    scope.Restore();
    return true;
}
}   // namespace ns_TESRegionDataManager_LoadRegionData

// @f4 0x14028e5f0
namespace ns_TESRegionDataManager_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionDataManager_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionDataManager_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionDataManager_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESRegionDataManager_scalar_deleting_dtor

// @f4 0x14028e640
namespace ns_TESRegionDataManager_GetLastLoadedRegion {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESRegionDataManager_GetLastLoadedRegion(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_TESRegionDataManager_GetLastLoadedRegion
