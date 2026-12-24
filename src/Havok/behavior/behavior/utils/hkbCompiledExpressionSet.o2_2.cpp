// Functions of Havok/behavior/behavior/utils/hkbCompiledExpressionSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141a64ea0
namespace ns_hkbCompiledExpressionSet_getVariables {
// src: PC_PDB_2019 0x141a64ea0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class K> struct hkMapOperations;

template <class K, class V, class OPS> class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A> class hkPointerMap
{
public:
    void insert(K key, V val) { m_map.insert(A::get(), (unsigned __int64)key, (unsigned __int64)val); }
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};


class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        float m_data;
        signed char m_type;
    };
    void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const;
    char pad[0x10];
    Token* m_rpn;    // 0x10
    int m_rpnSize;   // 0x18
};

void hkbCompiledExpressionSet::getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const
{
    const int numTokens = m_rpnSize;
    for (int i = 0; i < numTokens; i++)
    {
        if (m_rpn[i].m_type == 3)
            variables.insert((int)m_rpn[i].m_data, true);
    }
}
}   // namespace ns_hkbCompiledExpressionSet_getVariables
