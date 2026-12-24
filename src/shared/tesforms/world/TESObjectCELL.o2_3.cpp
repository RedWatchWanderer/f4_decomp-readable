// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <string.h>

// @f4 0x1403c5080
namespace ns_TESObjectCELL_InitStatics {
// src: PC_PDB_2019 0x1403c5080
// Shared/TESForms/World/TESObjectCELL.cpp

class bhkWorld
{
public:
    virtual void Unused(); // vtable slot 0

    long m_refCount; // +0x08

    void IncRef() { _InterlockedIncrement(&m_refCount); }
};

class MemoryContext
{
public:
    explicit MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~MemoryContext() { etMemContextS_2 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

extern "C"
{
    void CELLJobs_Init(); // CELLJobs::Init
    void BGSCombinedCellGeometryDB_InitSDM(); // BGSCombinedCellGeometryDB::InitSDM
    void TESObjectCELL_InitQueuedAttachSystem(); // TESObjectCELL::InitQueuedAttachSystem
    bhkWorld* TESObjectCELL_CreateWorld(NiPoint3* apCenter, void* apCell); // CreateWorld
    void SettingHandlerMap_SettingUpdated(void* apSetting);                       // SettingUpdated
    void* MemoryManager_Allocate(void* apManager, uint64_t aSize, unsigned int aAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern float NiPoint3_ZERO_2;
    extern float NiPoint3_ZERO_y;
    extern float NiPoint3_ZERO_z;
    extern unsigned int TESObjectCELL_iNodeCullFlags;
    extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    extern void* pExteriorCellSingleton;
    extern float real_45000000;
    extern char TESObjectCELL_fSeenDataUpdateRadius[]; // TESObjectCELL::fSeenDataUpdateRadius
}

inline void* AllocateMemory(uint64_t aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, aSize, 0, false);
}

class TESObjectCELL
{
private:
    static void InitStatics();
};

void TESObjectCELL::InitStatics()
{
    MemoryContext context(0x67);

    CELLJobs_Init();
    BGSCombinedCellGeometryDB_InitSDM();
    TESObjectCELL_InitQueuedAttachSystem();

    NiPoint3 center;
    center.x = NiPoint3_ZERO_2;
    center.y = NiPoint3_ZERO_y;
    center.z = NiPoint3_ZERO_z;
    TESObjectCELL_iNodeCullFlags = 0;

    void* pMemory = AllocateMemory(8);
    if (pMemory)
    {
        bhkWorld* pWorld = (bhkWorld*)TESObjectCELL_CreateWorld(&center, 0);
        BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = pMemory;
        *(bhkWorld**)pMemory = pWorld;
        if (pWorld)
            pWorld->IncRef();
        pExteriorCellSingleton = pMemory;
    }
    else
    {
        pExteriorCellSingleton = 0;
    }

    if (*(float*)(TESObjectCELL_fSeenDataUpdateRadius + 8) > real_45000000)
    {
        *(unsigned int*)(TESObjectCELL_fSeenDataUpdateRadius + 8) = 0x45000000;
        SettingHandlerMap_SettingUpdated(TESObjectCELL_fSeenDataUpdateRadius);
    }
}
}   // namespace ns_TESObjectCELL_InitStatics

// @f4 0x1403c51b0
namespace ns_TESObjectCELL_KillStatics {
// addr: 0x1403c51b0
// src: reasoned; PC_PDB_2019 0x1403c51b0 (TESObjectCELL::KillStatics)

class bhkWorld;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct WorldHolder;
extern WorldHolder* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

struct MemoryManager;
void MemoryManager_Deallocate(MemoryManager* apManager, void* apMem, bool abAligned);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct StaticsHolder {
    NiRefObject* m_pObject;
    ~StaticsHolder()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = 0;
    }
    void operator delete(void* apMem)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((MemoryManager*)&MemoryManager_Instance_cbuffer, apMem, false);
    }
};

struct WorldHolder {
    bhkWorld* pWorld;
};

extern __declspec(thread) unsigned int etMemContextS_2;
extern StaticsHolder* pExteriorCellSingleton;

void FOIslandActivationListener_RemoveFromWorld(bhkWorld* apWorld);
void BGSCombinedCellGeometryDB_KillSDM();

struct ContextGuard {
    unsigned int saved;
    ContextGuard(unsigned int id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    void Leave() { etMemContextS_2 = saved; }
};

struct Unit {
    static void TESObjectCELL_KillStatics();
};

void Unit::TESObjectCELL_KillStatics()
{
    ContextGuard guard(0x67);
    FOIslandActivationListener_RemoveFromWorld(BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld);
    BGSCombinedCellGeometryDB_KillSDM();
    delete pExteriorCellSingleton;
    guard.Leave();
    pExteriorCellSingleton = 0;
}
}   // namespace ns_TESObjectCELL_KillStatics

// @f4 0x1403c57e0
namespace ns_TESObjectCELL_DetachHavok_NiPointer_TESObjectREFR {
extern "C" void* ExtraDataList_GetPrimitive(void* self);

struct Cls {
    uint8_t unk00[0x40];
    uint8_t flags40;
};

struct Cls_arg {
    void* vtable;
};

extern "C" void TESObjectCELL_DetachHavok_NiPointer_TESObjectREFR(Cls* self, Cls_arg* arg)
{
    if (self->flags40 & 1) {
        void* vtable = arg->vtable;
        void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x100);
        void* r = ExtraDataList_GetPrimitive(p);
        if (r == nullptr) {
            return;
        }
        void* vtable2 = arg->vtable;
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable2) + 0xe0);
        if (q == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(q) + 0x1a) != 0x1b) {
            return;
        }
    }
    void* vtable3 = arg->vtable;
    void** fn = *reinterpret_cast<void***>(vtable3);
    reinterpret_cast<void(*)(void*, int)>(fn[0x420 / 8])(vtable3, 0);
}
}   // namespace ns_TESObjectCELL_DetachHavok_NiPointer_TESObjectREFR

