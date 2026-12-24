// Functions of Havok/common/base/algorithm/unionfind/hkUnionFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1418e3870
namespace ns_hkUnionFind_ctor {
// src: PC_PDB_2019 0x1418e3870

template <class T>
class hkFixedArray
{
public:
	T*  m_data;  // 00
	int m_size;  // 08
};

template <class T>
class hkDebugOnlyMember
{
public:
	hkDebugOnlyMember(const T& a_value) : m_value(a_value) {}

	T m_value;
};

class hkUnionFind
{
public:
	hkUnionFind(hkFixedArray<int>& parents, int numnode);
	void clear();

	hkFixedArray<int>& m_parents;                    // 00
	int m_numNodes;                                  // 08
	unsigned int m_isCollapsed;                      // 0C
	int m_numRoots;                                  // 10
	hkDebugOnlyMember<unsigned int> m_isAddingEdges; // 14
};

hkUnionFind::hkUnionFind(hkFixedArray<int>& parents, int numnode)
	: m_parents(parents)
	, m_isAddingEdges(0)
{
	m_numNodes = numnode;
	clear();
}
}   // namespace ns_hkUnionFind_ctor

// @f4 0x1418e38a0
namespace ns_hkUnionFind_clear {
struct ItemList
{
    int* items;
};

struct IndexSet
{
    ItemList* list;
    int count;
    int flag;
    int lastValue;
};

void hkUnionFind_clear(IndexSet* set)
{
    int index = 0;
    if (set->count > 0) {
        do {
            set->list->items[index] = -1;
            ++index;
        } while (index < set->count);
    }
    set->flag = 1;
    set->lastValue = -1;
}
}   // namespace ns_hkUnionFind_clear

// @f4 0x1418e38f0
namespace ns_hkUnionFind_addEdge {
typedef struct {
    int* m_data;
    int& operator[](int i) { return m_data[i]; }
} hkFixedArrayInt;

typedef struct {
public:
    hkFixedArrayInt& m_parents;
    int m_numNodes;
    int m_isCollapsed;
    int m_numRoots;
    int m_isAddingEdges;

    __forceinline int findRootOfNode(int i) {
        int root = i;
        while (m_parents[root] >= 0) root = m_parents[root];
        while (m_parents[i] >= 0) { int next = m_parents[i]; m_parents[i] = root; i = next; }
        return i;
    }
    __forceinline void unionRoots(int r1, int r2) {
        int v1 = m_parents[r1];
        if (r1 < r2) { m_parents[r1] += m_parents[r2]; m_parents[r2] = r1; }
        else { m_parents[r2] += v1; m_parents[r1] = r2; }
    }
    void addEdge(int i1, int i2);
} hkUnionFind;

// src: PC_PDB_2019 0x1418e38f0
void hkUnionFind::addEdge(int i1, int i2) {
    int r1 = findRootOfNode(i1);
    int r2 = findRootOfNode(i2);
    if (r1 != r2) unionRoots(r1, r2);
}
}   // namespace ns_hkUnionFind_addEdge

// @f4 0x1418e39e0
namespace ns_hkUnionFind_assignGroups {
// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }
		__forceinline const T& operator[] (int i) const { return m_data[i]; }

	protected:
		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

// Havok 2014.1 hkUnionFind.h
class hkUnionFind
{
	public:
		typedef hkFixedArray<int> IntArray;

		hkResult assignGroups( hkArray<int>& elementsPerGroup );
		int collapseTree();

	public:
		IntArray& m_parents;
		int m_numNodes;
		hkBool32 m_isCollapsed;
		int m_numRoots;
		hkDebugOnlyMember<hkBool32> m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e39e0
hkResult hkUnionFind::assignGroups( hkArray<int>& elementsPerGroup )
{
	int numRoots = collapseTree();
	hkResult res = elementsPerGroup.reserve(numRoots);
	if ( res != HK_SUCCESS )
	{
		return HK_FAILURE;
	}

	// assign group indices to roots
	int group = 0;
	for (int i = 0; i < m_numNodes; i++)
	{
		if ( m_parents[i] < 0 )
		{
			elementsPerGroup.pushBackUnchecked( -m_parents[i] );
			m_parents[i] = group;
			group++;
		}
		else
		{
			m_parents[i] = m_parents[ m_parents[i] ];
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hkUnionFind_assignGroups

// @f4 0x1418e3e10
namespace ns_hkUnionFind_moveBiggestGroupToIndexZero {
struct BucketSorter {
    hkArray<int>* m_keys;
    int m_numKeys;

    int moveLargestToFront(hkArray<int>& counts);
};

int BucketSorter::moveLargestToFront(hkArray<int>& counts) {
    int numBuckets = counts.getSize();
    int maxVal = counts[0];
    int maxIdx = 0;
    for (int i = 1; i < numBuckets; ++i) {
        if (counts[i] > maxVal) {
            maxVal = counts[i];
            maxIdx = i;
        }
    }
    if (maxIdx == 0) {
        return 0;
    }
    hkArray<int, hkContainerTempAllocator> remap(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        remap[i] = i;
    }
    remap[0] = maxIdx;
    remap[maxIdx] = 0;
    int tmp = counts[maxIdx];
    counts[maxIdx] = counts[0];
    counts[0] = tmp;
    for (int i = 0; i < m_numKeys; ++i) {
        (*m_keys)[i] = remap[(*m_keys)[i]];
    }
    return maxIdx;
}
}   // namespace ns_hkUnionFind_moveBiggestGroupToIndexZero

// @f4 0x1418e3fd0
namespace ns_hkUnionFind_findRootOfNode {
template <class T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }

private:
    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int findRootOfNode(int i);

private:
    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
};

// src: PC_PDB_2019 0x1418e3fd0
int hkUnionFind::findRootOfNode(int i)
{
    int node = i;
    int root = i;
    while (m_parents[root] >= 0) {
        root = m_parents[root];
    }
    while (m_parents[node] >= 0) {
        const int parent = m_parents[node];
        m_parents[node] = root;
        node = parent;
    }
    return node;
}
}   // namespace ns_hkUnionFind_findRootOfNode
