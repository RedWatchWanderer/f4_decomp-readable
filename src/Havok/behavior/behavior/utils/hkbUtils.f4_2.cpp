// Functions of Havok/behavior/behavior/utils/hkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141883230
namespace ns_hkbUtils_collectNodesLeafFirstInternal {
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}
	__forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			this->clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

class hkbNode;
class hkbBehaviorGraph;

struct hkbNodeChildInfo
{
	hkbNode* m_node;
	void* m_childPtr;
	void* m_pad;
};

class hkbNode
{
public:
	enum GetChildrenFlagBits { FLAG_NONE = 0 };
	struct ChildrenInfo
	{
		__forceinline ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos) : m_childInfos(childInfos) {}
		hkArray<hkbNodeChildInfo>& m_childInfos;
	};
	virtual ~hkbNode();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual int getMaxNumChildren(GetChildrenFlagBits flags);
	virtual void getChildren(GetChildrenFlagBits flags, ChildrenInfo& childrenInfo);

	char m_pad8[0x43 - 8];
	unsigned char m_type;
};

class hkbBehaviorGraph : public hkbNode
{
};

class hkbUtils
{
public:
	struct NodeBehaviorPair
	{
		__forceinline NodeBehaviorPair(hkbNode* node, const hkbBehaviorGraph* behavior) : m_node(node), m_behavior(behavior) {}
		hkbNode* m_node;
		const hkbBehaviorGraph* m_behavior;
	};
private:
	static void collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap);
};

// src: PC_PDB_2019 0x141883230
void hkbUtils::collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap)
{
	if (behavior && rootNodeTemplate->m_type == 1)
	{
		behavior = static_cast<const hkbBehaviorGraph*>(rootNodeTemplate);
	}

	hkLocalArray<hkbNodeChildInfo> childInfos(rootNodeTemplate->getMaxNumChildren((hkbNode::GetChildrenFlagBits)flags));
	hkbNode::ChildrenInfo childrenInfo(childInfos);
	rootNodeTemplate->getChildren((hkbNode::GetChildrenFlagBits)flags, childrenInfo);

	int numChildren = childInfos.getSize();
	if (numChildren > 0)
	for (int i = 0; i < numChildren; i++)
	{
		hkbNode* child = childInfos[i].m_node;
		if (child && !nodeToIndexMap.isValid(nodeToIndexMap.findKey(child)))
		{
			collectNodesLeafFirstInternal(child, behavior, flags, nodeInfo, nodeToIndexMap);
		}
	}

	nodeToIndexMap.insert(rootNodeTemplate, nodeInfo.getSize());
	nodeInfo.pushBack(NodeBehaviorPair(rootNodeTemplate, behavior));
}
}   // namespace ns_hkbUtils_collectNodesLeafFirstInternal

// @f4 0x141883990
namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141883990
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template class hkLocalPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_dtor