// @f4 0x1403c5840
namespace ns_TESObjectCELL_ProcessAddonNodesForRefs {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual NiNode* IsNode();
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct ObjectRefLoadedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t bit0 : 1;
    bool hasAddonNodes : 1;
};

class TESObjectREFR
{
public:
    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual NiAVObject* Get3D(); // +0x460

    static bool AddMasterParticleAddonNodes(NiNode* node, bool flag);
    static bool RemoveMasterParticleAddonNodes(NiNode* node);

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    BSHandleRefObject refHandle; // +0x20
    uint64_t ref30;
    uint64_t ref38;
    uint64_t ref40;
    uint64_t ref48;
    uint64_t ref50;
    uint64_t ref58;
    uint64_t ref60;
    uint64_t ref68;
    uint64_t ref70;
    uint64_t ref78;
    uint64_t ref80;
    uint64_t ref88;
    uint64_t ref90;
    uint64_t ref98;
    uint64_t refA0;
    uint64_t refA8;
    uint64_t refB0;
    uint64_t refB8;
    uint64_t refC0;
    uint64_t refC8;
    uint64_t refD0;
    uint64_t refD8;
    uint64_t refE0;
    uint64_t refE8;
    ObjectRefLoadedData* loadedData; // +0xF0
};

struct RefArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    TESObjectREFR* operator[](int32_t index) const
    {
        return static_cast<TESObjectREFR**>(allocator.data)[index];
    }
};

class TESObjectCELL
{
    uint64_t form00;
    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    uint64_t fullName20;
    uint64_t fullName28;
    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;     // 0x38
    uint16_t sCellFlags;          // 0x40
    uint16_t sCellGameFlags;      // 0x42
    uint8_t cCellState;           // 0x44
    bool bAutoWaterLoaded;        // 0x45
    bool bCellDetached;           // 0x46
    void* spExtraList;            // 0x48
    void* pCellData;              // 0x50
    void* pCellLand;              // 0x58
    float fWaterHeight;           // 0x60
    void* pNavMeshes;             // 0x68
    RefArray ReferencesA;         // 0x70
    void* spAutoWater;            // 0x88
    uint64_t waterSet90;
    uint64_t waterSet98;
    uint64_t waterSetA0;
    uint64_t waterSetA8;
    uint64_t waterSetB0;
    uint64_t waterSetB8;
    BSSpinLock kSpinLock;         // 0xC0

    void CellRefLockEnter();
    void ProcessAddonNodesForRefs(bool abAttach);
};

