// Functions of Havok/physics/physics/dynamics/motion/hknpMotionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14175ebb0
namespace ns_hknpMotionManager_dtor {
// Destroying the physics motion manager: free the motion buffer unless the user owns it, then the motion grid and
// motion arrays release themselves.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hknpBodyManager;

struct hknpMotionId
{
    hkUint32 m_value;
};

struct hknpMotion
{
    hkUint8 m_data[128];
};

class hknpMotionManager
{
public:
    struct CellData
    {
        hkArray<hknpMotionId, ContainerHeap> m_solverIdToMotionId;
    };

    ~hknpMotionManager();

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, ContainerHeap> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, ContainerHeap> m_activeMotionGrid;
    hkBool m_isLocked;
};

// src: PC_PDB_2019 0x14175ebb0
hknpMotionManager::~hknpMotionManager()
{
    if (!m_motionBufferIsUserOwned)
    {
        hkMemoryRouter::alignedFree(static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap(), m_motions.begin());
    }
}
}   // namespace ns_hknpMotionManager_dtor
