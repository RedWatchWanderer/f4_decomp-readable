// Functions of Havok/common/serialize/data/util/hkDataWorldCloner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14193f040
namespace ns_hkMap_tryInsert_hkDataWorldCloner {
// src: PC_PDB_2019 0x14193f040

class hkMemoryAllocator;

extern "C" {
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
}

struct hkResult {
    int m_enum;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class OPS>
class hkMapBase {
public:
    unsigned int tryInsert(hkMemoryAllocator& allocator, K key, V value, hkResult& result);
};

template <class K, class V, class OPS, class ALLOC>
class hkMap : public hkMapBase<K, V, OPS> {
public:
    unsigned int tryInsert(K key, V value, hkResult& result);
};

unsigned int hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::tryInsert(
    hkDataObject_Handle key, int value, hkResult& result)
{
    hkDataObject_Handle copy = key;
    return hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::tryInsert(
        hkContainerHeapAllocator_s_alloc, copy, value, result);
}
}   // namespace ns_hkMap_tryInsert_hkDataWorldCloner

// @f4 0x14193f070
namespace ns_hkMapBase_tryInsert_hkMemoryAllocator_hkDataObject_Handle_int_hkResult {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x14193f070
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, int>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val, hkResult& res);
}   // namespace ns_hkMapBase_tryInsert_hkMemoryAllocator_hkDataObject_Handle_int_hkResult