// src: PC_PDB_2019 0x1403c5840
void TESObjectCELL::ProcessAddonNodesForRefs(bool abAttach)
{
    CellRefLockEnter();
    if (abAttach)
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::AddMasterParticleAddonNodes(ref->Get3D()->IsNode(), false);
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    else
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::RemoveMasterParticleAddonNodes(ref->Get3D()->IsNode());
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_ProcessAddonNodesForRefs

// @f4 0x1403c5a20
namespace ns_LOADED_CELL_DATA_ctor {
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <const uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the four maps (0xDEADBEEF).  src: PC_PDB_2019 (deadbeef)
extern const uint32_t BSTScatterTableKernel_deadbeef_92;
extern const uint32_t BSTScatterTableKernel_deadbeef_93;
extern const uint32_t BSTScatterTableKernel_deadbeef_94;
extern const uint32_t BSTScatterTableKernel_deadbeef_95;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A list of handles.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class BSSimpleList {
public:
    BSSimpleList() : kItem(0), pNext(0) {}
    T kItem;
    BSSimpleList* pNext;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
// A resource handle.  src: PC_PDB_2019 (class name RHandleType); layout src: reasoned
class CombinedGeometryHandle {
public:
    CombinedGeometryHandle() : pEntry(0) {}
    void* pEntry;
};
// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
class NiNode;
class QueuedFile;
class BSPortalGraph;
class BGSEncounterZone;

// What a loaded cell keeps while it is loaded.  src: PC_PDB_2019 (struct, field names and types); the map and
// array element types are left out (src: reasoned)
struct LOADED_CELL_DATA {
    // src: PC_PDB_2019 (bound name)
    LOADED_CELL_DATA();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_92> EmittanceSourceRefMap;     // +00
    BSTHashMap<&BSTScatterTableKernel_deadbeef_93> EmittanceLightRefMap;      // +30
    BSTHashMap<&BSTScatterTableKernel_deadbeef_94> MultiboundRefMap;          // +60
    BSTHashMap<&BSTScatterTableKernel_deadbeef_95> RefMultiboundMap;          // +90
    BSTArray<NiPointer<NiNode> > PreCombinedA;            // +C0
    BSTArray<NiPointer<NiNode> > AttachedTransitionCellA; // +D8
    BSTArray<void*> AnimatedRefA;                         // +F0
    BSTArray<uint32_t> FlickeringLightA;                  // +108
    BSTArray<uint32_t> MovingRefs;                        // +120
    BSTArray<uint32_t> DecalRefsA;                        // +138
    BSTArray<uint32_t> SkyActorsA;                        // +150
    BSTArray<uint32_t> FlightAvoidAreasA;                 // +168
    BSReadWriteLock kWaterLock;                           // +180
    CombinedGeometryHandle hCombinedGeometry;             // +188
    NiPointer<QueuedFile> spCombinedGeometryTask;         // +190
    BSSimpleList<uint32_t> ActivatingRefs;                // +198
    BSSimpleList<uint32_t> WaterRefs;                     // +1A8
    NiPointer<BSPortalGraph> spPortalGraph;               // +1B8
    NiPointer<NiNode> spCell3D;                           // +1C0
    NiPointer<NiNode> spLightMarkerNode;                  // +1C8
    NiPointer<NiNode> spSoundMarkerNode;                  // +1D0
    NiPointer<NiNode> spMultiBoundNode;                   // +1D8
    NiPointer<NiNode> spCombinedObjects;                  // +1E0
    NiPointer<NiNode> spCombinedStaticCollision;          // +1E8
    BGSEncounterZone* pEncounterZone;                     // +1F0
    unsigned __int64 uiVisibleDistantFadeInTime;          // +1F8
    int iCriticalQueuedRefCount;                          // +200
    int iQueuedRefCount;                                  // +204
    int iQueuedDistantRefCount;                           // +208
    unsigned int RefsAttachedDelay;                       // +20C
    BSTAtomicValue<unsigned int> CombinedObjectsAttached; // +210
    bool bDecalsQueued;                                   // +214
    bool bRefsFullyLoaded;                                // +215
    bool bCombinedObjectsRegistered;                      // +216
    bool bGrassIsShown;                                   // +217
};

// Starts empty: no references, nothing loaded, grass shown.  src: PC_PDB_2019 0x1403c5a20
LOADED_CELL_DATA::LOADED_CELL_DATA() : pEncounterZone(0), uiVisibleDistantFadeInTime(0xffffffffffffffff),
    iCriticalQueuedRefCount(0), iQueuedRefCount(0), iQueuedDistantRefCount(0), bDecalsQueued(false),
    bRefsFullyLoaded(false), bCombinedObjectsRegistered(false), bGrassIsShown(true)
{
}
}   // namespace ns_LOADED_CELL_DATA_ctor

// @f4 0x1403c5cd0
namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectCELL {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1403c5cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectCELL

// @f4 0x1403df000
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL

// @f4 0x1403df030
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2

// @f4 0x1403df060
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df0a0
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundaryC00(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0xc00) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end

// @f4 0x1403df0e0
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df120
namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df160
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df1a0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end {
struct Result
{
    char* ptr;
    uint64_t extra;
};

struct Source
{
    char pad00[0x18];
    char* base;                 // 0x18
    char pad20[0x28 - 0x20];
    char* fallback;             // 0x28

    Result* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end(Result* out);
};

Result* Source::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end(Result* out)
{
    char* result = fallback;
    if (base)
    {
        char** slot = (char**)(base + 0x100);
        if (result >= (char*)slot)
        {
            if (*slot)
                result = *slot;
        }
    }
    out->ptr = result;
    out->extra = 0;
    return out;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df1e0
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df220
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df260
namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getInt {
struct Self {
    unsigned int value;
};

// src: reasoned — low two bits of the field at offset 0
unsigned int hkPtrAndInt_hkSlot_unsigned_int_3_getInt(Self* self)
{
    return self->value & 3;
}
}   // namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getInt

// @f4 0x1403df270
namespace ns_NiPointer_BSLeafAnimNode_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSLeafAnimNode_getPtr(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSLeafAnimNode_getPtr

// @f4 0x1403df280
namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getPtr {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFC(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffc;
}
}   // namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getPtr

// @f4 0x1403df290
namespace ns_hknpRayCastQueryResult_getShapeCollisionFilterInfo {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int hknpRayCastQueryResult_getShapeCollisionFilterInfo(Owner* p) { return p->value; }
}   // namespace ns_hknpRayCastQueryResult_getShapeCollisionFilterInfo

// @f4 0x1403df2a0
namespace ns_hkSignal2_MemberSlot_matchMethod_TESObjectCELL {
struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_TESObjectCELL(hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self* self, hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_TESObjectCELL

// @f4 0x1403df2e0
namespace ns_hknpShapeQueryInterface_queryPoint_TESObjectCELL {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?queryPoint@hknpShapeQueryInterface@@SAXPEAUhknpCollisionQueryContext@@AEBUhknpPointQuery@@AEBVhknpShape@@AEBVhkTransformf@@PEAVhknpCollisionQueryCollector@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/TESForms/World/TESObjectCELL.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBlockStream;
template<class T0> class hkRelArray;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeQueryInterface;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverInfo;
class hknpTriangleShape;
class hknpShapeQueryInterface
{
public:
	static void queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector);
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hknpShapeType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpPointQuery : public hknpCollisionQuery
{
	hkVector4f m_point;
	hkPadSpu<float> m_maxDistance;
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;
struct hknpShapeQueryInfo
{
    __m128i m_a;
    unsigned __int64 m_b;
    int m_c;
    int m_d;
    const hkTransformf* m_shapeToWorld;
    unsigned __int64 m_e;
    float m_f;
    int m_g;
    int m_h;
    int m_pad;
    hkVector4f m_i;
    hkVector4f m_j;
    hknpShapeQueryInfo()
    {
        m_a = _mm_setzero_si128();
        m_d = 0;
        m_b = 0;
        m_i = xmm_3f8000003f8000003f8000003f800000;
        m_j.setZero();
        m_f = 0.0f;
        m_e = 0;
        m_g = 0;
        m_h = 0;
    }
};
struct hkTimerEntry
{
    const char* m_label;
    unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
    unsigned __int64 m_start;
    hkTimerEntry* m_cursor;
    unsigned __int64 m_pad;
    hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
void hknpShapeQueryInterface::queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector)
{
    hkMonitorStreamHolder* stream = (hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
    hkTimerRecord(stream, "TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    targetShapeFilterData.m_materialId = hknpMaterialId::invalid();
    targetShapeFilterData.m_collisionFilterInfo = 0;
    targetShapeFilterData.m_userData = 0;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_c = -1;
    targetShapeInfo.m_shapeToWorld = &targetShapeTransform;
    targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    hkTimerRecord(stream, string_92);
}
}   // namespace ns_hknpShapeQueryInterface_queryPoint_TESObjectCELL
