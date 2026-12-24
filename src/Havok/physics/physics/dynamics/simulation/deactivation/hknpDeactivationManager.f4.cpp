// Functions of Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141754ff0
namespace ns_hknpDeactivationManager_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clearAndDeallocate() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkPodArray() {
        clearAndDeallocate();
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }
};

class hknpWorld;

class hknpDeactivatedIsland {
public:
    ~hknpDeactivatedIsland();
    uint8_t m_data[0x60];

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hknpDeactivatedIsland)));
    }
};

struct hknpDeactivationState {
    uint8_t m_data[0x10];
};

struct hknpCollisionCacheRange {
    uint8_t m_data[0x10];
};

// src: PC_PDB_2019 0x141754ff0
class hknpDeactivationManager {
public:
    ~hknpDeactivationManager();

    hknpWorld* m_world;
    hkPodArray<hknpDeactivationState> m_deactivationStates;
    hkPodArray<hknpDeactivatedIsland*> m_deactivatedIslands;
    hkPodArray<uint16_t> m_freeIslandIds;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_bodyLinks;
    hkPodArray<uint32_t> m_bodiesMarkedForDeactivation;
    hkPodArray<uint16_t> m_islandsMarkedForActivation;
    hkPodArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
    hkPodArray<uint16_t> m_inactiveIslands;
    int32_t m_totalGarbage;
    int32_t m_garbageIterator;
    int32_t m_garbageIteratorEnd;
    int32_t m_largeIslandSize;
    hkPodArray<uint32_t> m_newActivatedBodyIds;
    hkPodArray<uint64_t> m_activatedBodyPairsWithoutCache;
    hkPodArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;
};

// src: PC_PDB_2019 0x141754ff0
hknpDeactivationManager::~hknpDeactivationManager() {
    for (int i = 0; i < m_deactivatedIslands.m_size; ++i) {
        delete m_deactivatedIslands.m_data[i];
    }
    m_deactivatedIslands.clearAndDeallocate();
}
}   // namespace ns_hknpDeactivationManager_dtor

// @f4 0x14175a0d0
namespace ns_hknpWorld_accessMotion {
struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    unsigned char m_data[128];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    unsigned char m_pad10_d8[0xd8 - 0x10];
    hknpMotionManager m_motionManager;
    unsigned char m_padE8_690[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x14175a0d0
hknpMotion& hknpWorld::accessMotion(hknpMotionId motionId)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace ns_hknpWorld_accessMotion
