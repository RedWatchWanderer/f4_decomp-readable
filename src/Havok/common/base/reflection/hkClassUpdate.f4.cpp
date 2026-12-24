// Functions of Havok/common/base/reflection/hkClassUpdate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1419437b0
namespace ns_hkClass_updateMetadataInplace_hkClassUpdate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    hkPointerMap() { m_elem = 0; m_numElems = 0; m_hashMod = -1; }
    ~hkPointerMap() { clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }
};

class hkClass
{
public:
    static void updateMetadataInplace(hkClass** c, int sourceVersion);
    static void updateMetadataInplace(hkClass* c, hkPointerMap<const hkClass*, int, hkContainerHeapAllocator>& updated, int sourceVersion);
};

// src: PC_PDB_2019 0x1419437b0
void hkClass::updateMetadataInplace(hkClass** c, int sourceVersion)
{
    hkPointerMap<const hkClass*, int, hkContainerHeapAllocator> updated;
    for (int i = 0; c[i] != 0; ++i)
        updateMetadataInplace(c[i], updated, sourceVersion);
}
}   // namespace ns_hkClass_updateMetadataInplace_hkClassUpdate
